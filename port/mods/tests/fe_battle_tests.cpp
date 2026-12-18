// Pure-logic tests of fe10.battle (fe_logic_tests.cpp). Put the logic under test in a header the
// service and this file both include, so it builds without the game.
#include "fe_battle_rules.hpp"

#include <cmath>
#include <cstdio>
#include <limits>

namespace {
int failures;
void expect(bool ok, const char* what) {
    if (!ok) {
        fprintf(stderr, "fe_battle_tests: %s\n", what);
        ++failures;
    }
}

// ---- lot D1: strikes, triangle, affinity, biorhythm ----
void d1_tests() {
    using namespace fe10::battle_rules;
    int v = 99;
    expect(whole(2.4, minStrikes, maxStrikes, v) && v == 2, "whole rounds down below .5");
    expect(whole(2.5, minStrikes, maxStrikes, v) && v == 3, "whole rounds .5 up");
    expect(whole(-7, minStrikes, maxStrikes, v) && v == 1, "whole clamps to the minimum");
    expect(whole(1e9, minStrikes, maxStrikes, v) && v == 4, "whole clamps to the maximum");
    expect(whole(-1000, minBonus, maxBonus, v) && v == -127, "bonus minimum");
    expect(whole(1000, minBonus, maxBonus, v) && v == 127, "bonus maximum");
    v = 5;
    expect(!whole(std::nan(""), 0, 10, v) && v == 5, "NaN is refused and leaves the value");
    expect(!whole(std::numeric_limits<double>::infinity(), 0, 10, v) && v == 5, "infinity is refused");

    expect(fit_strikes(1, 2, 0) == 1, "a decrease is kept");
    expect(fit_strikes(2, 2, 31) == 2, "the game's own count is kept");
    expect(fit_strikes(4, 1, 0) == 4, "4 strikes fit from slot 0 (20 with Astra)");
    expect(fit_strikes(4, 1, 13) == 3, "from slot 13 only 3 base strikes fit (15 with Astra)");
    expect(fit_strikes(3, 1, 28) == 1, "no room left: back to the game's count");
    expect(fit_strikes(3, 2, 40) == 2, "a slot past the arrays gives the game's count");
    expect(fit_strikes(3, 1, -1) == 1, "a bad slot gives the game's count");
}
} // namespace

int fe_battle_tests() {
    d1_tests();
    return failures;
}
