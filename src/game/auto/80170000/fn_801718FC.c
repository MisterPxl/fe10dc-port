#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * itemRecordByName(char *);
/* fn_8010F4F0.c: a campaign's key is a copy */
FE10_PROTO extern void *(*fe10_item_original)(void *);
#else
u32 itemRecordByName();
#endif
extern u8 lbl_8036B2DC[0x2c];

s32 itemIsKey(
#if TARGET_PC
void *arg0
#else
u32 arg0
#endif
) {
    s32 var_r30;

    var_r30 = 0;
#if TARGET_PC
    if (fe10_item_original) arg0 = fe10_item_original(arg0);
#endif
    if (arg0 == itemRecordByName(lbl_8036B2DC)) {
        var_r30 = 1;
    } else if (arg0 == itemRecordByName(lbl_8036B2DC + 0x10)) {
        var_r30 = 2;
    } else if (arg0 == itemRecordByName(lbl_8036B2DC + 0x1C)) {
        var_r30 = 0x80;
    }
    return var_r30;
}
