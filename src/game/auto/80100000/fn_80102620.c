#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitAnimFilesPreloadByName(void *, char *);
#else
M2C_UNK unitAnimFilesPreloadByName();
#endif
extern u8 lbl_80367D50[0x140];

void procMuDeadPreload(s8 *arg0) {
#if TARGET_PC
    unitAnimFilesPreloadByName(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)), lbl_80367D50 + 0x11C);
#else
    unitAnimFilesPreloadByName(M2C_FIELD(arg0, s32 *, 0x30), lbl_80367D50 + 0x11C);
#endif
}
