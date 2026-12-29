#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void mapPositionSet(void *, float, float);
FE10_PROTO void unitAnimModeApply(void *, int);
#else
M2C_UNK mapPositionSet();
M2C_UNK unitAnimModeApply();
#endif
extern f32 lbl_804CDB50;

void procMuShoveEnd(s8 *arg0) {
    if ((s32) M2C_FIELD(arg0, u8 *, 0x48) == 0) {
#if TARGET_PC
        unitAnimModeApply(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)), -1);
#else
        unitAnimModeApply(M2C_FIELD(arg0, s32 *, 0x30), -1);
#endif
    }
#if TARGET_PC
    mapPositionSet(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)), lbl_804CDB50 + (f32) M2C_FIELD(arg0, s32 *, 0x40), lbl_804CDB50 + (f32) M2C_FIELD(arg0, s32 *, 0x44));
#else
    mapPositionSet(M2C_FIELD(arg0, s32 *, 0x30), lbl_804CDB50 + (f32) M2C_FIELD(arg0, s32 *, 0x40), lbl_804CDB50 + (f32) M2C_FIELD(arg0, s32 *, 0x44));
#endif
}
