#pragma once

#include <cstdint>
#include <string>

namespace fe10::ui {

enum class DesktopFolder { GameFiles, Mods, Saves, Profile };

// Disc roots are in the host filesystem encoding. Display paths are UTF-8.
std::string desktopFolderPath(DesktopFolder folder, const std::string& root);
std::string openDesktopFolder(DesktopFolder folder, const std::string& root);

struct ShaderCache {
    std::uintmax_t bytes = 0;
    bool clearPending = false;
    std::string error;
};

std::string desktopShaderCachePath();
ShaderCache shaderCache();
std::string shaderCacheLabel(const ShaderCache& cache);
std::string scheduleShaderCacheClear();
// Call before opening Aurora's databases, after the previous app has quit.
std::string consumeShaderCacheClear();

inline constexpr char directLaunchKey[] = "launcher.direct_launch";
bool directLaunchEnabled();
bool startupShiftHeld();
// macOS: the launcher leaves the Dock while the game, a second process of the same app, has its own icon there.
void showInDock(bool shown);

} // namespace fe10::ui
