#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 fn_8031F6BC();
extern u8 lbl_8042A470[0x4328];

s32 saveWorkerThreadIsDone(void) {
    return fn_8031F6BC(lbl_8042A470) != 0;
}
