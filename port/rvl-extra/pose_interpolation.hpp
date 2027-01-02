#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace fe10::pose {
struct Matrix {
    float m[3][4];
};
static_assert(sizeof(Matrix) == 48);

inline Matrix compose(const Matrix& a, const Matrix& b) {
    Matrix c{};
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j)
            for (int k = 0; k < 3; ++k) c.m[i][j] += a.m[i][k] * b.m[k][j];
        c.m[i][3] += a.m[i][3];
    }
    return c;
}

inline bool inverse(const Matrix& a, Matrix& inv) {
    const auto& m = a.m;
    for (int i = 0; i < 3; ++i) {
        int u = (i+1)%3, v = (i+2)%3;
        for (int j = 0; j < 3; ++j) {
            int s = (j+1)%3, t = (j+2)%3;
            inv.m[i][j] = m[s][u]*m[t][v] - m[s][v]*m[t][u];
        }
    }
    float det = 0;
    for (int j = 0; j < 3; ++j) det += inv.m[0][j]*m[j][0];
    if (!std::isfinite(det) || std::abs(det) < 1e-9f) return false;
    for (auto& row : inv.m) {
        row[3] = 0;
        for (int j = 0; j < 3; ++j) {
            row[j] /= det;
            row[3] -= row[j]*m[j][3];
        }
        if (!std::isfinite(row[3])) return false;
    }
    return true;
}

// Phase is measured in quarters from the previous tick, including fractional quarters.
// A replay corrects the current draw, so its displacement runs backwards.
inline float previousWeight(float phase) { return 1.f - .25f*phase; }

inline bool rotation(const float (&rel)[3][3], float phase, Matrix& r) {
    if (!(phase > 0 && phase < 4)) return false;
    const float trace = rel[0][0]+rel[1][1]+rel[2][2];
    if (!(trace > -.999f && trace <= 3.001f)) return false;
    float s = std::sqrt(1+trace);
    float w = std::sqrt(.5f+.25f*s);
    float x = (rel[2][1]-rel[1][2])/(4*s*w);
    float y = (rel[0][2]-rel[2][0])/(4*s*w);
    float z = (rel[1][0]-rel[0][1])/(4*s*w);
    if (!(std::abs(w*w+x*x+y*y+z*z-1) < .001f)) return false;
    if (phase == 1 || phase == 3) {
        // Square root of the half rotation. Phase 1 needs three quarters
        // of the correction from the current orientation back to the old one.
        const float q = std::sqrt(.5f*(1+w));
        const float scale = phase == 1 ? q + w/(2*q) : 1/(2*q);
        x *= scale;
        y *= scale;
        z *= scale;
        w = phase == 1 ? q*(2*w-1) : q;
    } else if (phase != 2) {
        // (w,x,y,z) is already the half rotation. Raise it to twice the
        // required weight, using the small-angle limit at the identity.
        const float n = std::sqrt(x*x + y*y + z*z);
        const float power = 2 * previousWeight(phase);
        const float angle = power * std::atan2(n, w);
        const float factor = n > 1e-6f ? std::sin(angle) / n : power;
        x *= factor;
        y *= factor;
        z *= factor;
        w = std::cos(angle);
    }
    r = Matrix{{{1-2*(y*y+z*z), 2*(x*y-z*w), 2*(x*z+y*w), 0},
              {2*(x*y+z*w), 1-2*(x*x+z*z), 2*(y*z-x*w), 0},
              {2*(x*z-y*w), 2*(y*z+x*w), 1-2*(x*x+y*y), 0}}};
    return true;
}

// Preserve nonuniform scale. Snap degenerate axes and ambiguous half turns.
inline Matrix interpolate(const Matrix& a, const Matrix& b, float phase) {
    const float weight = previousWeight(phase);
    float rel[3][3]{}, ratio[3];
    for (int k = 0; k < 3; ++k) {
        float aa = 0, bb = 0;
        for (int i = 0; i < 3; ++i) {
            aa += a.m[i][k]*a.m[i][k];
            bb += b.m[i][k]*b.m[i][k];
        }
        if (!(aa > 1e-12f && bb > 1e-12f)) return b;
        ratio[k] = 1 + weight*(std::sqrt(aa/bb)-1);
        const float norm = 1/std::sqrt(aa*bb);
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) rel[i][j] += a.m[i][k]*b.m[j][k]*norm;
    }
    Matrix r;
    if (!rotation(rel, phase, r)) return b;
    Matrix out = compose(r, b);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) out.m[i][j] *= ratio[j];
        out.m[i][3] = weight*a.m[i][3] + (1-weight)*b.m[i][3];
    }
    return out;
}

// GNode after relocation (fn_8000DA60.c). Read the parent as an offset
// in the same 32-bit arena. Never dereference a stored game address.
struct Joint {
    int parent;
    uint32_t flags;
    Matrix bind;
};
inline bool hierarchy(const uint8_t* nodes, int count, std::vector<Joint>& joints) {
    constexpr uint32_t stride = 0xf4;
    joints.resize(count);
    for (int i = 0; i < count; ++i) {
        const auto* node = nodes + i*stride;
        uint32_t p, index;
        std::memcpy(&p, node, 4);
        std::memcpy(&index, node + 0xec, 4);
        if ((index >> 20) != unsigned(i)) return false;
        auto& joint = joints[i];
        joint.parent = -1;
        if (p) {
            uint32_t offset = p - uint32_t(reinterpret_cast<uintptr_t>(nodes));
            if (offset % stride || offset/stride >= unsigned(count)) return false;
            joint.parent = int(offset/stride);
        }
        std::memcpy(&joint.flags, node + 12, 4);
        std::memcpy(&joint.bind, node + 16, sizeof(Matrix));
    }
    return true;
}

// Interpolate in parent space so a turning elbow carries the wrist along
// an arc. Use the game's inverse binds only after rebuilding the hierarchy.
inline bool palette(const std::vector<Joint>& joints, const Matrix* before, const Matrix* now,
                    std::vector<Matrix>& skin, std::vector<Matrix>& world, float phase) {
    world.resize(joints.size());
    std::vector<uint8_t> state(joints.size());
    auto build = [&](auto& self, int i) -> bool {
        if (state[i]) return state[i] == 2;
        state[i] = 1;
        const auto& bone = joints[i];
        const int parent = bone.parent;
        if (bone.flags & 0x10000000) {
            world[i] = now[i]; // skipped by gAnimNodeWorldMatricesBuild
        } else {
            if (parent < 0) world[i] = interpolate(before[i], now[i], phase);
            else {
                if (!self(self, parent)) return false;
                Matrix a, b;
                if (inverse(before[parent], a) && inverse(now[parent], b))
                    world[i] = compose(world[parent], interpolate(compose(a, before[i]), compose(b, now[i]), phase));
                else world[i] = now[i];
            }
            skin[i] = bone.flags & 2 ? compose(world[i], bone.bind) : world[i];
            for (auto& row : skin[i].m)
                for (float v : row) if (!std::isfinite(v)) return false;
        }
        state[i] = 2;
        return true;
    };
    for (size_t i = 0; i < joints.size(); ++i)
        if (!build(build, int(i))) return false;
    return true;
}
} // namespace fe10::pose
