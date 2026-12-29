#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * nodeTableFirstResultForScript(void *, void *(*)(void *, void *), void *);
#else
M2C_UNK nodeTableFirstResultForScript();
#endif
extern u8 postEffectFindByTag[0x18];
extern u8 lbl_80387B68[0x20];

void
#if TARGET_PC
*
#endif
postEffectFindByTagNumber(s16 arg0) {
    s16 sp8;

    sp8 = arg0;
#if TARGET_PC
    return nodeTableFirstResultForScript(lbl_80387B68, postEffectFindByTag, &sp8);
#else
    nodeTableFirstResultForScript(lbl_80387B68, postEffectFindByTag, &sp8);
#endif
}
