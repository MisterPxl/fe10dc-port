#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK fn_80320D68();
M2C_UNK fn_80320E24();
extern u8 systemPowerButtonCallback[0x18];
extern u8 systemResetButtonCallback[0x18];
extern s16 lbl_804CA3C8;

void systemButtonCallbacksInstall(void) {
    lbl_804CA3C8 = -1;
    fn_80320E24(systemPowerButtonCallback);
    fn_80320D68(systemResetButtonCallback);
}
