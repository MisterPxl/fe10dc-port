// Exercise the same settings store as the launcher in an isolated profile.
#include "controllers.hpp"
#include "diagnostics.hpp"
#include "disc_progress.hpp"
#include "fe10/bindings.hpp"
#include "fe10/cloud.h"
#include "fe10/input_bindings.hpp"
#include "fe10/shader_progress.hpp"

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
    html = removal.html();
    CHECK(html.find("mod-remove-1") != std::string::npos && html.find("Shares") != std::string::npos);
    removal.action("mod-remove-confirm"); // Ignored without a pending request.
    removal.action("mod-remove-1");
    CHECK(removal.confirming() && removal.html().find("mod-remove-confirm") != std::string::npos);
    CHECK(removal.back() && !removal.confirming() && !removal.back());
    CHECK(fs::is_directory(zeta) && fs::is_directory(alpha));
    removal.action("mod-remove-1");
    removal.action("mod-toggle-0"); // Other actions wait for the answer.
    CHECK(removal.confirming() && fe10_mod_enabled(fe10_mods_dir(), "alpha, pack"));
    removal.action("mod-remove-confirm");
    CHECK(!removal.confirming() && !fs::exists(zeta) && fs::is_directory(alpha));
    html = removal.html();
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
    CHECK(shared.text(FE10_ACT_HOME, Column::Controller).empty());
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
    CHECK(Controllers::shortcuts(0, false).find("Enter Select") != std::string::npos);
    CHECK(Controllers::shortcuts(0, false, true).find("Click Select") != std::string::npos);
    CHECK(Controllers::shortcuts(xboxId, true).find("LB / RB Tabs") != std::string::npos);
    CHECK(Controllers::shortcuts(psId, true).find("L1 / R1 Tabs · × Select · ○ Back") != std::string::npos);
    CHECK(Controllers::shortcuts(swId, true).find("L / R Tabs · A Select · B Back") != std::string::npos);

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
    CHECK(manager.footerStatus() == "Controller: Test PlayStation");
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

int main() {
    auto dir = fs::temp_directory_path() /
        ("fe10-launcher-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    if (!fs::create_directory(dir)) return 1;
#ifdef _WIN32
    if (_putenv_s("FE10_USER_DIR", dir.string().c_str()) != 0) return 1;
#else
    if (setenv("FE10_USER_DIR", dir.c_str(), 1) != 0) return 1;
#endif
    bool ok = settings(dir) && sliders(dir) && extraction_bar() && shader_bar() && progress(dir) && mod_manager(dir) && binding_model(dir) && controllers(dir) && cloud(dir) && diagnostics(dir);
    fs::remove_all(dir);
    if (!ok) return 1;
    std::puts("Launcher settings, disc progress, mods, controllers, cloud saves and diagnostics passed.");
    return 0;
}
