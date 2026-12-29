#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void nodeTableDestroyByScript(void *);
FE10_PROTO void * nodeTableFirstResultForScript(void *, void *(*)(void *, void *), void *);
#else
M2C_UNK nodeTableDestroyByScript();
M2C_UNK nodeTableFirstResultForScript();
#endif
extern u8 muEffectNodeFreeUnlessFlagged[0x3c];
extern u8 lbl_80384218[0x24];
extern u8 lbl_80384278[0x50];

void effectsClearUnkept(void) {
    nodeTableFirstResultForScript(lbl_80384278, muEffectNodeFreeUnlessFlagged, 0);
    nodeTableDestroyByScript(lbl_80384218);
}
