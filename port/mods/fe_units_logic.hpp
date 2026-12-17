// Pure logic of fe10.units items, skills and supports (lot B1 of
// docs/port/DOMAIN_SERVICES_PLAN.md): argument checks and the game's own limits, written so that
// fe_units.cpp and the unit tests (mods/tests/fe_units_tests.cpp) share them without the game.
#pragma once

namespace fe10::fe::units_logic {
constexpr int invSlots = 7;      // Unit +0x1BC, 7 x 0x28
constexpr int skillSlots = 18;   // Unit +0x12C, 18 x 8 (fn_8011ABCC .. fn_8011B958 loop to 18)
constexpr int supportMax = 0x48; // Unit +0x300, 0x48 point bytes (fn_8012ECF8 clears 0x48)
constexpr int visibleSkillMax = 6; // fn_8004B03C (skill scroll) and rI fn_80204348 (base menu)

// A whole number in lo..hi.
inline bool whole_in(double v, double lo, double hi) { return v >= lo && v <= hi && v == static_cast<int>(v); }

// give_item: -1 keeps the item's own maximum (fn_80110BFC copies item +0x1B), else 0..255.
inline bool give_uses_ok(int uses) { return uses == -1 || (uses >= 0 && uses <= 255); }

// What equip does with an item, from the low flag word (item +0x3C) the game tests:
// 0x11 weapon or staff (fn_80129CB8), 0x60 accessory (fn_80129F40), else not equippable.
enum EquipKind { NotEquippable = 0, Weapon = 1, Accessory = 2 };
inline EquipKind equip_kind(unsigned flagsLo) {
    if (flagsLo & 0x11) return Weapon;
    if (flagsLo & 0x60) return Accessory;
    return NotEquippable;
}

// Why add_skill refused (reason out-parameter of Fe10UnitsService::add_skill).
enum AddSkill { Added = 0, AlreadyHas = 1, NoFreeSlot = 2, OverCapacity = 3, TooManyVisible = 4 };
// `used` = fn_8011B8A4 (cost of the listed skills without flag 2), `capacity` = fn_80127A90,
// `cost` = skill +0x1E, `visible` = fn_8011AB30 (skills whose +0x1F is non-zero),
// `isVisible` = the new skill's +0x1F. Order of the checks: as fn_80204348 (count, then room).
inline AddSkill add_skill_check(bool already, bool freeSlot, int visible, bool isVisible, int used, int capacity,
                                int cost) {
    if (already) return AlreadyHas;
    if (!freeSlot) return NoFreeSlot;
    if (isVisible && visible >= visibleSkillMax) return TooManyVisible;
    if (used + cost > capacity) return OverCapacity;
    return Added;
}
inline const char* add_skill_reason(int reason) {
    switch (reason) {
    case AlreadyHas: return "already has the skill";
    case NoFreeSlot: return "no free skill slot";
    case OverCapacity: return "over the skill capacity";
    case TooManyVisible: return "six skills shown already";
    }
    return nullptr;
}

// Support level from points and the three thresholds of RelianceParam (fn_8012E8BC):
// 0 none, 1 C, 2 B, 3 A.
inline int support_level(unsigned points, const unsigned char lv[3]) {
    if (points <= lv[0]) return 0;
    if (points <= lv[1]) return 1;
    return points <= lv[2] ? 2 : 3;
}
// The number of partners the game reads (SupN: the big-endian count cut to u8), bounded by the
// unit's 0x48 point bytes.
inline int support_count(unsigned beCount) {
    const int n = static_cast<int>(beCount & 0xFF);
    return n > supportMax ? supportMax : n;
}
} // namespace fe10::fe::units_logic
