#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32
#if TARGET_PC
*
#endif
saveHeaderDataPtr(
#if TARGET_PC
s8 *arg0
#else
s32 arg0
#endif
) {
    return arg0 + 0x70;
}
