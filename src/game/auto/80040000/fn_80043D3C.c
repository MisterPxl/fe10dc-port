#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK armiesInit();
s8 * saveGameBlockAddress();

void gameOverReinitArmies(void) {
    s8 *temp_r3;

    temp_r3 = saveGameBlockAddress();
    M2C_FIELD(temp_r3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x40) & 0xFFFFFFC7);
    armiesInit();
}
