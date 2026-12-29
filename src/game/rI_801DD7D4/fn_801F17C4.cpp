#include "game/names.h"
/* helpBarBuild: builds the help bar (0x68 widget, id -0x1000) of the unit-list screen, enables its second
   line in the two special modes and clears the shared selection word.
   Exact (check_func.py --symbol-map helpBarBuild.symbols.json --strict-references): needs the real class
   hierarchy in game/helpbar.h. */
#include "game/rI_801DD7D4/types.h"
#include "game/helpbar.h"
#pragma auto_inline off
extern "C" {
extern char lbl_8036F03C[];
extern int lbl_803CA870[];
int sallyProcIsRunning(void);
int reinforceProcIsRunning(void);
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskInsertEntry(void*, void*);
}
extern "C" void helpBarBuild(void* s) {
    HbHelpBar* b = new HbHelpBar;
    int one = 1;
    b->id = -0x1000;
    b->s.w[3] = one;
    b->a64 = lbl_8036F03C;
    b->flags |= 0x10;
    b->a60 = 0;
    b->a28 = 8;
    uiSlideTaskInsertEntry(s, b);
    if (sallyProcIsRunning() != 0 && reinforceProcIsRunning() != 0) {
        HbHelpBar* h = (HbHelpBar*)uiTaskWindowFindById(s, -0x1000, 0);
        if (h != NULL) h->a60 = one;
    }
    lbl_803CA870[1] = 0;
    if (sallyProcIsRunning() != 0 || reinforceProcIsRunning() != 0) {
        HbHelpBar* h = (HbHelpBar*)uiTaskWindowFindById(s, -0x1000, 0);
        if (h != NULL) h->a60 = 1;
    }
}
