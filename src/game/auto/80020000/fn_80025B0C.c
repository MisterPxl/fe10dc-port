#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void mapMainGoto(int);
FE10_PROTO void nodeTableDestroyByName(char *);
#else
M2C_UNK mapMainGoto();
M2C_UNK nodeTableDestroyByName();
#endif
M2C_UNK facesReleaseAll();
#if TARGET_PC
FE10_PROTO void gameControllerSetWord60(int);
#else
M2C_UNK gameControllerSetWord60();
#endif
M2C_UNK soundSilenceAll();
s8 * saveGameBlockAddress();
extern u8 lbl_80379288[0xb];

s32 menuSelectMapReset(void) {
    s8 *temp_r3;

    temp_r3 = saveGameBlockAddress();
    M2C_FIELD(temp_r3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x40) & 0xFFFFFFC7);
    soundSilenceAll();
    facesReleaseAll();
    gameControllerSetWord60(5);
    mapMainGoto(6);
    nodeTableDestroyByName(lbl_80379288);
    return 5;
}
