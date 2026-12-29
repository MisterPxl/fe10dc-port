#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern u8 lbl_8041EDE8[0xd0];
extern s8 *lbl_804CA900;

void matrixStackInit(void) {
    lbl_804CA900 = lbl_8041EDE8 + 0xD0;
}
