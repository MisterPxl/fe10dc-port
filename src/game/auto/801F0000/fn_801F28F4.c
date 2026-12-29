#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO s32 unitInventoryIsEmpty(void *);
#else
s32 unitInventoryIsEmpty(u32);
#endif

/* Trade target filter of the base Items unit list (callback x7c of the list, set by itemTradeScreenBuild):
   arg0 = list entry, arg1 = the unit the menu was opened for. */
s32 tradePairHasItems(
#if TARGET_PC
s32 arg0_, void *arg1   /* host: the list hands its entry over as a 32-bit Wii address in an int (unitListWindowRowSelectable) */
#else
u32 arg0, u32 arg1
#endif
) {
#if TARGET_PC
    void *arg0 = fe10_p32((u32)arg0_);
#endif
    if (arg0 == arg1) {
        return 0;
    }
    if ((unitInventoryIsEmpty(arg0) != 0) && (unitInventoryIsEmpty(arg1) != 0)) {
        return 0;
    }
    return 1;
}
