#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void* gameDataArmyOrders(void*, int);
extern u8 lbl_803CAB38[0x988];
int gameDataTeamRecordGetTileRow(u8 *arg0) {
    u8 *t = gameDataArmyOrders(lbl_803CAB38, *arg0);
    if (t == NULL) {
        return -1;
    }
    return t[7];
}
