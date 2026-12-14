// Exercise the same settings store as the launcher in an isolated profile.
#include "disc_progress.hpp"
#include "mod_manager.hpp"
#include "settings_draft.hpp"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <set>

namespace fs = std::filesystem;
using namespace fe10::ui;

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "Launcher test failed on line %d: %s\n", __LINE__, #condition); \
    return false; \
} } while (false)

static bool settings(const fs::path& dir) {
    std::ofstream(dir / "settings.ini") << "[other]\nkey = preserved\n"
        "[graphics]\nresolution = custom\naspect = wide\nfullscreen = yes\n";
    SettingsDraft draft;
    draft.load();
    std::set<std::string> seen;
    int audio = -1, volume = -1;
    for (int p = 0; p < (int)pages.size(); ++p) {
        const auto& options = pages[p].options;
        CHECK(!options.empty() && options.size() <= 7);
        for (int r = 0; r < (int)options.size(); ++r) {
            const auto& option = options[r];
            CHECK(seen.insert(option.key).second);
            CHECK(option.defaultIndex >= 0 && option.defaultIndex < (int)option.choices.size());
            std::string key = option.key;
            if (key == "audio.volume") {
                audio = p;
                volume = r;
            }
            if (key == "graphics.resolution") {
                CHECK(std::string(draft.label(p, r)) == "Custom");
                continue;
            }
            CHECK(std::string(draft.label(p, r)) == option.choices[option.defaultIndex].label);
            draft.step(p, r, 1);
            CHECK(draft.changed(p, r));
            draft.step(p, r, -1);
            CHECK(!draft.changed(p, r));
        }
    }
    CHECK(audio >= 0 && volume >= 0);
    draft.step(audio, volume, -1);
    CHECK(std::string(draft.label(audio, volume)) == "90%");
    draft.load(); // Cancel
    CHECK(std::string(draft.label(audio, volume)) == "100%");
    draft.step(audio, volume, -1);
    CHECK(draft.save());
    fe10_settings_load();
    CHECK(fe10_setting_int("audio.volume", -1) == 90);
    CHECK(std::string(fe10_setting("graphics.resolution", "")) == "custom");
    CHECK(std::string(fe10_setting("graphics.aspect", "")) == "wide");
    CHECK(std::string(fe10_setting("other.key", "")) == "preserved");

    draft.load();
    draft.reset(audio);
    CHECK(fs::create_directory(dir / "settings.ini.tmp")); // force a write error
    CHECK(!draft.save());
    CHECK(fe10_setting_int("audio.volume", -1) == 90);
    fs::remove(dir / "settings.ini.tmp");
    CHECK(draft.save()); // retry
    CHECK(fe10_setting_int("audio.volume", -1) == 100);
    return true;
}

static bool progress(const fs::path& dir) {
    const auto working = dir / "game.partial";
    const auto fstPath = working / "sys/fst.bin";
    const auto files = working / "files";
    DiscProgress progress;
    CHECK(progress.sample() == -1);
    fs::create_directories(working / "sys");
    fs::create_directories(files / "nested");
    // Root directory and two files of 256 and 768 bytes, all big endian.
    std::array<char, 36> fst{};
    fst[0] = 1;
    fst[11] = 3;
    fst[22] = 1;
    fst[34] = 3;
    std::ofstream(fstPath, std::ios::binary).write(fst.data(), fst.size() - 1);
    CHECK(progress.sample() == -1);
    std::ofstream(fstPath, std::ios::binary).write(fst.data(), fst.size());
    CHECK(progress.sample() == 0);
    std::ofstream(files / "a").close();
    fs::resize_file(files / "a", 256);
    CHECK(progress.sample() == 25);
    std::ofstream(files / "nested/b").close();
    fs::resize_file(files / "nested/b", 768);
    CHECK(progress.sample() == 99);
    fs::rename(working, dir / "game");
    CHECK(progress.sample() == -1);
    return true;
}

static bool mod_manager(const fs::path& dir) {
    namespace mods = fe10::mods;
    const auto modsDir = dir / "mods";
    const auto alpha = modsDir / "alpha, pack";
    const auto zeta = modsDir / "zeta";
    fs::create_directories(alpha / "Xbox/files/Fonts");
    fs::create_directories(alpha / "Xbox/textures/fonts");
    fs::create_directories(alpha / "PlayStation/files");
    fs::create_directories(alpha / "Switch/files");
    fs::create_directories(zeta / "files/fonts");
    fs::create_directories(zeta / "textures/other");
    std::ofstream(alpha / "mod.ini") << "[mod]\nname = Alpha & player\n"
        "description = <menu glyphs>\npriority = 20\n"
        "variants = Xbox, PlayStation, Switch\nlabels = Xbox, PlayStation, Switch Pro\n";
    std::ofstream(alpha / "Xbox/files/Fonts/Font.cms").close();
    std::ofstream(zeta / "files/fonts/font.cms").close();
    std::ofstream(alpha / "Xbox/textures/fonts/tex1_16x16_aaaaaaaaaaaaaaaa_14.png").close();
    std::ofstream(zeta / "textures/other/tex1_16x16_AAAAAAAAAAAAAAAA_14.dds").close();
#ifdef _WIN32
    CHECK(_putenv_s("FE10_MODS_DIR", modsDir.string().c_str()) == 0);
#else
    CHECK(setenv("FE10_MODS_DIR", modsDir.c_str(), 1) == 0);
#endif

    auto catalog = mods::discover(fe10_mods_dir());
    CHECK(catalog.size() == 2);
    mods::order_by_priority(catalog, {}, true);
    CHECK(catalog.front().id == "zeta");
    mods::order_by_priority(catalog, {}, false);
    CHECK(catalog.front().id == "alpha, pack");

    ModManager manager;
    auto html = manager.html();
    CHECK(html.find("Alpha &amp; player") < html.find("zeta"));
    CHECK(html.find("&lt;menu glyphs&gt;") != std::string::npos);
    CHECK(html.find("Xbox (selected)") != std::string::npos);
    CHECK(html.find("Switch Pro") != std::string::npos);
    CHECK(html.find("Shares 1 disc file and 1 texture") != std::string::npos);
    manager.action("mod-variant-0-1");
    CHECK(std::string(fe10_mod_variant(fe10_mods_dir(), "alpha, pack")) == "PlayStation");
    CHECK(manager.html().find("Shares") == std::string::npos);
    manager.action("mod-variant-0-0");
    CHECK(manager.html().find("Shares") != std::string::npos);
    manager.action("mod-toggle-1");
    CHECK(!fe10_mod_enabled(fe10_mods_dir(), "zeta"));
    CHECK(manager.html().find("Shares") == std::string::npos);
    manager.action("mod-toggle-1");

    CHECK(fs::create_directory(dir / "settings.ini.tmp"));
    manager.reorder("mod-drag-1", "mod-row-0");
    CHECK(manager.html().find("could not be saved") != std::string::npos);
    CHECK(mods::read_order().empty());
    fs::remove(dir / "settings.ini.tmp");

    manager.reorder("mod-drag-1", "mod-row-0");
    fe10_settings_load();
    auto order = mods::read_order();
    CHECK(order == (std::vector<std::string>{"zeta", "alpha, pack"}));
    html = manager.html();
    CHECK(html.find("zeta") < html.find("Alpha &amp; player"));
    CHECK(html.find("could not be saved") == std::string::npos);
    manager.action("mod-up-1");
    fe10_settings_load();
    order = mods::read_order();
    CHECK(order == (std::vector<std::string>{"alpha, pack", "zeta"}));
    mods::order_by_priority(catalog, order, true);
    CHECK(catalog.front().id == "alpha, pack");
    mods::order_by_priority(catalog, order, false);
    CHECK(catalog.front().id == "alpha, pack");

    // A long order round-trips through settings.ini as one value.
    for (int i = 0; i < 100; ++i) order.push_back("a mod folder with punctuation;=, " + std::to_string(i));
    fe10_setting_set("mod-order.ids", mods::encode_order(order).c_str());
    CHECK(fe10_settings_save());
    fe10_settings_load();
    CHECK(mods::read_order() == order);
    return true;
}

int main() {
    auto dir = fs::temp_directory_path() /
        ("fe10-launcher-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    if (!fs::create_directory(dir)) return 1;
#ifdef _WIN32
    if (_putenv_s("FE10_USER_DIR", dir.string().c_str()) != 0) return 1;
#else
    if (setenv("FE10_USER_DIR", dir.c_str(), 1) != 0) return 1;
#endif
    bool ok = settings(dir) && progress(dir) && mod_manager(dir);
    fs::remove_all(dir);
    if (!ok) return 1;
    std::puts("Launcher settings, extraction progress and mod management passed.");
    return 0;
}
