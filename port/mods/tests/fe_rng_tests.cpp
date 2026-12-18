// Pure-logic tests of fe10.rng (fe_logic_tests.cpp): fe_rng_logic.hpp.
#include "fe_rng_logic.hpp"

#include <cstdio>
#include <cstring>

namespace {
int failures;
void check(bool ok, const char* what) {
    if (!ok) {
        fprintf(stderr, "fe_rng_tests: %s\n", what);
        ++failures;
    }
}
} // namespace

int fe_rng_tests() {
    namespace rng = fe10::fe::rng;
    // SplitMix64 reference outputs for seed 0 (Vigna's splitmix64.c).
    uint64_t s = 0;
    check(rng::next(s) == 0xE220A8397B1DCDAFull, "splitmix64 1");
    check(rng::next(s) == 0x6E789E6AA1B965F4ull, "splitmix64 2");
    check(rng::next(s) == 0x06C45D188009454Full, "splitmix64 3");
    check(s == 3 * 0x9E3779B97F4A7C15ull, "splitmix64 state");
    // FNV-1a 64
    check(rng::fnv1a("", 0) == 0xCBF29CE484222325ull, "fnv1a empty");
    check(rng::fnv1a("a", 1) == 0xAF63DC4C8601EC8Cull, "fnv1a a");
    // number seeds
    uint64_t seed = 1;
    check(rng::number_seed(0, seed) && seed == 0, "seed 0");
    check(rng::number_seed(12345, seed) && seed == 12345, "seed 12345");
    check(rng::number_seed(9007199254740991.0, seed) && seed == 9007199254740991ull, "seed 2^53-1");
    check(!rng::number_seed(9007199254740992.0, seed), "seed 2^53 refused");
    check(!rng::number_seed(-1, seed), "seed -1 refused");
    check(!rng::number_seed(1.5, seed), "seed 1.5 refused");
    check(!rng::number_seed(0.0 / 0.0, seed), "seed NaN refused");
    // unit interval
    check(rng::unit(0) == 0.0, "unit 0");
    check(rng::unit(~0ull) < 1.0, "unit max < 1");
    // ranges
    check(rng::range_ok(1, 6) && rng::range_ok(-5, -5) && rng::range_ok(0, 9007199254740991.0), "range ok");
    check(!rng::range_ok(6, 1) && !rng::range_ok(1.5, 3) && !rng::range_ok(0, 9007199254740992.0) &&
              !rng::range_ok(-9007199254740992.0, 9007199254740992.0) && !rng::range_ok(0, 0.0 / 0.0),
          "range refused");
    {
        // span 3: 2^64 mod 3 = 1, so the output 0 is rejected and the next one used
        const uint64_t outs[] = {0, 5};
        int i = 0;
        check(rng::range(1, 3, [&] { return outs[i++]; }) == 3 && i == 2, "range rejection");
        i = 0;
        const uint64_t one[] = {7};
        check(rng::range(10, 10, [&] { return one[i++]; }) == 10, "range single");
        uint64_t st = 99;
        for (int k = 0; k < 1000; ++k) {
            const int64_t v = rng::range(-3, 4, [&] { return rng::next(st); });
            if (v < -3 || v > 4) {
                check(false, "range bounds");
                break;
            }
        }
    }
    // the game's draw formulas (rD fn_80089AA8.cpp)
    check(rng::percent(0) == 0 && rng::percent(0x8000) == 50 && rng::percent(0xFFFF) == 99, "percent");
    check(rng::below(0xFFFF, 7) == 6 && rng::below(0, 7) == 0, "below");
    check(rng::between(0x8000, 10, 20) == 15 && rng::between(0xFFFF, 10, 20) == 19, "between");
    check(rng::roll(rng::Chance2, 0x8000, 0xFFFF) == 74, "chance2 roll");
    check(rng::result(rng::Chance2, 75, 0, 0x8000, 0xFFFF) == 1 && rng::result(rng::Chance2, 74, 0, 0x8000, 0xFFFF) == 0,
          "chance2 result");
    check(rng::result(rng::Chance, 51, 0, 0x8000, 0) == 1 && rng::result(rng::Chance, 50, 0, 0x8000, 0) == 0, "chance");
    check(rng::kind_name(0) == nullptr && rng::kind_name(6) == nullptr && !strcmp(rng::kind_name(5), "chance2"), "kinds");
    {
        uint16_t g[3] = {0x1234, 0x8765, 0x0F0F};
        const uint16_t t = rng::game_step(g);
        // t = (b << 11) + (a >> 5) = 0x2800 + 0x91 = 0x2891; c = (0x0F0F << 1) | 1 = 0x1E1F; t ^= c
        check(t == (0x2891 ^ 0x1E1F) && g[0] == t && g[1] == 0x1234 && g[2] == 0x8765, "game step");
    }
    // rewind blob
    {
        const std::vector<rng::Saved> in = {{0, true, 0x0123456789ABCDEFull}, {1, false, 0}, {7, true, 42}};
        const std::vector<uint8_t> blob = rng::encode(in);
        check(blob.size() == 13 + 5 + 13, "blob size");
        std::vector<rng::Saved> out;
        check(rng::decode(blob.data(), blob.size(), out) && out.size() == 3 && out[0].state == 0x0123456789ABCDEFull &&
                  !out[1].has && out[2].index == 7 && out[2].state == 42,
              "blob round trip");
        check(!rng::decode(blob.data(), blob.size() - 1, out) && out.empty(), "blob truncated");
        std::vector<uint8_t> bad = blob;
        bad[4] = 2;
        check(!rng::decode(bad.data(), bad.size(), out), "blob bad flag");
        check(rng::decode(nullptr, 0, out) && out.empty(), "blob empty");
        uint8_t b8[8];
        rng::state_bytes(0x0102030405060708ull, b8);
        check(b8[0] == 8 && b8[7] == 1 && rng::state_of(b8) == 0x0102030405060708ull, "state bytes");
    }
    return failures;
}
