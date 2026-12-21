#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

namespace fe10 {

// One batch of Aurora's pipeline queue, read from its two counters (AuroraStats). A batch starts
// when something is queued; its full bar stays for a moment after the queue empties. The bar
// eases forward and never runs backwards, although the total can grow while compiling.
class ShaderProgress {
public:
    static constexpr uint64_t kHoldMs = 300;

    void update(uint32_t queued, uint32_t created, uint64_t nowMs, bool reduceMotion) {
        const double elapsed = double(nowMs - lastMs) / 1000.;
        lastMs = nowMs;
        if (queued) {
            if (!active || finished) {
                active = true;
                finished = false;
                base = created;
                shown = 0.;
            }
            compiled = created - base;
            batch = compiled + queued;
            const double target = double(compiled) / batch;
            if (target > shown)
                shown += (target - shown) * (reduceMotion ? 1. : 1. - std::exp(-std::min(elapsed, .25) / .18));
        } else if (active && !finished) {
            finished = true;
            finishedMs = nowMs;
            compiled = batch = std::max(batch, created - base);
            shown = 1.;
        } else if (active && nowMs - finishedMs >= kHoldMs) {
            active = false;
        }
    }

    bool visible() const { return active; }
    double fraction() const { return shown; }
    std::string label() const {
        return "Preparing shaders \xC2\xB7 " + std::to_string(compiled) + " of " + std::to_string(batch);
    }

private:
    uint64_t lastMs = 0, finishedMs = 0;
    uint32_t base = 0, compiled = 0, batch = 0;
    double shown = 0.;
    bool active = false, finished = false;
};

} // namespace fe10
