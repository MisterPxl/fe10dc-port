#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void streamReadBytes(char *, int, void*); extern u8 lbl_804CB8D0[0x4];
#else
void streamReadBytes(int, int, void*); extern u8 lbl_804CB8D0[0x4];
#endif
#if TARGET_PC
void saveReadTimestampWord(char *a) /* host: stream pointer */
#else
void saveReadTimestampWord(int a)
#endif
{ streamReadBytes(a, 8, lbl_804CB8D0); }
