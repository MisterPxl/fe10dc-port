#pragma once

#include "appearance.hpp"
#include <aurora/rmlui.hpp>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace fe10::ui {

// The pictures the launcher's theme names as fe10ui://NAME: its own artwork, which is there before a
// disc is, and the player's custom PNGs. Owns the pixels for the whole document lifetime.
class LauncherArt {
    using Surface = std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)>;
    std::unordered_map<std::string, Surface> pictures; // Decoded when first asked for.
    const SDL_Surface* picture(std::string_view name);

public:
    Appearance appearance;
    LauncherArt();
    ~LauncherArt();
    // The scene behind the menus: the player's background or the launcher's map.
    std::string background() const;
    Rml::Vector2i backgroundSize();
};

} // namespace fe10::ui
