#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern u8 lbl_804CB140;

u8 menuIsActiveReinforceManageItems(void) {
    return (u8) ((lbl_804CB140 - 0x83) == 0);
}
