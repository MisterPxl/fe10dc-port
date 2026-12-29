#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s8 * effectTaskFindById(int);
void effectFadeOutStart(s8*, int);
#if TARGET_PC
void effectHandPowderFadeOut(void){ s8 *r = effectTaskFindById(3); if (r != NULL) { effectFadeOutStart(r, -1); *(s16*)(((s8*)fe10_p32(*(u32*)(r+0x30)))+4) = 0; } }
#else
void effectHandPowderFadeOut(void){ s8 *r = effectTaskFindById(3); if (r != NULL) { effectFadeOutStart(r, -1); *(s16*)(*(s8**)(r+0x30)+4) = 0; } }
#endif
