#pragma once

#include <SDL3/SDL_video.h>
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

namespace fe10::ui {

// File names are fixed. Paths returned by the native picker are only read.
enum class Artwork { Background, Logo, Icon };
inline constexpr std::array artworkItems{Artwork::Background, Artwork::Logo, Artwork::Icon};
const char* artworkName(Artwork item);
void applyGameIcon(SDL_Window* window);

struct LauncherPreferences {
    bool reduceMotion = false;
    int volume = 0; // Music is opt-in.
    bool muted = false;
};

inline constexpr char reduceMotionSetting[] = "launcher.reduce_motion";

class Appearance {
    using Surface = std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)>;
    std::array<Surface, 3> assets{Surface(nullptr, SDL_DestroySurface), Surface(nullptr, SDL_DestroySurface),
                                  Surface(nullptr, SDL_DestroySurface)};
    std::array<bool, 3> invalid{};

public:
    void load(SDL_Window* window);
    std::string change(Artwork item, const std::string& path, SDL_Window* window);
    LauncherPreferences preferences() const;
    std::optional<std::string> changePreference(std::string_view action);
    SDL_Surface* get(Artwork item) const { return assets[size_t(item)].get(); }
    std::string preview(Artwork item, int width, int height) const;
    std::string rows() const;
};

} // namespace fe10::ui
