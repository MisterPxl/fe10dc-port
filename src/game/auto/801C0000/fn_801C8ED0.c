#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitStatusClearKeepItemTimers(void *);
#else
M2C_UNK unitStatusClearKeepItemTimers();
#endif
extern u8 lbl_803C8E80[0x1648];

void battleSlotsClear(void) {
    unitStatusClearKeepItemTimers(lbl_803C8E80 + 0x5B0);
#if TARGET_PC
    unitStatusClearKeepItemTimers(((s8 *)fe10_p32((u32)M2C_FIELD(lbl_803C8E80, s32 *, 0x890)) + 0x110));
#else
    unitStatusClearKeepItemTimers(M2C_FIELD(lbl_803C8E80, s32 *, 0x890) + 0x110);
#endif
}
