#pragma once

#include "appearance.hpp"

#include <SDL3/SDL_audio.h>

namespace fe10::ui {

enum class LauncherSound { Move, Confirm, Back };

// Navigation sounds on a private playback device. The game session owns its own audio.
class LauncherAudio {
public:
    LauncherAudio() = default;
    ~LauncherAudio();
    LauncherAudio(const LauncherAudio&) = delete;
    LauncherAudio& operator=(const LauncherAudio&) = delete;

    void start();
    void stop();
    void configure(LauncherPreferences preferences);
    void play(LauncherSound sound);

private:
    LauncherPreferences settings;
    SDL_AudioDeviceID device = 0;
    SDL_AudioStream* navigation = nullptr;
    bool initialized = false;
};

} // namespace fe10::ui
