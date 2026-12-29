#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void scriptVmRun(s8 *);
#if TARGET_PC
/* host: the stack pointer at +0x18 is a 32-bit slot (event VM state, Wii layout) */
s32 scriptVmRunAndPop(s8 *a){ s32 *t; if (*(s32*)(a+0xC) == 0) return 0; scriptVmRun(a); t = (s32 *)fe10_p32(*(u32*)(a+0x18)) - 1; *(u32*)(a+0x18) = fe10_c32(t); return *t; }
#else
s32 scriptVmRunAndPop(s8 *a){ s32 *t; if (*(s32*)(a+0xC) == 0) return 0; scriptVmRun(a); t = *(s32**)(a+0x18) - 1; *(s32**)(a+0x18) = t; return *t; }
#endif
