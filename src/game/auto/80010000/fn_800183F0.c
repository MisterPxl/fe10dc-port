#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
#ifdef __cplusplus
extern "C"
#endif
int fe10_sprite_actor(void *actor);   /* mod: 2.5D sprites (rE fn_800F7890.cpp), 1 = drawn */
FE10_PROTO int fn_80018208(void *, int);
FE10_PROTO void fn_80018888(unsigned int *, int);
#else
s32 fn_80018208();
M2C_UNK fn_80018888();
#endif

void fn_800183F0(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
#if TARGET_PC
    if (fe10_sprite_actor(arg0)) return;
#endif
    if (fn_80018208(arg0, 1) == 0) {
        fn_80018888(arg0, 1);
    }
}

