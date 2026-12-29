// Pure logic of fe10.rng (fe_rng.cpp, luau_fe_rng.cpp, tests/fe_rng_tests.cpp): the mod stream
// (SplitMix64), seeds, unbiased ranges, the results of the game's five draw functions, and the
// rewind blob of the mod streams. No game globals, no services.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace fe10::fe::rng {
// ---- mod stream: SplitMix64 (Steele, Lea, Flood 2014; public-domain reference by S. Vigna) ----
inline uint64_t next(uint64_t& state) {
    uint64_t z = (state += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}

// A string seed: FNV-1a 64 of its bytes.
inline uint64_t fnv1a(const void* data, size_t size) {
    const auto* p = static_cast<const uint8_t*>(data);
    uint64_t h = 0xCBF29CE484222325ull;
    for (size_t i = 0; i < size; ++i) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

constexpr double kMaxSeed = 9007199254740992.0; // 2^53: number seeds are whole numbers below

// A number seed: a whole number 0 <= v < 2^53; false otherwise (NaN, fraction, out of range).
inline bool number_seed(double v, uint64_t& out) {
    if (!(v >= 0.0) || !(v < kMaxSeed) || v != static_cast<double>(static_cast<uint64_t>(v))) return false;
    out = static_cast<uint64_t>(v);
    return true;
}

// [0, 1) with 53 random bits.
inline double unit(uint64_t z) { return static_cast<double>(z >> 11) * (1.0 / 9007199254740992.0); }

// Whole numbers m..n (m <= n, n - m < 2^53, both exact in a double): unbiased by rejection of
// the lowest (2^64 mod span) outputs. `draw` returns the next 64-bit output.
template <class Draw> int64_t range(int64_t m, int64_t n, Draw draw) {
    const uint64_t span = static_cast<uint64_t>(n - m) + 1;
    const uint64_t threshold = (0 - span) % span;
    for (;;) {
        const uint64_t z = draw();
        if (z >= threshold) return m + static_cast<int64_t>(z % span);
    }
}

// The bounds random(m, n) accepts: whole numbers in -2^53..2^53, m <= n, n - m < 2^53.
inline bool range_ok(double m, double n) {
    auto whole = [](double v) { return v >= -kMaxSeed && v <= kMaxSeed && v == static_cast<double>(static_cast<int64_t>(v)); };
    return whole(m) && whole(n) && m <= n && (n - m) < kMaxSeed;
}

// ---- the game's draw functions (rD fn_80089AA8.cpp), from the drawn 16-bit word(s) ----
enum Kind { Percent = 1, Below = 2, Between = 3, Chance = 4, Chance2 = 5 };
inline const char* kind_name(int kind) {
    switch (kind) {
    case Percent: return "percent"; // randomPercentRoll()
    case Below: return "below";     // scriptGetRnd(n)
    case Between: return "between"; // randomRangeBelow(lo, hi)
    case Chance: return "chance";   // randPercentCheck(rate)
    case Chance2: return "chance2"; // randTwoRollCheck(rate)
    default: return nullptr;
    }
}
// Number of words the function draws.
inline int words(int kind) { return kind == Chance2 ? 2 : 1; }
// The game's own expressions, in int arithmetic as the game computes them.
inline int percent(uint16_t raw) { return static_cast<int>(raw) * 100 / 0x10000; }
inline int below(uint16_t raw, int n) { return static_cast<int>(raw) * n / 0x10000; }
inline int between(uint16_t raw, int lo, int hi) { return lo + static_cast<int>(raw) * (hi - lo) / 0x10000; }
// The roll compared with the rate (chance: one percent; chance2: the mean of two, rounded down).
inline int roll(int kind, uint16_t raw, uint16_t raw2) {
    return kind == Chance2 ? (percent(raw) + percent(raw2)) >> 1 : percent(raw);
}
// The function's return value (1/0 for the chances). raw2 is the second word of chance2.
inline int result(int kind, int x, int y, uint16_t raw, uint16_t raw2) {
    switch (kind) {
    case Percent: return percent(raw);
    case Below: return below(raw, x);
    case Between: return between(raw, x, y);
    case Chance:
    case Chance2: return roll(kind, raw, raw2) < x ? 1 : 0;
    default: return 0;
    }
}
// One step of the game's generator (rnd() in rD fn_80089AA8.cpp) on {a, b, c}; returns the word.
inline uint16_t game_step(uint16_t s[3]) {
    uint16_t t = static_cast<uint16_t>((s[1] << 11) + (s[0] >> 5));
    s[2] = static_cast<uint16_t>(s[2] << 1);
    if (s[1] & 0x8000) s[2]++;
    t ^= s[2];
    s[2] = s[1];
    s[1] = s[0];
    s[0] = t;
    return t;
}

// ---- rewind blob: per attached mod (its index in the attach order) the stream or none ----
struct Saved {
    uint32_t index;
    bool has;
    uint64_t state;
};
inline void put_le(std::vector<uint8_t>& out, uint64_t v, int bytes) {
    for (int i = 0; i < bytes; ++i) out.push_back(static_cast<uint8_t>(v >> (8 * i)));
}
inline std::vector<uint8_t> encode(const std::vector<Saved>& in) {
    std::vector<uint8_t> out;
    for (const Saved& s : in) {
        put_le(out, s.index, 4);
        out.push_back(s.has ? 1 : 0);
        if (s.has) put_le(out, s.state, 8);
    }
    return out;
}
// false (out cleared) on a malformed blob.
inline bool decode(const uint8_t* p, size_t size, std::vector<Saved>& out) {
    out.clear();
    size_t i = 0;
    auto get = [&](int bytes, uint64_t& v) {
        if (size - i < static_cast<size_t>(bytes)) return false;
        v = 0;
        for (int k = 0; k < bytes; ++k) v |= static_cast<uint64_t>(p[i + k]) << (8 * k);
        i += bytes;
        return true;
    };
    while (i < size) {
        uint64_t index = 0, has = 0, state = 0;
        if (!get(4, index) || !get(1, has) || has > 1 || (has && !get(8, state))) {
            out.clear();
            return false;
        }
        out.push_back({static_cast<uint32_t>(index), has == 1, state});
    }
    return true;
}
// The 8-byte form of a stream in the mod's save data (name "fe10.rng").
inline void state_bytes(uint64_t state, uint8_t out[8]) {
    for (int i = 0; i < 8; ++i) out[i] = static_cast<uint8_t>(state >> (8 * i));
}
inline uint64_t state_of(const uint8_t in[8]) {
    uint64_t v = 0;
    for (int i = 0; i < 8; ++i) v |= static_cast<uint64_t>(in[i]) << (8 * i);
    return v;
}
} // namespace fe10::fe::rng
