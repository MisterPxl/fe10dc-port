#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * itemRecordByName(char *);
/* fn_8010F4F0.c: a campaign's staff is a copy */
FE10_PROTO extern void *(*fe10_item_original)(void *);
#else
u32 itemRecordByName();
#endif
extern u8 lbl_8036E6D8[0x258];

#if TARGET_PC   /* arg0 is the item's 32-bit window address (slot word): compare against the window
   address of the record, not the host pointer itemRecordByName returns (the per-turn staff heal of
   priests/healers was always 0) */
#define IID_W(s) fe10_c32(itemRecordByName(s))
#else
#define IID_W(s) itemRecordByName(s)
#endif
s32 itemTurnRecoveryBonus(u32 arg0) {
    u32 temp_r3;

#if TARGET_PC
    if (fe10_item_original) arg0 = fe10_c32(fe10_item_original(fe10_p32(arg0)));
#endif
    if (arg0 == IID_W(lbl_8036E6D8)) {
        return 5;
    }
    if (arg0 == IID_W(lbl_8036E6D8 + 9)) {
        return 0xF;
    }
    if (arg0 == IID_W(lbl_8036E6D8 + 0x14)) {
        return 0x19;
    }
    if (arg0 == IID_W(lbl_8036E6D8 + 0x20)) {
        return 0x14;
    }
    if (arg0 == IID_W(lbl_8036E6D8 + 0x2B)) {
        return 0x1E;
    }
    if (arg0 == IID_W(lbl_8036E6D8 + 0x37)) {
        return 0x1E;
    }
    if (arg0 == IID_W(lbl_8036E6D8 + 0x46)) {
        return 0x14;
    }
    temp_r3 = IID_W(lbl_8036E6D8 + 0x51);
    return ((s32) ~((arg0 - temp_r3) | (temp_r3 - arg0)) >> 0x1F) & 0x14;
}
