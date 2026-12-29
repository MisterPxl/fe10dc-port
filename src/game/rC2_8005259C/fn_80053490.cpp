#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void fn_80053490(void* p) {
    switch (lbl_803CA870.b0c) {
    case 0x33:
    case 0x34:
        fn_80083DC4(p, 8);
        return;
    }
    fn_800466B4(&lbl_803CA870, p);
}

extern "C" void fn_800534C8(void) {
    fn_8004559C(&lbl_803CA870, 1);
}

#if TARGET_PC
extern "C" int fe10_rewind_pending(void);   /* port/rvl-extra/rewind.cpp */
#endif
extern "C" void fn_800534D8(void* p) {
    u64 f;
    Unit2* u = (Unit2*)lbl_803CA870.unit;
    f = u->flags108;
    if (!(f & 1)) {
        u->flags108 = f | 1;
#if TARGET_PC
        /* Rewind: the lord fell in this action; without a unit left to act the phase would end here
           and the whole enemy phase (and a win by turns) came before the rewind's free cursor */
        if (fe10_rewind_pending()) return;
#endif
        if (fn_80060728(&lbl_803CAB38)->c2 != 0 ||
            (fn_80060728(&lbl_803CAB38)->b18 != 1 && fn_80067880(0) == 0)) {
            fn_80193014();
            fn_80081A90(p);
        }
    }
}
