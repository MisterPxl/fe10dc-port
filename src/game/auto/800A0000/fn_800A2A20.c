#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void tipBannerShow(void *, ...);
#else
void tipBannerShow(int, int);
#endif
int scriptTutShow(
#if TARGET_PC
void *a
#else
int a
#endif
) { tipBannerShow(a, 0); return 1; }
