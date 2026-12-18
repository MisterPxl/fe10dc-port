// Pure-logic tests of fe10.units (fe_logic_tests.cpp): the checks of fe_units_logic.hpp that
// fe_units.cpp applies before it calls the game's item, skill and support functions.
#include "fe_units_logic.hpp"

#include <cstdio>

namespace {
int failures = 0;
void check(bool ok, const char* what) {
    if (!ok) {
        fprintf(stderr, "fe_units_tests: %s\n", what);
        failures++;
    }
}
} // namespace

int fe_units_tests() {
    using namespace fe10::fe::units_logic;
    check(give_uses_ok(-1) && give_uses_ok(0) && give_uses_ok(255), "give uses accepted");
    check(!give_uses_ok(-2) && !give_uses_ok(256), "give uses refused");
    check(whole_in(0, 0, 255) && whole_in(255, 0, 255), "whole_in bounds");
    check(!whole_in(-1, 0, 255) && !whole_in(256, 0, 255) && !whole_in(1.5, 0, 255), "whole_in refuses");
    check(!whole_in(0.0 / 0.0, 0, 255), "whole_in refuses NaN");

    check(equip_kind(0x1) == Weapon && equip_kind(0x10) == Weapon && equip_kind(0x11) == Weapon, "weapon or staff");
    check(equip_kind(0x20) == Accessory && equip_kind(0x40) == Accessory, "accessory");
    check(equip_kind(0x21) == Weapon, "weapon bit first, as fn_8012A088");
    check(equip_kind(0) == NotEquippable && equip_kind(0x4) == NotEquippable, "not equippable");

    // add_skill_check(already, freeSlot, visible, isVisible, used, capacity, cost)
    check(add_skill_check(false, true, 0, true, 0, 20, 10) == Added, "room left");
    check(add_skill_check(false, true, 0, true, 10, 20, 10) == Added, "exactly full is allowed (>= 0 left)");
    check(add_skill_check(false, true, 0, true, 11, 20, 10) == OverCapacity, "over capacity");
    check(add_skill_check(true, true, 0, true, 0, 20, 10) == AlreadyHas, "already has");
    check(add_skill_check(false, false, 0, true, 0, 20, 10) == NoFreeSlot, "no slot");
    check(add_skill_check(false, true, 6, true, 0, 20, 0) == TooManyVisible, "seventh shown skill");
    check(add_skill_check(false, true, 6, false, 0, 20, 0) == Added, "hidden skill past six shown");
    check(add_skill_check(true, false, 6, true, 99, 0, 10) == AlreadyHas, "check order");
    check(add_skill_reason(OverCapacity) && !add_skill_reason(Added) && !add_skill_reason(99), "reasons");

    // 1.5: move, spawn
    check(map_side(0) && map_side(3) && !map_side(-1) && !map_side(4) && !map_side(6), "map sides 0..3");
    check(spawn_level_ok(0) && spawn_level_ok(40) && !spawn_level_ok(-1) && !spawn_level_ok(41), "spawn level");
    check(move_check(5, true, false, 0, 1) == Moved && move_check(5, true, false, 0, 30000) == Moved, "free passable tile");
    check(move_check(5, true, false, 7, 1) == Occupied, "occupied tile");
    check(move_check(5, true, true, 5, 1) == SameTile, "same tile");
    check(move_check(5, true, false, 0, 0x7fff) == Impassable && move_check(5, true, false, 0, 0) == Impassable, "impassable");
    check(move_check(5, true, false, 7, 0x7fff) == Occupied, "occupied before impassable");
    check(move_check(5, false, true, 5, 0x7fff) == Outside, "outside first");
    check(in_area(10, 10, 10, 10, 22, 20) && in_area(21, 19, 10, 10, 22, 20), "area corners (bmap0101: border 10)");
    check(!in_area(9, 10, 10, 10, 22, 20) && !in_area(22, 19, 10, 10, 22, 20) && !in_area(10, 20, 10, 10, 22, 20), "outside the area");
    check(move_reason(Occupied) && !move_reason(Moved) && !move_reason(9), "move reasons");

    const unsigned char lv[3] = {10, 20, 30};
    check(support_level(0, lv) == 0 && support_level(10, lv) == 0, "no support level");
    check(support_level(11, lv) == 1 && support_level(20, lv) == 1, "C");
    check(support_level(21, lv) == 2 && support_level(30, lv) == 2, "B");
    check(support_level(31, lv) == 3 && support_level(255, lv) == 3, "A");
    check(support_count(5) == 5 && support_count(0x48) == 0x48 && support_count(0x49) == 0x48, "count bound");
    check(support_count(0x105) == 5, "count cut to u8 as SupN");
    return failures;
}
