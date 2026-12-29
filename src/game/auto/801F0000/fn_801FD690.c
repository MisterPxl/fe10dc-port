#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s32 itemListFirstEmptySlot(void *);
#if TARGET_PC
FE10_PROTO s32 outfitNothingToStore(void *);
#else
s32 outfitNothingToStore(s32);
#endif
void *convoyListForCurrentArmy(void);
extern s32 lbl_803CA870[0x40];
s32 outfitMenuIsActiveStore(u8 *arg0) {
#if TARGET_PC
    if (outfitNothingToStore(fe10_i2p(lbl_803CA870[0])) != 0) {
#else
    if (outfitNothingToStore(lbl_803CA870[0]) != 0) {
#endif
        arg0[4] = 0;
        return 2;
    }
    if (itemListFirstEmptySlot(convoyListForCurrentArmy()) < 0) {
        arg0[4] = 1;
        return 2;
    }
    return 0;
}
