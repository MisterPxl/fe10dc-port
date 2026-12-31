// Exercise the packaged launcher's real setup path without linking game data.
#include "fe10/prelaunch.hpp"
#include "desktop.hpp"
#include <aurora/aurora.h>
#include <SDL3/SDL.h>
#include <cstdio>
#include <cstdlib>

int main(int argc, char** argv) {
    const char* user = std::getenv("FE10_USER_DIR");
#ifdef __APPLE__
    // Finder launches do not inherit a terminal's test directory.
    if (!user || !*user) {
        char* path = SDL_GetPrefPath(nullptr, "FE10 Launcher Preview");
        if (path && setenv("FE10_USER_DIR", path, 1) == 0) user = std::getenv("FE10_USER_DIR");
        SDL_free(path);
    }
#endif
    if (!user || !*user || !SDL_CreateDirectory(user)) {
        std::fprintf(stderr, "Set FE10_USER_DIR to a writable test directory.\n");
        return 1;
    }
    if (!std::getenv("FE10_NAND_DIR"))
        SDL_setenv_unsafe("FE10_NAND_DIR", (std::string(user) + "/nand").c_str(), 1);
    user = std::getenv("FE10_USER_DIR");
    AuroraConfig config{};
    config.appName = "FE10 Launcher Preview";
    if (auto error = fe10::ui::consumeShaderCacheClear(); !error.empty())
        std::fprintf(stderr, "fe10: %s\n", error.c_str());
    const auto cache = fe10::ui::desktopShaderCachePath();
    if (!SDL_CreateDirectory(cache.c_str())) {
        std::fprintf(stderr, "Could not create the preview shader cache. %s\n", SDL_GetError());
        return 1;
    }
    config.cachePath = cache.c_str();
    config.vsync = true;
    config.windowWidth = 1280;
    config.windowHeight = 720;
    config.logCallback = [](AuroraLogLevel level, const char* module, const char* message, unsigned len) {
        if (level >= LOG_WARNING) std::fprintf(stderr, "%s: %.*s\n", module, (int)len, message);
    };
    aurora_initialize(argc, argv, &config);
    const char* base = SDL_GetBasePath();
    auto files = fe10::ui::prelaunch(base ? base : ".");
    if (!files.empty()) std::printf("Selected %s\n", files.c_str());
    aurora_shutdown();
    return 0;
}
