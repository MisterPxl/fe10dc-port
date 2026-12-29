#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO s32 itemListOccupiedCount(void *);
FE10_PROTO void * convoyListForCurrentArmy(void);
FE10_PROTO int unitInventoryIsFull(void *);
#else
s32 itemListOccupiedCount(s32);
s32 convoyListForCurrentArmy(void);
s32 unitInventoryIsFull();
#endif
struct S870 { s32 a; u8 pad[0x12c]; };
extern struct S870 lbl_803CA870;

s32 outfitMenuIsActiveCheck(s8 *arg0) {
    s32 temp_r31;

    temp_r31 = lbl_803CA870.a;
    if (itemListOccupiedCount(convoyListForCurrentArmy()) == 0) {
        M2C_FIELD(arg0, s8 *, 4) = 0;
        return 2;
    }
#if TARGET_PC
    if (unitInventoryIsFull(fe10_i2p(temp_r31)) != 0) {
#else
    if (unitInventoryIsFull(temp_r31) != 0) {
#endif
        M2C_FIELD(arg0, s8 *, 4) = 1;
        return 2;
    }
    return 0;
}

