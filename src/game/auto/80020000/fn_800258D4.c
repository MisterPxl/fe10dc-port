#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void mapMainGoto(int);
FE10_PROTO void nodeTableDestroyByName(char *);
FE10_PROTO void gameControllerSetWord60(int);
#else
M2C_UNK mapMainGoto();
M2C_UNK nodeTableDestroyByName();
M2C_UNK gameControllerSetWord60();
#endif
M2C_UNK soundSilenceAll();
M2C_UNK sysMessWinRequestClose();
extern u8 lbl_80361260[0xa8];

void cardStatusQuitMap(void) {
    soundSilenceAll();
    gameControllerSetWord60(5);
    mapMainGoto(6);
    nodeTableDestroyByName(lbl_80361260 + 0x86);
    sysMessWinRequestClose();
}
