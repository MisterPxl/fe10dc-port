#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s32 reinforceProcIsRunning();
#if TARGET_PC
FE10_PROTO int gameDataHasConvoy(void *);
FE10_PROTO int unitLinkChainLength(void *);
#else
s32 gameDataHasConvoy();
s32 unitLinkChainLength();
#endif
extern u8 lbl_803CAB38[0x988];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CB814;
#else
extern s32 lbl_804CB814;
#endif

s32 outfitMenuIsActiveListTrade(void) {
    s32 var_r31;

    var_r31 = 0;
    if (reinforceProcIsRunning() == 0) {
        var_r31 = unitLinkChainLength(lbl_804CB814);
    }
    var_r31 += unitLinkChainLength(lbl_804CB814 + 0x3C);
    if ((var_r31 <= 1) && (gameDataHasConvoy(lbl_803CAB38) == 0)) {
        return 2;
    }
    return 0;
}

