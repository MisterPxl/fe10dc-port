#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * nodeTableFindByName(char *);
FE10_PROTO void * basesProcCreate(void *);
#else
M2C_UNK nodeTableFindByName();
M2C_UNK basesProcCreate(M2C_UNK);
#endif
extern u8 lbl_80364C1C[0x424];

s32 scriptTutorialBaseCreate(void) {
    basesProcCreate(nodeTableFindByName(lbl_80364C1C + 0x2D));
    return 1;
}
