#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * residentFileLoadLinkedFlags(void *, int);
#else
s32 residentFileLoadLinkedFlags();
#endif
M2C_UNK aiSpecialCommandsRegister();
M2C_UNK aiItemTableResolveHandles();
M2C_UNK aiItemIdTableResolveNames();
extern u8 lbl_8036B0D0[0xf];
extern s32 lbl_804CB8C0;

void aiDataOpen(void) {
    lbl_804CB8C0 = residentFileLoadLinkedFlags(lbl_8036B0D0, 0x20);
    aiItemIdTableResolveNames();
    aiItemTableResolveHandles();
    aiSpecialCommandsRegister();
}
