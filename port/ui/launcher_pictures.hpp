#pragma once

#include <cstddef>
#include <span>
#include <string_view>

namespace fe10::ui {

// A PNG of assets/launcher/ui, built into the program (port/CMakeLists.txt writes the table).
struct LauncherPicture {
    std::string_view name; // The file name without .png; the theme asks for fe10ui://NAME.
    std::span<const unsigned char> png;
};

std::span<const LauncherPicture> launcherPictures();

} // namespace fe10::ui
