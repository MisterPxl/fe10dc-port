#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void unitModelSetAnimSpeed(void *, float);
#else
M2C_UNK unitModelSetAnimSpeed();
#endif
#if TARGET_PC
FE10_PROTO void unitAnimRecordStart(void *, s32, s32, s32, void *);
#else
void unitAnimRecordStart(s32, s32, s32, s32, s32);
#endif
extern f32 lbl_804CDB4C;
extern f32 lbl_804CDB94;

void procMuBumpAnimStart(s8 *arg0) {
    s32 t = M2C_FIELD(arg0, s8 *, 0x6A);
#if TARGET_PC
    unitAnimRecordStart(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)), t, 8, 0, 0);
#else
    unitAnimRecordStart(M2C_FIELD(arg0, s32 *, 0x30), t, 8, 0, 0);
#endif
    if ((s32) M2C_FIELD(arg0, u8 *, 0x6C) != 0) {
#if TARGET_PC
        unitModelSetAnimSpeed(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)), lbl_804CDB94);
#else
        unitModelSetAnimSpeed(M2C_FIELD(arg0, s32 *, 0x30), lbl_804CDB94);
#endif
        return;
    }
#if TARGET_PC
    unitModelSetAnimSpeed(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)), lbl_804CDB4C);
#else
    unitModelSetAnimSpeed(M2C_FIELD(arg0, s32 *, 0x30), lbl_804CDB4C);
#endif
}

