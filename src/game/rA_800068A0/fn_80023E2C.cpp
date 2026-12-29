#include "game/names.h"
/* reinforceItemListDone: Sally menu step: re-adds the help bar (0x68 widget, id -0x1000, line 2 on), resumes the
   child proc in p50 and ends this proc.
   Exact (check_func.py --symbol-map reinforceItemListDone.symbols.json --strict-references). */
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
void reinforceItemListDone(Mnu* p) {
    addHelp(p);
    procChildCountDec(p->p50);
    nodeUnblock(p);
}
}
