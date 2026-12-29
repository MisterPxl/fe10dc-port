#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void fn_80079210(void *); FE10_PROTO void uiWindowTaskDestroy(void *, int);
#else
void fn_80079210(s32); void uiWindowTaskDestroy(s32, int);
#endif
#if TARGET_PC   /* destructor: the object comes in as a host pointer */
void* conversationEntryListDtor(void* a, s32 b){ if (a != 0) { uiWindowTaskDestroy(a, 0); if (b > 0) fn_80079210(a); } return a; }
#else
s32 conversationEntryListDtor(s32 a, s32 b){ if (a != 0) { uiWindowTaskDestroy(a, 0); if (b > 0) fn_80079210(a); } return a; }
#endif
