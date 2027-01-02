#pragma once

#include <array>
#include <cstdint>

namespace fe10::interpolation {
// The VI clock advances by 1001/60000 seconds. The grid is tied to the
// tick number, so a dropped frame or a missing draw never shifts it.
struct Schedule {
    static constexpr unsigned capacity = 4;
    unsigned count{};
    std::array<float, capacity> quarters{};
    std::uint64_t periodNs{};
    bool endpoint = true;
};

inline Schedule schedule(unsigned hz, std::uint64_t frame) {
    Schedule result;
    if (hz < 90 || hz > 240) return result;
    // Keep exact 2x/3x/4x modes locked to the VI. At other rates put a
    // sample on every display deadline in the half-open interval (t-1,t].
    constexpr unsigned grid = 60000;
    const unsigned span = hz * (hz % 60 == 0 ? 1000 : 1001);
    result.periodNs = (1001000000000ULL + span / 2) / span;
    const unsigned carry = unsigned(((frame ? frame - 1 : 0) % grid) * span % grid);
    unsigned offset = grid - carry;
    for (; offset < span; offset += grid)
        result.quarters[result.count++] = 4.f * float(offset) / float(span);
    // Always execute the original commands. Only present their image if the
    // grid reaches the endpoint, or if no safe intermediate can be drawn.
    result.endpoint = offset == span;
    return result;
}
} // namespace fe10::interpolation
