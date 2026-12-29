#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK __register_global_object();
#if TARGET_PC
FE10_PROTO void archiveReaderInit(void *);
#else
M2C_UNK archiveReaderInit();
#endif
extern u8 archiveObjectDtor[0xa4];
extern u8 lbl_8041ED10[0xc];
extern u8 lbl_8041ED1C[0xcc];

void archiveObjectStaticInit(void) {
    archiveReaderInit(lbl_8041ED1C);
    __register_global_object(lbl_8041ED1C, archiveObjectDtor, lbl_8041ED10);
}
