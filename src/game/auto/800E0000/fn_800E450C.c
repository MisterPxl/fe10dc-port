#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void nodeDestroy(void*);
s32 muEffectNodeFreeUnlessFlagged(u8 *arg0) {
#if TARGET_PC
    if (*(s32*)(((u8*)fe10_p32(*(u32*)(arg0 + 0x30))) + 0x18) & 0x08000000)
#else
    if (*(s32*)(*(u8**)(arg0 + 0x30) + 0x18) & 0x08000000)
#endif
    {
        return 0;
    }
    nodeDestroy(arg0);
    return 0;
}
