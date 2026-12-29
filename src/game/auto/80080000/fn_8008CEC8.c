#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
#if TARGET_PC
FE10_PROTO unsigned char widescreenFlagGet(void); FE10_PROTO void filePreloadByName(s8 *, int, ...); s8 * saveSystemBlockAddress();
#else
FE10_PROTO unsigned char widescreenFlagGet(void); void filePreloadByName(s32, int, void*); s8 * saveSystemBlockAddress();
#endif
#else
s32 widescreenFlagGet(); void filePreloadByName(s32, int, void*); s8 * saveSystemBlockAddress();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_80381300[6][2];
#else
extern s32 lbl_80381300[6][2];
#endif
void screenAdjustPicturePreload(void){ s32 i = widescreenFlagGet(); filePreloadByName(lbl_80381300[*(s8*)(saveSystemBlockAddress()+0x1BC8)][i], 0, lbl_80381300); }
