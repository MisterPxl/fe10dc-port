#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void filePreloadByName(char *, int);
#else
void filePreloadByName(int, int);
#endif
void soundFilePreloadThunk(
#if TARGET_PC
char *a /* host: a file name pointer (main passes a string table entry) */
#else
int a
#endif
) { filePreloadByName(a, 0x880); }
