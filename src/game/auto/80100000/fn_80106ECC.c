#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * gameDataArmyOrders(void *, unsigned int);
#else
s8 * gameDataArmyOrders();
#endif
extern u8 lbl_803CAB38[0x988];
s32 gameDataTeamRecordGetTileCol(u8 *a){ s8 *r = gameDataArmyOrders(lbl_803CAB38, *a); if (r == NULL) return -1; return *(u8*)(r+6); }
