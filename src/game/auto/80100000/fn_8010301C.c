#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO f32 unitHeadingToUnit(void *, void *);
#else
f32 unitHeadingToUnit(s32, s32);
#endif
#if TARGET_PC
FE10_PROTO void * unitTurnAnimStart(void *, int, void *, float, void *);
#else
s32 unitTurnAnimStart();
#endif

s32 unitTurnTowardUnit(
#if TARGET_PC
void *arg0, void *arg1, s32 arg2, s32 arg3, void *arg4
#else
s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4
#endif
) {
    if (arg1 == 0) {
        return 0;
    }
#if TARGET_PC
    return (s32) FE10_PTRINT(unitTurnAnimStart(arg0, arg2, (void *) (intptr_t) arg3, (f32) (s32) unitHeadingToUnit(arg0, arg1), arg4));
#else
    return unitTurnAnimStart(arg0, arg2, arg3, arg4, (f32) (s32) unitHeadingToUnit(arg0, arg1));
#endif
}
