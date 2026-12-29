#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
typedef struct { u16 a; u16 c : 8; u16 b : 8; } BF; /* b = the high byte */
#else
typedef struct { u16 a; u16 b : 8; u16 c : 8; } BF;
#endif
void unitStatusClearKeepItemTimers(BF *p) {
    p->a = (u32)p->a & 0xFFFF0000;
    p->b = 0;
}
