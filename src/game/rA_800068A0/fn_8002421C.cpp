#include "game/names.h"
/* reinforceSelectDone: Sally menu step: if the pending command byte lbl_803CA870[0xC] is 0x81, jumps the proc to
   label 11; otherwise resumes the child proc, re-adds the help bar, refreshes and ends this proc.
   Exact (check_func.py --symbol-map reinforceSelectDone.symbols.json --strict-references). */
#include "game/rA_800068A0/types.h"
#include "game/helpbar.h"

extern "C" {
#if TARGET_PC
struct Mnu { u8 pad[0x50]; FE10_P32(void) p50; };
#else
struct Mnu { u8 pad[0x50]; void* p50; };
#endif
extern char lbl_80361118[];
extern void* uiTaskWindowFindById(void*, int, int);
extern void uiSlideTaskInsertEntry(void*, void*);
extern void procChildCountDec(void*);
extern void nodeUnblock(void*);
extern u32 lbl_803CA870[];
extern void procScriptGotoState(void*, int);
extern void reinforceChosenUnitsFirst(void);
}

static inline void addHelp(Mnu* p) {
    HbHelpBar* b = new HbHelpBar(0x316);
    int one = 1;
    HbHelpBar* x;
    b->id = -0x1000;
    b->s.w[3] = one;
    b->a64 = lbl_80361118;
    b->flags |= 0x10;
    b->a60 = 0;
    b->a28 = 8;
    uiSlideTaskInsertEntry(p, b);
    x = (HbHelpBar*)uiTaskWindowFindById(p, -0x1000, 0);
    if (x != 0) x->a60 = one;
}

extern "C" {
void reinforceSelectDone(Mnu* p) {
    switch (((u8*)lbl_803CA870)[0xC]) {
    case 0x81:
        procScriptGotoState(p, 0xB);
        break;
    default:
        procChildCountDec(p->p50);
        addHelp(p);
        reinforceChosenUnitsFirst();
        nodeUnblock(p);
        break;
    }
}
}
