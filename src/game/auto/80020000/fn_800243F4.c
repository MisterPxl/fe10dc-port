#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procScriptGotoState(void *, int);
#else
M2C_UNK procScriptGotoState();
#endif
M2C_UNK procLockDec(s8 *);

void reinforceProcUpdate4(s8 *arg0) {
    procLockDec(arg0);
    procScriptGotoState(arg0, M2C_FIELD(arg0, u8 *, 0x54));
}
