#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procScriptGotoState(void *, int);
#else
M2C_UNK procScriptGotoState();
#endif
M2C_UNK cameraUnlock();
extern u8 lbl_803CA870[0x130];

void reinforceProcStep4(s8 *arg0) {
    cameraUnlock();
    switch ((s32) M2C_FIELD(lbl_803CA870, u8 *, 0xC)) { /* irregular */
    case 0x81:
        procScriptGotoState(arg0, 0xBU);
        return;
    case 0x80:
        procScriptGotoState(arg0, M2C_FIELD(arg0, u8 *, 0x54));
        return;
    }
}
