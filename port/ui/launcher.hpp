#pragma once

#include "campaigns.hpp"
#include "controllers.hpp"
#include "desktop.hpp"
#include "diagnostics.hpp"
#include "disc_progress.hpp"
#include "fe10/shader_progress.hpp"
#include "launcher_art.hpp"
#include "launcher_audio.hpp"
#include "mod_installer.hpp"
#include "mod_manager.hpp"
#include "rml_controls.hpp"
#include "save_manager.hpp"
#include "settings_draft.hpp"

#include <aurora/input.hpp>
#include <RmlUi/Core.h>
#include <SDL3/SDL.h>

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace fe10::ui {

inline constexpr const char* validationHelp =
    "Checks that this is the US release of the game, in a revision this app supports, and that "
    "its game program is intact. Other game files are not checked one by one.";

// The launcher document: Home, the Settings tabs and the screens opened from either.
// prelaunch.cpp runs its frames and carries out the actions that need the disc or a game
// session. The members are defined by area:
//   launcher.cpp          lifetime, Home, artwork and per-frame updates
//   launcher_settings.cpp the Settings tabs
//   launcher_screens.cpp  Mods, Campaigns, Saves, Controllers and the other screens
//   launcher_input.cpp    keyboard, gamepad, pointer and document events
//
// The input layer and listeners live exactly as long as the visible document.
// Keyboard and mouse share a focus list for the current screen.
class Launcher final : public Rml::EventListener {
public:
    enum class Action {
        None, Play, Setup, Appearance, PickArt, Image, Folder, Settings, Controllers, Mods, Saves, Diagnostics,
        Manage, ModZip, ModFolder, Reorder, Quit, Option, Save, Reset, Cancel, ChangeDisc, Recheck, Folders, ClearCache,
        Direct, PlayWithoutMods, Discard, CancelImport, Campaigns, PlayCampaign,
    };

    Launcher(Rml::ElementDocument* doc, SDL_Window* hostWindow, const std::string& gameRoot);
    ~Launcher() override;

    // Home. `ready` offers Play instead of Set up game; `busy` is markup and leaves no action.
    void show(bool ready, const std::string& error = "", const std::string& busy = "");
    // Handles the pending action, or returns it when the caller has to.
    Action takeAction(bool ready);

    // Every frame.
    bool pollJobs(); // True while a job runs.
    void fitBackground();
    void pipelines();
    void updateControllers();
    void updatePresentation();

    // Disc, artwork and file drops.
    void progress(DiscBytes bytes);
    void completeProgress();
    void finishDiscChange(const std::string& error, bool cancelled = false);
    // A Cancel button under the extraction bar, for as long as the extraction can be stopped.
    void offerCancel();
    bool cancelRequested(); // True once, when the button was used.
    void endCancel();
    void rechecked(const std::string& error);
    void finishArtwork(const std::string& path, const std::string& error);
    void finishModPick(const std::string& path, const std::string& error);
    void drop(const char* path);

    // Around a game session.
    bool beginTransition();
    void startSession();
    void showSessionFailure();
    const std::string& campaign() const { return campaigns.path(); } // The package PlayCampaign is about.
    void showCampaigns(int result); // Back to the list a campaign was started from.
    void resetInput();
    void resume();

private:
    enum class Screen {
        None, Setup, Folders, ClearCache, Appearance, Mods, Saves, Controllers, Diagnostics, Recovery, ResetGraphics,
        DiscardSettings, Campaigns,
    };
    struct Button {
        Rml::Element* element;
        Action action;
        int index = 0;
    };
    struct SettingsFocus {
        int page = -1;
        std::string id;
    };
    // What a screen shows. `notice` is text, `content` is markup.
    struct ScreenView {
        const char* title = "";
        const char* help = "";
        std::string notice, content;
        bool confirm = false; // A question: Back becomes Cancel and takes the focus.
        bool cancels = false; // Back becomes Cancel.
        const char* dismiss = nullptr; // Back's label instead of Cancel or Back.
        bool split = false; // The list and details of the Mods screen.
        bool open = false;  // Drawn on the map, without the sheet: the Mods and Saves screens.
        std::string tools;  // Buttons for the band under the title.
    };

    Rml::Element* get(const std::string& id) const { return document->GetElementById(id); }
    bool busy() const { return saves.busy() || installer.busy(); }
    void focus(int index, bool reveal = true);
    void toast(const std::string& text);
    void configurePresentation();
    void refreshArt();
    void showFacts();
    std::string confirmLabel(const Rml::Element& item) const; // What Confirm does on it.
    // A question keeps its way out beside it; elsewhere Back is part of the bottom line.
    bool backInLine() const { return screen != Screen::None && !asking; }
    std::string playerOne() const { return portStatus.empty() ? "Keyboard and mouse" : portStatus; }
    std::string installationLabel() const; // The disc and its revision.
    void renderProgress();

    // launcher_settings.cpp
    void buildSettings();
    void loadSettings();
    void saveSettings(bool ready);
    bool settingsChanged() const;
    void resetTab();
    void openTab(int index, std::string_view keep = {});
    void returnToSettings();
    void refreshGeneral();
    void renderValue(int row);
    void refreshChoice(int row);
    void renderDirect();
    void pick(int choice); // A click on one of a row's values.
    void hint();

    // launcher_screens.cpp
    static Screen screenFor(Action action);
    void openScreen(Screen next);
    void renderScreen(const std::string& keep = {});
    void collectButtons();
    void showMod(Rml::Element& row);
    void adjustMod(int direction);
    void focusMod(); // The row whose details are shown.
    int neighbour(int direction) const; // The index Up or Down goes to.
    bool within(Rml::Element& element, const char* id) const;
    void showColumn(); // Which binding column the focused row highlights.
    ScreenView view();
    ScreenView setupView();
    ScreenView foldersView() const;
    ScreenView clearCacheView() const;
    ScreenView modsView();
    ScreenView campaignsView();
    ScreenView recoveryView() const;
    Action buttonAction(const std::string& id) const;
    void manage(const std::string& id);
    void manageFolders(const std::string& id);
    void manageCache();
    void manageAppearance(const std::string& id);
    void manageRecovery(const std::string& id);
    void recovery(std::string message, const std::string& keep = {});
    bool pickArtwork();
    void offerMod(const std::string& path);
    bool stepBack();
    static constexpr const char* cloudId = "cloud-saves";
    std::string cloudRow() const;
    void toggleCloud();

    // launcher_input.cpp
    void adjust(int direction);
    void activate(int direction = 1);
    void back();
    void slide(Rml::Element& slider, int value);
    bool onSlider() const;
    void setLauncherVolume(int volume);
    void input(const aurora::input::InputEvent& event);
    void key(const aurora::input::InputEvent::KeyChanged& key);
    void button(const aurora::input::InputEvent::ButtonChanged& button, SDL_JoystickID id);
    void axis(const aurora::input::InputEvent::AxisChanged& axis, SDL_JoystickID id);
    void pointer(const aurora::input::InputEvent& event);
    bool captureMouse(const aurora::input::InputEvent& event);
    void hover(float x, float y);
    bool capturing() const { return screen == Screen::Controllers && controllers.isCapturing(); }
    void ProcessEvent(Rml::Event& event) override;

    Rml::ElementDocument* document;
    std::vector<Button> buttons;
    FocusList<Button> visible;
    TabStrip tabs;
    const std::string& root;
    SDL_Window* window;
    Action pending = Action::None;
    bool launching = false;

    LauncherArt art;
    LauncherAudio audio;
    Artwork picked = Artwork::Background;
    bool picking = false; // A file dialog is open.
    Rml::Vector2i sceneSize{};
    ExtractionBar extraction;
    std::string progressText, portStatus, shortcuts, backMarkup;
    uint64_t toastUntil = 0, nextControllers = 0;
    ShaderProgress shaders;
    std::string shaderText, shaderWidth;
    bool cancellable = false;

    // General precedes the game settings in the tab strip. Keep the indices into
    // the shared game options unchanged for both RmlUi documents.
    const int controlsPage = pageIndex("Controls"); // Also holds the row that opens the bindings.
    const int generalPage = int(pages.size());
    int page = -1; // The open Settings tab.
    SettingsDraft draft;
    bool direct = false;
    SliderSync sliders;
    ShaderCache cache;

    Screen screen = Screen::None;
    SettingsFocus settingsFocus; // Where the screen was opened from.
    std::string recoveryFocus, screenHelp, notice;
    std::string source, target; // Dragged mod rows.
    int step = 1;               // The direction a mod's value was last changed in.
    bool installOpen = false;   // The Mods screen offers a ZIP or a folder.
    bool asking = false;        // The screen is a question or can be cancelled.
    ModManager mods;
    fe10::ui::Campaigns campaigns;
    ModInstaller installer;
    SaveManager saves;
    Controllers controllers;
    Diagnostics diagnostics;

    aurora::input::LayerId layer;
    SDL_Scancode capturedKey = SDL_SCANCODE_UNKNOWN; // Its repeats must not move the focus.
    SDL_JoystickID shortcutPad = 0, stickPad = 0;
    bool shortcutMouse = false, stickHeld = false;
    std::optional<SDL_FPoint> hoverPosition; // Where the pointer last was.
#ifdef __APPLE__
    SDL_FPoint mousePosition{};
    bool mouseHeld = false;
#endif
};

} // namespace fe10::ui
