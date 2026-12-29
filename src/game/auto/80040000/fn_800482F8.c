#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void doorChestFlagsExpandAll(unsigned char *);
#else
M2C_UNK doorChestFlagsExpandAll();
#endif

void actionDoorChestChoiceStore(s8 *arg0, u8 *arg1) {
    M2C_FIELD(arg0, u8 *, 0x17) = (u8) *arg1;
    doorChestFlagsExpandAll(arg0 + 0x17);
}
