// Pure logic of the fe10.battle resolution side (lot D2): which skill a battle log code stands
// for, and the clamps of the hook results. No game globals: fe_battle_resolve.cpp and the unit
// tests (mods/tests/fe_battle_tests.cpp) both include it.
//
// The battle log is the command list at Battle +0xDE0 (rA eventPushValue appends {code, value}).
// The game's own table of "log code -> skill" is battleEventSkillRecordForCode (rF fn_801CFA90.cpp), which the
// battle animation uses to show a skill's name; each case names an .sdata slot lbl_804CAxxx
// that holds the address of the skill's ID string. The slot names were read from the generated
// host data of Rev 0 (the slot points at the string, e.g. lbl_804CA5EC -> "SID_CRUSH").
#pragma once

namespace fe10::battle_resolve {

// Low 12 bits of the .sdata slot (lbl_804CA000 + slot) that battleEventSkillRecordForCode picks for `code`,
// 0 when the code names no skill.
constexpr int skill_slot(int code) {
    switch (code) {
    case 0x44: return 0x5E4; // SID_AETHER
    case 0x42: return 0x5E8; // SID_ASTRA
    case 0x4A: return 0x5EC; // SID_CRUSH
    case 0x51: return 0x5F0; // SID_COLOSSUS
    case 0x48: return 0x5F4; // SID_DEADEYE
    case 0x4B: return 0x5F8; // SID_LUNA
    case 0x4C: return 0x5FC; // SID_LUNA2
    case 0x4F: return 0x600; // SID_LETHALITY
    case 0x50: return 0x604; // SID_BANE
    case 0x4D: return 0x608; // SID_FLARE
    case 0x4E: return 0x60C; // SID_AURORAL
    case 0x43: return 0x610; // SID_SOL
    case 0x63: return 0x614; // SID_STUN
    case 0x52: return 0x618; // SID_ROAR
    case 0x53: return 0x61C; // SID_SMASH
    case 0x54: return 0x620; // SID_GRANDEUR
    case 0x55: return 0x624; // SID_SOARING
    case 0x56: return 0x628; // SID_DISPLEASURE
    case 0x45: return 0x690; // SID_ADEPT
    case 0x0A: case 0x15: case 0x1B: case 0x1C: return 0x6A8; // SID_NIHIL
    case 0x3F: return 0x698; // SID_VANTAGE
    case 0x49: return 0x688; // SID_WRATH
    case 0x46: case 0x47: return 0x684; // SID_RESOLVE (0x46 attacker, 0x47 defender)
    case 0x40: return 0x6F4; // SID_GAMBLE
    case 0x3D: return 0x6F0; // SID_PARITY
    case 0x41: return 0x69C; // SID_WARMUP
    case 0x64: return 0x694; // SID_COUNTER
    case 0x57: return 0x640; // SID_HOWL
    case 0x58: return 0x644; // SID_SONIC
    case 0x59: return 0x648; // SID_CALL
    case 0x5A: return 0x64C; // SID_VORTEX
    case 0x69: return 0x5DC; // SID_AURA
    case 0x5B: return 0x670; // SID_CORROSION
    case 0x5C: return 0x674; // SID_RELEASE
    case 0x5D: return 0x68C; // SID_CANCEL
    case 0x5E: return 0x6E0; // SID_PAVIS
    case 0x5F: return 0x680; // SID_MIRACLE
    case 0x60: return 0x6A0; // SID_MERCY
    case 0x6A: return 0x63C; // SID_MANTLE
    }
    return 0;
}

// The skills of the defender of a strike, as battleEventCodeFighterSide sides them (the codes it answers with
// the other side): Resolve of the defender, Pavise, Miracle, Mantle. Every other skill code is
// the striking unit's.
constexpr bool by_defender(int code) { return code == 0x47 || code == 0x5E || code == 0x5F || code == 0x6A; }

// A strike stopped whole by the defender's skill (skillsResolveAndAmendDamage returns before any damage):
// Mantle (0x6A) or Pavise (0x5E). The game logs 0x6D (no damage) after either.
constexpr bool nullifies(int code) { return code == 0x5E || code == 0x6A; }

// Strike result bytes (BU +0x445, rB combatOutcomeCode): 0x6E hit, 0x6F crit, 0x70 miss.
constexpr const char* result_name(int result) {
    return result == 0x6E ? "hit" : result == 0x6F ? "crit" : result == 0x70 ? "miss" : nullptr;
}

// The range of a damage a handler may return: the game keeps strike damage (BU +0x45A, s16)
// and the counter damage (BU +0x488) in 0..127 (battleCounterBlowResolve clamps to 0x7F).
constexpr int damage_lo = 0, damage_hi = 127;
// Staff EXP: CapExp bounds it again by what the unit may still gain (unitExpUntilLevelCapClamped, 0..100).
constexpr int exp_lo = 0, exp_hi = 100;

// The entries of the open group of a battle log, [first, last), or false when the counts are
// not those of a group of the 511-entry list (s16 n at +0, s16 mark at +2).
constexpr bool group_range(int n, int mark, int& first, int& last) {
    if (mark < 1 || n < mark || n > 0x1FF) return false;
    first = mark;
    last = n;
    return true;
}

} // namespace fe10::battle_resolve
