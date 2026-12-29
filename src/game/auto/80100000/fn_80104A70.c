#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void nodeDestroy(void*, void*);
s32 unitProcNodeSameUnitDestroy(u8 *arg0, u8 *arg1) {
    if (*(u32*)(arg0 + 0x30) == *(u32*)(arg1 + 0x30)) {
        nodeDestroy(arg0, arg1);
    }
    return 0;
}
