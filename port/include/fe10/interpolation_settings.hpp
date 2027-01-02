#pragma once

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <iterator>
#include <optional>
#include <string_view>

namespace fe10::interpolation {
inline constexpr char modeKey[] = "graphics.interpolation";
inline constexpr char rateKey[] = "graphics.interpolation_fps";
inline constexpr char modeLabel[] = "Frame interpolation";
inline constexpr char rateLabel[] = "Custom frame rate";
inline constexpr char modeHelp[] = "Auto follows your display up to 240 FPS. Below 90 Hz the game runs at its original rate.";
inline constexpr char rateHelp[] = "Choose 90 to 240 FPS. Your display limits the actual frame rate.";
inline constexpr char overrideHelp[] = "FE10_INTERPOLATE overrides this setting. Unset it to use the saved value.";
inline constexpr int minHz = 90, maxHz = 240, defaultHz = 120;

inline const char* help(const char* hint) {
    return std::getenv("FE10_INTERPOLATE") ? overrideHelp : hint;
}

struct Mode { const char* value; const char* label; };
inline constexpr Mode modes[] = {
    {"auto", "Auto"}, {"off", "Off"}, {"90", "90"}, {"120", "120"},
    {"144", "144"}, {"165", "165"}, {"240", "240"}, {"custom", "Custom"},
};

inline int modeIndex(std::string_view value) {
    for (int i = 0; i < int(std::size(modes)); ++i)
        if (value == modes[i].value) return i;
    return 0;
}

inline int parseHz(std::string_view text) {
    if (text.empty()) return 0;
    int hz = 0;
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, hz);
    return result.ec == std::errc{} && result.ptr == end && hz >= minHz && hz <= maxHz ? hz : 0;
}

inline int customHz(std::string_view text) {
    const int hz = parseHz(text);
    return hz ? hz : defaultHz;
}

// An absent display means an offscreen run. Allow explicit rates for captures
// there, but do not change the default cadence of unattended checks.
inline unsigned targetHz(std::string_view mode, int custom, std::optional<float> display) {
    if (mode == "off") return 0;
    const bool automatic = mode == "auto";
    const int requested = automatic ? maxHz : mode == "custom" ? custom : parseHz(mode);
    if (requested < minHz || requested > maxHz) return 0;
    if (!display) return automatic ? 0 : requested;
    if (!std::isfinite(*display) || *display < minHz - .5f) return 0;
    return std::min(requested, int(std::lround(std::min(*display, float(maxHz)))));
}
} // namespace fe10::interpolation
