#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void gameDataPlayerExpTotalAdd(NameTable* t, s16 v) {
    t->hb8 += v;
}

extern "C" void gameDataOtherArmyExpTotalAdd(NameTable* t, s16 v) {
    t->hba += v;
}

extern "C" void* gameDataArmyOrders(GameData* g, u32 k) {
    if (k == 0) {
        return (u8*)g + 0x134;
    }
    if (k == 3) {
        return (u8*)g + 0x13c;
    }
    armyTeamBytesSet(lbl_804CB558, 1);
    return lbl_804CB558;
}
