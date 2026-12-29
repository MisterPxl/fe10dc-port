#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gameHeapFree(void *);
#else
M2C_UNK gameHeapFree();
#endif

void procWaveShaderDtor(s8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
#if TARGET_PC
    gameHeapFree(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x60)));
#else
    gameHeapFree(M2C_FIELD(arg0, s32 *, 0x60));
#endif
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
}
