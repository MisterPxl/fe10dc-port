#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void eventClearBuffer(char *);
#else
M2C_UNK eventClearBuffer();
#endif
M2C_UNK battleFieldsReset(void *);

void battleFieldsResetAll(s8 *arg0) {
    battleFieldsReset(arg0);
    battleFieldsReset(arg0 + 0x4A0);
    battleFieldsReset(arg0 + 0x940);
    eventClearBuffer(arg0 + 0xDE0);
    M2C_FIELD(arg0, s32 *, 0x15E8) = 0;
    M2C_FIELD(arg0, s32 *, 0x15EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x15F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x15F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x15F8) = 0;
    M2C_FIELD(arg0, s8 *, 0x15FC) = -1;
    M2C_FIELD(arg0, s8 *, 0x1604) = 0;
}
