#pragma once

#include <aurora/event.h>
#include <SDL3/SDL_video.h>

#include <functional>
#include <string>

namespace Rml {
class Context;
class ElementDocument;
}

namespace fe10::ui {

// The launcher owns the document's UI and the game session. The caller supplies
// the desktop event loop and the lookup for the currently installed disc.
struct LauncherRuntime {
    SDL_Window* window;
    std::function<std::string(std::string& root)> installedDisc;
    std::function<const AuroraEvent*()> pollEvents;
    void (*present)();
};

Rml::ElementDocument* loadLauncherDocument(Rml::Context& context);
std::string runLauncher(Rml::ElementDocument& document, const LauncherRuntime& runtime,
                        const std::string& exeDir, const std::string& executable, bool bypassDirectLaunch = false);

} // namespace fe10::ui
