#include "launcher_audio.hpp"

#include <SDL3/SDL_init.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <span>
#include <vector>

namespace fe10::ui {
namespace {
constexpr int sampleRate = 24000;
constexpr SDL_AudioSpec format{SDL_AUDIO_F32, 1, sampleRate};

void addNote(std::span<float> samples, int midi, float gain, float attack, float tail) {
    const float frequency = 440.f * std::exp2((midi - 69) / 12.f);
    const float step = 2.f * std::numbers::pi_v<float> * frequency / sampleRate;
    const float duration = float(samples.size()) / sampleRate;
    for (size_t i = 0; i < samples.size(); ++i) {
        const float time = float(i) / sampleRate;
        const float envelope = std::min({1.f, time / attack, (duration - time) / tail});
        const float angle = float(i) * step;
        samples[i] += gain * envelope * (std::sin(angle) + .16f * std::sin(2.f * angle));
    }
}

const std::vector<float>& cue(LauncherSound sound) {
    static const auto cues = [] {
        std::array<std::vector<float>, 3> samples;
        samples[0].resize(sampleRate * 38 / 1000);
        addNote(samples[0], 76, .27f, .006f, .028f);
        samples[1].resize(sampleRate * 110 / 1000);
        addNote(samples[1], 72, .24f, .006f, .085f);
        addNote(std::span(samples[1]).subspan(sampleRate / 35), 79, .19f, .008f, .062f);
        samples[2].resize(sampleRate * 96 / 1000);
        addNote(samples[2], 69, .23f, .006f, .074f);
        addNote(std::span(samples[2]).subspan(sampleRate / 40), 64, .19f, .008f, .060f);
        return samples;
    }();
    return cues[size_t(sound)];
}
} // namespace

LauncherAudio::~LauncherAudio() { stop(); }

void LauncherAudio::start() {
    if (device || !SDL_InitSubSystem(SDL_INIT_AUDIO)) return;
    initialized = true;
    device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (device) {
        navigation = SDL_CreateAudioStream(&format, nullptr);
        if (navigation && SDL_BindAudioStream(device, navigation)) {
            configure(settings);
            return;
        }
    }
    stop();
}

void LauncherAudio::stop() {
    if (navigation) SDL_DestroyAudioStream(navigation);
    if (device) SDL_CloseAudioDevice(device);
    if (initialized) SDL_QuitSubSystem(SDL_INIT_AUDIO);
    navigation = nullptr;
    device = 0;
    initialized = false;
}

void LauncherAudio::configure(LauncherPreferences preferences) {
    settings = preferences;
    if (!device) return;
    SDL_SetAudioStreamGain(navigation, .32f * float(settings.volume) / 100.f);
    if (!settings.volume) SDL_ClearAudioStream(navigation);
}

void LauncherAudio::play(LauncherSound sound) {
    if (!navigation || !settings.volume) return;
    const auto& samples = cue(sound);
    // Replace a pending cue when the user moves again quickly.
    SDL_ClearAudioStream(navigation);
    SDL_PutAudioStreamData(navigation, samples.data(), int(samples.size() * sizeof(float)));
}

} // namespace fe10::ui
