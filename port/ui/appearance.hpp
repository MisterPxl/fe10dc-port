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
    int volume = 100; // Music and navigation sounds, 0–100; 0 is silent.
};

inline constexpr char reduceMotionSetting[] = "launcher.reduce_motion";

// The Appearance volume row and its slider.
inline constexpr char volumeId[] = "launcher-volume";
inline constexpr char volumeSliderId[] = "launcher-volume-slider";
inline std::string volumeLabel(int volume) {
    return volume ? std::to_string(volume) + "%" : "Off";
}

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
    // Empty on success, else the message to show.
    std::string setVolume(int volume);
    SDL_Surface* get(Artwork item) const { return assets[size_t(item)].get(); }
    std::string preview(Artwork item, int width, int height) const;
    std::string rows() const;
};

} // namespace fe10::ui
