#pragma once

#include "pose_interpolation.hpp"
#include <cmath>
#include <cstdint>

namespace fe10::map_view {
struct Sample {
    float view[3][4];
    float projection[7];
};

// Only the first draw of each frame advances the history. All material layers
// of one instance share the same displacement. A gap or a new owner snaps.
struct Motion {
    int frame = -2;
    const void* actor = nullptr;
    const void* mesh = nullptr;
    uint32_t owner = 0;
    pose::Matrix previous{}, root{};
    float offset[3]{};
    bool moving = false, continuous = false, turning = false;

    bool sample(int tick, const void* instance, const void* model, uint32_t person,
                const float (&matrix)[3][4]) {
        const bool same = instance == actor && model == mesh && owner == person;
        if (same && tick == frame) return moving;
        previous = root;
        std::memcpy(root.m, matrix, sizeof(root.m));
        float distance2 = 0, axes2 = 0;
        for (int i = 0; i < 3; ++i) {
            const float delta = previous.m[i][3] - matrix[i][3];
            offset[i] = delta * .5f;
            distance2 += delta * delta;
            for (int j = 0; j < 3; ++j) {
                const float d = previous.m[i][j] - matrix[i][j];
                axes2 += d*d;
            }
        }
        // World units are tiles. Skip pointer warps and teleports.
        continuous = same && frame == tick - 1 && distance2 <= 1.21f && std::isfinite(axes2);
        moving = continuous && distance2 > 1e-10f;
        turning = continuous && axes2 > 1e-10f;
        actor = instance;
        mesh = model;
        owner = person;
        frame = tick;
        return moving;
    }

    pose::Matrix correction(float phase, bool rotate = true) const {
        using namespace pose;
        const float k = 2 * previousWeight(phase);
        const Matrix translation{{{1,0,0,k*offset[0]}, {0,1,0,k*offset[1]}, {0,0,1,k*offset[2]}}};
        if (!rotate || !turning) return translation;
        Matrix inv;
        if (!inverse(root, inv)) return translation;
        // A 180-degree in-place flip or an instantaneous model resize is
        // discrete. Keep translation even when rotation cannot be sampled.
        const auto relative = compose(previous, inv);
        float trace = 0;
        for (int j = 0; j < 3; ++j) {
            float length2 = 0;
            for (const auto& row : relative.m) length2 += row[j]*row[j];
            if (!(length2 >= .25f && length2 <= 4.f)) return translation;
            trace += relative.m[j][j] / std::sqrt(length2);
        }
        if (!(trace >= .999f)) return translation;
        const auto sample = interpolate(previous, root, phase);
        return std::memcmp(&sample, &root, sizeof(root)) ? compose(sample, inv) : translation;
    }
};

// Return V_phase * inverse(V_now) for the renderer. Interpolate camera centres
// in world space, not the translation column of two differently rotated views.
inline bool cameraDelta(const Sample& previous, const Sample& current, float (&out)[3][4],
                        float phase, bool movingActor = false) {
    const auto& a = previous.view;
    const auto& b = current.view;
    if (previous.projection[0] != 0 || current.projection[0] != 0) return false;
    for (int i = 1; i < 7; ++i) {
        const float delta = previous.projection[i] - current.projection[i];
        if (!std::isfinite(delta) || std::fabs(delta) > 0.0001f) return false;
    }
    float rel[3][3]{};
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < 3; ++k) rel[i][j] += a[i][k] * b[j][k];
        }
    }
    const float trace = rel[0][0] + rel[1][1] + rel[2][2];
    if (!(trace > 2.93f && trace < 3.001f)) return false; // cut or non-rigid view
    pose::Matrix correction;
    if (!pose::rotation(rel, phase, correction)) return false;
    // Express the camera centre displacement in current eye space. Apply
    // cut thresholds to the full change, independent of the requested phase.
    float displacement[3]{}, distance2 = 0, rotation2 = 0;
    for (int i = 0; i < 3; ++i) {
        displacement[i] = -b[i][3];
        for (int j = 0; j < 3; ++j) {
            displacement[i] += rel[j][i] * a[j][3];
            const float d = rel[i][j] - float(i == j);
            rotation2 += d*d;
        }
        distance2 += displacement[i]*displacement[i];
    }
    for (int i = 0; i < 3; ++i) {
        out[i][3] = 0;
        for (int j = 0; j < 3; ++j) {
            out[i][j] = correction.m[i][j];
            out[i][3] += pose::previousWeight(phase) * out[i][j] * displacement[j];
        }
    }
    return distance2 < 4.f && (movingActor || distance2 > 1e-10f || rotation2 > 1e-11f);
}
} // namespace fe10::map_view
