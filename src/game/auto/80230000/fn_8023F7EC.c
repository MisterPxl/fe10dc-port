#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
/* Host: name is a pointer. +0x50: FE::flags (rI fn_fe.h, Wii layout). Atomic: the loader thread
   sets its "loaded" bit in the same word, and a plain read and write back could drop it. */
u8* fileTableFindByName(const char*);
s32 fileTableSetFlags(const char* a, s32 arg1) {
    u8 *t = fileTableFindByName(a);
    s32 r;
    if (t != NULL) {
        r = __atomic_or_fetch((s32*)(t + 0x50), arg1, __ATOMIC_SEQ_CST);
    } else {
        r = 0;
    }
    return r;
}
#else
u8* fileTableFindByName(int);
s32 fileTableSetFlags(int a, s32 arg1) {
    u8 *t = fileTableFindByName(a);
    s32 r;
    if (t != NULL) {
        r = *(s32*)(t + 0x50) | arg1;
        *(s32*)(t + 0x50) = r;
    } else {
        r = 0;
    }
    return r;
}
#endif
