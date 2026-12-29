#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void scriptTableSlotSet(int, void **);
#else
M2C_UNK scriptTableSlotSet();
#endif
extern u8 lbl_80381058[0x58];

void bootScriptOpcodesInstall(void) {
    scriptTableSlotSet(1, lbl_80381058);
}
