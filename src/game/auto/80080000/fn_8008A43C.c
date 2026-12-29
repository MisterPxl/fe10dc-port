#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK memcpy();

void streamReadBytes(
#if TARGET_PC
s8 *arg0, s32 arg1, void *arg2
#else
s8 *arg0, s32 arg1, s32 arg2
#endif
) {
#if TARGET_PC
    memcpy(arg2, (*(u8 **)((u8 *)arg0 + 8)), arg1);   /* MemStream.cur (host layout, rD fn_80089AA8.cpp) */
    (*(u8 **)((u8 *)arg0 + 8)) += arg1;
#else
    memcpy(arg2, M2C_FIELD(arg0, s32 *, 4), arg1);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + arg1);
#endif
}
