#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * sallyProcStart(void *);
FE10_PROTO void * nodeTableFindByName(char *);
#else
M2C_UNK sallyProcStart(M2C_UNK);
M2C_UNK nodeTableFindByName();
#endif
extern u8 lbl_80364C1C[0x424];

s32 scriptTutorialSallyCreate(void) {
    sallyProcStart(nodeTableFindByName(lbl_80364C1C + 0x2D));
    return 1;
}
