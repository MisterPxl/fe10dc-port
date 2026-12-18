// fe10.battle, lot D1: the limits the port puts on what the strike, triangle, affinity and
// biorhythm handlers return (docs/port/SCRIPTING.md, fe10.battle). Pure logic: no game globals
// and no VM, so mods/tests/fe_battle_tests.cpp builds it without the game.
#pragma once

#include <cmath>

namespace fe10::battle_rules {
// Strikes of one round before the skills that add strikes (Astra x5, Adept +1, the doubling skill
// x2). The game's own count is 1, or 2 with a brave weapon.
constexpr int minStrikes = 1, maxStrikes = 4;
// The battle's per-strike roll slots (lbl_803C8DA0: u8[0x20] at +0x00, s16[0x20] at +0x20 and
// +0x60, the next slot at +0xA0). A strike past slot 0x1F reads the neighbouring arrays as forced
// results and scripted damage.
constexpr int rollSlots = 0x20, astraStrikes = 5;
// The bonus bytes of the triangle, affinity and biorhythm hooks.
constexpr int minBonus = -127, maxBonus = 127;

// A handler's number, rounded to the nearest whole value and clamped to lo..hi. False (and `out`
// untouched) for NaN and infinities.
inline bool whole(double v, int lo, int hi, int& out) {
    if (!std::isfinite(v)) return false;
    const double r = std::floor(v + 0.5);
    out = r < lo ? lo : r > hi ? hi : static_cast<int>(r);
    return true;
}

// The strikes of a resolved round after the handlers. `wanted` is their result (1..4), `game` the
// game's own count, `slot` the battle's next roll slot. A decrease is kept. An increase is lowered
// so that the round fits in the slots left even if every base strike becomes an Astra (5 strikes),
// but never below the game's own count.
inline int fit_strikes(int wanted, int game, int slot) {
    if (wanted <= game) return wanted;
    int room = slot >= 0 && slot < rollSlots ? (rollSlots - slot) / astraStrikes : 0;
    if (room < game) room = game;
    return wanted < room ? wanted : room;
}
} // namespace fe10::battle_rules
