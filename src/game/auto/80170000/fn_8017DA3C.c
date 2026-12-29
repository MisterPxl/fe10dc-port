#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void streamWriteBytes(char *, int, void*);
#else
void streamWriteBytes(int, int, void*);
#endif
extern u8 lbl_804CB8D0[0x4];
#if TARGET_PC
void saveWriteTimestampWord(char *a) /* host: stream pointer */
#else
void saveWriteTimestampWord(int a)
#endif
{ streamWriteBytes(a, 8, lbl_804CB8D0); }
