#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int animModeIndexByName(char *, ...);
FE10_PROTO void * unitAnimRecordStart(void *, int, int, unsigned short, void *);
#else
s32 animModeIndexByName();
M2C_UNK unitAnimRecordStart();
#endif
extern u8 lbl_80367D50[0x140];

void procMuTackleAnimStart(s8 *arg0) {
    s32 temp_r31;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0x30);
#if TARGET_PC
    unitAnimRecordStart(fe10_i2p(temp_r31), animModeIndexByName(lbl_80367D50 + 0x33, lbl_80367D50), 8, 0, 0);
#else
    unitAnimRecordStart(temp_r31, animModeIndexByName(lbl_80367D50 + 0x33, lbl_80367D50), 8, 0, 0);
#endif
}
