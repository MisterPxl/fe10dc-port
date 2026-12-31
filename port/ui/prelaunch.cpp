#include "fe10/prelaunch.hpp"

#include "fe10/input_bindings.hpp"
#include "fe10/mods.h"
#include "desktop.hpp"
#include "launcher.hpp"
#include "launcher_runtime.hpp"
#include "prelaunch_rml.hpp"
#include "rml_fonts.hpp"

#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/gfx.h>
#include <aurora/rmlui.hpp>
#include <RmlUi/Core.h>
#include <SDL3/SDL.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <thread>
#include <utility>
#include <vector>

// The launcher's frame loop, disc import and game sessions. launcher.hpp has its document.
namespace fe10::ui {
namespace {
using Action = Launcher::Action;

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

// Keeps the launcher alive behind a native dialog. False when the window was closed meanwhile.
bool waitFor(const Selection& selection, Launcher& home, const LauncherRuntime& runtime) {
    bool open = true;
    while (!selection.done)
        if (!frame(home, runtime)) open = false;
    return open;
}

// Leaves the full bar on screen for a moment before Home replaces it. False when the window was closed.
bool holdCompletedBar(Launcher& home, const LauncherRuntime& runtime) {
    home.completeProgress();
    const std::uint64_t end = SDL_GetTicks() + 300;
    while (SDL_GetTicks() < end)
        if (!frame(home, runtime)) return false;
    return true;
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

    if (!waitFor(selection, home, runtime)) return false;
    bool closing = false, cancelled = false;
    if (!selection.source.empty()) {
        home.show(false, "", folder ? "Checking game files..." : "Checking and extracting your disc...<br/>This may take a few minutes.");
        if (!folder) home.offerCancel(); // A folder is only checked, not extracted.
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
            if (!folder && !cancelled) {
                // The worker stores done before total: a total read first never outruns its bytes.
                const auto bytes = total.load();
                home.progress({done.load(), bytes});
            }
            if (!frame(home, runtime)) closing = true;
            cancelled = cancelled || home.cancelRequested();
            // Stops dtk; the partial extraction is removed. Repeated, as prepare() clears it on entry.
            if (closing || cancelled) disc::cancelPrepare();
        }
        worker.join();
        cancelled = cancelled || home.cancelRequested();
        home.endCancel();
        if (cancelled) selection.error.clear(); // Asked for, so not reported as a failure.
        const bool keep = !closing && !cancelled;
        if (keep && selection.error.empty()) selection.error = disc::save(selection.root, selection.source);
        if (keep && selection.error.empty()) {
            root = selection.root;
            if (!folder) closing = !holdCompletedBar(home, runtime);
            home.loadArt();
        } else if (!selection.root.empty()) {
            disc::discardPrepared(selection.root, folder);
        }
    }
    home.finishDiscChange(selection.error, cancelled);
    return !closing;
}
bool chooseArtwork(Launcher& home, const LauncherRuntime& runtime) {
    static constexpr SDL_DialogFileFilter png{"PNG image", "png"};
    Selection selection;
    SDL_ShowOpenFileDialog(Selection::chosen, &selection, runtime.window, &png, 1, nullptr, false);
    if (!waitFor(selection, home, runtime)) return false;
    home.finishArtwork(selection.source, selection.error);
    return true;
}

bool chooseMod(Launcher& home, const LauncherRuntime& runtime, bool folder) {
    static constexpr SDL_DialogFileFilter zip{"Mod package", "zip"};
    Selection selection;
    if (folder)
        SDL_ShowOpenFolderDialog(Selection::chosen, &selection, runtime.window, nullptr, false);
    else
        SDL_ShowOpenFileDialog(Selection::chosen, &selection, runtime.window, &zip, 1, nullptr, false);
    if (!waitFor(selection, home, runtime)) return false;
    home.finishModPick(selection.source, selection.error);
    return true;
}

// The launcher keeps its document, GPU and event loop. Each game owns a fresh Wii
// scheduler and process-global game state. False when the app should quit.
bool playSession(Launcher& home, const LauncherRuntime& runtime, const std::string& executable, std::string& root,
                 bool transition, Action action) {
    if (transition && home.beginTransition()) {
        const auto end = SDL_GetTicks() + 180;
        while (SDL_GetTicks() < end)
            if (!frame(home, runtime)) return false;
    }
    home.startSession();
    SDL_HideWindow(runtime.window);
    // The session test has no real window. A process that enters the Dock and exits at once leaves a dead icon there.
    const char* driver = SDL_GetCurrentVideoDriver();
    const bool dock = driver && SDL_strcmp(driver, "dummy") != 0;
    if (dock) showInDock(false);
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
    const bool campaign = action == Action::PlayCampaign;
    const int result = campaign ? disc::runCampaign(executable, home.campaign(), root + "/files", poll)
                                : disc::runSession(executable, root + "/files", poll, action == Action::PlayWithoutMods);
    if (result == 0 || quitRequested) return false;
    home.resetInput();
    fe10_settings_load();
    home.resume();
    const auto error = runtime.installedDisc(root);
    std::fprintf(stderr, "fe10: back at launcher (game exit %d)\n", result);
    home.loadArt();
    home.show(!root.empty(), error);
    if (campaign) home.showCampaigns(result);
    else if (result != fe10_return_to_launcher) home.showSessionFailure();
    if (dock) showInDock(true);
    SDL_ShowWindow(runtime.window);
    SDL_RaiseWindow(runtime.window);
    // Replay device changes through Aurora after restoring the launcher.
    for (auto& event : controllerChanges) SDL_PushEvent(&event);
    return true;
}
} // namespace

Rml::ElementDocument* loadLauncherDocument(Rml::Context& context) {
    return loadFonts() ? context.LoadDocumentFromMemory(homeDocument) : nullptr;
}

std::string runLauncher(Rml::ElementDocument& document, const LauncherRuntime& runtime,
                        const std::string& exeDir, const std::string& executable, bool bypassDirectLaunch) {
    SDL_SetEventEnabled(SDL_EVENT_DROP_FILE, true);
    SDL_SetWindowTitle(runtime.window, "Radiant Dawn");
    // The controller screen edits the same lines as the game: bring an older settings.ini up to date first.
    input::migrateKeyLayout();
    input::loadKeyNames();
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
        if (action == Action::Quit) break;
        if (action == Action::Recheck) {
            error = runtime.installedDisc(root);
            home.loadArt();
            home.rechecked(error);
        } else if (action == Action::PickArt) {
            if (!chooseArtwork(home, runtime)) break;
        } else if (action == Action::ModZip || action == Action::ModFolder) {
            if (!chooseMod(home, runtime, action == Action::ModFolder)) break;
        } else if (action == Action::Image || action == Action::Folder) {
            if (!choose(home, runtime, action == Action::Folder, exeDir, root)) break;
        } else if ((action == Action::Play || action == Action::PlayWithoutMods || action == Action::PlayCampaign) &&
                   !root.empty()) {
            if (executable.empty()) return root + "/files"; // standalone preview
            if (!playSession(home, runtime, executable, root, !automatic, action)) break;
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
