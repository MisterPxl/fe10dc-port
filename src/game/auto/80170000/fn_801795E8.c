#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void sheetHandleRelease(void *);
FE10_PROTO void gameHeapFree(void *);
FE10_PROTO void nodeDestroy(void *);
#else
M2C_UNK sheetHandleRelease();
M2C_UNK gameHeapFree();
M2C_UNK nodeDestroy();
#endif

s8 *scrollArrowsDtor(s8 *arg0, s32 arg1) {
    if (arg0 != NULL) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 0) {
#if TARGET_PC
            sheetHandleRelease(fe10_p32(M2C_FIELD(arg0, u32 *, 0x34)));
#else
            sheetHandleRelease(M2C_FIELD(arg0, s32 *, 0x34));
#endif
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x30) != 0) {
#if TARGET_PC
            nodeDestroy(fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)));
#else
            nodeDestroy(M2C_FIELD(arg0, s32 *, 0x30));
#endif
            M2C_FIELD(arg0, s32 *, 0x30) = 0;
        }
        if (arg1 > 0) {
            gameHeapFree(arg0);
        }
    }
    return arg0;
}

