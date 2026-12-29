#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int scriptRegisterCommand(char *, void *, unsigned char);
#else
M2C_UNK scriptRegisterCommand();
#endif
extern u8 scriptTfxTstSignal[0x28];
extern u8 lbl_8036EA60[0xd];

void scriptRegisterTfxTstSignal(void) {
    scriptRegisterCommand(lbl_8036EA60, scriptTfxTstSignal, 0);
}
