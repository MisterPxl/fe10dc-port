#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO s8 unitEffectiveMovement(void *);
FE10_PROTO s32 aiDoCheckInvade(void *, void *, s32, s32, s32, s32);
#else
s8 unitEffectiveMovement(s32);
void aiDoCheckInvade(s32, s32, s32, s32, s32, s32);
#endif
#if TARGET_PC
s32 aiCheckInvadeWithMoveScale(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0) {
    f32 v = (f32) unitEffectiveMovement(arg1);
    return aiDoCheckInvade(arg0, arg1, (s32) (v * farg0), arg2, arg3, arg4);
}
#else
void aiCheckInvadeWithMoveScale(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0) {
    f32 v = (f32) unitEffectiveMovement(arg1);
    aiDoCheckInvade(arg0, arg1, (s32) (v * farg0), arg2, arg3, arg4);
}
#endif
