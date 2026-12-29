#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int fn_8011B77C(void *, void *);
FE10_PROTO int fn_8011FF28(void *, int, ...);
#else
s32 fn_8011B77C();
s32 fn_8011FF28();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4E0;
FE10_PROTO extern void *lbl_804CA4E4;
#else
extern s32 lbl_804CA4E0;
extern s32 lbl_804CA4E4;
#endif

#if TARGET_PC
/* What a campaign says of an item that promotes (port/editor/campaign_host.cpp): 0 no, 1 without a look at the tier, -1 as below.
 * The game calls this with the item too. The value makes it a definition: the host link takes a common symbol for a missing one. */
FE10_PROTO int (*fe10_promotes)(void *, void *) = 0;
#endif

s32 fn_801C6F48(
#if TARGET_PC
s32 arg0, void *arg1
#else
s32 arg0
#endif
) {
#if TARGET_PC
    int own = fe10_promotes ? fe10_promotes(fe10_i2p(arg0), arg1) : -1;
    if (own == 0) return 0;
    if (own == 1) return fn_8011FF28(fe10_i2p(arg0), 1, 1);
#endif
#if TARGET_PC
    if (fn_8011B77C(fe10_i2p(arg0 + 0x12C), lbl_804CA4E0) != 0)
#else
    if (fn_8011B77C(arg0 + 0x12C, lbl_804CA4E0) != 0)
#endif
    {
        return 0;
    }
#if TARGET_PC
    if (fn_8011B77C(fe10_i2p(arg0 + 0x12C), lbl_804CA4E4) != 0)
#else
    if (fn_8011B77C(arg0 + 0x12C, lbl_804CA4E4) != 0)
#endif
    {
        return 0;
    }
#if TARGET_PC
    return fn_8011FF28(fe10_i2p(arg0), 1, 1);
#else
    return fn_8011FF28(arg0, 1, 1);
#endif
}
