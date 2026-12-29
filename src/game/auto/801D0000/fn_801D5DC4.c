#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s8 * saveSystemBlockAddress();
#if TARGET_PC
FE10_PROTO extern void *lbl_8038C244[7];
#else
extern s32 lbl_8038C244[7];
#endif
s32
#if TARGET_PC
*
#endif
basesRectFileNameByLanguage(void){ return lbl_8038C244[*(s8*)(saveSystemBlockAddress()+0x1BC8)]; }
