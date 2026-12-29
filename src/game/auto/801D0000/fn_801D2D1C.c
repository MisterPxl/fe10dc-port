#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void procHoldCountInc(void *);
FE10_PROTO void * rectNodeFindByName(char *);
FE10_PROTO void fileMenuSpawnSave(void *, ...);
FE10_PROTO void procLockInc(void *);
#else
M2C_UNK procHoldCountInc();
M2C_UNK rectNodeFindByName();
M2C_UNK fileMenuSpawnSave();
M2C_UNK procLockInc();
#endif
extern u8 lbl_803CAB38[0x988];

void procBaseSaveEnterHold(s8 *arg0) {
#if TARGET_PC
    procHoldCountInc(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x4C)));
#else
    procHoldCountInc(M2C_FIELD(arg0, s32 *, 0x4C));
#endif
    if (M2C_FIELD(arg0, s32 *, 0x40) != 0) {
#if TARGET_PC
        procHoldCountInc(rectNodeFindByName(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x40))));
#else
        procHoldCountInc(rectNodeFindByName(M2C_FIELD(arg0, s32 *, 0x40)));
#endif
    }
    procLockInc(arg0);
    M2C_FIELD(lbl_803CAB38, s8 *, 0x9C) = 1;
    fileMenuSpawnSave(arg0, lbl_803CAB38);
}

