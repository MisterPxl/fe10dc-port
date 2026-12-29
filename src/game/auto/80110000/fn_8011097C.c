#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
/* Host: SFXC string pointer, not s32 */
s32 classTagBitFromName(const char*);

void classTagsAddByName(u16 *arg0, const char* arg1) {
    *arg0 |= classTagBitFromName(arg1);
}
#else
s32 classTagBitFromName();

void classTagsAddByName(u16 *arg0, s32 arg1) {
    *arg0 |= classTagBitFromName(arg1);
}
#endif
