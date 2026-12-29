#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
typedef struct { u16 b : 13; u16 a : 3; } BF; /* a = 0xE000, poison */
#else
typedef struct { u16 a : 3; u16 b : 13; } BF;
#endif
void unitStatusClearTopThree(BF *arg0) {
    arg0->a = 0;
}
