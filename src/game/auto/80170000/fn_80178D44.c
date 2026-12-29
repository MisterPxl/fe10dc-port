#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gActorTrailFree(void *);
#else
M2C_UNK gActorTrailFree();
#endif
M2C_UNK gSceneCaptureBufferReleaseDeferred();
#if TARGET_PC
FE10_PROTO void gameHeapFree(void *);
#else
M2C_UNK gameHeapFree();
#endif

void procTraceDtor(s8 *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x50) & 4) {
#if TARGET_PC
        gActorTrailFree(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)));
#else
        gActorTrailFree(M2C_FIELD(arg0, s32 *, 0x30));
#endif
    }
    if (M2C_FIELD(arg0, u8 *, 0x50) & 8) {
        gSceneCaptureBufferReleaseDeferred();
    }
#if TARGET_PC
    gameHeapFree(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x44)));
#else
    gameHeapFree(M2C_FIELD(arg0, s32 *, 0x44));
#endif
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
#if TARGET_PC
    gameHeapFree(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x40)));
#else
    gameHeapFree(M2C_FIELD(arg0, s32 *, 0x40));
#endif
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
}
