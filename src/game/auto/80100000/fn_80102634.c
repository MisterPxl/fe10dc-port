#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gActorOwnerClip(void *);
FE10_PROTO void procScriptGotoState(void *, int);
FE10_PROTO int animModeIndexByName(char *, ...);
FE10_PROTO void * unitAnimRecordStart(void *, int, int, unsigned short, void *);
#else
s8 * gActorOwnerClip();
M2C_UNK procScriptGotoState();
s32 animModeIndexByName();
M2C_UNK unitAnimRecordStart();
#endif
extern u8 lbl_80367D50[0x140];

void procMuDeadAnimStart(s8 *arg0) {
    s32 temp_r0;
    s32 temp_r3;
    s8 *temp_r3_2;
    s8 *temp_r5;

    temp_r3 = animModeIndexByName(lbl_80367D50 + 0x11C, lbl_80367D50);
#if TARGET_PC
    temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)));
#else
    temp_r5 = M2C_FIELD(arg0, s8 **, 0x30);
#endif
    if (temp_r3 == (s8) M2C_FIELD(temp_r5, u8 *, 0xC7)) {
        procScriptGotoState(arg0, 0);
        return;
    }
    unitAnimRecordStart(temp_r5, temp_r3, 0x10, 0, 0);
#if TARGET_PC
    temp_r3_2 = gActorOwnerClip(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))) + 0x28);
#else
    temp_r3_2 = gActorOwnerClip(M2C_FIELD(arg0, s8 **, 0x30) + 0x28);
#endif
    if (temp_r3_2 == NULL) {
        procScriptGotoState(arg0, 0x63);
        return;
    }
    temp_r0 = (M2C_FIELD(temp_r3_2, s32 *, 0x18) - M2C_FIELD(temp_r3_2, s32 *, 0x14)) - 8;
    M2C_FIELD(arg0, s32 *, 0x3C) = temp_r0;
    if (temp_r0 < 0) {
        M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
}
