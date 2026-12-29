#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 heapArenaFreeSize();
#if TARGET_PC
FE10_PROTO int heapCreate(char *, unsigned int, ...);
#else
M2C_UNK heapCreate();
#endif
M2C_UNK heapDestroyCurrent();
#if TARGET_PC
FE10_PROTO void * spriteCreateActive(void *, void *);
#else
M2C_UNK spriteCreateActive();
#endif
extern u8 lbl_80361684[0xbc];

void mapHeapSwapRunChild(s8 *arg0) {
    heapDestroyCurrent();
    heapCreate(lbl_80361684 + 0xA6, heapArenaFreeSize(), lbl_80361684);
#if TARGET_PC
    spriteCreateActive(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x54)), arg0);
#else
    spriteCreateActive(M2C_FIELD(arg0, s32 *, 0x54), arg0);
#endif
}
