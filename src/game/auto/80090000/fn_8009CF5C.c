#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void filePreloadByName(char *, int);
#else
M2C_UNK filePreloadByName();
#endif
extern u8 lbl_80364A70[0x98];

void startupScriptPreload(void) {
    filePreloadByName(lbl_80364A70, 0xC00);
}
