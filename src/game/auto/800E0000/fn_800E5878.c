#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void effectAimAtPair(void *, void *, void *);
#else
void effectAimAtPair(int, int, int);
#endif
void effectAimAtUnit(
#if TARGET_PC
void *a, void *b
#else
int a, int b
#endif
) { effectAimAtPair(a, 0, b); }
