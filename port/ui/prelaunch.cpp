#include "fe10/prelaunch.hpp"
#include "fe10/mods.h"
#include "fe10/input_bindings.hpp"
#include "controllers.hpp"
#include "diagnostics.hpp"
#include "prelaunch_rml.hpp"
#include "launcher_runtime.hpp"
#include "launcher_art.hpp"
#include "launcher_audio.hpp"
#include "desktop.hpp"
#include "rml_fonts.hpp"
#include "rml_controls.hpp"
#include "settings_draft.hpp"
#include "disc_progress.hpp"
#include "mod_manager.hpp"
#include "mod_install.hpp"
#include "campaigns.hpp"
#include "save_manager.hpp"
#include <future>
#include <chrono>
#include <optional>
#include <aurora/gfx.h>

#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/rmlui.hpp>
#include <RmlUi/Core.h>
#include <SDL3/SDL.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <utility>
#include <vector>

namespace fe10::ui {
namespace {
using namespace aurora::input;

enum class Action {
    None, Play, Setup, Appearance, PickArt, Image, Folder, Settings, Controllers, Mods, Saves, Diagnostics, Manage,
    Reorder, Quit, Option, Save, Reset, Cancel,
    ChangeDisc, Recheck, Folders, ClearCache, Direct, Recovery, ResetGraphics, PlayWithoutMods,
    Campaigns, PlayCampaign,
};

constexpr const char* validationHelp =
    "Checks the RFEE01 header, revision (0 or 1), files folder, file table and main.dol SHA-1. "
    "Individual data files are not verified.";

std::string cacheLabel(const ShaderCache& cache) {
    if (!cache.error.empty()) return "Unavailable";
    if (cache.clearPending) return "Clear scheduled";
    if (cache.bytes < 1024) return std::to_string(cache.bytes) + " B";
    if (cache.bytes < 1024 * 1024) return std::to_string(cache.bytes / 1024) + " KiB";
    char size[48];
    std::snprintf(size, sizeof(size), "%.1f MiB", cache.bytes / 1048576.);
    return size;
}

// The input layer and listeners live exactly as long as the visible document.
// Keyboard and mouse share a focus list for the current screen.
class Launcher final : public Rml::EventListener {
    struct Button {
        Rml::Element* element;
        Action action;
        int index = 0;
    };
    Rml::ElementDocument* document;
    std::vector<Button> buttons;
    FocusList<Button> visible;
    TabStrip tabs;
    LauncherArt art;
    LauncherAudio audio;
    const std::string& root;
    bool direct = false;
    bool launching = false;
    std::optional<std::string> artRoot; // Unset until the first loadArt().
    uint64_t toastUntil = 0;
    struct SettingsFocus {
        int page = -1;
        std::string id;
    };
    SettingsFocus settingsFocus;
    std::string recoveryFocus, managerHelp;
    ShaderCache cache;

    void configurePresentation() {
        const auto& prefs = art.appearance.preferences();
        audio.configure(prefs);
        get("sky")->SetClass("reduced-motion", prefs.reduceMotion);
    }

    void toast(const std::string& text) {
        auto* el = get("toast");
        el->SetInnerRML(Rml::StringUtilities::EncodeRml(text));
        el->SetClass("hidden", text.empty());
        toastUntil = SDL_GetTicks() + 2600;
    }

    SDL_Window* window;
    Artwork picked = Artwork::Background;
    bool pickingArtwork = false;
    Rml::Vector2i sceneSize{};
    void refreshArt() {
        bool custom = art.appearance.get(Artwork::Background) != nullptr;
        const auto landscape = custom ? "<img class='landscape' src='fe10ui://background'/>" : art.image("landscape");
        get("scene")->SetInnerRML(landscape.empty() ? "" : "<div class='drift'>" + landscape + "</div>");
        get("scene")->SetClass("animated", !custom && !art.image("landscape").empty());
        sceneSize = {};
        auto logo = art.appearance.preview(Artwork::Logo, 420, 136);
        get("custom-logo")->SetInnerRML(logo);
        get("custom-logo")->SetClass("hidden", logo.empty());
        get("branding")->SetClass("hidden", !logo.empty());
    }
    SettingsDraft draft;
    ModManager mods;
    SaveManager saves;
    Campaigns campaigns;
    Controllers controllers;
    Diagnostics diagnostics;
    SDL_JoystickID shortcutPad = 0;
    bool shortcutMouse = false;
    SDL_JoystickID stickPad = 0;
    uint64_t nextControllers = 0;
    std::string portStatus, shortcuts;
    Action manager = Action::None;
    std::string source, target, dropped, notice;
    // A dropped package: awaiting Install, being installed, or awaiting Replace.
    std::string installing, replacing, replaceId;
    std::future<ModInstall> installation;
    double progressShown = 0., progressTarget = 0.;
    uint64_t progressTicks = 0;
    std::string progressText;

    bool busy() { return saves.busy() || installation.valid(); }

    void renderManager(const std::string& keep = {}) {
        visible.clear();
        get("menu")->SetClass("hidden", true);
        get("manager")->SetClass("hidden", false);
        get("manager-content")->SetScrollTop(0);
        auto* body = get("manager-content");
        auto* status = get("manager-notice");
        const char* title = "";
        std::string managerNotice, content;
        const bool confirm = !dropped.empty() || !replacing.empty() || manager == Action::ClearCache ||
                             manager == Action::ResetGraphics ||
                             (manager == Action::Mods && mods.confirming()) ||
                             (manager == Action::Campaigns && campaigns.confirming());
        const char* help = "";
        using Rml::StringUtilities::EncodeRml;
        switch (manager) {
        case Action::Folders:
            title = "Open folder";
            managerNotice = notice;
            help = "Open a folder in your system file manager.";
            content = managerButton("open-game", "Game files") + managerButton("open-mods", "Mods") +
                      managerButton("open-saves", "Saves") + managerButton("open-profile", "Profile");
            break;
        case Action::ClearCache:
            title = "Clear shader cache?";
            managerNotice = cache.error;
            if (managerNotice.empty()) {
                content = confirmationMarkup("Clear " + cacheLabel(cache) +
                    " when you close and reopen the app? Shaders will rebuild as needed. "
                    "The first launch may take longer. Settings and saves are kept.",
                    "confirm-clear", "Clear on next app startup");
            }
            break;
        case Action::Recovery:
            title = "Session recovery";
            managerNotice = notice;
            help = "Launching once without mods keeps your selections and load order.";
            if (!root.empty())
                content = managerButton("retry", "Try again") + managerButton("retry-clean", "Play once without mods");
            else content = managerButton("retry-setup", "Set up game");
            content += managerButton("reset-graphics", "Reset graphics") +
                       managerButton("recovery-diagnostics", "Diagnostics") +
                       managerButton("recovery-backups", "Save backups");
            break;
        case Action::ResetGraphics:
            title = "Reset graphics?";
            content = confirmationMarkup("Restore the default graphics settings for your next game session? "
                "This will replace your saved graphics preferences.", "confirm-graphics", "Reset graphics");
            break;
        case Action::Appearance:
            help = "Changes apply immediately to this profile.";
            title = "Appearance";
            managerNotice = notice;
            content = art.appearance.rows();
            break;
        case Action::Setup:
            title = root.empty() ? "Set up game" : "Change game";
            help = validationHelp;
            managerNotice = disc::buildRevision() < 0 ? "Use your US Wii disc (RFEE01, revision 0 or 1)."
                : "Use your US Wii disc (RFEE01, revision " + std::to_string(disc::buildRevision()) +
                  "). This build was made for that revision.";
            if (!root.empty()) {
                const auto source = disc::source();
                if (!source.empty()) content = "<p>Current source<br/>" + EncodeRml(source) + "</p>";
            }
            content += managerButton("image", "Choose disc image") + managerButton("folder", "Use extracted folder");
            break;
        case Action::Mods:
            title = "Mods";
            help = "Drop a folder or ZIP to install. Drag the handles to change priority. Remove deletes a mod's folder.";
            managerNotice = notice;
            if (!dropped.empty()) {
                content = confirmationMarkup("Install this mod or campaign?\n" + dropped, "install", "Install");
            } else if (!replacing.empty()) {
                content = confirmationMarkup("A mod named " + replaceId + " is already installed. Replace it with this "
                    "package?\n" + replacing + "\nThe installed folder is deleted once the new package has been "
                    "checked and put in its place. Your settings for the mod are kept.", "replace-mod", "Replace mod");
            } else if (installation.valid()) {
                content = "Installing mod...";
            } else {
                if (managerNotice.empty()) managerNotice = "Drop a mod folder or .zip here to install it.";
                content = mods.html();
            }
            break;
        case Action::Campaigns:
            title = "Campaigns";
            help = "Each version of a campaign has its own saves. Your Radiant Dawn saves and mods are not used.";
            managerNotice = notice;
            if (!dropped.empty()) {
                content = confirmationMarkup("Install this campaign?\n" + dropped, "install", "Install");
            } else if (!replacing.empty()) {
                content = confirmationMarkup(replaceId + " is already installed. Replace it with this package?\n" +
                    replacing + "\nSaves made with another version do not load in the new one. They are kept, and load "
                    "again if you install that version again.", "replace-mod", "Replace campaign");
            } else if (installation.valid()) {
                content = "Installing...";
            } else {
                if (managerNotice.empty()) managerNotice = "Drop a campaign .zip here to install it.";
                content = campaigns.html(!root.empty());
            }
            break;
        case Action::Saves:
            title = "Saves";
            help = "Review the destination before replacing a save.";
            managerNotice = notice;
            content = saves.html();
            break;
        case Action::Controllers:
            title = "Controllers";
            help = "Select a controller or assign buttons for Port 1.";
            managerNotice = controllers.notice();
            content = controllers.html();
            break;
        case Action::Diagnostics:
            title = "Diagnostics";
            help = "Use Left and Right to turn pages. Review the report before exporting.";
            managerNotice = diagnostics.notice();
            content = diagnostics.html();
            break;
        default: break;
        }
        get("manager-title")->SetInnerRML(art.label(title, 34));
        managerHelp = help;
        status->SetInnerRML(EncodeRml(managerNotice));
        body->SetInnerRML(content);
        Rml::ElementList items;
        // Query in document order so nested import actions precede Export all.
        body->QuerySelectorAll(items, ".manager-button");
        for (auto* item : items) {
            Action action = Action::Manage;
            if (manager == Action::Setup) action = item->GetId() == "image" ? Action::Image : Action::Folder;
            if (manager == Action::Appearance && item->GetId().starts_with("pick-")) action = Action::PickArt;
            if (manager == Action::Recovery) {
                if (item->GetId() == "retry") action = Action::Play;
                if (item->GetId() == "retry-clean") action = Action::PlayWithoutMods;
            }
            if (manager == Action::Campaigns && Campaigns::plays(item->GetId())) action = Action::PlayCampaign;
            visible.add({item, action});
        }
        auto* back = get("manager-back");
        back->SetInnerRML(confirm || (manager == Action::Controllers && controllers.isCapturing()) ? "Cancel" : "Back");
        back->SetClass("hidden", busy());
        if (confirm) back->SetAttribute("data-confirm-cancel", true);
        else back->RemoveAttribute("data-confirm-cancel");
        if (!busy()) visible.add({back, Action::Cancel});
        // The rebuilt rows need their layout before focus can scroll to one.
        document->UpdateDocument();
        if (visible.empty()) setHelp(*get("manager-help"), managerHelp);
        else focus(visible.initialIndex(keep));
    }

    void recovery(std::string message, const std::string& keep = {}) {
        manager = Action::Recovery;
        notice = std::move(message);
        recoveryFocus.clear();
        renderManager(keep);
    }

    void manage(std::string id) {
        if (manager == Action::Recovery) {
            recoveryFocus = id;
            if (id == "reset-graphics") manager = Action::ResetGraphics;
            else if (id == "recovery-diagnostics") manager = Action::Diagnostics;
            else if (id == "retry-setup") manager = Action::Setup;
            else if (id == "recovery-backups") {
                manager = Action::Saves;
                saves.openBackups();
            }
            notice.clear();
            renderManager();
            return;
        }
        if (manager == Action::ResetGraphics) {
            recovery(resetRecoveryGraphics() ? "Graphics defaults saved." : "Could not save graphics defaults.",
                     "reset-graphics");
            return;
        }
        if (manager == Action::ClearCache) {
            auto error = scheduleShaderCacheClear();
            if (error.empty()) {
                returnToSettings();
                toast("Close and reopen the app to clear the shader cache.");
            } else {
                cache.error = error;
                renderManager();
            }
            return;
        }
        if (manager == Action::Folders) {
            const auto folder = id == "open-game" ? DesktopFolder::GameFiles : id == "open-mods" ? DesktopFolder::Mods :
                                id == "open-saves" ? DesktopFolder::Saves : DesktopFolder::Profile;
            notice = openDesktopFolder(folder, root);
            if (notice.empty()) notice = desktopFolderPath(folder, root);
            renderManager(id);
            return;
        }
        if (manager == Action::Appearance) {
            if (auto message = art.appearance.changePreference(id)) {
                configurePresentation();
                notice = *message;
                renderManager(id);
                return;
            }
            for (auto item : artworkItems) {
                if (id == std::string("reset-") + artworkName(item)) {
                    notice = art.appearance.change(item, {}, window);
                    refreshArt();
                    renderManager(std::string("pick-") + artworkName(item));
                    return;
                }
            }
            return;
        }
        if (manager == Action::Controllers) {
            controllers.action(id);
            renderManager(controllers.isCapturing() ? "" : id);
            return;
        }
        if (manager == Action::Saves) {
            if (saves.action(id)) toast(id == "save-confirm-restore" ? "Backup restored." : "Saves imported.");
        } else if (manager == Action::Diagnostics) diagnostics.action(id);
        else if (id == "install") {
            installing = std::exchange(dropped, {});
            installation = std::async(std::launch::async, installModPackage, installing, false);
        } else if (id == "replace-mod") {
            if (replacing.empty()) return;
            installing = std::exchange(replacing, {});
            replaceId.clear();
            installation = std::async(std::launch::async, installModPackage, installing, true);
        } else if (manager == Action::Campaigns) {
            notice.clear();
            campaigns.action(id);
        } else {
            notice.clear();
            mods.action(id);
        }
        renderManager(id);
    }

    // General precedes the game settings in the tab strip. Keep the indices into
    // the shared game options unchanged for both RmlUi documents.
    const int toolsPage = int(pages.size());
    const int generalPage = toolsPage + 1;
    int page = -1;
    bool stickHeld = false;
#ifdef __APPLE__
    SDL_FPoint mousePosition{};
    bool mouseHeld = false;
#endif
    LayerId layer;
    Action pending = Action::None;
    uint32_t lastQueued = 0;
    uint64_t nextStats = 0;

    Rml::Element* get(const std::string& id) { return document->GetElementById(id); }

    void hint() {
        if (page < 0) return;
        const auto& button = visible.current();
        const char* text = "";
        const char* title = "Settings";
        switch (button.action) {
        case Action::Option: {
            const auto& option = pages[page].options[button.index];
            const char* unavailable = option.unavailable ? option.unavailable() : nullptr;
            title = option.label;
            text = unavailable ? unavailable : option.hint;
            break;
        }
        case Action::ChangeDisc: title = "Game installation"; text = "Choose a new disc image or extracted folder. The change is saved after validation."; break;
        case Action::Recheck: title = "Recheck installation"; text = validationHelp; break;
        case Action::Folders: title = "Open folder"; text = "Find your game files, mods, saves or profile on disk."; break;
        case Action::ClearCache: title = "Shader cache"; text = "Clear cached shaders on the next app startup. You will be asked to confirm."; break;
        case Action::Direct: title = "Direct launch"; text = "Go straight to the game when the installation is valid. Hold Shift while opening the app to show the launcher."; break;
        case Action::Appearance: title = "Appearance"; text = "Adjust motion, launcher audio, background, title logo and app icon."; break;
        case Action::Controllers: title = "Controllers"; text = "Assign devices and configure button mappings."; break;
        case Action::Saves: title = "Saves"; text = "Manage local saves and transfers."; break;
        case Action::Diagnostics: title = "Diagnostics"; text = "Review session logs and crash reports."; break;
        case Action::Save: text = "Save changes from all tabs to settings.ini."; break;
        case Action::Reset: text = "Restore the defaults for this tab. Choose Save to keep them."; break;
        case Action::Cancel: text = "Discard changes from all tabs."; break;
        default: break;
        }
        get("hint-title")->SetInnerRML(art.label(title, 24));
        setHelp(*get("hint"), text);
    }

    void focus(int index) {
        if (visible.empty()) return;
        if (visible.select(index, manager != Action::None)) audio.play(LauncherSound::Move);
        const auto* item = visible.current().element;
        if (std::getenv("FE10_TRACE_LAUNCHER"))
            std::fprintf(stderr, "fe10-launcher: focus %s\n", item->GetId().c_str());
        if (manager != Action::None) {
            auto help = item->GetAttribute<Rml::String>("data-help", managerHelp);
            if (manager == Action::Saves && item->GetId().starts_with("save-backup-"))
                help = saves.backupHint(item->GetId());
            setHelp(*get("manager-help"), help);
        }
        hint();
    }

    void renderValue(int row) {
        const auto id = std::to_string(row);
        get("value" + id)->SetInnerRML(draft.label(page, row));
        get("row" + id)->SetClass("changed", draft.changed(page, row));
    }

    void renderDirect() {
        get("direct-value")->SetInnerRML(direct ? "On" : "Off");
        get("direct")->SetClass("changed", direct != directLaunchEnabled());
    }

    void refreshGeneral() {
        const int rev = disc::revision(root);
        std::string info = root.empty() ? "No verified installation" :
            (rev < 0 ? "Game files" : "RFEE01 · Revision " + std::to_string(rev)) +
            "<br/>" + Rml::StringUtilities::EncodeRml(desktopFolderPath(DesktopFolder::GameFiles, root));
        if (const auto mismatch = disc::revisionNotice(root); !mismatch.empty())
            info += "<br/>" + Rml::StringUtilities::EncodeRml(mismatch);
        get("game-location")->SetInnerRML(info);
        cache = shaderCache();
        get("cache-size")->SetInnerRML("<span>" + cacheLabel(cache) + "</span>");
        renderDirect();
    }

    void returnToSettings() {
        manager = Action::None;
        get("manager")->SetClass("hidden", true);
        const auto origin = std::exchange(settingsFocus, {});
        openTab(origin.page, origin.id);
    }

    void openTab(int index, std::string_view keep = {}) {
        page = index;
        tabs.activate(page);
        const bool tools = page == toolsPage;
        const bool general = page == generalPage;
        get("general")->SetClass("hidden", !general);
        if (general) refreshGeneral();
        get("tools")->SetClass("hidden", !tools);
        get("rows")->SetClass("hidden", tools || general);
        get("reset")->SetClass("hidden", tools || general);
        get("sky")->SetClass("settings", true);
        get("menu")->SetClass("hidden", true);
        get("preferences")->SetClass("hidden", false);
        visible.clear();
        for (auto button : buttons) {
            if (button.action == Action::Option) {
                bool hidden = general || tools || button.index >= (int)pages[page].options.size();
                button.element->SetClass("hidden", hidden);
                if (hidden) continue;
                get("label" + std::to_string(button.index))->SetInnerRML(
                    art.image("pointer") + art.label(pages[page].options[button.index].label, 20));
                renderValue(button.index);
                visible.add(button);
            } else if (general && button.element->GetParentNode() == get("general")) {
                visible.add(button);
            } else if (tools && (button.action == Action::Controllers || button.action == Action::Saves ||
                                 button.action == Action::Diagnostics || button.action == Action::Appearance)) {
                visible.add(button);
            } else if (button.action == Action::Save || (!general && !tools && button.action == Action::Reset) ||
                       button.action == Action::Cancel) {
                visible.add(button);
            }
        }
        focus(visible.initialIndex(keep));
    }

    void adjust(int direction) {
        if (manager == Action::Diagnostics) {
            if (diagnostics.turnPage(direction)) renderManager();
            return;
        }
        if (visible.current().action == Action::Direct) {
            direct = !direct;
            renderDirect();
            audio.play(LauncherSound::Move);
            return;
        }
        if (visible.current().action != Action::Option) return;
        audio.play(LauncherSound::Move);
        int row = visible.current().index;
        draft.step(page, row, direction);
        renderValue(row);
        hint();
    }

    void activate(int direction = 1) {
        const auto action = visible.current().action;
        if (action == Action::Option || action == Action::Direct) adjust(direction);
        else {
            audio.play(action == Action::Cancel ? LauncherSound::Back : LauncherSound::Confirm);
            pending = action;
        }
    }

    void back() {
        audio.play(LauncherSound::Back);
        if (page >= 0 || manager != Action::None) pending = Action::Cancel;
        else focus((int)visible.size() - 1);
    }

    void input(const InputEvent& event) {
        if (launching || pickingArtwork || visible.empty() || pending != Action::None || busy()) return;
        const auto id = event.source.kind == InputSource::Kind::Controller ? gamepad_for_source(event.source.id) : 0;
        const bool capture = manager == Action::Controllers && controllers.isCapturing();
        if (auto key = event.payload.get_if<InputEvent::KeyChanged>()) {
            if (!key->pressed) return;
            shortcutPad = 0;
            shortcutMouse = false;
            if (capture) {
                if (key->scancode == SDL_SCANCODE_ESCAPE && !key->repeat) back();
                return;
            }
            switch (key->scancode) {
            case SDL_SCANCODE_UP: focus(visible.index() - 1); break;
            case SDL_SCANCODE_DOWN: focus(visible.index() + 1); break;
            case SDL_SCANCODE_LEFT: adjust(-1); break;
            case SDL_SCANCODE_RIGHT: adjust(1); break;
            case SDL_SCANCODE_TAB: {
                int step = key->modifiers & SDL_KMOD_SHIFT ? -1 : 1;
                if (page >= 0) openTab(tabs.adjacentPage(step));
                else focus(visible.index() + step);
                break;
            }
            case SDL_SCANCODE_RETURN:
            case SDL_SCANCODE_KP_ENTER:
            case SDL_SCANCODE_SPACE:
                if (!key->repeat) activate();
                break;
            case SDL_SCANCODE_ESCAPE: if (!key->repeat) back(); break;
            default: break;
            }
        } else if (auto button = event.payload.get_if<InputEvent::ButtonChanged>()) {
            if (!button->pressed) return;
            if (id) shortcutPad = id;
            if (capture) {
                if (controllers.captureButton(id, button->button)) renderManager(controllers.focusId());
                return;
            }
            auto* pad = id ? SDL_GetGamepadFromID(id) : nullptr;
            switch (fe10::input::bindingButton(pad, button->button, fe10::input::padByLabel())) {
            case SDL_GAMEPAD_BUTTON_DPAD_UP: focus(visible.index() - 1); break;
            case SDL_GAMEPAD_BUTTON_DPAD_DOWN: focus(visible.index() + 1); break;
            case SDL_GAMEPAD_BUTTON_DPAD_LEFT: adjust(-1); break;
            case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: adjust(1); break;
            case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: if (page >= 0) openTab(tabs.adjacentPage(-1)); break;
            case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: if (page >= 0) openTab(tabs.adjacentPage(1)); break;
            case SDL_GAMEPAD_BUTTON_SOUTH: activate(); break;
            case SDL_GAMEPAD_BUTTON_EAST: back(); break;
            default: break;
            }
        } else if (auto axis = event.payload.get_if<InputEvent::AxisChanged>()) {
            if (id && std::abs(axis->value) > 0.6f) shortcutPad = id;
            if (capture) {
                if (controllers.captureAxis(id, axis->axis, axis->value)) {
                    stickHeld = axis->axis == SDL_GAMEPAD_AXIS_LEFTY;
                    stickPad = id;
                    renderManager(controllers.focusId());
                }
                return;
            }
            if (axis->axis != SDL_GAMEPAD_AXIS_LEFTY) return;
            if (stickPad == id && std::abs(axis->value) < kAxisNeutral) stickHeld = false;
            if ((!stickHeld || stickPad != id) && std::abs(axis->value) > 0.6f) {
                focus(visible.index() + (axis->value > 0 ? 1 : -1));
                stickHeld = true;
                stickPad = id;
            }
        } else {
            if (event.payload.is<InputEvent::Cancelled>()) stickHeld = false;
            if (const auto* pointer = event.payload.get_if<InputEvent::PointerChanged>();
                pointer && pointer->phase == InputEvent::PointerChanged::Phase::Down &&
                event.source.kind == InputSource::Kind::Mouse) {
                shortcutPad = 0;
                shortcutMouse = true;
            }
#ifdef __APPLE__
            // Captured macOS releases can report a different coordinate space.
            // Use the last motion in window coordinates, or the press for a click.
            using Pointer = InputEvent::PointerChanged;
            if (event.payload.is<InputEvent::Cancelled>()) mouseHeld = false;
            if (auto* ptr = event.payload.get_if<Pointer>(); ptr && event.source.kind == InputSource::Kind::Mouse) {
                if (ptr->phase == Pointer::Phase::Cancel) mouseHeld = false;
                if (ptr->phase == Pointer::Phase::Down && ptr->button == SDL_BUTTON_LEFT) {
                    mouseHeld = true;
                    mousePosition = ptr->position;
                }
                if (mouseHeld && ptr->phase == Pointer::Phase::Move) mousePosition = ptr->position;
                if (mouseHeld && ptr->phase == Pointer::Phase::Up && ptr->button == SDL_BUTTON_LEFT) {
                    mouseHeld = false;
                    auto release = *ptr;
                    release.position = mousePosition;
                    aurora::rmlui::process_input({event.source, event.timestampNs, release});
                    return;
                }
            }
#endif
            aurora::rmlui::process_input(event);
        }
    }

    void ProcessEvent(Rml::Event& event) override {
        if (launching || pickingArtwork || pending != Action::None) return;
        auto* current = event.GetCurrentElement();
        if (current == get("manager")) {
            if (manager == Action::None || busy()) return;
            current = event.GetTargetElement();
            if (event.GetId() == Rml::EventId::Dragdrop) {
                auto* handle = static_cast<Rml::Element*>(event.GetParameter<void*>("drag_element", nullptr));
                if (!handle || !handle->IsClassSet("mod-handle")) return;
                while (current && !current->IsClassSet("mod-row")) current = current->GetParentNode();
                if (current) {
                    source = handle->GetId();
                    target = current->GetId();
                    pending = Action::Reorder;
                }
                return;
            }
            current = closestElement(current, get("manager"), [](const Rml::Element& element) {
                return element.GetId() == "manager-back" || element.IsClassSet("manager-button");
            });
            if (!current) return;
        }
        bool click = event.GetId() == Rml::EventId::Click;
        if (const int chosenPage = tabs.pageFor(*current); chosenPage >= 0) {
            if (std::getenv("FE10_TRACE_LAUNCHER"))
                std::fprintf(stderr, "fe10-launcher: %s %s\n", click ? "click" : "hover", current->GetId().c_str());
            if (click && page >= 0) openTab(chosenPage);
            return;
        }
        const int index = visible.indexOf(current);
        if (index < 0) return;
        if (index != visible.index()) focus(index);
        if (click) activate(adjustmentDirection(*current, 1));
    }

public:
    Launcher(Rml::ElementDocument* doc, SDL_Window* hostWindow, const std::string& gameRoot)
        : document(doc), buttons{
        {get("play"), Action::Play}, {get("setup"), Action::Setup}, {get("campaigns"), Action::Campaigns},
        {get("settings"), Action::Settings},
        {get("controllers"), Action::Controllers},
        {get("mods"), Action::Mods}, {get("saves"), Action::Saves},
        {get("diagnostics"), Action::Diagnostics}, {get("appearance"), Action::Appearance}, {get("quit"), Action::Quit},
    }, tabs(*get("tabs")), root(gameRoot), window(hostWindow) {
        art.appearance.load(window);
        configurePresentation();
        refreshArt();
        get("general")->SetInnerRML(
            "<div class='location' id='game-location'></div>"
            + buttonMarkup("change-disc", "option", "<div class='label'><span>Change game image or folder</span></div>")
            + buttonMarkup("recheck", "option", "<div class='label'><span>Recheck installation</span></div>")
            + buttonMarkup("folders", "option", "<div class='label'><span>Open folder</span></div>")
            + buttonMarkup("cache", "option", "<div class='label'><span>Clear shader cache</span></div>"
                                              "<div class='choice' id='cache-size'></div>")
            + buttonMarkup("direct", "option", "<div class='label'><span>Direct launch</span></div><div class='choice'>" +
                adjustmentArrow(-1, "arrow previous") + "<div class='value' id='direct-value'></div>" +
                adjustmentArrow(1, "arrow") + "</div>"));
        buttons.push_back({get("change-disc"), Action::ChangeDisc});
        buttons.push_back({get("recheck"), Action::Recheck});
        buttons.push_back({get("folders"), Action::Folders});
        buttons.push_back({get("cache"), Action::ClearCache});
        buttons.push_back({get("direct"), Action::Direct});
        tabs.add("general-tab", generalPage, "General");
        std::string rows;
        size_t maxRows = 0;
        for (int i = 0; i < (int)pages.size(); ++i) {
            tabs.add("tab" + std::to_string(i), i, pages[i].title);
            maxRows = std::max(maxRows, pages[i].options.size());
        }
        tabs.add("tools-tab", toolsPage, "Tools");
        tabs.mount(*this);
        for (size_t i = 0; i < maxRows; ++i) {
            const auto id = std::to_string(i);
            rows += buttonMarkup("row" + id, "option", "<div class='label' id='label" + id +
                "'></div><div class='choice'>" + adjustmentArrow(-1, "arrow previous") +
                "<div class='value' id='value" + id + "'></div>" + adjustmentArrow(1, "arrow") + "</div>");
        }
        get("rows")->SetInnerRML(rows);
        for (int i = 0; i < (int)maxRows; ++i)
            buttons.push_back({get("row" + std::to_string(i)), Action::Option, i});
        buttons.push_back({get("save"), Action::Save});
        buttons.push_back({get("reset"), Action::Reset});
        buttons.push_back({get("cancel"), Action::Cancel});
        for (auto button : buttons) {
            auto* el = button.element;
            if (el->GetParentNode() == get("actions") || el->GetParentNode() == get("tools"))
                el->SetAttribute("data-label", el->GetInnerRML());
            button.element->AddEventListener(Rml::EventId::Mouseover, this);
            button.element->AddEventListener(Rml::EventId::Click, this);
        }
        for (auto type : {Rml::EventId::Click, Rml::EventId::Mouseover, Rml::EventId::Dragdrop})
            get("manager")->AddEventListener(type, this);
        layer = register_layer({
            .label = "Prelaunch",
            // Prelaunch is the only interactive UI until Play hands off to the game.
            .priority = kImGuiLayerPriority + 1,
            .onEvent = [](const InputEvent& event, void* data) {
                static_cast<Launcher*>(data)->input(event);
                return EventResult::Consume;
            },
            .pointerMode = [](void*) { return PointerMode::Visible; },
            .userdata = this,
        });
        document->Show();
    }

    ~Launcher() override {
        audio.stop();
        unregister_layer(layer);
        for (auto button : buttons) {
            button.element->RemoveEventListener(Rml::EventId::Mouseover, this);
            button.element->RemoveEventListener(Rml::EventId::Click, this);
        }
        for (auto type : {Rml::EventId::Click, Rml::EventId::Mouseover, Rml::EventId::Dragdrop})
            get("manager")->RemoveEventListener(type, this);
        tabs.unmount(*this);
        document->Close();
    }

    void loadArt() {
        if (root == artRoot) return;
        artRoot = root;
        art.load(root);
        refreshArt();
        get("ornament")->SetInnerRML(art.image("crest"));
        get("rule")->SetInnerRML("<div id='star'></div>");
        if (auto vine = art.image("vine"); !vine.empty())
            get("rule")->SetInnerRML("<div class='left-vine'>" + vine + "</div><div id='star'></div>"
                                      "<div class='right-vine'>" + vine + "</div>");
        std::string corners;
        for (auto side : {"tl", "tr", "bl", "br"})
            corners += std::string("<div class='") + side + "'>" + art.image("corner") + "</div>";
        get("frame")->SetInnerRML(corners);
        for (auto button : buttons) {
            auto* el = button.element;
            if (el->GetParentNode() == get("actions") || el->GetParentNode() == get("tools")) {
                el->SetInnerRML(art.image("pointer") + art.label(el->GetAttribute<Rml::String>("data-label", ""), 30));
            }
        }
        tabs.renderLabels([this](const std::string& label) { return art.label(label, 20); });
        get("heading")->SetInnerRML(art.label("Settings", 40));
    }

    void show(bool ready, const std::string& error = "", const std::string& busy = "") {
        progressShown = progressTarget = 0.;
        progressTicks = 0;
        progressText.clear();
        Action returning = page >= 0 ? Action::Settings : manager;
        get("sky")->SetClass("settings", false);
        if (busy.empty()) settingsFocus = {};
        recoveryFocus.clear();
        manager = Action::None;
        get("manager")->SetClass("hidden", true);
        page = -1;
        get("preferences")->SetClass("hidden", true);
        get("menu")->SetClass("hidden", false);
        get("progress")->SetClass("hidden", true);
        auto* status = get("status");
        std::string message;
        if (!error.empty()) message = Rml::StringUtilities::EncodeRml(error);
        else if (ready) message = Rml::StringUtilities::EncodeRml(disc::revisionNotice(root));
        if (!busy.empty()) message = busy;
        status->SetInnerRML(message);
        status->SetClass("error", !error.empty());
        visible.clear();
        int initial = 0;
        for (auto button : buttons) {
            if (button.element->GetParentNode() != get("actions")) continue;
            bool enabled = busy.empty() && (button.action == Action::Quit || button.action == Action::Settings ||
                                            button.action == Action::Mods || button.action == Action::Campaigns ||
                                            button.action == (ready ? Action::Play : Action::Setup));
            button.element->SetClass("hidden", !enabled);
            if (!enabled) continue;
            if (button.action == returning) initial = (int)visible.size();
            visible.add(button);
        }
        focus(initial);
    }

    // Samples arrive a few times per second. Ease the bar toward the latest one
    // every frame so it moves continuously, and never let it run backwards.
    void progress(DiscBytes bytes) {
        const auto now = SDL_GetTicksNS();
        const double elapsed = progressTicks ? double(now - progressTicks) / 1e9 : 0.;
        progressTicks = now;
        if (bytes.total) progressTarget = std::max(progressTarget, std::min(1., double(bytes.done) / double(bytes.total)));
        if (art.appearance.preferences().reduceMotion) progressShown = progressTarget;
        else progressShown += (progressTarget - progressShown) * (1. - std::exp(-std::min(elapsed, .25) / .18));
        if (progressTarget - progressShown < 1e-4) progressShown = progressTarget;

        char text[160];
        if (!bytes.total)
            std::snprintf(text, sizeof(text), "Reading your disc...<br/>This may take a few minutes.");
        else if (bytes.done >= bytes.total)
            std::snprintf(text, sizeof(text), "Checking the extracted files...");
        else
            std::snprintf(text, sizeof(text), "Extracting game files · %d%%<br/>%.1f of %.1f GB",
                          int(progressShown * 100.), progressShown * double(bytes.total) / 1e9, bytes.total / 1e9);
        if (text != progressText) {
            progressText = text;
            get("status")->SetInnerRML(progressText);
        }
        char width[24];
        std::snprintf(width, sizeof(width), "%.2f%%", progressShown * 100.);
        get("progress")->SetClass("hidden", false);
        get("fill")->SetProperty("width", width);
    }

    void drop(const char* path) {
        if (std::getenv("FE10_TRACE_LAUNCHER")) std::fprintf(stderr, "fe10-launcher: file drop\n");
        if (launching || !path || !*path || page >= 0 || visible.empty() || busy() || !dropped.empty() ||
            !replacing.empty() ||
            (manager != Action::None && manager != Action::Mods && manager != Action::Campaigns) || pending != Action::None) return;
        dropped = path;
        notice.clear();
        mods.back(); // A pending removal gives way to the dropped package.
        campaigns.back();
        if (manager != Action::Campaigns) manager = Action::Mods;
        renderManager();
    }

    bool pollJobs() {
        if (installation.valid() && installation.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
            auto result = installation.get();
            const auto package = std::exchange(installing, {});
            if (result.campaign) manager = Action::Campaigns;
            else if (result.error.empty() || !result.existing.empty()) manager = Action::Mods;
            const std::string kind = result.campaign ? "Campaign" : "Mod";
            if (!result.existing.empty()) {
                // Ask before touching the installed mod.
                replacing = package;
                replaceId = std::move(result.existing);
                notice.clear();
            } else if (result.error.empty()) {
                notice = kind + (result.replaced ? " replaced." : " installed.");
                toast(notice);
            } else {
                notice = std::move(result.error);
            }
            mods.refresh();
            campaigns.refresh();
            renderManager();
        }
        if (manager == Action::Saves) {
            saves.poll();
            if (saves.dirty()) renderManager();
        }
        return busy();
    }

    void fitBackground() {
        const auto imageSize = art.backgroundSize();
        if (!imageSize.x || !imageSize.y) return;
        const auto size = document->GetContext()->GetDimensions();
        if (size == sceneSize) return;
        sceneSize = size;
        auto* layer = get("scene")->QuerySelector(".landscape");
        if (!layer) return;
        bool wide = size.x * imageSize.y > size.y * imageSize.x;
        layer->SetProperty("width", wide ? "100%" : "auto");
        layer->SetProperty("height", wide ? "auto" : "100%");
    }

    void finishArtwork(const std::string& path, const std::string& error) {
        pickingArtwork = false;
        if (path.empty() && error.empty()) return; // Cancellation never means restore.
        notice = error.empty() ? art.appearance.change(picked, path, window) : error;
        refreshArt();
        renderManager(std::string("pick-") + artworkName(picked));
    }

    void updateControllers() {
        const auto now = SDL_GetTicks();
        if (now >= nextControllers) {
            nextControllers = now + 150;
            const auto focused = manager == Action::Controllers && !visible.empty()
                ? visible.current().element->GetId() : "";
            if (controllers.refresh() && manager == Action::Controllers)
                renderManager(focused == "manager-back" ? controllers.focusId() : focused);
            auto status = controllers.status();
            if (status != portStatus) {
                portStatus = std::move(status);
                get("port-one")->SetInnerRML(Rml::StringUtilities::EncodeRml(portStatus));
            }
        }
        auto hints = manager == Action::Controllers && controllers.isCapturing()
            ? "Esc Cancel" : Controllers::shortcuts(shortcutPad, page >= 0, shortcutMouse);
        if (hints != shortcuts) {
            shortcuts = std::move(hints);
            get("shortcuts")->SetInnerRML(Rml::StringUtilities::EncodeRml(shortcuts));
        }
    }

    void updatePresentation() {
        audio.update();
        if (toastUntil && SDL_GetTicks() >= toastUntil) {
            get("toast")->SetClass("hidden", true);
            toastUntil = 0;
        }
    }

    void resume() {
        launching = false;
        configurePresentation();
        get("sky")->SetClass("launching", false);
        audio.start();
    }

    bool beginTransition() {
        launching = true;
        if (art.appearance.preferences().reduceMotion) return false;
        get("sky")->SetClass("launching", true);
        return true;
    }

    void startSession() {
        audio.stop();
        diagnostics.startSession();
    }

    void showSessionFailure() {
        diagnostics.showFailure();
        recovery(diagnostics.notice());
    }

    const std::string& campaign() const { return campaigns.path(); }

    // Back from a campaign: to the list it was started from. Session recovery is for the normal game.
    void showCampaigns(int result) {
        manager = Action::Campaigns;
        campaigns.refresh();
        notice = result == fe10_return_to_launcher ? "" :
                 result == disc::campaignRefused ? campaigns.name() + " could not start." :
                 campaigns.name() + " closed unexpectedly (code " + std::to_string(result) +
                 "). The report is in its save folder.";
        renderManager();
    }

    void finishDiscChange(const std::string& error) {
        if (settingsFocus.page < 0) {
            show(!root.empty(), error);
            return;
        }
        returnToSettings();
        if (!error.empty()) setHelp(*get("hint"), error, true);
    }

    void rechecked(const std::string& error) {
        refreshGeneral();
        setHelp(*get("hint"), !error.empty() ? error :
            root.empty() ? "No installation found. Choose an image or extracted folder." : "Installation verified.",
            root.empty());
    }

    void resetInput() {
        stickHeld = false;
        nextControllers = 0;
#ifdef __APPLE__
        mouseHeld = false;
#endif
    }

    void pipelines() {
        const auto now = SDL_GetTicks();
        if (now < nextStats) return;
        nextStats = now + 150;
        // Match Aurora's atomic updates in lib/gfx/pipeline_cache.cpp.
        const auto& queued = aurora_get_stats()->queuedPipelines;
        const auto count = __atomic_load_n(&queued, __ATOMIC_RELAXED);
        if (count == lastQueued) return;
        lastQueued = count;
        auto* badge = get("pipelines");
        badge->SetClass("hidden", count == 0);
        if (count) badge->SetInnerRML("Compiling " + std::to_string(count) + (count == 1 ? " pipeline" : " pipelines"));
    }

    Action takeAction(bool ready) {
        auto action = std::exchange(pending, Action::None);
        switch (action) {
        case Action::PickArt:
            for (auto item : artworkItems) {
                if (visible.current().element->GetId() == std::string("pick-") + artworkName(item)) {
                    picked = item;
                    pickingArtwork = true;
                    return action;
                }
            }
            break;
        case Action::ChangeDisc:
        case Action::Folders:
        case Action::ClearCache:
        case Action::Appearance:
        case Action::Setup:
        case Action::Mods:
        case Action::Campaigns:
        case Action::Saves:
        case Action::Controllers:
        case Action::Diagnostics:
            if (page >= 0) {
                settingsFocus = {page, visible.focusedId()};
                page = -1;
                get("preferences")->SetClass("hidden", true);
            }
            manager = action == Action::ChangeDisc ? Action::Setup : action;
            notice.clear();
            if (manager == Action::Mods) mods.refresh();
            else if (manager == Action::Campaigns) campaigns.refresh();
            else if (manager == Action::Saves) saves.refresh();
            else if (manager == Action::Controllers) controllers.open();
            else if (manager == Action::Diagnostics) diagnostics.open();
            renderManager();
            break;
        case Action::PlayCampaign:
            campaigns.choose(visible.current().element->GetId());
            return action;
        case Action::Manage:
            manage(visible.current().element->GetId());
            break;
        case Action::Reorder:
            mods.reorder(source, target);
            renderManager();
            break;
        case Action::Settings:
            draft.load();
            direct = directLaunchEnabled();
            openTab(generalPage);
            break;
        case Action::Reset:
            draft.reset(page);
            for (int i = 0; i < (int)pages[page].options.size(); ++i) renderValue(i);
            focus(0);
            break;
        case Action::Save: {
            const bool directChanged = direct != directLaunchEnabled();
            if (directChanged) fe10_setting_set(directLaunchKey, direct ? "on" : "off");
            if (!draft.save(directChanged)) {
                setHelp(*get("hint"), "Could not save settings.ini. Check folder permissions and try again.", true);
                break;
            }
            toast("Settings saved.");
            show(ready);
            break;
        }
        case Action::Cancel:
            if (manager == Action::Saves && saves.back()) {
                renderManager();
                break;
            }
            if (manager == Action::Controllers && controllers.back()) {
                renderManager(controllers.focusId());
                break;
            }
            if (manager == Action::Diagnostics && diagnostics.back()) {
                renderManager();
                break;
            }
            if (!replacing.empty()) {
                replacing.clear();
                replaceId.clear();
                mods.refresh();
                campaigns.refresh();
                renderManager();
                break;
            }
            if ((manager == Action::Mods && dropped.empty() && mods.back()) ||
                (manager == Action::Campaigns && dropped.empty() && campaigns.back())) {
                renderManager();
                break;
            }
            if (!dropped.empty()) {
                dropped.clear();
                mods.refresh();
                renderManager();
            } else if (!recoveryFocus.empty()) {
                const auto keep = recoveryFocus;
                recovery("Choose how to continue.", keep);
            } else if (settingsFocus.page >= 0) {
                returnToSettings();
            } else show(ready);
            break;
        default: return action;
        }
        return Action::None;
    }
};

// SDL may deliver the result on a different thread. Keep pumping even on
// close until the callback or the extraction worker has released its data.
struct Selection {
    std::string source, root, error;
    std::atomic<bool> done{false};

    static void SDLCALL chosen(void* data, const char* const* paths, int) {
        auto& selection = *static_cast<Selection*>(data);
        if (!paths) selection.error = SDL_GetError();
        else if (*paths) selection.source = *paths;
        selection.done = true;
    }
};

bool frame(Launcher& home, const LauncherRuntime& runtime) {
    home.updatePresentation();
    home.pollJobs();
    home.pipelines();
    for (auto* event = runtime.pollEvents(); event && event->type != AURORA_NONE; ++event)
        if (event->type == AURORA_EXIT) return false;
        else if (event->type == AURORA_SDL_EVENT && event->sdl.type == SDL_EVENT_DROP_FILE)
            home.drop(event->sdl.drop.data);
    home.fitBackground();
    home.updateControllers();
    runtime.present();
    return true;
}

void presentLauncher() {
    const auto size = aurora_get_window_size();
    aurora::rmlui::set_ui_scale(std::min(size.native_fb_width / 1100.f, size.native_fb_height / 680.f));
    if (aurora_begin_frame()) aurora_end_frame();
    SDL_Delay(12);
}

bool choose(Launcher& home, const LauncherRuntime& runtime, bool folder, const std::string& exeDir, std::string& root) {
    Selection selection;
    home.show(false, "", "Waiting for your selection...");
    static constexpr SDL_DialogFileFilter filters[] = {
        {"Wii disc images", "wbfs;iso;rvz;wia;ciso;gcz"}, {"All files", "*"}
    };
    if (folder)
        SDL_ShowOpenFolderDialog(Selection::chosen, &selection, runtime.window, nullptr, false);
    else
        SDL_ShowOpenFileDialog(Selection::chosen, &selection, runtime.window, filters, 2, nullptr, false);

    bool closing = false;
    while (!selection.done) {
        if (!frame(home, runtime)) closing = true;
    }
    if (closing) return false;
    if (!selection.source.empty()) {
        home.show(false, "", folder ? "Checking game files..." : "Checking and extracting your disc...<br/>This may take a few minutes.");
        selection.done = false;
        std::atomic<std::uint64_t> done{0}, total{0};
        std::thread worker([&] {
            DiscProgress progress(disc::partialPath());
            selection.error = disc::prepare(selection.source, folder, exeDir, selection.root, [&] {
                const auto bytes = progress.sample();
                done = bytes.done;
                total = bytes.total;
            });
            selection.done = true;
        });
        while (!selection.done) {
            if (!folder) {
                // The worker stores done before total: a total read first never outruns its bytes.
                const auto bytes = total.load();
                home.progress({done.load(), bytes});
            }
            if (!frame(home, runtime) && !closing) {
                closing = true;
                disc::cancelPrepare(); // Stop dtk now. The partial extraction is removed.
            }
        }
        worker.join();
        if (!closing && selection.error.empty()) selection.error = disc::save(selection.root, selection.source);
        if (!closing && selection.error.empty()) {
            root = selection.root;
            home.loadArt();
        } else if (!selection.root.empty()) {
            disc::discardPrepared(selection.root, folder);
        }
    }
    home.finishDiscChange(selection.error);
    return !closing;
}
} // namespace

Rml::ElementDocument* loadLauncherDocument(Rml::Context& context) {
    return loadFonts() ? context.LoadDocumentFromMemory(homeDocument) : nullptr;
}

std::string runLauncher(Rml::ElementDocument& document, const LauncherRuntime& runtime,
                        const std::string& exeDir, const std::string& executable, bool bypassDirectLaunch) {
    SDL_SetEventEnabled(SDL_EVENT_DROP_FILE, true);
    SDL_SetWindowTitle(runtime.window, "Radiant Dawn");
    std::string root;
    Launcher home(&document, runtime.window, root);
    auto error = runtime.installedDisc(root);
    home.loadArt();
    home.show(!root.empty(), error);
    bool direct = !bypassDirectLaunch && !executable.empty() && !root.empty() && error.empty() && directLaunchEnabled();
    if (!direct) home.resume();
    while (direct || frame(home, runtime)) {
        // Only the first session can bypass home, even if a failed child leaves direct launch enabled.
        const bool automatic = std::exchange(direct, false);
        auto action = automatic ? Action::Play : home.takeAction(!root.empty());
        if (action == Action::Recheck) {
            error = runtime.installedDisc(root);
            home.loadArt();
            home.rechecked(error);
        }
        if (action == Action::Quit) break;
        if (action == Action::PickArt) {
            static constexpr SDL_DialogFileFilter png{"PNG image", "png"};
            Selection selection;
            SDL_ShowOpenFileDialog(Selection::chosen, &selection, runtime.window, &png, 1, nullptr, false);
            bool closing = false;
            while (!selection.done)
                if (!frame(home, runtime)) closing = true;
            if (closing) break;
            home.finishArtwork(selection.source, selection.error);
        }
        const bool campaign = action == Action::PlayCampaign;
        if ((action == Action::Play || action == Action::PlayWithoutMods || campaign) && !root.empty()) {
            if (executable.empty()) return root + "/files"; // standalone preview
            // The launcher keeps its document, GPU and event loop. Each game
            // owns a fresh Wii scheduler and process-global game state.
            if (!automatic && home.beginTransition()) {
                const auto end = SDL_GetTicks() + 180;
                while (SDL_GetTicks() < end) {
                    if (!frame(home, runtime)) return {};
                }
            }
            home.startSession();
            SDL_HideWindow(runtime.window);
            std::vector<SDL_Event> controllerChanges;
            bool quitRequested = false;
            const auto poll = [&] {
                // Aurora blocks in SDL_WaitEvent when hidden. Poll without waiting so
                // the child can exit even when the launcher receives no window input.
                SDL_Event event;
                while (SDL_PollEvent(&event)) {
                    if (event.type == SDL_EVENT_GAMEPAD_ADDED || event.type == SDL_EVENT_GAMEPAD_REMOVED ||
                        event.type == SDL_EVENT_GAMEPAD_REMAPPED)
                        controllerChanges.push_back(event);
                    else if (event.type == SDL_EVENT_QUIT)
                        quitRequested = true; // Honoured once the game has closed and saved.
                }
            };
            const int result = campaign
                ? disc::runCampaign(executable, home.campaign(), root + "/files", poll)
                : disc::runSession(executable, root + "/files", poll, action == Action::PlayWithoutMods);
            if (result == 0 || quitRequested) break;
            home.resetInput();
            fe10_settings_load();
            home.resume();
            error = runtime.installedDisc(root);
            std::fprintf(stderr, "fe10: back at launcher (game exit %d)\n", result);
            home.loadArt();
            home.show(!root.empty(), error);
            if (campaign) home.showCampaigns(result);
            else if (result != fe10_return_to_launcher) home.showSessionFailure();
            SDL_ShowWindow(runtime.window);
            SDL_RaiseWindow(runtime.window);
            // Replay device changes through Aurora after restoring the launcher.
            for (auto& event : controllerChanges) SDL_PushEvent(&event);
        }
        if (action == Action::Image || action == Action::Folder) {
            if (!choose(home, runtime, action == Action::Folder, exeDir, root)) break;
        }
    }
    while (home.pollJobs()) {
        SDL_PumpEvents();
        SDL_Delay(12);
    }
    return {};
}

std::string prelaunch(const std::string& exeDir, const std::string& executable, bool bypassDirectLaunch) {
    auto* context = aurora::rmlui::get_context();
    auto* document = context ? loadLauncherDocument(*context) : nullptr;
    if (!document) {
        std::fprintf(stderr, "fe10: could not initialize the launcher document or fonts\n");
        // A double-clicked app has no terminal to show this.
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Radiant Dawn",
                                 "The launcher could not load its interface or a system font.\n"
                                 "Check that the system fonts are installed, then open the app again.",
                                 aurora_get_window());
        aurora_shutdown();
        std::exit(1);
    }
    const LauncherRuntime runtime{
        .window = aurora_get_window(),
        .installedDisc = disc::installed,
        .pollEvents = aurora_update,
        .present = presentLauncher,
    };
    return runLauncher(*document, runtime, exeDir, executable, bypassDirectLaunch);
}
} // namespace fe10::ui
