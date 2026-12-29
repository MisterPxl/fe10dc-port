#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
extern s8 lbl_803CAB38[0x988];
s32 nodeOpSetGameStateByte(s8 *a) {
#if TARGET_PC
    /* host: a is a Wii-layout Proc; Proc.cur (+4) is a 32-bit slot (lwz/stw) */
    u32 *p = (u32 *)fe10_p32(*(u32 *)(a + 4)); u32 v = *p >> 16; lbl_803CAB38[0x9C] = v; *(u32 *)(a + 4) = fe10_c32((const void *)(p + 1)); return 1;
#else
    u32 **pp = (u32**)(a+4); u32 v = **pp >> 16; lbl_803CAB38[0x9C] = v; *pp = *pp + 1; return 1;
#endif
}
