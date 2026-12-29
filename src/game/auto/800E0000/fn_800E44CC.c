#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * nodeTableFirstResultForScript(void *, void *(*)(void *, void *), void *);
#else
s32 nodeTableFirstResultForScript();
#endif
extern u8 effectTaskNotKeptFilter[0x18];
extern u8 lbl_80384278[0x50];

s32 effectTasksAnyActive(void) {
    return nodeTableFirstResultForScript(lbl_80384278, effectTaskNotKeptFilter, 0) != 0;
}
