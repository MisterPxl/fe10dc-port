#include "game/names.h"
/* prepCaptionBarBuildUnlessAction81: sortie-menu command: when the shared command byte (lbl_803CA870+0xC) is 0x81, jump to proc label
   0x27; otherwise add the help bar (id -0x1000, second line on) like the prepOutfitBackdropWindowBuild family, call armyListMoveFlaggedLast and
   end the proc.
   Exact (check_func.py --symbol-map prepCaptionBarBuildUnlessAction81.symbols.json --strict-references); help bar class in hb316.h. */
#include "game/helpbar.h"
#pragma auto_inline off
typedef unsigned char u8;
extern "C" {
extern char lbl_80361F9C[];
extern int lbl_803CA870[];
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskInsertEntry(void*, void*);
void nodeUnblock(void*);
void procScriptGotoState(void*, int);
void armyListMoveFlaggedLast(void);
}

extern "C" void prepCaptionBarBuildUnlessAction81(void* proc) {
    switch (((u8*)lbl_803CA870)[0xc]) {
    case 0x81:
        procScriptGotoState(proc, 0x27);
        break;
    default: {
        HbHelpBar* b = new HbHelpBar(0x316);
        int one = 1;
        b->id = -0x1000;
        b->s.w[3] = one;
        b->a64 = lbl_80361F9C + 0x6f;
        b->flags |= 0x10;
        b->a60 = 0;
        b->a28 = 8;
        uiSlideTaskInsertEntry(proc, b);
        HbHelpBar* h = (HbHelpBar*)uiTaskWindowFindById(proc, -0x1000, 0);
        if (h != 0) h->a60 = one;
        armyListMoveFlaggedLast();
        nodeUnblock(proc);
        break;
    }
    }
}
