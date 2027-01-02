// Exercise the same settings store as the launcher in an isolated profile.
#include "controllers.hpp"
#include "diagnostics.hpp"
#include "disc_progress.hpp"
#include "fe10/bindings.hpp"
#include "fe10/cloud.h"
#include "fe10/input_bindings.hpp"
#include "fe10/shader_progress.hpp"
#include "fe10/vfs.hpp"

#include <SDL3/SDL_init.h>
#include "mod_manager.hpp"
#include "settings_draft.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <set>
#include <string_view>

namespace fs = std::filesystem;
using namespace fe10::ui;

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "Launcher test failed on line %d: %s\n", __LINE__, #condition); \
    return false; \
} } while (false)

static std::string readText(const fs::path& path) {
    std::ifstream file(path);
    return {std::istreambuf_iterator<char>(file), {}};
}

static bool settings(const fs::path& dir) {
    std::ofstream(dir / "settings.ini") << "[other]\nkey = preserved\n"
        "[graphics]\nresolution = custom\naspect = wide\nfullscreen = yes\n";
    SettingsDraft draft;
    draft.load();
    std::set<std::string> seen;
    int audio = -1, volume = -1;
    for (int p = 0; p < (int)pages.size(); ++p) {
        const auto& options = pages[p].options;
        // The parchment fits nine rows, including the Controls bindings shortcut.
        CHECK(!options.empty() && options.size() + (p == pageIndex("Controls")) <= 9);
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
            if (option.unavailable && option.unavailable()) {
                CHECK(!draft.step(p, r, 1));
                CHECK(!draft.changed(p, r));
                continue;
            }
            const int count = (int)option.choices.size();
            const int toward = option.defaultIndex + 1 < count ? 1 : -1;
            CHECK(draft.step(p, r, toward));
            CHECK(draft.changed(p, r) && draft.dirty());
            CHECK(draft.step(p, r, -toward));
            CHECK(!draft.changed(p, r) && !draft.dirty());
            if (count == 2) { // Toggles flip both ways.
                CHECK(draft.step(p, r, -toward) && draft.step(p, r, -toward) && !draft.changed(p, r));
            } else { // Longer lists stop at either end.
                const int end = toward > 0 ? 0 : count - 1;
                for (int i = 0; i < count; ++i) draft.step(p, r, -toward);
                CHECK(!draft.step(p, r, -toward));
                CHECK(std::string(draft.label(p, r)) == option.choices[end].label);
                for (int i = 0; i < count; ++i) draft.step(p, r, toward);
                CHECK(!draft.step(p, r, toward));
                draft.load();
            }
        }
    }
    CHECK(audio >= 0 && volume >= 0);
    CHECK(!draft.step(audio, volume, 1)); // 100% stays at 100%.
    CHECK(std::string(draft.label(audio, volume)) == "100%");
    draft.step(audio, volume, -1);
    CHECK(std::string(draft.label(audio, volume)) == "99%");
    draft.load(); // Cancel
    CHECK(std::string(draft.label(audio, volume)) == "100%");
    draft.step(audio, volume, -1);
    CHECK(draft.save());
    fe10_settings_load();
    CHECK(fe10_setting_int("audio.volume", -1) == 99);
    CHECK(std::string(fe10_setting("graphics.resolution", "")) == "custom");
    CHECK(std::string(fe10_setting("graphics.aspect", "")) == "wide");
    CHECK(std::string(fe10_setting("other.key", "")) == "preserved");

    draft.load();
    draft.reset(audio);
    CHECK(fs::create_directory(dir / "settings.ini.tmp")); // force a write error
    CHECK(!draft.save());
    CHECK(fe10_setting_int("audio.volume", -1) == 99);
    fs::remove(dir / "settings.ini.tmp");
    CHECK(draft.save()); // retry
    CHECK(fe10_setting_int("audio.volume", -1) == 100);
    return true;
}

static bool find_option(std::string_view key, int& page, int& row) {
    for (page = 0; page < (int)pages.size(); ++page)
        for (row = 0; row < (int)pages[page].options.size(); ++row)
            if (key == pages[page].options[row].key) return true;
    return false;
}

static bool interpolationSettings(const fs::path& dir) {
    using namespace fe10::interpolation;
    CHECK(targetHz("auto", 120, std::nullopt) == 0);
    CHECK(targetHz("auto", 120, 0.f) == 0);
    CHECK(targetHz("auto", 120, 60.f) == 0);
    CHECK(targetHz("auto", 120, 89.49f) == 0);
    CHECK(targetHz("auto", 120, 89.99f) == 90);
    CHECK(targetHz("auto", 120, 119.88f) == 120);
    CHECK(targetHz("auto", 120, 164.9f) == 165);
    CHECK(targetHz("auto", 120, 360.f) == 240);
    CHECK(targetHz("off", 120, 240.f) == 0);
    CHECK(targetHz("240", 120, 144.f) == 144);
    CHECK(targetHz("144", 120, 240.f) == 144);
    CHECK(targetHz("custom", 137, 165.f) == 137);
    CHECK(targetHz("custom", 137, 60.f) == 0);
    CHECK(targetHz("custom", 237, std::nullopt) == 237);
    CHECK(customHz("89") == 120 && customHz("241") == 120 && customHz("137x") == 120);

    int graphics, row, page, rate;
    CHECK(find_option(modeKey, graphics, row) && find_option(rateKey, page, rate));
    CHECK(page == graphics && rate == row + 1);
    const auto previous = readText(dir / "settings.ini");
    SettingsDraft draft;
    draft.load();
    CHECK(std::string(draft.label(page, row)) == "Auto" && !draft.visible(page, rate));
    CHECK(draft.set(page, row, modeIndex("custom")) && draft.visible(page, rate));
    CHECK(std::string(draft.label(page, rate)) == "120 FPS");
    CHECK(draft.set(page, rate, -1) && std::string(draft.label(page, rate)) == "90 FPS");
    CHECK(draft.set(page, rate, 999) && std::string(draft.label(page, rate)) == "240 FPS");
    CHECK(draft.set(page, rate, 137 - minHz) && draft.save());
    fe10_settings_load();
    draft.load();
    CHECK(!draft.dirty() && draft.visible(page, rate) && std::string(draft.label(page, rate)) == "137 FPS");
    CHECK(draft.set(page, row, modeIndex("off")) && !draft.visible(page, rate) && draft.save());
    fe10_settings_load();
    CHECK(std::string(fe10_setting(modeKey, "")) == "off" && fe10_setting_int(rateKey, 0) == 137);
    draft.load();
    draft.reset(page);
    CHECK(std::string(draft.label(page, row)) == "Auto" && !draft.visible(page, rate));
    CHECK(std::string(draft.label(page, rate)) == "120 FPS");
    std::ofstream(dir / "settings.ini") << previous;
    fe10_settings_load();
    return true;
}

static bool sliders(const fs::path& dir) {
    int audio = -1, volume = -1, rewind = -1, uses = -1;
    CHECK(find_option("audio.volume", audio, volume) && pages[audio].options[volume].slider);
    CHECK(find_option("rewind.per_chapter", rewind, uses) && pages[rewind].options[uses].slider);
    CHECK(pages[audio].options[volume].choices.size() == 101);

    const std::string previous = readText(dir / "settings.ini");
    // Any whole percent is a choice; a count above the list sits at its nearest choice, unsaved.
    std::ofstream(dir / "settings.ini") << "[audio]\nvolume = 35\n[rewind]\nper_chapter = 15\n";
    fe10_settings_load();
    SettingsDraft draft;
    draft.load();
    CHECK(std::string(draft.label(audio, volume)) == "35%" && draft.position(audio, volume) == 35);
    CHECK(std::string(draft.label(rewind, uses)) == "Custom" && draft.position(rewind, uses) == 9);
    CHECK(!draft.dirty() && draft.save());
    fe10_settings_load();
    CHECK(fe10_setting_int("rewind.per_chapter", -1) == 15);

    CHECK(draft.set(rewind, uses, -5) && std::string(draft.label(rewind, uses)) == "1");
    CHECK(draft.set(rewind, uses, 99) && std::string(draft.label(rewind, uses)) == "Unlimited");
    CHECK(!draft.set(rewind, uses, 10));
    draft.load();
    CHECK(draft.step(rewind, uses, -1) && std::string(draft.label(rewind, uses)) == "9");
    draft.load();
    CHECK(draft.step(rewind, uses, 1) && std::string(draft.label(rewind, uses)) == "Unlimited");

    CHECK(draft.set(audio, volume, 150) && draft.position(audio, volume) == 100);
    CHECK(draft.set(audio, volume, 7) && std::string(draft.label(audio, volume)) == "7%");
    CHECK(draft.save());
    fe10_settings_load();
    CHECK(fe10_setting_int("audio.volume", -1) == 7);

    std::ofstream(dir / "settings.ini") << "[audio]\nvolume = loud\n";
    fe10_settings_load();
    draft.load();
    CHECK(std::string(draft.label(audio, volume)) == "Custom" &&
          draft.position(audio, volume) == pages[audio].options[volume].defaultIndex);
    std::ofstream(dir / "settings.ini") << previous;
    fe10_settings_load();
    return true;
}

static bool shader_bar() {
    fe10::ShaderProgress bar;
    bar.update(0, 100, 1000, false);
    CHECK(!bar.visible());
    bar.update(30, 100, 1150, false); // Counted from what was already created.
    CHECK(bar.visible() && bar.fraction() == 0. && bar.label().ends_with("0 of 30"));
    bar.update(20, 110, 1300, false);
    const double eased = bar.fraction();
    CHECK(eased > 0. && eased < 1. / 3 && bar.label().ends_with("10 of 30"));
    bar.update(50, 110, 1450, false); // More queued: the total grows, the bar holds.
    CHECK(bar.fraction() >= eased && bar.label().ends_with("10 of 60"));
    bar.update(0, 160, 1600, false);
    CHECK(bar.visible() && bar.fraction() == 1. && bar.label().ends_with("60 of 60"));
    bar.update(0, 160, 1600 + fe10::ShaderProgress::kHoldMs, false);
    CHECK(!bar.visible());
    bar.update(4, 160, 3000, true); // A new batch; no easing with reduced motion.
    bar.update(2, 162, 3150, true);
    CHECK(bar.fraction() == .5 && bar.label().ends_with("2 of 4"));
    return true;
}

static bool extraction_bar() {
    constexpr std::uint64_t frame = 16'000'000, gigabyte = 1'000'000'000;
    ExtractionBar bar;
    bar.update({}, frame, false);
    CHECK(bar.fraction() == 0. && bar.markup().starts_with("Reading your disc"));
    // Eases toward a new sample, and stays put when a later one is lower.
    bar.update({2 * gigabyte, 4 * gigabyte}, 2 * frame, false);
    const double first = bar.fraction();
    CHECK(first > 0. && first < .5);
    bar.update({gigabyte, 4 * gigabyte}, 3 * frame, false);
    CHECK(bar.fraction() > first && bar.fraction() < .5);
    for (int i = 4; i < 400; ++i) bar.update({gigabyte, 4 * gigabyte}, i * frame, false);
    CHECK(bar.fraction() == .5 && bar.markup() == "Extracting game files · 50%<br/>2.0 of 4.0 GB");
    bar.update({4 * gigabyte, 4 * gigabyte}, 400 * frame, true); // Reduced motion does not ease.
    CHECK(bar.fraction() == 1. && bar.markup().starts_with("Checking"));
    bar.reset();
    bar.update({gigabyte, 4 * gigabyte}, frame, false);
    bar.complete(); // Full at once, whatever the easing had reached.
    CHECK(bar.fraction() == 1. && bar.markup() == "Game files ready.");
    bar.reset();
    CHECK(bar.fraction() == 0.);
    return true;
}

static bool progress(const fs::path& dir) {
    const auto working = dir / "game.partial";
    const auto fstPath = working / "sys/fst.bin";
    const auto files = working / "files";
    DiscProgress progress;
    const auto sample = [&](std::uint64_t done, std::uint64_t total) {
        const auto bytes = progress.sample();
        return bytes.done == done && bytes.total == total;
    };
    CHECK(sample(0, 0));
    fs::create_directories(working / "sys");
    fs::create_directories(files / "nested");
    // Big endian file table: root, a (256), nested/ {"\x82\x86" (256), b (512)}.
    // The Shift JIS name stands for one whose extracted name cannot be predicted.
    const char names[] = "a\0nested\0\x82\x86\0b";
    std::array<char, 5 * 12 + sizeof(names)> fst{};
    const auto entry = [&](int index, char type, int name, std::uint32_t value) {
        auto* bytes = fst.data() + index * 12;
        bytes[0] = type;
        bytes[3] = char(name);
        for (int i = 0; i < 4; ++i) bytes[8 + i] = char(value >> (24 - 8 * i));
    };
    entry(0, 1, 0, 5);
    entry(1, 0, 0, 256);
    entry(2, 1, 2, 5);
    entry(3, 0, 9, 256);
    entry(4, 0, 12, 512);
    std::copy(std::begin(names), std::end(names), fst.begin() + 60);
    std::ofstream(fstPath, std::ios::binary).write(fst.data(), 59);
    CHECK(sample(0, 0));
    std::ofstream(fstPath, std::ios::binary).write(fst.data(), fst.size());
    CHECK(sample(0, 1024));
    std::ofstream(files / "a").close();
    fs::resize_file(files / "a", 100);
    CHECK(sample(100, 1024));
    fs::resize_file(files / "a", 256);
    CHECK(sample(256, 1024));
    std::ofstream(files / "nested/b").close();
    CHECK(sample(512, 1024));
    fs::resize_file(files / "nested/b", 300);
    CHECK(sample(812, 1024));
    fs::resize_file(files / "nested/b", 512);
    CHECK(sample(1024, 1024));
    fs::rename(working, dir / "game");
    CHECK(sample(0, 0));
    return true;
}

// The shortcuts of the bottom line as one text.
static std::string spoken(const std::vector<Controllers::Shortcut>& shortcuts) {
    std::string text;
    for (const auto& [key, label] : shortcuts) text += (text.empty() ? "" : " · ") + key + " " + label;
    return text;
}

// The Mods screen shows the details of one mod at a time: the list, then the details of every mod.
static std::string everyMod(ModManager& manager) {
    auto page = manager.html();
    const auto list = page.substr(0, page.find("<div id='mod-detail'>"));
    page = list;
    for (size_t i = 0; list.find("id='mod-row-" + std::to_string(i) + "'") != std::string::npos; ++i) {
        manager.select(i);
        page += "<div id='mod-detail'>" + manager.details();
    }
    return page;
}

// The details of the mod called `name` (escaped), in everyMod().
static std::string detailOf(const std::string& page, const std::string& name) {
    const auto at = page.find("<div class='mod-title'>" + name);
    return at == std::string::npos ? std::string() : page.substr(at, page.find("<div id='mod-detail'>", at) - at);
}

// The ID of the switch of the mod called `name` (escaped).
static std::string toggleOf(const std::string& page, const std::string& name) {
    const auto at = page.find("<div class='mod-name'>" + name);
    const auto id = at == std::string::npos ? at : page.rfind("mod-toggle-", at);
    return id == std::string::npos ? std::string() : page.substr(id, page.find('\'', id) - id);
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
    auto html = everyMod(manager);
    CHECK(html.find("Alpha &amp; player") < html.find("zeta"));
    CHECK(html.find("&lt;menu glyphs&gt;") != std::string::npos);
    CHECK(html.find("<span class='mod-setting-value'>Xbox</span>") != std::string::npos);
    CHECK(html.find("Shares 1 disc file and 1 texture with zeta. Move one") != std::string::npos);
    CHECK(html.find("Shares files with zeta") != std::string::npos); // No saved order: no winner to name.
    manager.action("mod-variant-0-prev"); // The arrows wrap.
    CHECK(everyMod(manager).find("Switch Pro") != std::string::npos);
    manager.action("mod-variant-0-next");
    manager.action("mod-variant-0-1");
    CHECK(std::string(fe10_mod_variant(fe10_mods_dir(), "alpha, pack")) == "PlayStation");
    CHECK(everyMod(manager).find("Shares") == std::string::npos);
    manager.action("mod-variant-0-0");
    CHECK(everyMod(manager).find("Shares") != std::string::npos);
    manager.action("mod-toggle-1");
    CHECK(!fe10_mod_enabled(fe10_mods_dir(), "zeta"));
    CHECK(everyMod(manager).find("Shares") == std::string::npos);
    manager.action("mod-toggle-1");

    CHECK(fs::create_directory(dir / "settings.ini.tmp"));
    manager.reorder("mod-drag-1", "mod-row-0");
    CHECK(everyMod(manager).find("could not be saved") != std::string::npos);
    CHECK(mods::read_order().empty());
    fs::remove(dir / "settings.ini.tmp");

    manager.reorder("mod-drag-1", "mod-row-0");
    fe10_settings_load();
    auto order = mods::read_order();
    CHECK(order == (std::vector<std::string>{"zeta", "alpha, pack"}));
    html = everyMod(manager);
    CHECK(html.find("zeta") < html.find("Alpha &amp; player"));
    CHECK(html.find("could not be saved") == std::string::npos);
    CHECK(html.find("Wins over Alpha &amp; player") != std::string::npos);
    CHECK(html.find("Partly hidden by zeta") != std::string::npos);
    CHECK(manager.select(0) && !manager.select(0) && !manager.select(2) && manager.focusId() == "mod-toggle-0");
    manager.action("mod-up-1");
    CHECK(manager.focusId("mod-up-1") == "mod-down-0"); // The moved mod is first now, and stays selected.
    CHECK(detailOf(everyMod(manager), "zeta").find("That mod is higher") != std::string::npos);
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

    const auto persisted = readText(dir / "settings.ini");
#ifdef _WIN32
    CHECK(_putenv_s("FE10_SESSION_NO_MODS", "1") == 0);
#else
    CHECK(setenv("FE10_SESSION_NO_MODS", "1", 1) == 0);
#endif
    CHECK(fe10_session_mods_disabled());
    CHECK(!fe10_mod_enabled(fe10_mods_dir(), "zeta"));
    CHECK(!fe10_mod_enabled(fe10_mods_dir(), "alpha, pack"));
    CHECK(readText(dir / "settings.ini") == persisted && mods::read_order() == order);
#ifdef _WIN32
    CHECK(_putenv_s("FE10_SESSION_NO_MODS", "") == 0);
#else
    CHECK(unsetenv("FE10_SESSION_NO_MODS") == 0);
#endif
    CHECK(!fe10_session_mods_disabled());
    CHECK(fe10_mod_enabled(fe10_mods_dir(), "zeta"));
    CHECK(fe10_mod_enabled(fe10_mods_dir(), "alpha, pack"));
    CHECK(std::string(fe10_mod_variant(fe10_mods_dir(), "alpha, pack")) == "Xbox");

    // Removal asks first, can be cancelled, and deletes only the chosen folder.
    ModManager removal;
    html = everyMod(removal);
    CHECK(html.find("mod-remove-1") != std::string::npos && html.find("Shares") != std::string::npos);
    removal.action("mod-remove-confirm"); // Ignored without a pending request.
    removal.action("mod-remove-1");
    html = removal.html();
    CHECK(removal.confirming() && html.find("mod-remove-confirm") != std::string::npos);
    CHECK(html.find("mod-toggle-") == std::string::npos && !removal.select(0)); // The list waits too.
    CHECK(removal.back() && !removal.confirming() && !removal.back());
    CHECK(fs::is_directory(zeta) && fs::is_directory(alpha));
    removal.action("mod-remove-1");
    removal.action("mod-toggle-0"); // Other actions wait for the answer.
    CHECK(removal.confirming() && fe10_mod_enabled(fe10_mods_dir(), "alpha, pack"));
    removal.action("mod-remove-confirm");
    CHECK(!removal.confirming() && !fs::exists(zeta) && fs::is_directory(alpha));
    html = everyMod(removal);
    CHECK(html.find("zeta") == std::string::npos && html.find("Shares") == std::string::npos);
    CHECK(html.find("Alpha &amp; player") != std::string::npos);
    return true;
}

static bool binding_model(const fs::path& dir) {
    using namespace fe10::input;
    const std::string previous = readText(dir / "settings.ini");
    std::ofstream(dir / "settings.ini") << "[input]\nkey.cancel = Escape\n"
        "[controller]\npad1.up = north\n";
    fe10_settings_load();
    const In keyF{In::Key, SDL_SCANCODE_F};
    const In west{In::PadBtn, SDL_GAMEPAD_BUTTON_WEST};

    Bindings shared;
    shared.load("");
    CHECK(listName(shared.list(FE10_ACT_UP, Column::Keyboard)) == listName(parseList(kActs[FE10_ACT_UP].defKeys)));
    CHECK(shared.text(FE10_ACT_CANCEL, Column::Keyboard) == "Escape");
    CHECK(shared.text(FE10_ACT_CONFIRM, Column::Controller) == "A / Cross");
    CHECK(!shared.customized() && shared.useShared().empty() && shared.customize().empty());
    CHECK(Bindings::accepts(Column::Keyboard, keyF) && !Bindings::accepts(Column::Controller, keyF));
    CHECK(Bindings::accepts(Column::Controller, west) && !Bindings::accepts(Column::Keyboard, west));

    // Capture writes the shared set unless the profile is customized.
    auto entries = shared.capture({FE10_ACT_UP, Column::Keyboard, keyF});
    CHECK(entries.size() == 1 && entries[0].key == "input.key.up" && entries[0].value == "F");
    // An entry customizes the profile; every controller capture then writes its own entries.
    Bindings pad;
    pad.load("pad1");
    CHECK(pad.customized() && pad.differs(FE10_ACT_UP) && !pad.differs(FE10_ACT_DOWN));
    CHECK(pad.text(FE10_ACT_UP, Column::Controller) == "Y / Triangle");
    CHECK(pad.text(FE10_ACT_DOWN, Column::Controller) == shared.text(FE10_ACT_DOWN, Column::Controller));
    entries = pad.capture({FE10_ACT_DOWN, Column::Controller, west});
    CHECK(entries.size() == 2 && entries[0].key == "controller.pad1.down" && entries[0].value == "west");
    // West is the map menu's default, which would otherwise give way to the new entry.
    CHECK(entries[1].key == "controller.pad1.wii_a" && entries[1].value == "west");
    entries = pad.capture({FE10_ACT_DOWN, Column::Keyboard, keyF});
    CHECK(entries.size() == 1 && entries[0].key == "input.key.down");

    Bindings other;
    other.load("pad2");
    entries = other.capture({FE10_ACT_DOWN, Column::Controller, west});
    CHECK(!other.customized() && entries.size() == 2 && entries[0].key == "input.pad.down" &&
          entries[1].key == "input.pad.wii_a");
    Bindings::write(other.customize());
    other.load("pad2");
    CHECK(other.customized() && !other.differs(FE10_ACT_DOWN));
    CHECK(other.capture({FE10_ACT_DOWN, Column::Controller, west})[0].key == "controller.pad2.down");
    Bindings::write(other.useShared());
    other.load("pad2");
    CHECK(!other.customized());

    // Reset: the shared default, or the shared binding for a customized controller.
    entries = shared.reset(FE10_ACT_UP, Column::Controller);
    CHECK(entries.size() == 1 && entries[0].key == "input.pad.up" && entries[0].value == "dpup, lefty-");
    entries = pad.reset(FE10_ACT_UP, Column::Controller);
    CHECK(entries.size() == 1 && entries[0].key == "controller.pad1.up" && entries[0].value.empty());
    CHECK(pad.reset(FE10_ACT_DOWN, Column::Controller).empty());
    CHECK(pad.reset(FE10_ACT_UP, Column::Keyboard)[0].key == "input.key.up");
    CHECK(shared.resetAll().size() == 2 * FE10_ACT_COUNT);
    CHECK(pad.resetAll().size() == 2 * FE10_ACT_COUNT + 2);
    entries = pad.useShared();
    CHECK(entries.size() == 2 && entries[0].key == "controller.pad1.customized" &&
          entries[1].key == "controller.pad1.up" && entries[0].value.empty() && entries[1].value.empty());

    Bindings::write(pad.capture({FE10_ACT_DOWN, Column::Controller, west}));
    pad.load("pad1");
    CHECK(pad.differs(FE10_ACT_DOWN) && pad.text(FE10_ACT_DOWN, Column::Controller) == "X / Square");
    Bindings::write(pad.useShared());
    pad.load("pad1");
    CHECK(!pad.customized() && !pad.differs(FE10_ACT_UP));
    CHECK(pad.text(FE10_ACT_UP, Column::Controller) == shared.text(FE10_ACT_UP, Column::Controller));

    // Replace drops the alternatives, Add keeps them; a conflict is another action's same input.
    std::ofstream(dir / "settings.ini") << "[input]\n";
    fe10_settings_load();
    Bindings set;
    set.load("");
    const In south{In::PadBtn, SDL_GAMEPAD_BUTTON_SOUTH};
    const In leftStick{In::PadBtn, SDL_GAMEPAD_BUTTON_LEFT_STICK};
    CHECK(set.capture({FE10_ACT_UP, Column::Controller, leftStick})[0].value == "leftstick");
    CHECK(set.capture({FE10_ACT_UP, Column::Controller, leftStick, CaptureMode::Add})[0].value ==
          "dpup, lefty-, leftstick");
    CHECK(set.conflicts({FE10_ACT_UP, Column::Controller, leftStick}).empty());
    CHECK(set.conflicts({FE10_ACT_CONFIRM, Column::Controller, south}).empty());
    const Change stolen{FE10_ACT_TURBO, Column::Controller, south};
    CHECK(set.conflicts(stolen) == std::vector<int>{FE10_ACT_CONFIRM});
    // Keep both writes the other action's line too: its default would leave out the taken input.
    entries = set.capture(stolen);
    CHECK(entries.size() == 2 && entries[0].value == "south" && entries[1].key == "input.pad.confirm" &&
          entries[1].value == "south");
    // Swap: the other action takes the replaced binding. Move: it only loses the input.
    entries = set.capture(stolen, true);
    CHECK(entries.size() == 2 && entries[0].value == "south" && entries[1].key == "input.pad.confirm" &&
          entries[1].value == "rightshoulder");
    entries = set.capture({FE10_ACT_TURBO, Column::Controller, south, CaptureMode::Add}, true);
    CHECK(entries[0].value == "rightshoulder, south" && entries[1].value == "none");
    // "none" stays unbound, also as a customized entry that would otherwise inherit.
    Bindings::write({{"input.pad.confirm", "none"}, {"controller.pad3.cancel", "none"}});
    set.load("pad3");
    CHECK(set.list(FE10_ACT_CONFIRM, Column::Controller).empty());
    CHECK(set.list(FE10_ACT_CANCEL, Column::Controller).empty() && set.differs(FE10_ACT_CANCEL));

    Rebinding rebinding;
    set.load("");
    rebinding.choose(FE10_ACT_WII_A, Column::Controller);
    CHECK(rebinding.step() == Rebinding::Step::Choose);
    rebinding.listen(CaptureMode::Replace);
    CHECK(rebinding.receive(set, south).size() == 1 && rebinding.step() == Rebinding::Step::Idle);
    rebinding.choose(FE10_ACT_WII_A, Column::Controller);
    rebinding.listen(CaptureMode::Replace);
    CHECK(rebinding.receive(set, {In::PadBtn, SDL_GAMEPAD_BUTTON_NORTH}).empty());
    CHECK(rebinding.step() == Rebinding::Step::Conflict);
    CHECK(rebinding.question(set) == "Already used by Danger zone.");
    CHECK(std::string_view(rebinding.takeLabel(set)) == "Swap");
    CHECK(rebinding.resolve(set, false).size() == 2 && rebinding.step() == Rebinding::Step::Idle);

    // A settings file from before the WASD layout: old defaults become the new ones, own keys stay.
    const auto shown = [&](int action) { return set.text(action, Column::Keyboard); };
    std::ofstream(dir / "settings.ini") << "[input]\nkey.confirm = " << kActs[FE10_ACT_CONFIRM].oldKeys << "\n";
    fe10_settings_load();
    migrateKeyLayout();
    set.load("");
    CHECK(fe10_setting_int("input.layout", 1) == 2 && fs::exists(dir / "settings.ini.old"));
    CHECK(set.list(FE10_ACT_CONFIRM, Column::Keyboard).size() == parseList(kActs[FE10_ACT_CONFIRM].defKeys).size());
    const std::string wasd = shown(FE10_ACT_UP);
    std::ofstream(dir / "settings.ini") << "[input]\nkey.confirm = G\n";
    fe10_settings_load();
    migrateKeyLayout();
    set.load("");
    CHECK(shown(FE10_ACT_CONFIRM) == "G" && shown(FE10_ACT_UP) != wasd);
    // A default leaves out what another line took.
    std::ofstream(dir / "settings.ini") << "[input]\nlayout = 2\nkey.turbo = W\n";
    fe10_settings_load();
    set.load("");
    CHECK(shown(FE10_ACT_TURBO) == "W" && shown(FE10_ACT_UP) != wasd);
    fs::remove(dir / "settings.ini.old");

    std::ofstream(dir / "settings.ini") << previous;
    fe10_settings_load();
    return true;
}

static bool controllers(const fs::path& dir) {
    using namespace fe10::input;
    CHECK(SDL_Init(SDL_INIT_GAMEPAD));
    {
        // Without a controller, the keyboard column is there and takes keys, buttons and the wheel.
        Controllers alone;
        alone.open();
        CHECK(alone.html().find("cell-key") != std::string::npos);
        CHECK(alone.html().find("cell-pad") == std::string::npos);
        CHECK(!alone.setColumn(Column::Controller) && alone.column() == Column::Keyboard);
        const auto row = "bind-" + std::to_string(FE10_ACT_CONFIRM);
        const auto keys = [] {
            return std::string(fe10_setting("input.key.confirm", kActs[FE10_ACT_CONFIRM].defKeys));
        };
        alone.action(row);
        alone.action("capture-replace");
        CHECK(alone.capturingKeys() && alone.captureWheel(-1));
        CHECK(!alone.isCapturing() && keys() == "Wheel Down");
        alone.action(row);
        alone.action("capture-replace");
        CHECK(alone.captureKey(SDL_SCANCODE_F) && keys() == "F");
        alone.action(row);
        alone.action("capture-add");
        CHECK(alone.captureMouse(SDL_BUTTON_MIDDLE) && keys() == "F, Mouse Middle");
        CHECK(!alone.captureKey(SDL_SCANCODE_G));
        alone.action(row);
        alone.action("capture-replace");
        CHECK(!alone.captureKey(SDL_SCANCODE_UNKNOWN) && alone.isCapturing());
        CHECK(alone.back() && !alone.modal() && keys() == "F, Mouse Middle");
        // The separator of a settings line has a name of its own.
        alone.action(row);
        alone.action("capture-add");
        CHECK(alone.captureKey(SDL_SCANCODE_COMMA) && keys() == "F, Mouse Middle, Comma");
        CHECK(parseList(keys().c_str()).size() == 3);
        alone.action(row);
        alone.action("capture-reset");
        CHECK(!alone.modal() && keys() == kActs[FE10_ACT_CONFIRM].defKeys);

        // Reset all asks first, and recording a binding turns custom bindings back on.
        fe10_setting_set("input.layer", "off");
        alone.open();
        CHECK(alone.notice().find("Custom bindings are off") != std::string::npos);
        alone.action(row);
        alone.action("capture-replace");
        CHECK(alone.captureKey(SDL_SCANCODE_F) && fe10_setting_bool("input.layer", 0) == 1);
        CHECK(alone.notice().find("turned on") != std::string::npos);
        alone.action("reset-all");
        CHECK(alone.confirming() && alone.focusId() == "reset-all-confirm" && keys() == "F");
        CHECK(alone.back() && !alone.confirming() && keys() == "F");
        CHECK(!alone.back());
        alone.action("reset-all");
        alone.action("reset-all-confirm");
        CHECK(!alone.confirming() && keys() == kActs[FE10_ACT_CONFIRM].defKeys);
    }
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    auto attach = [&](const char* name, Uint16 vendor, Uint16 product) {
        desc.name = name;
        desc.vendor_id = vendor;
        desc.product_id = product;
        const auto id = SDL_AttachVirtualJoystick(&desc);
        return SDL_OpenGamepad(id);
    };
    auto* xbox = attach("Test Xbox", 0x045e, 0x0b12);
    auto* ps = attach("Test PlayStation", 0x054c, 0x0ce6);
    auto* sw = attach("Test Switch", 0x057e, 0x2009);
    CHECK(xbox && ps && sw);
    const auto xboxId = SDL_GetGamepadID(xbox);
    const auto psId = SDL_GetGamepadID(ps);
    const auto swId = SDL_GetGamepadID(sw);
    const auto xboxProfile = profileId(xboxId, xbox);
    const auto psProfile = profileId(psId, ps);
    CHECK(xboxProfile != psProfile);
    CHECK(spoken(Controllers::shortcuts(0, false)).find("Enter Select") != std::string::npos);
    CHECK(spoken(Controllers::shortcuts(0, false, true)).find("Click Select") != std::string::npos);
    CHECK(spoken(Controllers::shortcuts(xboxId, true)).find("LB / RB Tabs") != std::string::npos);
    CHECK(spoken(Controllers::shortcuts(psId, true)).find("L1 / R1 Tabs · × Select · ○ Back") != std::string::npos);
    CHECK(spoken(Controllers::shortcuts(swId, true)).find("L / R Tabs · A Select · B Back") != std::string::npos);

    Controllers manager;
    manager.open();
    const auto automatic = manager.status();
    manager.action("device-" + std::to_string(psId));
    fe10_setting_set("input.layer", "off");
    manager.action("controller-assign");
    CHECK(fe10_setting_bool("input.layer", 1) == 0); // Assigning a pad does not turn them on.
    fe10_setting_set("input.layer", "on");
    CHECK(manager.column() == Column::Controller && manager.html().find("cell-pad") != std::string::npos);
    CHECK(manager.status().find("Test PlayStation") != std::string::npos);
    CHECK(manager.footerStatus() == "Test PlayStation");
    CHECK(std::string(fe10_setting(port1Key, "")) == psProfile);

    const auto confirm = "bind-" + std::to_string(FE10_ACT_CONFIRM);
    // A row asks Replace or Add before it listens.
    auto rebind = [&](const char* mode) {
        manager.action(confirm);
        manager.action(mode);
    };
    manager.action(confirm);
    CHECK(manager.modal() && !manager.isCapturing() && manager.focusId() == "capture-replace");
    CHECK(manager.html().find("Add alternative") != std::string::npos);
    CHECK(!manager.captureButton(psId, SDL_GAMEPAD_BUTTON_WEST));
    CHECK(manager.back() && !manager.modal());

    // Assigning does not customize the pad: a capture changes the shared set. North is Danger zone's.
    rebind("capture-replace");
    CHECK(manager.isCapturing());
    CHECK(!manager.captureButton(xboxId, SDL_GAMEPAD_BUTTON_NORTH));
    CHECK(manager.captureButton(psId, SDL_GAMEPAD_BUTTON_NORTH));
    CHECK(!manager.isCapturing() && manager.focusId() == "conflict-take");
    CHECK(manager.notice() == "Already used by Danger zone.");
    CHECK(manager.html().find("Swap") != std::string::npos);
    CHECK(padBinding(xboxProfile, FE10_ACT_CONFIRM) == "south");
    manager.action("conflict-take");
    CHECK(padBinding(xboxProfile, FE10_ACT_CONFIRM) == "north");
    CHECK(padBinding(xboxProfile, FE10_ACT_WII_B) == "south");
    rebind("capture-replace");
    CHECK(manager.captureButton(psId, SDL_GAMEPAD_BUTTON_SOUTH));
    manager.action("conflict-take");
    CHECK(padBinding(xboxProfile, FE10_ACT_CONFIRM) == "south");
    CHECK(padBinding(xboxProfile, FE10_ACT_WII_B) == "north");

    CHECK(manager.html().find("Customize for this controller") != std::string::npos);
    manager.action("controller-custom");
    CHECK(manager.html().find("Use shared bindings") != std::string::npos);
    rebind("capture-replace");
    CHECK(manager.captureButton(psId, SDL_GAMEPAD_BUTTON_WEST));
    manager.action("conflict-keep");
    fe10_settings_load();
    CHECK(padBinding(psProfile, FE10_ACT_CONFIRM) == "west");
    CHECK(padBinding(psProfile, FE10_ACT_WII_A) == "west");
    CHECK(padBinding(xboxProfile, FE10_ACT_CONFIRM) == "south");
    CHECK(manager.html().find("□") != std::string::npos);

    CHECK(fs::create_directory(dir / "settings.ini.tmp"));
    rebind("capture-replace");
    CHECK(manager.captureButton(psId, SDL_GAMEPAD_BUTTON_NORTH));
    manager.action("conflict-keep");
    CHECK(manager.notice().find("Could not save") != std::string::npos);
    CHECK(padBinding(psProfile, FE10_ACT_CONFIRM) == "west");
    fs::remove(dir / "settings.ini.tmp");
    rebind("capture-replace");
    CHECK(manager.captureAxis(psId, SDL_GAMEPAD_AXIS_RIGHTX, -0.8f));
    CHECK(manager.notice().find("Already used by") != std::string::npos); // The camera's stick.
    manager.action("conflict-keep");
    CHECK(padBinding(psProfile, FE10_ACT_CONFIRM) == "rightx-");
    rebind("capture-add");
    CHECK(manager.captureButton(psId, SDL_GAMEPAD_BUTTON_LEFT_STICK));
    CHECK(padBinding(psProfile, FE10_ACT_CONFIRM) == "rightx-, leftstick");

    manager.action("controller-custom");
    CHECK(padBinding(psProfile, FE10_ACT_CONFIRM) == "south");
    rebind("capture-replace");
    CHECK(SDL_DetachVirtualJoystick(psId));
    CHECK(manager.refresh());
    CHECK(!manager.isCapturing() && !manager.modal());
    CHECK(manager.status().find("disconnected") != std::string::npos);
    CHECK(manager.footerStatus().empty());
    SDL_CloseGamepad(ps);
    ps = attach("Test PlayStation", 0x054c, 0x0ce6);
    CHECK(ps && manager.refresh());
    CHECK(manager.status().find("Test PlayStation") != std::string::npos);
    manager.action("controller-auto");
    CHECK(manager.status() == automatic);

    SDL_CloseGamepad(ps);
    SDL_CloseGamepad(sw);
    SDL_CloseGamepad(xbox);
    SDL_Quit();
    return true;
}

static bool cloud(const fs::path& dir) {
    const auto local = dir / "cloud-local";
    const auto remote = dir / "cloud-remote";
    fs::create_directories(local);
    fs::create_directories(remote);
#ifdef _WIN32
    CHECK(_putenv_s("FE10_CLOUD_DIR", remote.string().c_str()) == 0);
#else
    CHECK(setenv("FE10_CLOUD_DIR", remote.c_str(), 1) == 0);
#endif
    CHECK(fe10_cloud_unavailable() == nullptr);
    const auto save = local / "FE10_US.dat";
    const auto mirror = remote / save.filename();
    const auto savePath = local.string() + "/" + save.filename().string();
    std::ofstream(save) << "local save";
    std::ofstream(mirror) << "remote save";
    fs::last_write_time(save, fs::last_write_time(mirror) - std::chrono::minutes(5));
    fe10_cloud_init(local.string().c_str());
    CHECK(readText(save) == "local save");

    // The launcher's Saves panel writes the key at once (launcher_session_tests drives that row).
    CHECK(std::string_view(fe10_setting(fe10::cloud::key, "off")) == "off");
    fe10_setting_set(fe10::cloud::key, "icloud");
    CHECK(fe10_settings_save());
    fe10_settings_load();
    CHECK(std::string_view(fe10_setting(fe10::cloud::key, "")) == "icloud");
    fe10_cloud_saved(savePath.c_str());
    CHECK(readText(mirror) == "remote save");
    CHECK(readText(save) == "local save");

    fe10_cloud_init(local.string().c_str());
    CHECK(readText(save) == "remote save");
    const auto backup = fs::directory_iterator(local / "backup");
    CHECK(backup != fs::directory_iterator());
    CHECK(readText(backup->path()) == "local save");
    std::ofstream(save) << "next save";
    fe10_cloud_saved(savePath.c_str());
    CHECK(readText(mirror) == "next save");

    fe10_setting_set(fe10::cloud::key, "off");
    CHECK(fe10_settings_save());
    fe10_cloud_init(local.string().c_str());
    std::ofstream(save) << "unsynced save";
    fe10_cloud_saved(savePath.c_str());
    CHECK(readText(mirror) == "next save");
    return true;
}

static bool diagnostics(const fs::path& dir) {
    Diagnostics viewer;
    viewer.open();
    CHECK(viewer.html().find("No crash reports") != std::string::npos);

    const auto reports = dir / "crash_reports";
    const auto old = reports / "2026-12-14_12-00-00_2";
    const auto latest = reports / "2026-12-14_12-00-00_10";
    fs::create_directories(old);
    std::ofstream(old / "report.txt") << "Previous report\n";
    std::ofstream(dir / "last_run.log") << "A log from a prior session\n";
    viewer.startSession();
    viewer.showFailure();
    CHECK(viewer.notice().find("No new crash report") != std::string::npos);
    viewer.action("diagnostics-export");
    CHECK(!fs::exists(dir / "bug_reports"));
    viewer.action("diagnostics-preview-export");
    CHECK(viewer.html().find("No new game log") != std::string::npos);
    CHECK(viewer.html().find("No new crash report") != std::string::npos);
    CHECK(viewer.html().find("Previous report") == std::string::npos);
    CHECK(viewer.html().find("prior session") == std::string::npos);

    fs::create_directories(latest);
    {
        std::ofstream out(latest / "report.txt");
        out << "Fault at <unknown> & report\n";
        out << "Program: /Volumes/Private User/game.app/Contents/MacOS/fe10_host\n";
        for (int i = 0; i < 32; ++i) out << "Frame " << i << '\n';
    }
    viewer.showFailure();
    CHECK(viewer.notice().find(latest.filename().string()) != std::string::npos);
    CHECK(viewer.html().find("&lt;unknown&gt; &amp; report") != std::string::npos);
    CHECK(viewer.turnPage(1));
    CHECK(viewer.html().find("Page 2 / 3") != std::string::npos);
    CHECK(viewer.back());
    CHECK(viewer.html().find(latest.filename().string()) < viewer.html().find(old.filename().string()));

    {
        std::ofstream log(dir / "last_run.log");
        log << "Old log text\n" << std::string(300 * 1024, 'x') << "\nMost recent log line\n"
            << "Opened C:\\Users\\PersonalName\\game with spaces.iso\n"
            << "Read \\\\server\\private\\backup.dat\n"
            << "Root: ~/Private Folder/disc\n"
            << "Selected 'Private Local Folder/disc'\n";
    }
    viewer.open();
    viewer.action("diagnostics-log");
    CHECK(viewer.notice().find("Last 256 KiB") != std::string::npos);
    CHECK(viewer.html().find("Most recent log line") != std::string::npos);
    CHECK(viewer.html().find("Old log text") == std::string::npos);
    std::ofstream(latest / "mem1.bin") << "Memory dump";
    std::ofstream(latest / "settings.ini") << "Private settings";
    viewer.action("diagnostics-preview-export");
    const auto preview = viewer.html();
    CHECK(preview.find("Diagnostics build") != std::string::npos);
    CHECK(preview.find("Crash report") != std::string::npos);
    CHECK(preview.find("Most recent log line") != std::string::npos);
    CHECK(preview.find("[path redacted]") != std::string::npos);
    CHECK(preview.find("Private") == std::string::npos &&
          preview.find("PersonalName") == std::string::npos &&
          preview.find("server") == std::string::npos);
    // Saving must use the exact preview even if the log is later overwritten.
    std::ofstream(dir / "last_run.log") << "New text after preview\n";
    viewer.action("diagnostics-export");
    CHECK(viewer.notice().find("Saved to ") != std::string::npos);
    const auto exports = dir / "bug_reports";
    CHECK(std::distance(fs::directory_iterator(exports), fs::directory_iterator{}) == 1);
    const auto exported = fs::directory_iterator(exports)->path();
    CHECK(std::distance(fs::directory_iterator(exported), fs::directory_iterator{}) == 1);
    const auto report = readText(exported / "bug-report.txt");
    CHECK(report.find("Fault at <unknown> & report") != std::string::npos);
    CHECK(report.find("Most recent log line") != std::string::npos);
    CHECK(report.find("[path redacted]") != std::string::npos);
    CHECK(report.find("Private") == std::string::npos &&
          report.find("PersonalName") == std::string::npos &&
          report.find("server") == std::string::npos &&
          report.find("Memory dump") == std::string::npos &&
          report.find("Previous report") == std::string::npos &&
          report.find("New text after preview") == std::string::npos);

    fe10_setting_set("graphics.msaa", "4");
    fe10_setting_set("graphics.fullscreen", "off");
    fe10_setting_set("map.battle_models_on_map", "off");
    fe10_setting_set("mods.test-pack", "on");
    CHECK(resetRecoveryGraphics());
    fe10_settings_load();
    CHECK(std::string(fe10_setting("graphics.msaa", "")) == "1");
    CHECK(std::string(fe10_setting("graphics.fullscreen", "")) == "on");
    CHECK(std::string(fe10_setting("map.battle_models_on_map", "")) == "off");
    CHECK(std::string(fe10_setting("mods.test-pack", "")) == "on");
    return true;
}

// Like CHECK, but keeps going so that one run reports every wrong expectation of the mod.json suite.
#define EXPECT(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "Mod manifest test failed on line %d: %s\n", __LINE__, #condition); \
    pass = false; \
} } while (false)

// mod.json manifests, dependency resolution, load order hints, version and ID helpers, the
// disc overlay folders, the VFS path helpers and the Mods screen on top of them.
static bool mod_manifests(const fs::path& dir) {
    namespace mods = fe10::mods;
    bool pass = true;
    const auto root = dir / "catalog";
    // Writes <root>/<scenario>/<folder>/mod.json for each pair and returns the scenario's mods folder.
    const auto build = [&](const std::string& scenario,
                           std::initializer_list<std::pair<std::string, std::string>> list) {
        const auto folder = root / scenario;
        fs::create_directories(folder);
        for (const auto& [name, text] : list) {
            fs::create_directories(folder / name);
            std::ofstream(folder / name / "mod.json", std::ios::binary) << text;
        }
        return folder.generic_string();
    };
    const auto find = [](const std::vector<mods::Manifest>& catalog, const std::string& id) {
        for (const auto& mod : catalog)
            if (mod.id == id) return mod;
        return mods::Manifest{};
    };
    const auto position = [](const std::vector<mods::Manifest>& catalog, const std::string& id) {
        for (size_t i = 0; i < catalog.size(); ++i)
            if (catalog[i].id == id) return static_cast<int>(i);
        return -1;
    };
    const auto blocking = [](const std::vector<mods::Issue>& found, const std::string& id, const std::string& text) {
        for (const auto& issue : found)
            if (issue.mod == id && issue.blocking && issue.text.find(text) != std::string::npos) return true;
        return false;
    };
    const auto note = [](const std::vector<mods::Issue>& found, const std::string& id, const std::string& text) {
        for (const auto& issue : found)
            if (issue.mod == id && !issue.blocking && issue.text.find(text) != std::string::npos) return true;
        return false;
    };
    const auto count = [](const std::vector<mods::Issue>& found, const std::string& id) {
        return std::count_if(found.begin(), found.end(), [&](const auto& issue) { return issue.mod == id; });
    };

    // --- read_manifest: every key ---
    auto single = build("keys", {{"full-folder",
        R"({"id": "full.pack", "name": "Full Pack", "version": "1.2.3", "author": "Ann", "description": "Desc",
            "min_port_version": "0.9", "update_url": "https://example.invalid/u", "runtime": "native",
            "default": false, "priority": -7, "categories": "ignore",
            "variants": ["a", {"folder": "b", "label": "Bee"}, {"folder": "../x"}, "c/d", "..", "e:f", {"label": "none"}],
            "dependencies": ["dep1", {"id": "dep2", "version": "2.0", "optional": true}, {"version": "1"}, 7],
            "conflicts": ["c1", {"id": "c2"}],
            "load_order": {"after": ["x1", "x2"], "before": ["y1"]}})"}});
    auto full = mods::read_manifest(single, "full-folder");
    EXPECT(full.present && full.json && full.error.empty());
    EXPECT(full.id == "full-folder" && full.packageId == "full.pack" && full.name == "Full Pack");
    EXPECT(full.version == "1.2.3" && full.author == "Ann" && full.description == "Desc");
    EXPECT(full.minPortVersion == "0.9" && full.updateUrl == "https://example.invalid/u" && full.runtime == "native");
    EXPECT(!full.defaultEnabled && full.priority == -7 && full.ignoreCategories);
    EXPECT(full.variants == (std::vector<std::string>{"a", "b"}));   // unsafe folder names are dropped
    EXPECT(full.labels == (std::vector<std::string>{"a", "Bee"}));
    EXPECT(full.dependencies.size() == 2);
    if (full.dependencies.size() == 2) {
        EXPECT(full.dependencies[0].id == "dep1" && full.dependencies[0].minVersion.empty() && !full.dependencies[0].optional);
        EXPECT(full.dependencies[1].id == "dep2" && full.dependencies[1].minVersion == "2.0" && full.dependencies[1].optional);
    }
    EXPECT(full.conflicts == (std::vector<std::string>{"c1", "c2"}));
    EXPECT(full.loadAfter == (std::vector<std::string>{"x1", "x2"}) && full.loadBefore == (std::vector<std::string>{"y1"}));
    EXPECT(!mods::switched_on(full));

    // Name falls back to the folder name, and defaults apply.
    single = build("fallback", {{"Folder Name", R"({"version": "1"})"}, {"empty-name", R"({"name": ""})"}});
    const auto fallback = mods::read_manifest(single, "Folder Name");
    EXPECT(fallback.json && fallback.name == "Folder Name" && fallback.packageId == "Folder Name");
    EXPECT(fallback.defaultEnabled && fallback.priority == 0 && !fallback.ignoreCategories && fallback.error.empty());
    EXPECT(mods::read_manifest(single, "empty-name").name == "empty-name");

    // mod.json wins over mod.ini in the same folder; a folder with only mod.ini reads as before.
    single = build("both", {{"both", R"({"name": "From JSON", "priority": 3})"}});
    std::ofstream(root / "both" / "both" / "mod.ini") << "[mod]\nname = From INI\npriority = 9\nvariants = X\n";
    fs::create_directories(root / "both" / "inionly");
    std::ofstream(root / "both" / "inionly" / "mod.ini") << "[mod]\nname = Legacy\npriority = 4\ndefault = off\nvariants = A, B\n";
    const auto both = mods::read_manifest(single, "both");
    EXPECT(both.json && both.name == "From JSON" && both.priority == 3 && both.variants.empty());
    const auto legacy = mods::read_manifest(single, "inionly");
    EXPECT(!legacy.json && legacy.present && legacy.packageId == "inionly" && legacy.id == "inionly");
    EXPECT(legacy.name == "Legacy" && legacy.priority == 4 && !legacy.defaultEnabled && legacy.variants.size() == 2);
    EXPECT(legacy.version.empty() && legacy.author.empty() && legacy.dependencies.empty() && legacy.error.empty());

    // --- error cases ---
    const std::string huge = std::string("{\"name\": \"") + std::string(1 << 20, 'a') + "\"}";
    single = build("errors", {{"bad-json", "{\"id\": "}, {"array", "[1, 2]"}, {"bad-id", R"({"id": "Bad ID"})"},
                              {"num-id", R"({"id": 5})"}, {"huge", huge}, {"fine", R"({"name": "Fine"})"}});
    auto errors = mods::discover(single);
    for (const char* id : {"bad-json", "array", "bad-id", "num-id", "huge"}) {
        const auto mod = find(errors, id);
        EXPECT(mod.json && !mod.error.empty());
        EXPECT(mods::switched_on(mod) && !mods::enabled(mod));
        EXPECT(mod.id == id && mod.present);
    }
    EXPECT(find(errors, "array").error.find("object") != std::string::npos);
    EXPECT(find(errors, "bad-id").error.find("id") != std::string::npos);
    EXPECT(find(errors, "huge").error.find("large") != std::string::npos);
    EXPECT(find(errors, "fine").error.empty() && mods::enabled(find(errors, "fine")));
    const auto errorIssues = mods::issues(errors);
    EXPECT(blocking(errorIssues, "bad-json", "mod.json") && blocking(errorIssues, "huge", "mod.json"));
    EXPECT(count(errorIssues, "fine") == 0);
    // Exactly 1 MiB still reads.
    const std::string edge = std::string("{\"name\": \"") + std::string((1 << 20) - 12, 'a') + "\"}";
    EXPECT(edge.size() == (1u << 20));
    single = build("edge", {{"edge", edge}});
    EXPECT(mods::read_manifest(single, "edge").error.empty());

    // --- resolve / discover ---
    const std::string portNow = mods::portVersion;
    auto resolved = mods::discover(build("resolve", {
        {"r-lib", R"({"id": "r.lib", "version": "1.5"})"},
        {"r-missing", R"({"dependencies": ["r.ghost"]})"},
        {"r-low", R"({"dependencies": [{"id": "r.lib", "version": "1.6"}]})"},
        {"r-equal", R"({"dependencies": [{"id": "r.lib", "version": "1.5"}]})"},
        {"r-high", R"({"dependencies": [{"id": "r.lib", "version": "1.4"}]})"},
        {"r-optional", R"({"dependencies": [{"id": "r.ghost", "optional": true}, {"id": "r.lib", "version": "9", "optional": true}]})"},
        {"r-port-above", R"({"min_port_version": "99.0"})"},
        {"r-port-equal", std::string(R"({"min_port_version": ")") + portNow + "\"}"},
        {"r-port-older", R"({"min_port_version": "0.1"})"},
        {"r-chain-a", R"({"dependencies": ["r-chain-b"]})"},
        {"r-chain-b", R"({"dependencies": ["r-chain-c"]})"},
        {"r-chain-c", R"({"dependencies": ["r.ghost"]})"},
        {"r-by-folder", R"({"dependencies": ["r-lib"]})"},
        {"r-cycle-a", R"({"dependencies": ["r-cycle-b"]})"},
        {"r-cycle-b", R"({"dependencies": ["r-cycle-a"]})"},
    }));
    EXPECT(resolved.size() == 15);
    EXPECT(find(resolved, "r-missing").error.find("r.ghost") != std::string::npos);
    EXPECT(!mods::enabled(find(resolved, "r-missing")));
    EXPECT(!find(resolved, "r-low").error.empty() && !mods::enabled(find(resolved, "r-low")));
    EXPECT(find(resolved, "r-equal").error.empty() && mods::enabled(find(resolved, "r-equal")));
    EXPECT(find(resolved, "r-high").error.empty() && mods::enabled(find(resolved, "r-high")));
    EXPECT(find(resolved, "r-optional").error.empty() && mods::enabled(find(resolved, "r-optional")));
    EXPECT(find(resolved, "r-optional").required.empty());
    EXPECT(!find(resolved, "r-port-above").error.empty() && !mods::enabled(find(resolved, "r-port-above")));
    EXPECT(find(resolved, "r-port-equal").error.empty() && mods::enabled(find(resolved, "r-port-equal")));
    EXPECT(find(resolved, "r-port-older").error.empty());
    EXPECT(!find(resolved, "r-chain-c").error.empty());
    EXPECT(!find(resolved, "r-chain-b").error.empty() && !find(resolved, "r-chain-a").error.empty());
    EXPECT(!mods::enabled(find(resolved, "r-chain-a")) && !mods::enabled(find(resolved, "r-chain-b")));
    EXPECT(find(resolved, "r-by-folder").error.empty() && mods::enabled(find(resolved, "r-by-folder")));
    EXPECT(find(resolved, "r-by-folder").required.size() == 1 && find(resolved, "r-by-folder").required[0].id == "r-lib");
    EXPECT(find(resolved, "r-cycle-a").error.empty() && find(resolved, "r-cycle-b").error.empty());
    EXPECT(mods::enabled(find(resolved, "r-cycle-a")) && mods::enabled(find(resolved, "r-cycle-b")));
    EXPECT(find(resolved, "r-lib").error.empty() && find(resolved, "r-lib").required.empty());
    // Required folders are direct and indirect, without the mod itself.
    EXPECT(find(resolved, "r-cycle-a").required.size() == 1 && find(resolved, "r-cycle-a").required[0].id == "r-cycle-b");
    // Calling resolve again on its own result changes nothing.
    auto again = resolved;
    mods::resolve(again);
    for (size_t i = 0; i < again.size() && i < resolved.size(); ++i)
        EXPECT(again[i].error == resolved[i].error && again[i].required.size() == resolved[i].required.size());

    // --- enabled() versus switched_on() ---
    auto chain = mods::discover(build("switch", {{"sw-a", R"({"dependencies": ["sw-b"]})"},
                                                 {"sw-b", R"({"dependencies": ["sw-c"]})"}, {"sw-c", "{}"}}));
    EXPECT(find(chain, "sw-a").required.size() == 2);
    for (const char* id : {"sw-a", "sw-b", "sw-c"}) EXPECT(mods::switched_on(find(chain, id)) && mods::enabled(find(chain, id)));
    EXPECT(mods::issues(chain).empty());
    fe10_setting_set("mods.sw-c", "off");
    EXPECT(!mods::switched_on(find(chain, "sw-c")) && !mods::enabled(find(chain, "sw-c")));
    for (const char* id : {"sw-a", "sw-b"}) {
        EXPECT(mods::switched_on(find(chain, id)));
        EXPECT(!mods::enabled(find(chain, id)));
    }
    auto offIssues = mods::issues(chain);
    EXPECT(blocking(offIssues, "sw-a", "switched off") && blocking(offIssues, "sw-b", "switched off"));
    EXPECT(count(offIssues, "sw-a") == 1 && count(offIssues, "sw-b") == 1 && count(offIssues, "sw-c") == 0);
    // A mod the user switched off itself reports nothing.
    fe10_setting_set("mods.sw-a", "off");
    EXPECT(count(mods::issues(chain), "sw-a") == 0);
    fe10_setting_set("mods.sw-a", "on");
    fe10_setting_set("mods.sw-c", "on");
    for (const char* id : {"sw-a", "sw-b", "sw-c"}) EXPECT(mods::enabled(find(chain, id)));
    EXPECT(mods::issues(chain).empty());

    // --- issues: conflicts, duplicate IDs, contradictory load order ---
    auto cf = mods::discover(build("conflicts", {{"cf-a", R"({"conflicts": ["cf-b", "cf-self-missing"]})"},
                                                 {"cf-b", "{}"}, {"cf-c", R"({"id": "cf.c"})"},
                                                 {"cf-d", R"({"conflicts": ["cf.c"]})"}}));
    auto cfIssues = mods::issues(cf);
    EXPECT(note(cfIssues, "cf-a", "Conflicts with") && count(cfIssues, "cf-b") == 0);
    EXPECT(note(cfIssues, "cf-d", "Conflicts with") && !blocking(cfIssues, "cf-a", "Conflicts"));   // by package ID
    fe10_setting_set("mods.cf-b", "off");
    cfIssues = mods::issues(cf);
    EXPECT(count(cfIssues, "cf-a") == 0 && count(cfIssues, "cf-d") == 1);
    fe10_setting_set("mods.cf-c", "off");
    EXPECT(mods::issues(cf).empty());
    fe10_setting_set("mods.cf-b", "on");
    fe10_setting_set("mods.cf-c", "on");
    EXPECT(mods::enabled(find(cf, "cf-a")));   // a conflict does not stop loading

    auto dup = mods::discover(build("dups", {{"dup-1", R"({"id": "same.id", "name": "First"})"},
                                             {"dup-2", R"({"id": "same.id", "name": "Second"})"},
                                             {"dup-3", R"({"id": "other.id"})"}}));
    const auto dupIssues = mods::issues(dup);
    EXPECT(dupIssues.size() == 1 && note(dupIssues, "dup-2", "same.id") && count(dupIssues, "dup-1") == 0);

    auto lo = mods::discover(build("loadorder", {
        {"lo-a", R"({"load_order": {"before": ["lo-b"]}})"}, {"lo-b", R"({"load_order": {"before": ["lo-a"]}})"},
        {"lo-c", R"({"load_order": {"before": ["lo-d"], "after": ["lo-d"]}})"}, {"lo-d", "{}"},
        {"lo-e", R"({"dependencies": ["lo-f"], "load_order": {"before": ["lo-f"]}})"}, {"lo-f", "{}"},
        {"lo-g", R"({"load_order": {"before": ["lo-h"]}})"}, {"lo-h", "{}"}}));
    const auto loIssues = mods::issues(lo);
    EXPECT(note(loIssues, "lo-a", "load order") && note(loIssues, "lo-b", "load order"));
    EXPECT(note(loIssues, "lo-c", "load order") && note(loIssues, "lo-e", "load order"));
    EXPECT(count(loIssues, "lo-g") == 0 && count(loIssues, "lo-d") == 0 && count(loIssues, "lo-f") == 0);

    // --- order_by_priority hints ---
    // Legacy order is by folder name, highest first: z-dep, y-aft, b-bef, a-mod.
    auto hinted = mods::discover(build("order", {
        {"a-mod", R"({"dependencies": ["z-dep"], "load_order": {"after": ["y-aft"], "before": ["b-bef"]}})"},
        {"z-dep", "{}"}, {"y-aft", "{}"}, {"b-bef", "{}"}}));
    for (const bool disc : {true, false}) {
        auto ranked = hinted;
        mods::order_by_priority(ranked, {}, disc);
        EXPECT(ranked.size() == 4);
        EXPECT(position(ranked, "b-bef") < position(ranked, "a-mod"));
        EXPECT(position(ranked, "a-mod") < position(ranked, "z-dep"));
        EXPECT(position(ranked, "a-mod") < position(ranked, "y-aft"));
        // A saved order lists the mods: the hints no longer apply.
        const std::vector<std::string> saved{"z-dep", "y-aft", "b-bef", "a-mod"};
        ranked = hinted;
        mods::order_by_priority(ranked, saved, disc);
        EXPECT(position(ranked, "z-dep") == 0 && position(ranked, "y-aft") == 1);
        EXPECT(position(ranked, "b-bef") == 2 && position(ranked, "a-mod") == 3);
        // Only some are saved: they stay first, the others follow their hints.
        ranked = hinted;
        mods::order_by_priority(ranked, {"z-dep"}, disc);
        EXPECT(position(ranked, "z-dep") == 0);
        EXPECT(position(ranked, "b-bef") < position(ranked, "a-mod") && position(ranked, "a-mod") < position(ranked, "y-aft"));
    }
    auto loop = mods::discover(build("hintloop", {{"h-a", R"({"load_order": {"after": ["h-b"]}})"},
                                                  {"h-b", R"({"load_order": {"after": ["h-a"]}})"}, {"h-c", "{}"}}));
    for (const bool disc : {true, false}) {
        mods::order_by_priority(loop, {}, disc);
        EXPECT(loop.size() == 3 && loop[0].id == "h-c" && loop[1].id == "h-b" && loop[2].id == "h-a");   // legacy: name, descending
    }
    // The priority still decides when the screen orders mods without hints.
    auto prio = mods::discover(build("priority", {{"p-low", R"({"priority": 1})"}, {"p-high", R"({"priority": 50})"}}));
    mods::order_by_priority(prio, {}, false);
    EXPECT(prio[0].id == "p-high");
    mods::order_by_priority(prio, {}, true);
    EXPECT(prio[0].id == "p-low");   // legacy disc order ignores the priority: name, descending

    // --- compare_versions, valid_package_id ---
    EXPECT(mods::compare_versions("1.2", "1.10") < 0 && mods::compare_versions("1.10", "1.2") > 0);
    EXPECT(mods::compare_versions("1.0", "1") == 0 && mods::compare_versions("1", "1.0.0") == 0);
    EXPECT(mods::compare_versions("1.2-beta", "1.2") == 0 && mods::compare_versions("", "0") == 0);
    EXPECT(mods::compare_versions("", "") == 0 && mods::compare_versions("2", "10") < 0);
    EXPECT(mods::compare_versions("1.0.1", "1") > 0 && mods::compare_versions("1", "1.0.1") < 0);
    EXPECT(mods::compare_versions("1.2", "1.2.0.0") == 0 && mods::compare_versions("0.9", "1.0") < 0);
    EXPECT(!mods::valid_package_id("") && mods::valid_package_id("a") && mods::valid_package_id("9"));
    EXPECT(mods::valid_package_id(std::string(64, 'a')) && !mods::valid_package_id(std::string(65, 'a')));
    EXPECT(!mods::valid_package_id("Abc") && !mods::valid_package_id("aBc"));
    EXPECT(!mods::valid_package_id(".abc") && !mods::valid_package_id("_abc") && !mods::valid_package_id("-abc"));
    EXPECT(mods::valid_package_id("a.b_c-d") && mods::valid_package_id("a-"));
    EXPECT(!mods::valid_package_id("a b") && !mods::valid_package_id("a/b") && !mods::valid_package_id("a+b"));
    EXPECT(!mods::valid_package_id("a\xC3\xA9"));

    // --- disc_folders ---
    const auto discs = root / "disc";
    fs::create_directories(discs / "none");
    fs::create_directories(discs / "files-only" / "files");
    fs::create_directories(discs / "overlay-only" / "overlay");
    fs::create_directories(discs / "both" / "overlay");
    fs::create_directories(discs / "both" / "files");
    const auto folderOf = [&](const char* name) { return (discs / name).generic_string(); };
    EXPECT(mods::disc_folders(folderOf("none")).empty());
    EXPECT(mods::disc_folders(folderOf("files-only")) == (std::vector<std::string>{folderOf("files-only") + "/files"}));
    EXPECT(mods::disc_folders(folderOf("overlay-only")) == (std::vector<std::string>{folderOf("overlay-only") + "/overlay"}));
    EXPECT(mods::disc_folders(folderOf("both")) ==
           (std::vector<std::string>{folderOf("both") + "/files", folderOf("both") + "/overlay"}));
    EXPECT(mods::disc_folders(folderOf("missing")).empty());

    // --- fe10::vfs::normalize and key ---
    EXPECT(fe10::vfs::normalize("") == "" && fe10::vfs::normalize("/") == "" && fe10::vfs::normalize("///") == "");
    EXPECT(fe10::vfs::normalize("/a//b\\c/") == "a/b/c" && fe10::vfs::normalize("a") == "a");
    EXPECT(fe10::vfs::normalize("\\\\a\\\\b\\") == "a/b" && fe10::vfs::normalize("a/./b") == "a/./b");
    EXPECT(fe10::vfs::normalize("Scripts//C0101.cmb") == "Scripts/C0101.cmb");
    EXPECT(fe10::vfs::key("") == "" && fe10::vfs::key("/Scripts\\C0101.CMB/") == "scripts/c0101.cmb");
    EXPECT(fe10::vfs::key("\\\\\xC3\x89" "A/\xC3\x80" "B") == "\xC3\x89" "a/\xC3\x80" "b");   // non-ASCII bytes stay
    EXPECT(fe10::vfs::key("\xC3\x89") == "\xC3\x89" && fe10::vfs::key("Z@[`{") == "z@[`{");

    // --- the Mods screen ---
    // fe10_mods_dir() is fixed by the first test: use its folder and keep only these mods in it.
    const fs::path screen = fe10_mods_dir();
    std::error_code ec;
    for (const auto& entry : fs::directory_iterator(screen, ec)) fs::remove_all(entry.path());
    const auto put = [&](const char* folder, const std::string& text) {
        fs::create_directories(screen / folder);
        std::ofstream(screen / folder / "mod.json") << text;
    };
    put("mm-user", R"({"name": "UserMod", "author": "Zed", "dependencies": ["mm-lib"]})");
    put("mm-lib", R"({"name": "LibMod", "version": "1.0.0"})");
    put("mm-host", R"({"name": "HostMod", "version": "<b>&\"", "author": "<i>'x'&"})");
    fs::create_directories(screen / "mm-legacy");
    std::ofstream(screen / "mm-legacy" / "mod.ini") << "[mod]\nname = LegacyMod\n";
    fs::create_directories(screen / "mm-host" / "files" / "Sub");
    fs::create_directories(screen / "mm-host" / "overlay" / "sub");
    std::ofstream(screen / "mm-host" / "files" / "Sub" / "a.bin").close();
    std::ofstream(screen / "mm-host" / "overlay" / "sub" / "A.bin").close();   // the same path in both folders
    fs::create_directories(screen / "mm-lib" / "overlay" / "Sub");
    std::ofstream(screen / "mm-lib" / "overlay" / "Sub" / "a.BIN").close();
    ModManager manager;
    auto page = everyMod(manager);
    const auto buttonOf = [&](const std::string& text, const std::string& id) {
        const auto at = text.find("id='" + id + "'");
        return at == std::string::npos ? std::string() : text.substr(at, text.find("</button>", at) - at);
    };
    EXPECT(page.find("Version &lt;b&gt;&amp;&quot;") != std::string::npos);
    EXPECT(page.find("by &lt;i&gt;&#39;x&#39;&amp;") != std::string::npos);
    EXPECT(page.find("<b>") == std::string::npos && page.find("<i>") == std::string::npos);
    EXPECT(page.find("Version 1.0.0</p>") != std::string::npos && page.find("by Zed</p>") != std::string::npos);
    EXPECT(page.find("\xC2\xB7") != std::string::npos);   // the separator, only for the mod with both
    EXPECT(page.find("\xC2\xB7", page.find("\xC2\xB7") + 1) == std::string::npos);
    EXPECT(page.find("Version 1.0.0 ") == std::string::npos && page.find("by Zed") == page.rfind("by Zed"));
    EXPECT(!detailOf(page, "LegacyMod").empty());
    EXPECT(detailOf(page, "LegacyMod").find("Version") == std::string::npos);
    EXPECT(detailOf(page, "LegacyMod").find(" by ") == std::string::npos);
    EXPECT(page.find("Not loaded") == std::string::npos && page.find("mod-blocked") == std::string::npos);
    // The same path in two folders of one mod counts once, and the other mod's overlay folder counts.
    EXPECT(page.find("Shares 1 disc file with") != std::string::npos && page.find("Shares 2 disc") == std::string::npos);
    EXPECT(page.find("Shares 1 disc file with") != page.rfind("Shares 1 disc file with"));   // both mods say it

    // Switching the library off: the mod that needs it is still switched on but does not load.
    const auto userToggle = toggleOf(page, "UserMod");
    const auto libToggle = toggleOf(page, "LibMod");
    EXPECT(!userToggle.empty() && !libToggle.empty() && userToggle != libToggle);
    EXPECT(buttonOf(page, userToggle).find("<span>On</span>") != std::string::npos);
    manager.action(libToggle);
    EXPECT(std::string(fe10_setting("mods.mm-lib", "")) == "off");
    page = everyMod(manager);
    EXPECT(page.find("Not loaded") != std::string::npos);
    EXPECT(page.find("switched off") != std::string::npos && page.find("class='mod-conflict mod-blocked'") != std::string::npos);
    EXPECT(buttonOf(page, userToggle).find("<span>On</span>") != std::string::npos);   // the switch, not "loads"
    EXPECT(buttonOf(page, libToggle).find("<span>Off</span>") != std::string::npos);
    EXPECT(page.find("Shares") == std::string::npos);   // only loading mods count: the host has nobody to share with
    // The dependent can be switched off although it does not load, and the notices go away.
    manager.action(userToggle);
    EXPECT(std::string(fe10_setting("mods.mm-user", "")) == "off");
    page = everyMod(manager);
    EXPECT(page.find("Not loaded") == std::string::npos && page.find("switched off") == std::string::npos);
    EXPECT(buttonOf(page, userToggle).find("<span>Off</span>") != std::string::npos);
    manager.action(userToggle);
    manager.action(libToggle);
    EXPECT(std::string(fe10_setting("mods.mm-user", "")) == "on" && std::string(fe10_setting("mods.mm-lib", "")) == "on");
    page = everyMod(manager);
    EXPECT(page.find("Not loaded") == std::string::npos && page.find("Shares 1 disc file with") != std::string::npos);

    // Other issues show under their mod, escaped, with a plain note for the non-blocking ones.
    put("mm-user", R"({"name": "UserMod", "dependencies": ["mm-lib"], "conflicts": ["mm-host"]})");
    put("mm-bad", R"({"name": "Bad <mod>", "dependencies": ["no.such<mod>"]})");
    manager.refresh();
    page = everyMod(manager);
    EXPECT(page.find("Conflicts with &quot;HostMod&quot;.") != std::string::npos);
    EXPECT(page.find("class='mod-conflict'>Conflicts with") != std::string::npos);
    EXPECT(page.find("class='mod-conflict mod-blocked'>Needs the mod &quot;no.such&lt;mod&gt;&quot;") != std::string::npos);
    EXPECT(page.find("Bad &lt;mod&gt;") != std::string::npos && page.find("Bad <mod>") == std::string::npos);
    EXPECT(page.find("Not loaded") != std::string::npos);   // the mod with the missing dependency is switched on
    return pass;
}

// "settings" of mod.json: parsing, the stored value, and the controls of the Mods screen.
static bool mod_settings(const fs::path& dir) {
    namespace mods = fe10::mods;
    bool pass = true;
    const auto root = dir / "catalog-settings";
    const auto put = [&](const fs::path& base, const std::string& folder, const std::string& text) {
        fs::create_directories(base / folder);
        std::ofstream(base / folder / "mod.json", std::ios::binary) << text;
    };
    const auto settingOf = [](const mods::Manifest& mod, const std::string& name) {
        for (const auto& setting : mod.settings)
            if (setting.name == name) return setting;
        return mods::Manifest::Setting{};
    };
    const auto names = [](const mods::Manifest& mod) {
        std::string list;
        for (const auto& setting : mod.settings) list += setting.name + ",";
        return list;
    };
    const std::string all = R"json({"name": "All", "settings": [
        {"name": "fast", "type": "bool", "default": true},
        {"name": "level", "type": "int", "default": 3, "min": 1, "max": 4, "label": "Level", "description": "How much"},
        {"name": "gain", "type": "float", "default": 0.5, "min": 0, "max": 1},
        {"name": "mode", "type": "string", "default": "a", "options": ["a", {"value": "b", "label": "Bee"}]},
        {"name": "pick", "type": "int", "default": 2, "options": [1, {"value": 2, "label": "Two"}, 3]},
        {"name": "title", "type": "string", "default": "hello"}]})json";
    put(root, "s-all", all);

    // --- parsing ---
    const auto mod = mods::read_manifest(root.generic_string(), "s-all");
    EXPECT(mod.error.empty() && mod.settings.size() == 6);
    EXPECT(names(mod) == "fast,level,gain,mode,pick,title,");
    const auto fast = settingOf(mod, "fast"), level = settingOf(mod, "level"), gain = settingOf(mod, "gain");
    const auto modeSetting = settingOf(mod, "mode"), pick = settingOf(mod, "pick"), title = settingOf(mod, "title");
    EXPECT(fast.type == mods::settingBool && fast.fallback == "on" && fast.label == "fast" && fast.description.empty());
    EXPECT(!fast.hasMin && !fast.hasMax && fast.options.empty());
    EXPECT(level.type == mods::settingInt && level.fallback == "3" && level.label == "Level" && level.description == "How much");
    EXPECT(level.hasMin && level.hasMax && level.min == 1 && level.max == 4);
    EXPECT(gain.type == mods::settingFloat && gain.fallback == "0.5" && gain.hasMin && gain.min == 0 && gain.max == 1);
    EXPECT(modeSetting.type == mods::settingString && modeSetting.fallback == "a" && modeSetting.options.size() == 2);
    EXPECT(modeSetting.options[0].value == "a" && modeSetting.options[0].label == "a");
    EXPECT(modeSetting.options[1].value == "b" && modeSetting.options[1].label == "Bee");
    EXPECT(pick.options.size() == 3 && pick.options[0].value == "1" && pick.options[1].label == "Two");
    EXPECT(title.type == mods::settingString && title.fallback == "hello" && title.options.empty());
    EXPECT(mods::setting_key(mod, "fast") == "mod-config.s-all.fast");

    // Every refusal skips its entry; the valid ones around it stay.
    std::string skip = R"json({"settings": [{"name": "ok1", "type": "bool", "default": false},)json";
    for (const char* bad : {
             R"json({"name": "a b", "type": "bool", "default": true})json",
             R"json({"name": "", "type": "bool", "default": true})json",
             R"json({"name": "dot.name", "type": "bool", "default": true})json",
             R"json({"name": "x", "type": "color", "default": true})json",
             R"json({"name": "x", "default": true})json",
             R"json({"name": "x", "type": "bool"})json",
             R"json({"name": "x", "type": "bool", "default": 1})json",
             R"json({"name": "x", "type": "int", "default": 1.5})json",
             R"json({"name": "x", "type": "int", "default": "1"})json",
             R"json({"name": "x", "type": "float", "default": "1"})json",
             R"json({"name": "x", "type": "string", "default": 7})json",
             R"json({"name": "x", "type": "string", "default": "a ;b"})json",
             R"json({"name": "x", "type": "string", "default": " padded"})json",
             R"json({"name": "x", "type": "string", "default": "line\nbreak"})json",
             R"json({"name": "x", "type": "int", "default": 1, "min": 5, "max": 2})json",
             R"json({"name": "x", "type": "int", "default": 9, "max": 5})json",
             R"json({"name": "x", "type": "bool", "default": true, "min": 0})json",
             R"json({"name": "x", "type": "int", "default": 1, "options": [1, 1.5]})json",
             R"json({"name": "x", "type": "int", "default": 3, "options": [1, 2]})json",
             R"json({"name": "x", "type": "float", "default": 1, "options": [1]})json",
             R"json({"name": "x", "type": "string", "default": "a", "label": 5})json",
             R"json({"name": "ok1", "type": "int", "default": 1})json",
             "12", "null"})
        skip += std::string(bad) + ",";
    skip += R"json({"name": "ok2", "type": "int", "default": 2, "options": [2, 4]}, {"name": "ok3", "type": "string", "default": ""}]})json";
    put(root, "s-skip", skip);
    const auto skipped = mods::read_manifest(root.generic_string(), "s-skip");
    EXPECT(skipped.error.empty() && names(skipped) == "ok1,ok2,ok3,");
    EXPECT(settingOf(skipped, "ok1").fallback == "off" && settingOf(skipped, "ok3").fallback.empty());

    std::string many = R"json({"settings": [)json";
    for (int i = 0; i < 40; ++i)
        many += std::string(i ? "," : "") + R"json({"name": "s)json" + std::to_string(i) + R"json(", "type": "bool", "default": true})json";
    put(root, "s-many", many + "]}");
    const auto limited = mods::read_manifest(root.generic_string(), "s-many");
    EXPECT(limited.settings.size() == 32 && limited.settings.front().name == "s0" && limited.settings.back().name == "s31");
    put(root, "s-object", R"json({"name": "O", "settings": {"name": "x"}})json");
    const auto notArray = mods::read_manifest(root.generic_string(), "s-object");
    EXPECT(notArray.error.empty() && notArray.settings.empty());
    EXPECT(mods::read_manifest(root.generic_string(), "s-none").settings.empty());

    // --- the stored value ---
    const auto value = [&](const char* name, const char* stored) {
        const auto key = mods::setting_key(mod, name);
        if (stored) fe10_setting_set(key.c_str(), stored);
        return mods::setting_value(mod, settingOf(mod, name));
    };
    EXPECT(value("fast", nullptr) == "on" && value("level", nullptr) == "3" && value("gain", nullptr) == "0.5");
    EXPECT(value("mode", nullptr) == "a" && value("pick", nullptr) == "2" && value("title", nullptr) == "hello");
    EXPECT(value("fast", "off") == "off" && value("fast", "no") == "off" && value("fast", "true") == "on");
    EXPECT(value("fast", "maybe") == "on" && value("fast", "") == "on");
    EXPECT(value("level", "2") == "2" && value("level", "1") == "1" && value("level", "4") == "4");
    EXPECT(value("level", "5") == "3" && value("level", "0") == "3" && value("level", "abc") == "3");
    EXPECT(value("level", "2.5") == "3" && value("level", "") == "3" && value("level", "9999999999999999999999") == "3");
    EXPECT(value("gain", "0.25") == "0.25" && value("gain", "1") == "1" && value("gain", "2") == "0.5");
    EXPECT(value("gain", "nan") == "0.5" && value("gain", "inf") == "0.5" && value("gain", "x") == "0.5");
    EXPECT(value("mode", "b") == "b" && value("mode", "zzz") == "a" && value("mode", "") == "a");
    EXPECT(value("pick", "3") == "3" && value("pick", "4") == "2" && value("pick", "x") == "2");
    EXPECT(value("title", "any text") == "any text" && value("title", "") .empty());
    EXPECT(value("title", " pad") == "hello" && value("title", "a ;b") == "hello" && value("title", "tab\there") == "hello");
    EXPECT(value("title", std::string(1025, 'a').c_str()) == "hello");
    for (const char* name : {"fast", "level", "gain", "mode", "pick", "title"})
        fe10_setting_set(mods::setting_key(mod, name).c_str(), "");

    // --- the Mods screen ---
    const fs::path screen = fe10_mods_dir();
    std::error_code ec;
    for (const auto& entry : fs::directory_iterator(screen, ec)) fs::remove_all(entry.path());
    put(screen, "cfg-on", R"json({"name": "CfgOn", "settings": [
        {"name": "fast", "type": "bool", "default": false, "label": "Fast <b>&\"", "description": "Desc <i>&'x'"},
        {"name": "level", "type": "int", "default": 3, "min": 1, "max": 4, "label": "Level"},
        {"name": "gain", "type": "float", "default": 0.5, "min": 0, "max": 1, "label": "Gain"},
        {"name": "mode", "type": "string", "default": "a", "label": "Mode",
         "options": ["a", {"value": "b", "label": "Bee <u>&\""}]},
        {"name": "title", "type": "string", "default": "he<l>lo", "label": "Title"},
        {"name": "free", "type": "float", "default": 5, "label": "Free"}]})json");
    put(screen, "cfg-off", R"json({"name": "CfgOff", "default": false,
        "settings": [{"name": "fast", "type": "bool", "default": false, "label": "OffLabel"}]})json");
    put(screen, "cfg=bad", R"json({"name": "CfgBad",
        "settings": [{"name": "fast", "type": "bool", "default": false, "label": "BadLabel"}]})json");
    put(screen, "cfg-none", R"json({"name": "CfgNone"})json");
    ModManager manager;
    auto page = everyMod(manager);
    const auto indexOf = [](const std::string& text, const char* name) {
        const auto id = toggleOf(text, name);
        return id.empty() ? id : id.substr(11);
    };
    const auto on = indexOf(page, "CfgOn");
    const auto off = indexOf(page, "CfgOff");
    const auto bad = indexOf(page, "CfgBad");
    EXPECT(!on.empty() && !off.empty() && !bad.empty());
    const auto buttonOf = [&](const std::string& text, const std::string& id) {
        const auto at = text.find("id='" + id + "'");
        return at == std::string::npos ? std::string() : text.substr(at, text.find("</button>", at) - at);
    };
    const auto control = [&](const std::string& index, const char* suffix) { return "mod-cfg-" + index + "-" + suffix; };
    const auto stored = [&](const char* folder, const char* name) {
        return std::string(fe10_setting((std::string("mod-config.") + folder + "." + name).c_str(), "<unset>"));
    };
    // The labels and descriptions are escaped; one control of each kind is there.
    EXPECT(page.find("Fast &lt;b&gt;&amp;&quot;") != std::string::npos);
    EXPECT(page.find("Desc &lt;i&gt;&amp;&#39;x&#39;") != std::string::npos);
    EXPECT(page.find("he&lt;l&gt;lo") != std::string::npos);
    EXPECT(page.find("<b>") == std::string::npos && page.find("<i>") == std::string::npos &&
           page.find("<u>") == std::string::npos && page.find("<l>") == std::string::npos);
    for (const char* row : {"0", "1", "2", "3", "5"})
        EXPECT(page.find("id='" + control(on, row) + "'") != std::string::npos);
    EXPECT(page.find("id='" + control(on, "4") + "'") == std::string::npos);   // a free string has no control
    EXPECT(page.find("Edit it in settings.ini.") != std::string::npos);
    const auto shows = [&](const std::string& text, const char* row, const char* value) {
        return buttonOf(text, control(on, row)).find(std::string("<span class='mod-setting-value'>") + value + "</span>") !=
               std::string::npos;
    };
    EXPECT(shows(page, "1", "3") && shows(page, "2", "0.5") && shows(page, "3", "a"));
    EXPECT(detailOf(page, "CfgNone").find("mod-cfg-") == std::string::npos);
    // A mod that is switched off or whose folder cannot be part of a key gets no controls.
    EXPECT(page.find("OffLabel") == std::string::npos && page.find("BadLabel") == std::string::npos);
    EXPECT(detailOf(page, "CfgBad").find("folder name cannot be used") != std::string::npos);
    EXPECT(detailOf(page, "CfgBad").find("mod-cfg-") == std::string::npos);

    // bool
    EXPECT(shows(page, "0", "Off"));
    manager.action(control(on, "0-toggle"));
    EXPECT(stored("cfg-on", "fast") == "on");
    EXPECT(shows(everyMod(manager), "0", "On"));
    manager.action(control(on, "0-toggle"));
    EXPECT(stored("cfg-on", "fast") == "off");
    // int: steps of one, clamped to min and max
    manager.action(control(on, "1-inc"));
    EXPECT(stored("cfg-on", "level") == "4");
    manager.action(control(on, "1-inc"));
    EXPECT(stored("cfg-on", "level") == "4");
    EXPECT(shows(everyMod(manager), "1", "4"));
    for (int i = 0; i < 5; ++i) manager.action(control(on, "1-dec"));
    EXPECT(stored("cfg-on", "level") == "1");
    // float: a twentieth of the range, clamped
    manager.action(control(on, "2-inc"));
    EXPECT(stored("cfg-on", "gain") == "0.55");
    for (int i = 0; i < 12; ++i) manager.action(control(on, "2-inc"));
    EXPECT(stored("cfg-on", "gain") == "1");
    for (int i = 0; i < 25; ++i) manager.action(control(on, "2-dec"));
    EXPECT(stored("cfg-on", "gain") == "0");
    manager.action(control(on, "2-inc"));
    EXPECT(stored("cfg-on", "gain") == "0.05");
    // float without bounds: steps of 0.1
    manager.action(control(on, "5-inc"));
    manager.action(control(on, "5-inc"));
    manager.action(control(on, "5-inc"));
    EXPECT(stored("cfg-on", "free") == "5.3");
    // options
    manager.action(control(on, "3-o1"));
    EXPECT(stored("cfg-on", "mode") == "b");
    EXPECT(shows(everyMod(manager), "3", "Bee &lt;u&gt;&amp;&quot;"));
    manager.action(control(on, "3-o7"));
    EXPECT(stored("cfg-on", "mode") == "b");
    manager.action(control(on, "3-o0"));
    EXPECT(stored("cfg-on", "mode") == "a");
    // The arrows of a row: switches and options wrap, numbers stop.
    manager.action(control(on, "0-next"));
    EXPECT(stored("cfg-on", "fast") == "on");
    manager.action(control(on, "0-prev"));
    EXPECT(stored("cfg-on", "fast") == "off");
    manager.action(control(on, "3-prev"));
    EXPECT(stored("cfg-on", "mode") == "b");
    manager.action(control(on, "3-next"));
    EXPECT(stored("cfg-on", "mode") == "a");
    manager.action(control(on, "1-prev"));
    EXPECT(stored("cfg-on", "level") == "1");
    manager.action(control(on, "1-next"));
    EXPECT(stored("cfg-on", "level") == "2");
    manager.action(control(on, "1-prev"));
    manager.action(control(on, "4-next"));
    // Values with no control, a wrong operation or a bad index change nothing.
    manager.action(control(on, "4-inc"));
    manager.action(control(on, "4-o0"));
    manager.action(control(on, "0-inc"));
    manager.action(control(on, "3-inc"));
    manager.action(control(on, "9-toggle"));
    manager.action(control(on, "x-toggle"));
    manager.action("mod-cfg-" + on);
    manager.action("mod-cfg-" + on + "-");
    EXPECT(stored("cfg-on", "title") == "<unset>");
    // The changes were saved to settings.ini.
    fe10_settings_load();
    EXPECT(stored("cfg-on", "level") == "1" && stored("cfg-on", "free") == "5.3" && stored("cfg-on", "fast") == "off");
    EXPECT(readText(fs::path(fe10_user_dir()) / "settings.ini").find("[mod-config]") != std::string::npos);
    // Switched-off and unsafe-folder mods: the action is refused too.
    manager.action(control(off, "0-toggle"));
    manager.action(control(bad, "0-toggle"));
    EXPECT(stored("cfg-off", "fast") == "<unset>" && stored("cfg=bad", "fast") == "<unset>");
    // Switching the mod off hides its controls; switching it on brings them back with the saved values.
    manager.action("mod-toggle-" + on);
    page = everyMod(manager);
    EXPECT(page.find("Fast &lt;b&gt;") == std::string::npos && page.find("mod-cfg-" + on + "-") == std::string::npos);
    manager.action(control(on, "1-inc"));
    EXPECT(stored("cfg-on", "level") == "1");
    manager.action("mod-toggle-" + on);
    EXPECT(everyMod(manager).find("Fast &lt;b&gt;") != std::string::npos);
    // The switched-off mod shows them once it is switched on.
    manager.action("mod-toggle-" + off);
    EXPECT(everyMod(manager).find("OffLabel") != std::string::npos);
    return pass;
}

// The "panel" of mod.json, the status values file and the panel page of the Mods screen.
static bool mod_panel(const fs::path& dir) {
    namespace mods = fe10::mods;
    bool pass = true;
    std::vector<mods::Manifest::Setting> settings;
    const auto settingsJson = fe10::json::parse(R"json([{"name": "seed", "type": "int", "default": 7}])json");
    EXPECT(settingsJson && mods::parse_settings(&*settingsJson, true, settings) && settings.size() == 1);
    const auto parse = [&](const std::string& text, bool strict, mods::Panel& panel, std::vector<std::string>& problems) {
        problems.clear();
        const auto document = fe10::json::parse(text);
        return document && mods::parse_panel(&*document, settings, strict, panel, &problems);
    };
    mods::Panel panel;
    std::vector<std::string> problems;

    // --- parsing ---
    EXPECT(parse(R"json({"title": "Growth randomizer", "items": [
        {"type": "heading", "text": "Seed"},
        {"type": "text", "text": "Line one\nline two"},
        {"type": "setting", "name": "seed"},
        {"type": "status", "key": "last_seed", "label": "Last seed", "fallback": "not played yet"},
        {"type": "status", "key": "Other-2", "future": true}], "future": 1})json", true, panel, problems));
    EXPECT(problems.empty() && panel.present && panel.title == "Growth randomizer" && panel.items.size() == 5);
    if (panel.items.size() == 5) {
        EXPECT(panel.items[0].type == mods::panelHeading && panel.items[0].text == "Seed");
        EXPECT(panel.items[1].type == mods::panelText && panel.items[1].text == "Line one\nline two");
        EXPECT(panel.items[2].type == mods::panelSetting && panel.items[2].name == "seed");
        EXPECT(panel.items[3].type == mods::panelStatus && panel.items[3].name == "last_seed" &&
               panel.items[3].label == "Last seed" && panel.items[3].fallback == "not played yet");
        EXPECT(panel.items[4].name == "Other-2" && panel.items[4].label.empty() && panel.items[4].fallback.empty());
    }
    EXPECT(parse(R"json({})json", true, panel, problems) && panel.present && panel.title.empty() && panel.items.empty());
    EXPECT(mods::parse_panel(nullptr, settings, true, panel, &problems) && !panel.present);

    // Each refusal: the strict check fails; the lenient one skips the item with one warning.
    const std::string longText(mods::maxPanelText + 1, 'a');
    for (const std::string& bad : std::vector<std::string>{
             R"json({"type": "picture", "text": "x"})json",
             R"json({"text": "no type"})json",
             R"json("text")json",
             R"json({"type": "heading"})json",
             R"json({"type": "heading", "text": ""})json",
             R"json({"type": "heading", "text": 5})json",
             R"json({"type": "heading", "text": "two\nlines"})json",
             R"json({"type": "text", "text": "tab\there"})json",
             "{\"type\": \"text\", \"text\": \"" + longText + "\"}",
             R"json({"type": "setting", "name": "unknown"})json",
             R"json({"type": "setting", "name": "a b"})json",
             R"json({"type": "setting"})json",
             R"json({"type": "status", "key": "a b"})json",
             R"json({"type": "status", "key": ""})json",
             R"json({"type": "status", "key": 5})json",
             "{\"type\": \"status\", \"key\": \"" + std::string(65, 'k') + "\"}",
             R"json({"type": "status", "key": "k", "label": 5})json",
             "{\"type\": \"status\", \"key\": \"k\", \"fallback\": \"" + longText + "\"}",
             R"json({"type": "status", "key": "k", "fallback": "a\nb"})json"}) {
        const auto text = R"json({"items": [{"type": "heading", "text": "kept"}, )json" + bad + "]}";
        EXPECT(!parse(text, true, panel, problems));
        EXPECT(parse(text, false, panel, problems) && panel.present && panel.items.size() == 1);
        EXPECT(problems.size() == 1 && problems[0].find("skips 1 invalid item") != std::string::npos);
    }
    EXPECT(parse(R"json({"items": [{"type": "setting", "name": "gone"}, 3]})json", false, panel, problems));
    EXPECT(problems.size() == 1 && problems[0].find("skips 2 invalid items (first: item 1: unknown setting \"gone\")") !=
                                       std::string::npos);
    std::string many = R"json({"items": [)json";
    for (size_t i = 0; i <= mods::maxPanelItems; ++i)
        many += std::string(i ? "," : "") + R"json({"type": "heading", "text": "h)json" + std::to_string(i) + "\"}";
    many += "]}";
    EXPECT(!parse(many, true, panel, problems));
    EXPECT(parse(many, false, panel, problems) && panel.items.size() == mods::maxPanelItems);
    EXPECT(problems.size() == 1 && problems[0].find("more than 64 items") != std::string::npos);
    EXPECT(!parse(R"json([1])json", true, panel, problems));
    EXPECT(parse(R"json([1])json", false, panel, problems) && !panel.present && problems.size() == 1);
    EXPECT(!parse(R"json({"items": {}})json", true, panel, problems));
    EXPECT(parse(R"json({"items": {}})json", false, panel, problems) && panel.present && panel.items.empty());
    const auto longTitle = "{\"title\": \"" + std::string(mods::maxPanelTitle + 1, 't') + "\"}";
    EXPECT(parse("{\"title\": \"" + std::string(mods::maxPanelTitle, 't') + "\"}", true, panel, problems));
    EXPECT(!parse(longTitle, true, panel, problems) && !parse(R"json({"title": 1})json", true, panel, problems));
    EXPECT(parse(longTitle, false, panel, problems) && panel.present && panel.title.empty() && problems.size() == 1);

    // --- the status values ---
    std::vector<std::pair<std::string, std::string>> values;
    using Values = std::vector<std::pair<std::string, std::string>>;
    EXPECT(mods::parse_panel_values(R"json({"version": 1, "values": {"a": "x", "B_2-c": "y <z>"}})json", values));
    EXPECT(values == (Values{{"a", "x"}, {"B_2-c", "y <z>"}}));
    EXPECT(mods::parse_panel_values(R"json({"version": 1})json", values) && values.empty());
    for (const std::string& refused : std::vector<std::string>{R"json({"version": 2, "values": {"a": "x"}})json",
                                      R"json({"version": "1", "values": {"a": "x"}})json",
                                      R"json({"values": {"a": "x"}})json",
                                      R"json({"version": 1, "values": ["x"]})json",
                                      R"json([1])json", R"json({"version": 1, "values": {"a": "x"})json", ""}) {
        EXPECT(!mods::parse_panel_values(refused, values) && values.empty());
    }
    std::string padded = R"json({"version": 1, "values": {"a": "x"}})json";
    padded += std::string(mods::maxPanelValuesFile - padded.size(), ' ');
    EXPECT(mods::parse_panel_values(padded, values) && values.size() == 1);
    padded += ' ';
    EXPECT(!mods::parse_panel_values(padded, values) && values.empty());
    EXPECT(mods::parse_panel_values("{\"version\": 1, \"values\": {\"ok\": \"1\", \"a b\": \"x\", \"\": \"x\", \"" +
                                    std::string(65, 'k') + "\": \"x\", \"num\": 5, \"obj\": {}, \"ctl\": \"a\\u0001\", "
                                    "\"nl\": \"a\\nb\", \"long\": \"" + std::string(mods::maxPanelValue + 1, 'v') +
                                    "\", \"max\": \"" + std::string(mods::maxPanelValue, 'v') + "\", \"ok\": \"2\"}}",
                                    values));
    EXPECT(values == (Values{{"ok", "2"}, {"max", std::string(mods::maxPanelValue, 'v')}}));
    std::string full = R"json({"version": 1, "values": {)json";
    for (size_t i = 0; i <= mods::maxPanelValues; ++i)
        full += std::string(i ? "," : "") + "\"k" + std::to_string(i) + "\": \"v\"";
    EXPECT(mods::parse_panel_values(full + ", \"k0\": \"again\"}}", values) && values.size() == mods::maxPanelValues);
    EXPECT(!values.empty() && values.front().second == "again" && values.back().first == "k31");

    // --- the Mods screen ---
    const fs::path screen = fe10_mods_dir();
    std::error_code ec;
    for (const auto& entry : fs::directory_iterator(screen, ec)) fs::remove_all(entry.path());
    const auto put = [&](const std::string& folder, const std::string& text) {
        fs::create_directories(screen / folder);
        std::ofstream(screen / folder / "mod.json", std::ios::binary) << text;
    };
    put("panel-mod", R"json({"name": "Panel <Mod>", "settings": [
        {"name": "seed", "type": "int", "default": 7, "min": 0, "max": 9, "label": "Seed <n>"}],
        "panel": {"title": "Seeds <&>", "items": [
            {"type": "heading", "text": "About <b>"},
            {"type": "text", "text": "First <script>\nsecond"},
            {"type": "setting", "name": "seed"},
            {"type": "status", "key": "last_seed", "label": "Last <seed>", "fallback": "not played <yet>"},
            {"type": "status", "key": "rolls", "label": "Rolls"},
            {"type": "status", "key": "plain"},
            {"type": "picture", "text": "skipped"}]}})json");
    put("plain-mod", R"json({"name": "Plain", "panel": 5})json");
    const auto userDir = fs::path(fe10_user_dir());
    const auto statusFile = userDir / "mod-ui" / "panel-mod.json";
    const auto writeStatus = [&](const std::string& text) {
        fs::create_directories(statusFile.parent_path());
        std::ofstream(statusFile, std::ios::binary) << text;
    };
    writeStatus(R"json({"version": 1, "values": {"last_seed": "12<34>", "bad key": "x"}})json");
    ModManager manager;
    auto html = everyMod(manager);
    const auto rowOf = [](const std::string& text, const char* name) {
        const auto id = toggleOf(text, name);
        return id.empty() ? id : id.substr(11);
    };
    const auto row = rowOf(html, "Panel &lt;Mod&gt;");
    const auto plain = rowOf(html, "Plain");
    EXPECT(!row.empty() && !plain.empty());
    EXPECT(html.find("id='mod-panel-" + row + "'") != std::string::npos);
    EXPECT(html.find("id='mod-panel-" + plain + "'") == std::string::npos);
    EXPECT(html.find("Its panel skips 1 invalid item (item 7: unknown type).") != std::string::npos);
    EXPECT(html.find("Its mod.json &quot;panel&quot; is not an object") != std::string::npos);
    EXPECT(!manager.showingPanel());
    manager.action("mod-panel-" + plain);
    EXPECT(!manager.showingPanel());

    manager.action("mod-panel-" + row);
    EXPECT(manager.showingPanel() && !manager.confirming());
    html = manager.html();
    EXPECT(html.find("Seeds &lt;&amp;&gt;") != std::string::npos && html.find("About &lt;b&gt;") != std::string::npos);
    EXPECT(html.find("First &lt;script&gt;<br/>second") != std::string::npos);
    EXPECT(html.find("<script>") == std::string::npos && html.find("<b>") == std::string::npos);
    EXPECT(html.find("Seed &lt;n&gt;") != std::string::npos);
    EXPECT(html.find("id='mod-cfg-" + row + "-0'") != std::string::npos);
    EXPECT(html.find("<span>Last &lt;seed&gt;</span><span>12&lt;34&gt;</span>") != std::string::npos);
    EXPECT(html.find("<span>Rolls</span><span>\xE2\x80\x94</span>") != std::string::npos);
    EXPECT(html.find("<span>plain</span><span>\xE2\x80\x94</span>") != std::string::npos);
    EXPECT(html.find("skipped") == std::string::npos && html.find("mod-toggle-") == std::string::npos);
    EXPECT(html.find("Plain") == std::string::npos);
    EXPECT(html.find("<span>Last") < html.find("<span>Rolls") && html.find("About") < html.find("First"));

    // The setting controls work and save as on the list; the other row actions wait.
    manager.action("mod-cfg-" + row + "-0-inc");
    fe10_settings_load();
    EXPECT(std::string(fe10_setting("mod-config.panel-mod.seed", "")) == "8");
    EXPECT(manager.showingPanel() && manager.html().find("<span class='mod-setting-value'>8</span>") != std::string::npos);
    manager.action("mod-toggle-" + row);
    manager.action("mod-remove-" + row);
    EXPECT(manager.showingPanel() && !manager.confirming() && fe10_mod_enabled(fe10_mods_dir(), "panel-mod"));

    // The status file is read when the page opens and on refresh().
    writeStatus(R"json({"version": 1, "values": {"last_seed": "99", "rolls": "3"}})json");
    EXPECT(manager.html().find("<span>12&lt;34&gt;</span>") != std::string::npos);
    manager.refresh();
    html = manager.html();
    EXPECT(manager.showingPanel() && html.find("<span>99</span>") != std::string::npos &&
           html.find("<span>Rolls</span><span>3</span>") != std::string::npos);
    writeStatus(R"json({"version": 1, "values": {"last_seed": ")json" + std::string(mods::maxPanelValuesFile, 'x') + "\"}}");
    manager.refresh();
    EXPECT(manager.html().find("<span>not played &lt;yet&gt;</span>") != std::string::npos);
    writeStatus(R"json({"version": 3, "values": {"last_seed": "99"}})json");
    manager.refresh();
    EXPECT(manager.html().find("<span>not played &lt;yet&gt;</span>") != std::string::npos);
    fs::remove(statusFile);
    manager.refresh();
    EXPECT(manager.showingPanel() && manager.html().find("<span>not played &lt;yet&gt;</span>") != std::string::npos);

    // Back returns to the list; a switched-off mod shows its settings without controls.
    EXPECT(manager.back() && !manager.showingPanel() && !manager.back());
    EXPECT(everyMod(manager).find("id='mod-panel-" + row + "'") != std::string::npos);
    manager.action("mod-toggle-" + row);
    EXPECT(!fe10_mod_enabled(fe10_mods_dir(), "panel-mod"));
    manager.action("mod-panel-" + row);
    html = manager.html();
    EXPECT(manager.showingPanel() && html.find("Enable the mod to change its settings.") != std::string::npos);
    EXPECT(html.find("mod-cfg-") == std::string::npos && html.find("<span class='mod-setting-value'>8</span>") != std::string::npos);
    manager.action("mod-cfg-" + row + "-0-inc");
    fe10_settings_load();
    EXPECT(std::string(fe10_setting("mod-config.panel-mod.seed", "")) == "8");
    EXPECT(manager.back());
    manager.action("mod-toggle-" + row);
    // A mod whose panel disappears closes the page.
    manager.action("mod-panel-" + row);
    put("panel-mod", R"json({"name": "Panel <Mod>"})json");
    manager.refresh();
    EXPECT(manager.html().find("Plain") != std::string::npos && !manager.showingPanel());
    return pass;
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
    bool ok = settings(dir) && interpolationSettings(dir) && sliders(dir) && extraction_bar() && shader_bar() && progress(dir) && mod_manager(dir) && mod_manifests(dir) && mod_settings(dir) && mod_panel(dir) && binding_model(dir) && controllers(dir) && cloud(dir) && diagnostics(dir);
    fs::remove_all(dir);
    if (!ok) return 1;
    std::puts("Launcher settings, disc progress, mods, controllers, cloud saves and diagnostics passed.");
    return 0;
}
