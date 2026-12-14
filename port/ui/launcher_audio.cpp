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
constexpr size_t chunk = sampleRate / 20;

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

// An original eight-bar cue synthesized once from the score below. Both ends
// fade to zero so refilling across the loop boundary is sample-continuous.
const std::vector<float>& musicLoop() {
    static const auto samples = [] {
        constexpr std::array<std::array<int, 4>, 8> score{{
            {{48, 55, 60, 67}}, {{45, 52, 60, 64}}, {{41, 53, 57, 65}}, {{43, 55, 62, 69}},
            {{48, 55, 64, 72}}, {{45, 52, 59, 67}}, {{41, 53, 60, 64}}, {{43, 50, 59, 62}},
        }};
        constexpr size_t barLength = 2 * sampleRate;
        std::vector<float> result(barLength * score.size());
        for (size_t bar = 0; bar < score.size(); ++bar) {
            auto segment = std::span(result).subspan(bar * barLength, barLength);
            addNote(segment, score[bar][0], .16f, .32f, .52f);
            for (size_t note = 1; note < score[bar].size(); ++note) {
                const size_t start = (note - 1) * sampleRate / 3;
                addNote(segment.subspan(start), score[bar][note], .09f, .16f, .85f);
            }
        }
        return result;
    }();
    return samples;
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
        music = SDL_CreateAudioStream(&format, nullptr);
        navigation = SDL_CreateAudioStream(&format, nullptr);
        if (music && navigation && SDL_BindAudioStream(device, music) && SDL_BindAudioStream(device, navigation)) {
            configure(settings);
            update();
            return;
        }
    }
    stop();
}

void LauncherAudio::stop() {
    if (music) SDL_DestroyAudioStream(music);
    if (navigation) SDL_DestroyAudioStream(navigation);
    if (device) SDL_CloseAudioDevice(device);
    if (initialized) SDL_QuitSubSystem(SDL_INIT_AUDIO);
    music = nullptr;
    navigation = nullptr;
    device = 0;
    initialized = false;
    musicOffset = 0;
}

void LauncherAudio::configure(LauncherPreferences preferences) {
    settings = preferences;
    if (!device) return;
    SDL_SetAudioStreamGain(music, settings.muted ? 0.f : float(settings.volume) / 100.f);
    SDL_SetAudioStreamGain(navigation, settings.muted ? 0.f : .32f);
    if (settings.muted) SDL_ClearAudioStream(navigation);
    if (settings.muted || !settings.volume) SDL_ClearAudioStream(music);
}

void LauncherAudio::update() {
    if (!music || settings.muted || !settings.volume) return;
    const auto& samples = musicLoop();
    // Keep at least 50 ms buffered without tying music time to rendered frames.
    const int queued = SDL_GetAudioStreamQueued(music);
    if (queued >= 0 && queued < int(chunk * sizeof(float))) {
        const size_t count = std::min(chunk, samples.size() - musicOffset);
        if (SDL_PutAudioStreamData(music, samples.data() + musicOffset, int(count * sizeof(float))))
            musicOffset = (musicOffset + count) % samples.size();
    }
}

void LauncherAudio::play(LauncherSound sound) {
    if (!navigation || settings.muted) return;
    const auto& samples = cue(sound);
    // Replace a pending cue when the user moves again quickly.
    SDL_ClearAudioStream(navigation);
    SDL_PutAudioStreamData(navigation, samples.data(), int(samples.size() * sizeof(float)));
}

} // namespace fe10::ui
