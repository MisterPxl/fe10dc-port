// Pure-logic tests of fe10.battle (fe_logic_tests.cpp). Put the logic under test in a header the
// service and this file both include, so it builds without the game.
#include "fe_battle_rules.hpp"
#include "fe_battle_resolve_logic.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>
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
// ---- lot D2: fe10.battle resolution side (fe_battle_resolve_logic.hpp) ----
int d2_resolve_tests() {
    namespace br = fe10::battle_resolve;
    int failed = 0;
    auto check = [&](bool ok, const char* what) {
        if (!ok) {
            fprintf(stderr, "fe_battle_tests (D2): %s\n", what);
            ++failed;
        }
    };
    // battleEventSkillRecordForCode cases (rF fn_801CFA90.cpp)
    check(br::skill_slot(0x49) == 0x688, "0x49 -> Wrath slot");
    check(br::skill_slot(0x46) == 0x684 && br::skill_slot(0x47) == 0x684, "0x46/0x47 -> Resolve slot");
    check(br::skill_slot(0x64) == 0x694, "0x64 -> Counter slot");
    check(br::skill_slot(0x69) == 0x5DC, "0x69 -> Aura slot");
    check(br::skill_slot(0x5E) == 0x6E0 && br::skill_slot(0x6A) == 0x63C, "nullify codes -> Pavise, Mantle");
    for (int c : {0x0A, 0x15, 0x1B, 0x1C}) check(br::skill_slot(c) == 0x6A8, "Nihil codes");
    for (int c : {0x00, 0x6D, 0x6E, 0x6F, 0x70, 0x74, 0x75, 0x96, 0xFF, -1}) check(br::skill_slot(c) == 0, "non-skill code");
    int named = 0;
    for (int c = 0; c < 256; ++c) named += br::skill_slot(c) != 0;
    check(named == 43, "43 codes name a skill");
    check(br::by_defender(0x47) && br::by_defender(0x5E) && br::by_defender(0x5F) && br::by_defender(0x6A), "defender codes");
    check(!br::by_defender(0x46) && !br::by_defender(0x49) && !br::by_defender(0x64), "attacker codes");
    check(br::nullifies(0x5E) && br::nullifies(0x6A) && !br::nullifies(0x5F) && !br::nullifies(0x6D), "nullify codes");
    check(!strcmp(br::result_name(0x6E), "hit") && !strcmp(br::result_name(0x6F), "crit") &&
              !strcmp(br::result_name(0x70), "miss") && !br::result_name(0x71),
          "result names");
    int first = -1, last = -1;
    check(br::group_range(5, 3, first, last) && first == 3 && last == 5, "group 3..5");
    check(br::group_range(1, 1, first, last) && first == 1 && last == 1, "empty group");
    check(!br::group_range(2, 3, first, last), "mark past count");
    check(!br::group_range(3, 0, first, last), "no mark");
    check(!br::group_range(0x200, 1, first, last), "count past the list");
    return failed;
}
} // namespace

int fe_battle_tests() {
    d1_tests();
    failures += d2_resolve_tests();
    return failures;
}
