#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gameControllerSetWord60(int);
#else
M2C_UNK gameControllerSetWord60();
#endif

void gameControllerSetMode13(void) {
    gameControllerSetWord60(0x13);
}
