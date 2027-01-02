#include "fe10/cloud.h"
#include "fe10/input_bindings.hpp"
#include "fe10/mods.h"
#include "fe10/prelaunch.hpp"
#include "launcher_runtime.hpp"
#include "appearance.hpp"
#include "desktop.hpp"
#include "launcher.hpp"

#include <RmlUi/Core.h>
#include <SDL3/SDL.h>
#include <aurora/input.hpp>

#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string_view>
#include <thread>

namespace {
namespace fs = std::filesystem;

constexpr char oldReport[] = "2026-01-01_00-00-00_1";
constexpr char newReport[] = "2026-01-01_00-01-00_1";
constexpr char reportText[] = "Synthetic report from the current session.";
constexpr char logText[] = "Synthetic log from the failed session.";

enum Session { ReturnToLauncher, FailWithReport, FailWithoutReport, QuitGame, RefuseCampaign, Done };

// RmlUi still builds and updates the actual document, with a renderer that needs no GPU.
class NoRenderer final : public Rml::RenderInterface {
    Rml::CompiledGeometryHandle CompileGeometry(Rml::Span<const Rml::Vertex>, Rml::Span<const int>) override {
        return 0;
    }
    void RenderGeometry(Rml::CompiledGeometryHandle, Rml::Vector2f, Rml::TextureHandle) override {}
    void ReleaseGeometry(Rml::CompiledGeometryHandle) override {}
    Rml::TextureHandle LoadTexture(Rml::Vector2i&, const Rml::String&) override { return 0; }
    Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte>, Rml::Vector2i) override { return 0; }
    void ReleaseTexture(Rml::TextureHandle) override {}
    void EnableScissorRegion(bool) override {}
    void SetScissorRegion(Rml::Rectanglei) override {}
};

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void write(const fs::path& path, std::string_view text) {
    std::ofstream file(path);
    file << text;
    file.close();
    require(static_cast<bool>(file), "Could not write the session fixture.");
}

std::string read(const fs::path& path) {
    std::ifstream file(path);
    return {std::istreambuf_iterator<char>(file), {}};
}

fs::path gameRoot(const fs::path& profile) { return profile / "empty game folder"; }

int runFakeGame(const char* files, bool clean) {
    const fs::path profile(fe10_user_dir());
    require(fs::path(files).lexically_normal() == gameRoot(profile) / "files",
            "The launcher passed the wrong game directory.");
    int session = -1;
    std::ifstream(profile / "session-case") >> session;
    require(session >= ReturnToLauncher && session < Done, "Unknown child fixture.");
    require(clean == (session == FailWithoutReport), "The one-session mod override leaked or was omitted.");
    auto log = read(profile / "session-history");
    log += std::to_string(session) + "\n";
    write(profile / "session-history", log);
    // Let the parent poll the hidden window even on hosts that spawn the child quickly.
    std::this_thread::sleep_for(std::chrono::milliseconds(175));

    switch (session) {
    case ReturnToLauncher:
        fe10_setting_set_int("audio.volume", 70);
        require(fe10_settings_save(), "Could not save child settings.");
        return fe10_return_to_launcher;
    case FailWithReport: {
        const auto report = profile / "crash_reports" / newReport;
        fs::create_directory(report);
        write(report / "report.txt", reportText);
        return 86;
    }
    case FailWithoutReport:
        write(profile / "last_run.log", logText);
        return 87;
    case QuitGame:
        return 0;
    default:
        throw std::runtime_error("Unhandled child fixture.");
    }
}

// Stands for fe10_host --campaign PACKAGE FILES.
int runFakeCampaign(const char* package, const char* files) {
    const fs::path profile(fe10_user_dir());
    require(fs::path(package).lexically_normal() == (profile / "campaigns/river-post/package").lexically_normal() &&
            fs::path(files).lexically_normal() == gameRoot(profile) / "files", "Wrong campaign arguments.");
    require(!fe10_session_mods_disabled(), "The one-session mod override leaked into a campaign.");
    int session = -1;
    std::ifstream(profile / "session-case") >> session;
    write(profile / "session-history", read(profile / "session-history") + "campaign " + std::to_string(session) + "\n");
    return session == ReturnToLauncher ? fe10_return_to_launcher :
           session == RefuseCampaign ? fe10::disc::campaignRefused : 86;
}

void appearanceTest(SDL_Window& window, const fs::path& profile) {
    using namespace fe10::ui;
    const auto source = profile / "custom image.png";
    auto bytes = source.u8string();
    const std::string path(bytes.begin(), bytes.end());
    auto makePng = [&](int width, int height) {
        auto* surface = SDL_CreateSurface(width, height, SDL_PIXELFORMAT_RGBA32);
        require(surface != nullptr, "Could not allocate PNG fixture.");
        SDL_FillSurfaceRect(surface, nullptr, 0x80553311);
        bool saved = SDL_SavePNG(surface, path.c_str());
        SDL_DestroySurface(surface);
        require(saved, "Could not write PNG fixture.");
    };
    Appearance art;
    // Launcher volume: 100% by default; older profiles keep their mute or music volume.
    require(art.preferences().volume == 100, "The launcher volume does not default to 100%.");
    fe10_setting_set_int("launcher.music_volume", 30);
    require(art.preferences().volume == 30, "The old launcher music volume was not kept.");
    fe10_setting_set("launcher.mute", "on");
    require(art.preferences().volume == 0, "An old muted profile is not silent.");
    require(art.setVolume(55).empty() && art.preferences().volume == 55, "The launcher volume did not save.");
    for (const char* key : {"launcher.volume", "launcher.music_volume", "launcher.mute"}) fe10_setting_set(key, "");
    require(fe10_settings_save() && art.preferences().volume == 100, "Could not reset the launcher volume fixture.");
    makePng(16, 16);
    for (auto item : artworkItems) {
        art.change(item, path, &window);
        require(art.get(item) && art.get(item)->w == 16, "Could not import artwork.");
    }
    makePng(40, 20);
    require(art.change(Artwork::Icon, path, &window).find("square PNG") != std::string::npos,
            "Invalid icon dimensions produced no explanation.");
    require(art.get(Artwork::Icon)->w == 16, "Non-square icon replaced the previous one.");
    art.change(Artwork::Logo, path, &window);
    require(art.preview(Artwork::Logo, 100, 100).find("height:50dp") != std::string::npos, "Logo aspect ratio changed.");
    write(source, "invalid PNG");
    require(art.change(Artwork::Background, path, &window).find("valid PNG") != std::string::npos,
            "Invalid background produced no explanation.");
    fs::remove(source);
    Appearance loaded;
    loaded.load(&window);
    require(loaded.get(Artwork::Background) && loaded.get(Artwork::Logo) && loaded.get(Artwork::Icon) &&
            loaded.get(Artwork::Background)->w == 16 && loaded.get(Artwork::Logo)->w == 40 &&
            loaded.get(Artwork::Icon)->w == 16, "Profile copies did not survive reload or invalid replacements.");
    for (auto item : artworkItems) loaded.change(item, {}, &window);
    art.load(&window);
    for (auto item : artworkItems) require(!art.get(item), "Restore left a custom image behind.");
    makePng(40, 20);
    require(art.change(Artwork::Logo, path, &window) == "Saved to this profile.",
            "Could not seed the launcher with a custom logo.");
    fs::remove(source);
}

// Catch assertions inside the callback, before they cross the no-exceptions UI objects.
std::string checkedLauncher(Rml::ElementDocument& document, fe10::ui::LauncherRuntime runtime,
                            const std::string& dir, const std::string& exe, bool bypass = false) {
    std::exception_ptr failure;
    auto poll = runtime.pollEvents;
    const AuroraEvent quit{.type = AURORA_EXIT};
    runtime.pollEvents = [&]() -> const AuroraEvent* {
        try {
            return poll();
        } catch (...) {
            failure = std::current_exception();
            return &quit;
        }
    };
    auto files = fe10::ui::runLauncher(document, runtime, dir, exe, bypass);
    if (failure) std::rethrow_exception(failure);
    return files;
}

void runTest(SDL_Window& window, Rml::ElementDocument& document, const fs::path& profile,
             const fs::path& executable) {
    auto element = [&](const char* id) -> Rml::Element& {
        auto* node = document.GetElementById(id);
        require(node != nullptr, id);
        return *node;
    };
    auto visible = [&](const char* id) { return !element(id).IsClassSet("hidden"); };
    auto contains = [&](const char* id, const char* text) {
        return element(id).GetInnerRML().find(text) != Rml::String::npos;
    };
    auto windowIsShown = [&] { return !(SDL_GetWindowFlags(&window) & SDL_WINDOW_HIDDEN); };
    auto checkHome = [&] {
        require(visible("menu") && !visible("manager") && visible("play"), "Expected the launcher home screen.");
    };
    auto checkDiagnostics = [&] {
        require(!visible("menu") && visible("manager") && contains("manager-title", "Diagnostics"),
                "Expected the launcher Diagnostics screen.");
    };

    auto checkRecovery = [&] {
        require(visible("manager") && contains("manager-title", "Session recovery") &&
                visible("retry") && visible("retry-clean") && visible("reset-graphics") && visible("recovery-diagnostics"),
                "Recovery options were unavailable.");
    };

    auto* context = document.GetContext();
    context->SetDensityIndependentPixelRatio(fe10::ui::launcherScale(760.f, 680.f));
    auto click = [&](const char* id) {
        context->Update();
        auto& target = element(id);
        const auto center = target.GetAbsoluteOffset() + target.GetBox().GetSize(Rml::BoxArea::Content) * 0.5f;
        context->ProcessMouseMove(int(center.x), int(center.y), 0);
        if (std::getenv("FE10_TRACE_LAUNCHER")) {
            auto* hover = context->GetHoverElement();
            std::fprintf(stderr, "test: click %s at %.1f,%.1f -> %s\n", id, center.x, center.y,
                         hover ? hover->GetId().c_str() : "none");
        }
        context->ProcessMouseButtonDown(0, 0);
        context->ProcessMouseButtonUp(0, 0);
    };
    auto drag = [&](const char* from, const char* to) {
        context->Update();
        const auto centre = [&](const char* id) {
            auto& target = element(id);
            return target.GetAbsoluteOffset() + target.GetBox().GetSize(Rml::BoxArea::Content) * 0.5f;
        };
        const auto start = centre(from), end = centre(to);
        context->ProcessMouseMove(int(start.x), int(start.y), 0);
        context->ProcessMouseButtonDown(0, 0);
        for (int i = 1; i <= 4; ++i)
            context->ProcessMouseMove(int(start.x + (end.x - start.x) * i / 4), int(start.y + (end.y - start.y) * i / 4), 0);
        context->ProcessMouseButtonUp(0, 0);
    };
    // Two mods for the Mods screen: "click-b" is listed first and on, "click-a" is off.
    const std::filesystem::path modsDir = fe10_mods_dir();
    for (const char* id : {"click-a", "click-b"}) std::filesystem::create_directories(modsDir / id);
    std::ofstream(modsDir / "click-a/mod.json") << R"({"name": "Click A", "default": false, "settings": [
        {"name": "fast", "type": "bool", "default": false, "label": "Fast"}]})";
    std::ofstream(modsDir / "click-b/mod.json") << R"({"name": "Click B"})";
    const auto enabledMods = [&] {
        return std::string(fe10_mod_enabled(fe10_mods_dir(), "click-b") ? "1" : "0") +
               (fe10_mod_enabled(fe10_mods_dir(), "click-a") ? "1" : "0");
    };
    int step = 0, modsStep = 0;
    const AuroraEvent quit{.type = AURORA_EXIT};
    const fe10::ui::LauncherRuntime setup{
        .window = &window,
        .installedDisc = [](std::string&) { return std::string{}; },
        .pollEvents = [&]() -> const AuroraEvent* {
            switch (step++) {
            case 0:
                require(!visible("play") && visible("setup") && visible("mods"), "Unexpected first-run actions.");
                require(visible("custom-logo") && contains("custom-logo", "fe10ui://logo"),
                        "The launcher did not load the saved logo.");
                click("setup");
                break;
            case 1:
                require(visible("manager") && !visible("menu") && visible("image") && visible("folder"),
                        "Missing first-run import choices.");
                click("manager-back");
                break;
            case 2:
                if (modsStep == 0) {
                    require(visible("menu") && element("setup").IsClassSet("selected"), "Setup did not restore focus.");
                    click("mods");
                } else if (modsStep == 1) {
                    require(visible("manager") && visible("mod-remove-0") && enabledMods() == "10",
                            "The Mods screen does not list the mods.");
                    click("install-mod");
                } else if (modsStep == 2) {
                    require(visible("install-zip") && visible("install-folder"),
                            "Mods cannot be installed without dragging a file.");
                    click("mod-toggle-1"); // The name, not the switch: shows the details only.
                } else if (modsStep == 3) {
                    require(enabledMods() == "10" && visible("mod-remove-1") &&
                            element("mod-row-1").IsClassSet("current"), "A click on a mod did not show its details.");
                    click("mod-switch-1");
                } else if (modsStep == 4) {
                    require(enabledMods() == "11" && visible("mod-cfg-1-0"), "The switch did not turn the mod on.");
                    click("mod-cfg-1-0");
                } else if (modsStep == 5) {
                    require(std::string_view(fe10_setting("mod-config.click-a.fast", "")) == "on",
                            "A click did not change a mod's setting.");
                    drag("mod-drag-1", "mod-row-0");
                } else if (modsStep == 6) {
                    require(contains("mod-toggle-0", "Click A") && element("mod-row-0").IsClassSet("current"),
                            "Dragging did not move the mod.");
                    click("manager-back");
                } else {
                    click("settings");
                }
                if (modsStep++ < 7) step = 2;
                break;
            case 3:
                require(element("general-tab").IsClassSet("active"), "Settings did not open on General.");
                click("appearance");
                break;
            case 4:
                require(visible("manager") && visible("pick-background") && visible("pick-logo") && visible("pick-icon"),
                        "Missing appearance options before disc setup.");
                require(contains(fe10::ui::volumeId, "100%"), "The launcher volume does not start at 100%.");
                click(fe10::ui::volumeSliderId);
                break;
            case 5: {
                const int volume = fe10_setting_int("launcher.volume", -1);
                require(volume > 0 && volume < 100 && element(fe10::ui::volumeId).IsClassSet("selected") &&
                        contains(fe10::ui::volumeId, (std::to_string(volume) + "%").c_str()) &&
                        fe10_setting_int("audio.volume", -1) == 40,
                        "Clicking the launcher volume did not set it independently of the game volume.");
                element(fe10::ui::volumeSliderId).SetAttribute("value", 0); // Dragged to the left end.
                break;
            }
            case 6:
                require(fe10_setting_int("launcher.volume", -1) == 0 && contains(fe10::ui::volumeId, "Off"),
                        "The launcher volume did not turn off at 0.");
                click("motion-toggle");
                break;
            case 7:
                require(element("sky").IsClassSet("reduced-motion"), "Reduced motion did not apply immediately.");
                click("motion-toggle");
                break;
            case 8:
                require(!element("sky").IsClassSet("reduced-motion"), "Motion was not restored.");
                element("reset-logo").Click();
                break;
            case 9:
                require(!visible("custom-logo") && !fs::exists(profile / "appearance" / "logo.png") &&
                        element("pick-logo").IsClassSet("selected"),
                        "Restoring the default logo did not update the document, profile and focus.");
                click("manager-back");
                break;
            default:
                require(visible("general") && element("appearance").IsClassSet("selected"),
                        "Appearance did not return to General.");
                return &quit;
            }
            return nullptr;
        },
        .present = [] {},
    };
    if (executable.empty()) {
        checkedLauncher(document, setup, "", "");
        require(step == 11, "Incomplete first-run test.");
        return;
    }
    using namespace aurora::input;
    const auto keyboard = create_source(InputSource::Kind::Keyboard, "Launcher test keyboard");
    // Panels opened from Settings, and the tab that holds each one.
    const std::array tools{"diagnostics", "controllers", "appearance"};
    const std::array toolTitles{"Diagnostics", "Controllers", "Appearance"};
    const std::array toolTabs{"general-tab", "controls-tab", "general-tab"};
    size_t toolIndex = 0;
    int homeStep = 0, discardStep = 0, bindStep = 0;
    auto press = [&](SDL_Scancode scancode) {
        inject({.source = keyboard, .payload = InputEvent::KeyChanged{.scancode = scancode, .pressed = true}});
        inject({.source = keyboard, .payload = InputEvent::KeyChanged{.scancode = scancode, .pressed = false}});
    };
    Rml::String pendingVolume;
    const fe10::ui::LauncherRuntime runtime{
        .window = &window,
        .installedDisc = [&](std::string& root) {
            root = gameRoot(profile).string();
            return std::string{};
        },
        .pollEvents = [&]() -> const AuroraEvent* {
            require(windowIsShown(), "The launcher window was not restored.");
            if (element("sky").IsClassSet("launching")) {
                SDL_Delay(5);
                return nullptr;
            }
            require(SDL_WasInit(SDL_INIT_AUDIO) != 0, "Audio did not resume in the launcher.");
            switch (step++) {
            case 0:
                // Saves opens from Home; its Cloud saves row applies at once.
                if (homeStep == 0) {
                    checkHome();
                    require(!visible("setup") && visible("mods") && visible("saves"), "Unexpected installed-game actions.");
                    require(!visible("custom-logo") && fe10_setting_int("launcher.volume", -1) == 0,
                            "Appearance changes did not survive reopening the launcher.");
                    click("saves");
                } else if (homeStep == 1) {
                    require(visible("manager") && contains("manager-title", "Saves") &&
                            contains("cloud-saves", "Off"), "Saves did not open from Home with Cloud saves off.");
                    require(contains("manager-tools", "save-file") && contains("manager-tools", "save-backups") &&
                            contains("manager-content", "No local saves"), // The fixture has none.
                            "The Saves screen lacks its buttons or its slots.");
                    click("cloud-saves");
                } else if (homeStep == 2) {
                    require(contains("cloud-saves", "On") &&
                            std::string_view(fe10_setting(fe10::cloud::key, "")) == "icloud",
                            "Cloud saves did not turn on at once.");
                    click("cloud-saves");
                } else if (homeStep == 3) {
                    require(std::string_view(fe10_setting(fe10::cloud::key, "")) == "off", "Cloud saves did not turn off.");
                    press(SDL_SCANCODE_ESCAPE);
                } else {
                    checkHome();
                    require(element("saves").IsClassSet("selected"), "Back from Saves did not restore its focus.");
                    click("settings");
                }
                if (homeStep++ < 4) step = 0;
                break;
            case 1: {
                require(visible("preferences") && !visible("menu"), "Settings did not open.");
                require(visible("general") && contains("game-location", "empty game folder"), "Missing game location.");
                require(visible("appearance") && visible("diagnostics"), "General lacks Appearance and Diagnostics.");
                // Tab walks every tab once and comes back to General; none is empty.
                const int tabCount = element("tabs").GetNumChildren();
                for (int i = 0; i < tabCount; ++i) {
                    press(SDL_SCANCODE_TAB);
                    require(visible("general") || visible("row0"), "A Settings tab was empty.");
                }
                require(element("general-tab").IsClassSet("active"), "Tab did not cycle back to General.");
                click("direct-choice1");
                require(element("direct-choice1").IsClassSet("on") && !element("direct-choice0").IsClassSet("on"),
                        "A click on On did not turn direct launch on.");
                click("tab0");
                require(element("row7-choice0").IsClassSet("on") && !visible("row8"),
                        "Frame interpolation did not start in Auto.");
                click("row7-choice7");
                require(visible("row8") && element("row8").IsClassSet("slider") && contains("value8", "120 FPS"),
                        "Custom did not reveal the frame rate slider.");
                press(SDL_SCANCODE_DOWN);
                press(SDL_SCANCODE_RIGHT);
                require(contains("value8", "121 FPS"), "The frame rate did not move by one FPS.");
                press(SDL_SCANCODE_LEFT);
                press(SDL_SCANCODE_UP);
                click("row7-choice0");
                require(!visible("row8") && !element("row7").IsClassSet("changed"),
                        "Auto did not hide the custom frame rate.");
                click("tab1");
                require(element("tab1").IsClassSet("active"), "Audio tab did not open.");
                // Mute audio: a click on a value picks it, on the current value it changes nothing.
                require(element("row1-choice0").IsClassSet("on"), "The current value is not marked.");
                click("row1-choice0");
                require(!element("row1").IsClassSet("changed"), "A click on the current value changed it.");
                click("row1-choice1");
                require(element("row1-choice1").IsClassSet("on") && !element("row1-choice0").IsClassSet("on") &&
                        element("row1").IsClassSet("changed") && element("row1").IsClassSet("selected"),
                        "A click on a value did not pick it.");
                click("row1-choice0");
                require(!element("row1").IsClassSet("changed"), "Picking the saved value left the row changed.");
                require(element("row0").IsClassSet("slider"), "Master volume is not a slider.");
                click("slider0");
                break;
            }
            case 2:
                require(element("row0").IsClassSet("changed") && element("row0").IsClassSet("selected"),
                        "Clicking the volume slider did not change and select the row.");
                pendingVolume = element("value0").GetInnerRML();
                require("• " + std::to_string(element("slider0").GetAttribute<int>("value", -1)) + "%" == pendingVolume,
                        "The changed volume does not carry its marker, or differs from the slider.");
                press(SDL_SCANCODE_RETURN);
                require(element("value0").GetInnerRML() == pendingVolume, "Confirm changed a slider.");
                press(SDL_SCANCODE_LEFT);
                require(element("value0").GetInnerRML() != pendingVolume, "Left did not move the volume slider.");
                press(SDL_SCANCODE_RIGHT);
                require(element("value0").GetInnerRML() == pendingVolume, "Right did not move the volume slider back.");
                {
                    const auto mouse = create_source(InputSource::Kind::Mouse, "Launcher test mouse");
                    context->Update();
                    auto& save = element("save");
                    const auto at = save.GetAbsoluteOffset() + save.GetBox().GetSize(Rml::BoxArea::Content) * 0.5f;
                    const auto move = [&] {
                        inject({.source = mouse, .payload = InputEvent::PointerChanged{
                            .phase = InputEvent::PointerChanged::Phase::Move, .position = {at.x, at.y}}});
                    };
                    context->ProcessMouseMove(int(at.x), int(at.y), 0);
                    require(!save.IsClassSet("selected"), "Hover alone took the highlight.");
                    move();
                    require(save.IsClassSet("selected"), "Moving the mouse did not take the highlight.");
                    press(SDL_SCANCODE_UP);
                    move();
                    require(!save.IsClassSet("selected"), "A still mouse took the highlight back from the keyboard.");
                }
                click("controls-tab");
                require(visible("controllers") && visible("row0") && visible("reset"),
                        "The Controls tab lacks its bindings row or its options.");
                click(toolTabs[toolIndex]);
                element(tools[toolIndex]).Click();
                break;
            case 3:
                require(visible("manager") && !visible("preferences") &&
                        contains("manager-title", toolTitles[toolIndex]), tools[toolIndex]);
                // Rebinding through the launcher's own input: keyboard column, Replace, Add, cancel.
                if (std::string_view(tools[toolIndex]) == "controllers" && bindStep < 9) {
                    const auto keys = [](const char* key) { return std::string(fe10_setting(key, "")); };
                    switch (bindStep++) {
                    case 0:
                        element("bind-4").Focus();
                        element("bind-4").Click();
                        break;
                    case 1:
                        // A real controller may be connected: go to the keyboard column and ask again.
                        press(SDL_SCANCODE_ESCAPE);
                        break;
                    case 2:
                        press(SDL_SCANCODE_LEFT);
                        press(SDL_SCANCODE_RETURN);
                        break;
                    case 3:
                        require(visible("capture-replace") && contains("manager-content", "Keyboard"),
                                "The row did not ask Replace or Add.");
                        element("capture-replace").Click();
                        break;
                    case 4:
                        require(contains("manager-notice", "Press a key"), "Replace did not listen for a key.");
                        press(SDL_SCANCODE_F);
                        require(keys("input.key.confirm") == "F", "The key was not bound.");
                        element("bind-5").Click();
                        break;
                    case 5:
                        element("capture-add").Click();
                        break;
                    case 6:
                        inject({.source = create_source(InputSource::Kind::Mouse, "Launcher test wheel"),
                                .payload = InputEvent::Scroll{.delta = {0.f, -1.f}}});
                        require(keys("input.key.cancel") ==
                                    std::string(fe10::input::kActs[FE10_ACT_CANCEL].defKeys) + ", Wheel Up",
                                "The wheel was not added to Cancel.");
                        element("bind-5").Click();
                        break;
                    case 7:
                        press(SDL_SCANCODE_ESCAPE);
                        break;
                    case 8:
                        require(visible("manager") && visible("bind-5"), "Escape did not close the question.");
                        break;
                    }
                    step = 3;
                    break;
                }
                inject({.source = keyboard, .payload = InputEvent::KeyChanged{
                    .scancode = SDL_SCANCODE_ESCAPE, .pressed = true}});
                inject({.source = keyboard, .payload = InputEvent::KeyChanged{
                    .scancode = SDL_SCANCODE_ESCAPE, .pressed = false}});
                break;
            case 4:
                require(!visible("manager") && visible("preferences") &&
                        element(toolTabs[toolIndex]).IsClassSet("active") &&
                        element(tools[toolIndex]).IsClassSet("selected") &&
                        context->GetFocusElement() == &element(tools[toolIndex]), tools[toolIndex]);
                if (++toolIndex < tools.size()) {
                    click(toolTabs[toolIndex]);
                    element(tools[toolIndex]).Click();
                    step = 3;
                    break;
                }
                click("tab1");
                require(element("row0").IsClassSet("changed") && element("value0").GetInnerRML() == pendingVolume,
                        "Opening a panel discarded the pending audio edit.");
                click("general-tab");
                require(element("direct").IsClassSet("changed") && element("direct-choice1").IsClassSet("on"),
                        "Opening a panel discarded the pending direct launch edit.");
                click("cancel");
                break;
            case 5: {
                // Cancel with pending changes asks first. Keep editing (Escape) returns to the tab with the
                // edits; Discard goes home.
                const bool asking = visible("manager") && !visible("preferences") &&
                                    contains("manager-title", "Discard") && contains("manager-back", "Keep editing");
                if (discardStep == 0) {
                    require(asking && context->GetFocusElement() == &element("manager-back"),
                            "Cancel with pending changes did not ask, with Keep editing focused.");
                    inject({.source = keyboard, .payload = InputEvent::KeyChanged{
                        .scancode = SDL_SCANCODE_ESCAPE, .pressed = true}});
                    inject({.source = keyboard, .payload = InputEvent::KeyChanged{
                        .scancode = SDL_SCANCODE_ESCAPE, .pressed = false}});
                } else if (discardStep == 1) {
                    require(!visible("manager") && visible("preferences") && element("direct").IsClassSet("changed") &&
                            element("cancel").IsClassSet("selected"), "Keep editing lost the pending edits.");
                    click("cancel");
                } else if (discardStep == 2) {
                    require(asking, "The second Cancel did not ask.");
                    click("confirm-discard");
                }
                if (discardStep++ < 3) {
                    step = 5;
                    break;
                }
                checkHome();
                require(element("settings").IsClassSet("selected"), "Discard did not restore Settings focus.");
                break;
            }
            case 6:
                checkHome();
                require(fe10_setting_int("audio.volume", -1) == 40 && !fe10::ui::directLaunchEnabled(),
                        "Cancelled settings were saved.");
                write(profile / "session-case", std::to_string(ReturnToLauncher));
                {
                    SDL_Event key{};
                    key.key.type = SDL_EVENT_KEY_DOWN;
                    key.key.scancode = SDL_SCANCODE_RETURN;
                    key.key.windowID = SDL_GetWindowID(&window);
                    key.key.down = true;
                    require(SDL_PushEvent(&key), "Could not queue the stale input fixture.");
                }
                element("play").Click();
                break;
            case 7:
                checkHome();
                require(!SDL_HasEvent(SDL_EVENT_KEY_DOWN), "Stale input survived the hidden session.");
                require(fe10_setting_int("audio.volume", -1) == 70, "Settings were not reloaded after return.");
                write(profile / "session-case", std::to_string(FailWithReport));
                element("play").Click();
                break;
            case 8:
                checkRecovery();
                require(contains("manager-notice", newReport), "The failure did not identify the new report.");
                click("recovery-diagnostics");
                break;
            case 9:
                checkDiagnostics();
                require(contains("manager-content", reportText), "The matching crash report did not open.");
                element("manager-back").Click();
                break;
            case 10:
                checkDiagnostics();
                require(contains("manager-content", oldReport) && contains("manager-content", newReport),
                        "Expected both reports in the history.");
                element("manager-back").Click();
                break;
            case 11:
                checkRecovery();
                click("reset-graphics");
                break;
            case 12:
                require(element("manager-back").IsClassSet("selected"), "Reset did not default to Cancel.");
                element("manager-back").Click();
                break;
            case 13:
                checkRecovery();
                require(fe10_setting_int("graphics.msaa", -1) == 4 && element("reset-graphics").IsClassSet("selected"),
                        "Cancelling graphics reset changed settings or lost recovery focus.");
                click("reset-graphics");
                break;
            case 14:
                click("confirm-graphics");
                break;
            case 15:
                checkRecovery();
                require(fe10_setting_int("graphics.msaa", -1) == 1 && fe10_setting_int("audio.volume", -1) == 70,
                        "Reset affected unrelated settings or failed.");
                write(profile / "session-case", std::to_string(FailWithoutReport));
                click("retry-clean");
                break;
            case 16:
                checkRecovery();
                require(contains("manager-notice", "No new crash report was found"), "Mistook a previous report for a new one.");
                click("recovery-diagnostics");
                break;
            case 17:
                checkDiagnostics();
                require(contains("manager-content", newReport) && !contains("manager-content", reportText),
                        "A past report was opened for a failure without a new report.");
                element("diagnostics-log").Click();
                break;
            case 18:
                checkDiagnostics();
                require(contains("manager-content", logText), "The failed session's log was unavailable.");
                element("manager-back").Click();
                break;
            case 19:
                checkDiagnostics();
                element("manager-back").Click();
                break;
            case 20:
                checkRecovery();
                fs::create_directories(profile / "save_backups/20261214-113200-start");
                click("recovery-backups");
                break;
            case 21:
                require(contains("manager-content", "2026-12-14") && contains("manager-help", "missing"),
                        "Missing save details were not shown in the backup list.");
                click("save-backup-0");
                break;
            case 22:
                require(document.GetElementById("save-confirm-restore") == nullptr &&
                        element("save-cancel-restore").IsClassSet("selected"),
                        "An invalid backup offered replacement.");
                click("manager-back");
                break;
            case 23:
                require(visible("save-backup-0"), "Back did not restore the backups list.");
                click("manager-back");
                break;
            case 24:
                checkRecovery();
                require(element("recovery-backups").IsClassSet("selected"), "Backup manager lost recovery focus.");
                write(profile / "session-case", std::to_string(QuitGame));
                click("retry");
                break;
            default:
                return &quit;
            }
            return nullptr;
        },
        .present = [] {},
    };

    const auto files = checkedLauncher(document, runtime, executable.parent_path().string(), executable.string());
    destroy_source(keyboard.id);
    require(files.empty(),
            "The launcher returned a game directory instead of running the sessions.");
    require(step == 25 && !windowIsShown(), "A clean game exit should close the launcher.");
    require(read(profile / "session-history") == "0\n1\n2\n3\n", "Not all four game sessions ran.");
}

void testGeneral(SDL_Window& window, Rml::Context& context, const fs::path& profile, const fs::path& executable) {
    using namespace fe10::ui;
    const AuroraEvent quit{.type = AURORA_EXIT};
    auto nextDocument = [&]() {
        context.Update();
        auto* doc = loadLauncherDocument(context);
        require(doc != nullptr, "Could not reload launcher for direct startup.");
        return doc;
    };
    auto* document = nextDocument();
    auto item = [&](const char* id) {
        auto* button = document->GetElementById(id);
        require(button != nullptr, id);
        return button;
    };
    int step = 0, checks = 0;
    LauncherRuntime runtime{
        .window = &window,
        .installedDisc = [&](std::string& root) {
            ++checks;
            root = gameRoot(profile).string();
            return std::string{};
        },
        .pollEvents = [&]() -> const AuroraEvent* {
            switch (step++) {
            case 0: item("settings")->Click(); break;
            case 1: item("recheck")->Click(); break;
            case 2:
                require(checks == 2, "Recheck skipped the validator.");
                item("change-disc")->Click();
                break;
            case 3: item("manager-back")->Click(); break;
            case 4:
                require(item("change-disc")->IsClassSet("selected"), "Change did not restore General focus.");
                item("cache")->Click();
                break;
            case 5:
                require(item("manager-back")->IsClassSet("selected"), "Clear did not default to Cancel.");
                item("manager-back")->Click();
                break;
            case 6:
                require(!shaderCache().clearPending, "Cancelled cache clear was persisted.");
                item("cache")->Click();
                break;
            case 7: item("confirm-clear")->Click(); break;
            case 8:
                require(shaderCache().clearPending, "Cache clear was not scheduled.");
                item("direct")->Click();
                item("save")->Click();
                break;
            default: return &quit;
            }
            return nullptr;
        },
        .present = [] {},
    };
    const auto exe = executable.string();
    checkedLauncher(*document, runtime, "", exe);
    require(directLaunchEnabled(), "Direct launch did not persist.");
    const auto history = read(profile / "session-history");
    runtime.pollEvents = [&]() -> const AuroraEvent* {
        require(!item("menu")->IsClassSet("hidden"), "Bypass did not open home.");
        return &quit;
    };
    document = nextDocument();
    checkedLauncher(*document, runtime, "", exe, true);
    require(read(profile / "session-history") == history, "Bypass unexpectedly launched a child.");
    document = nextDocument();
    auto validated = runtime.installedDisc;
    runtime.installedDisc = [](std::string& root) {
        root.clear();
        return std::string("Invalid installation");
    };
    runtime.pollEvents = [&]() -> const AuroraEvent* {
        require(!item("setup")->IsClassSet("hidden"), "Invalid direct launch did not return to setup.");
        return &quit;
    };
    checkedLauncher(*document, runtime, "", exe);
    require(read(profile / "session-history") == history, "Invalid installation reached a child.");
    document = nextDocument();
    runtime.installedDisc = validated;
    write(profile / "session-case", std::to_string(ReturnToLauncher));
    runtime.pollEvents = [&]() -> const AuroraEvent* {
        require(!(SDL_GetWindowFlags(&window) & SDL_WINDOW_HIDDEN) &&
                !item("menu")->IsClassSet("hidden") && item("play")->IsClassSet("selected"),
                "Successful direct launch did not return to home and restore Play focus.");
        require(read(profile / "session-history") == history + "0\n",
                "Direct launch did not run exactly once before opening home.");
        return &quit;
    };
    checkedLauncher(*document, runtime, "", exe);
    require(directLaunchEnabled(), "Returning from direct launch disabled the preference.");

    document = nextDocument();
    fs::remove_all(profile / "crash_reports" / newReport);
    write(profile / "session-case", std::to_string(FailWithReport));
    runtime.pollEvents = [&]() -> const AuroraEvent* {
        require(!item("manager")->IsClassSet("hidden") &&
                item("manager-title")->GetInnerRML().find("Session recovery") != Rml::String::npos &&
                item("manager-notice")->GetInnerRML().find(newReport) != Rml::String::npos &&
                item("retry")->IsClassSet("selected"), "Failed direct launch skipped recovery or lost its report.");
        return &quit;
    };
    checkedLauncher(*document, runtime, "", exe);
    require(read(profile / "session-history") == history + "0\n1\n", "Automatic retry loop or missing direct launch.");
}

// Drop a package, play it, and come back: from its launcher key, from a refusal and from a crash. The normal
// game is never started in its place, and stays what Play starts.
void testCampaigns(SDL_Window& window, Rml::Context& context, const fs::path& profile, const fs::path& executable) {
    using namespace fe10::ui;
    context.Update();
    auto* document = loadLauncherDocument(context);
    require(document != nullptr, "Could not reload the launcher for campaigns.");
    auto item = [&](const char* id) {
        auto* found = document->GetElementById(id);
        require(found != nullptr, id);
        return found;
    };
    auto says = [&](const char* id, const char* text) { return item(id)->GetInnerRML().find(text) != Rml::String::npos; };
    auto list = [&](const char* notice) {
        require(!item("manager")->IsClassSet("hidden") && says("manager-title", "Campaigns") &&
                says("manager-content", "The River Post") && says("manager-notice", notice), notice);
    };
    static std::string dropped;
    const auto source = fs::path(FE10_SAMPLE_CAMPAIGN).u8string();
    dropped.assign(source.begin(), source.end());
    AuroraEvent events[2]{};
    events[0].type = AURORA_SDL_EVENT;
    events[0].sdl.type = SDL_EVENT_DROP_FILE;
    events[0].sdl.drop.data = dropped.c_str();
    const AuroraEvent quit{.type = AURORA_EXIT};
    const auto history = read(profile / "session-history");
    auto play = [&](Session session) {
        write(profile / "session-case", std::to_string(session));
        item("campaign-play-0")->Click();
    };
    const auto package = profile / "campaigns/river-post/package";
    int step = 0;
    const auto deadline = SDL_GetTicks() + 20000;
    const LauncherRuntime runtime{
        .window = &window,
        .installedDisc = [&](std::string& root) {
            root = gameRoot(profile).string();
            return std::string{};
        },
        .pollEvents = [&]() -> const AuroraEvent* {
            require(SDL_GetTicks() < deadline, "The campaign test did not finish.");
            if (item("sky")->IsClassSet("launching")) return nullptr;
            switch (step++) {
            case 0: item("campaigns")->Click(); break;
            case 1:
                require(says("manager-content", "No campaigns installed"), "The list was not empty at first.");
                item("manager-back")->Click();
                break;
            case 2: return events; // from the home screen
            case 3: item("install")->Click(); break;
            case 4:
                if (says("manager-content", "Installing")) { --step; break; }
                list("Campaign installed.");
                require(fs::exists(package / "campaign.json"), "The campaign was not installed in the profile.");
                play(ReturnToLauncher);
                break;
            case 5: list(""); play(RefuseCampaign); break;
            case 6: list("The River Post could not start."); play(FailWithReport); break;
            case 7:
                list("closed unexpectedly (code 86)");
                item("campaign-remove-0")->Click();
                break;
            case 8:
                require(item("manager-back")->IsClassSet("selected"), "Remove did not default to Cancel.");
                item("manager-back")->Click();
                break;
            case 9: list(""); item("campaign-remove-0")->Click(); break;
            case 10: item("campaign-confirm")->Click(); break;
            case 11:
                require(says("manager-content", "No campaigns installed") && !fs::exists(package) &&
                        read(profile / "campaigns/river-post/saves/kept") == "save", "Remove touched the saves.");
                item("manager-back")->Click();
                break;
            case 12:
                write(profile / "session-case", std::to_string(ReturnToLauncher));
                item("play")->Click();
                break;
            default: return &quit;
            }
            return nullptr;
        },
        .present = [] {},
    };
    fs::create_directories(profile / "campaigns/river-post/saves");
    write(profile / "campaigns/river-post/saves/kept", "save");
    fe10_setting_set(directLaunchKey, "off");
    checkedLauncher(*document, runtime, "", executable.string());
    require(step == 14, "Incomplete campaign test.");
    require(read(profile / "session-history") == history + "campaign 0\ncampaign 4\ncampaign 1\n0\n",
            "The wrong sessions were started.");
}

// The Cancel button under the extraction bar. The extraction itself needs a disc image.
void importCancelTest(SDL_Window& window, Rml::Context& context) {
    auto* document = fe10::ui::loadLauncherDocument(context);
    require(document != nullptr, "Could not load the launcher document.");
    const std::string root;
    fe10::ui::Launcher home(document, &window, root);
    const auto hidden = [&](const char* id) { return document->GetElementById(id)->IsClassSet("hidden"); };
    home.show(false, "", "Extracting");
    require(hidden("cancel-import"), "Cancel showed before an extraction.");
    home.offerCancel();
    require(!hidden("cancel-import") && !home.cancelRequested(), "Cancel was not offered.");
    home.drop("package.zip");
    require(hidden("manager"), "A dropped file interrupted the extraction.");
    auto* button = document->GetElementById("cancel-import");
    button->Click();
    require(home.cancelRequested() && !home.cancelRequested(), "The click did not ask to cancel once.");
    require(hidden("cancel-import"), "Cancel stayed after it was used.");
    home.offerCancel();
    home.completeProgress();
    require(hidden("cancel-import"), "Cancel stayed on the full bar.");
}

void launcherSessionTest(const fs::path& profile, const fs::path& executable) {
    fs::create_directories(profile / "crash_reports" / oldReport);
    fs::create_directories(gameRoot(profile) / "files");
    write(profile / "crash_reports" / oldReport / "report.txt", "Report from a prior session.");
    write(profile / "settings.ini", "[audio]\nvolume = 40\n[graphics]\nmsaa = 4\n[mods]\norder = festive,classic\n");

    auto environment = [](const char* key, const std::string& value) {
#ifdef _WIN32
        const int result = _putenv_s(key, value.c_str());
#else
        const int result = value.empty() ? unsetenv(key) : setenv(key, value.c_str(), 1);
#endif
        require(result == 0, key);
    };
    environment("FE10_USER_DIR", profile.string());
    environment("FE10_NAND_DIR", (profile / "nand").string());
    environment("FE10_MODS_DIR", (profile / "mods").string());
    environment("FE10_CLOUD_DIR", (profile / "cloud").string());
    for (auto key : {"FE10_NAND_TEMPLATE", "FE10_TEX_DUMP", "FE10_SESSION_NO_MODS"}) environment(key, "");
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
    SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
    require(SDL_Init(SDL_INIT_VIDEO), SDL_GetError());
    auto* window = SDL_CreateWindow("Launcher session test", 760, 680, 0);
    require(window != nullptr, SDL_GetError());

    NoRenderer renderer;
    Rml::SetRenderInterface(&renderer);
    require(Rml::Initialise(), "Could not initialize RmlUi.");
    auto* context = Rml::CreateContext("launcher-test", {760, 680});
    require(context != nullptr, "Could not create the RmlUi context.");
    Rml::ElementDocument* document = nullptr;

    try {
        importCancelTest(*window, *context);
        document = fe10::ui::loadLauncherDocument(*context);
        require(document != nullptr, "Could not reload the launcher after the cancel test.");
        appearanceTest(*window, profile);
        runTest(*window, *document, profile, {});
        context->Update();
        document = fe10::ui::loadLauncherDocument(*context);
        require(document != nullptr, "Could not reload the launcher after setup.");
        runTest(*window, *document, profile, executable);
        require(SDL_WasInit(SDL_INIT_AUDIO) == 0, "The launcher left its audio device open.");
        require(std::string_view(fe10_setting("mods.order", "")) == "festive,classic", "Mod order changed during recovery.");
        SDL_ShowWindow(window);
        testGeneral(*window, *context, profile, executable);
        testCampaigns(*window, *context, profile, executable);
    } catch (...) {
        Rml::Shutdown();
        SDL_DestroyWindow(window);
        SDL_Quit();
        throw;
    }
    Rml::Shutdown();
    SDL_DestroyWindow(window);
    SDL_Quit();
}
} // namespace

int main(int argc, char** argv) {
    const std::string_view command = argc == 3 ? argv[1] : "";
    if (command == fe10::disc::gameSessionArgument || command == fe10::disc::unmoddedSessionArgument) {
        try {
            return runFakeGame(argv[2], command == fe10::disc::unmoddedSessionArgument);
        } catch (const std::exception& e) {
            std::fprintf(stderr, "Fake game: %s\n", e.what());
            return 125;
        }
    }

    if (argc == 4 && std::string_view(argv[1]) == fe10::disc::campaignArgument) {
        try {
            return runFakeCampaign(argv[2], argv[3]);
        } catch (const std::exception& e) {
            std::fprintf(stderr, "Fake campaign: %s\n", e.what());
            return 125;
        }
    }

    const auto profile = fs::temp_directory_path() /
        ("fe10-launcher-session-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    int status = 0;
    try {
        launcherSessionTest(profile, fs::absolute(argv[0]));
        std::puts("Launcher settings, presentation, session return, recovery, direct launch and bypass and campaigns passed.");
    } catch (const std::exception& e) {
        std::fprintf(stderr, "Launcher session test: %s\n", e.what());
        status = 1;
    }
    std::error_code error;
    fs::remove_all(profile, error);
    return status;
}
