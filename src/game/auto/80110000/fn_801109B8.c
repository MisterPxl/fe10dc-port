#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int classTagBitFromName(char *);
#else
s32 classTagBitFromName();
#endif

s32 classTagsHaveByName(
#if TARGET_PC
u16 *arg0, char *arg1
#else
u16 *arg0, s32 arg1
#endif
) {
    return (*arg0 & classTagBitFromName(arg1)) != 0;
}
