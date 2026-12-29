#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gActorTrailRebuildFlaggedParts(void *, int);
FE10_PROTO void gActorTrailRebuildWhole(void *, int);
#else
M2C_UNK gActorTrailRebuildFlaggedParts();
M2C_UNK gActorTrailRebuildWhole();
#endif

void trailRebuildSelect(s8 *arg0, s32 arg1) {
    if (arg1 != 0) {
#if TARGET_PC
        gActorTrailRebuildWhole(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)), 6);
#else
        gActorTrailRebuildWhole(M2C_FIELD(arg0, s32 *, 0x30), 6);
#endif
    } else {
#if TARGET_PC
        gActorTrailRebuildFlaggedParts(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)), 6);
#else
        gActorTrailRebuildFlaggedParts(M2C_FIELD(arg0, s32 *, 0x30), 6);
#endif
    }
    M2C_FIELD(arg0, u8 *, 0x50) = (u8) (M2C_FIELD(arg0, u8 *, 0x50) | 4);
}
