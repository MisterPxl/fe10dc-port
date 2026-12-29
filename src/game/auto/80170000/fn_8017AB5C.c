#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gameHeapFree(void *);
FE10_PROTO void fn_80079210(void *);
#else
M2C_UNK gameHeapFree();
M2C_UNK fn_80079210();
#endif

s8 *textEffectDtor(s8 *arg0, s32 arg1) {
    if (arg0 != NULL) {
#if TARGET_PC
        if ((fe10_ld32(arg0 + 0x24) >> 0x1FU) != 0) {
#else
        if (((arg0 + 0x24) != 0) && (((u32) M2C_FIELD(arg0, u32 *, 0x24) >> 0x1FU) != 0)) {
#endif
#if TARGET_PC
            fn_80079210(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x2C)));
#else
            fn_80079210(M2C_FIELD(arg0, s32 *, 0x2C));
#endif
        }
#if TARGET_PC
        if ((fe10_ld32(arg0 + 0x18) >> 0x1FU) != 0) {
#else
        if (((arg0 + 0x18) != NULL) && (((u32) M2C_FIELD(arg0, u32 *, 0x18) >> 0x1FU) != 0)) {
#endif
#if TARGET_PC
            fn_80079210(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x20)));
#else
            fn_80079210(M2C_FIELD(arg0, s32 *, 0x20));
#endif
        }
        if (arg1 > 0) {
            gameHeapFree(arg0);
        }
    }
    return arg0;
}
