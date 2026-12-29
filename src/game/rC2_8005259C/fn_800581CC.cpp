#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

#if TARGET_PC
typedef struct Obj4C_fn_800581CC {
    u8 pad0[0x4c];
    FE10_P32(void) p4c;
} Obj4C_fn_800581CC;
#else
typedef struct Obj4C_fn_800581CC {
    u8 pad0[0x4c];
    void* p4c;
} Obj4C_fn_800581CC;
#endif
extern "C" void procHoldCountDecIfPresent(Obj4C_fn_800581CC* p) {
    if (p->p4c) {
        procChildCountDec(p->p4c);
    }
}

#if TARGET_PC
typedef struct Obj4C_fn_800581E0 {
    u8 pad0[0x4c];
    FE10_P32(void) p4c;
} Obj4C_fn_800581E0;
#else
typedef struct Obj4C_fn_800581E0 {
    u8 pad0[0x4c];
    void* p4c;
} Obj4C_fn_800581E0;
#endif
extern "C" void procHoldCountIncIfPresent(Obj4C_fn_800581E0* p) {
    if (p->p4c) {
        procChildCountInc(p->p4c);
    }
}
