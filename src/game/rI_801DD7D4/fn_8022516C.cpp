#include "game/names.h"
/* eduSkillTitleBarsBuild (round 19): builds the title bar (0x50 widget, id 0x80) and the help bar of a screen and
   sets the help text. Same shape as eduExpHeaderAndHelpBuild with another string table.
   Exact (check_func.py --symbol-map eduSkillTitleBarsBuild.symbols.json --strict-references): help bar via game/helpbar.h. */
#include "game/helpbar.h"
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_8038CA50[], lbl_8038CA18[];
int sallyProcIsRunning(void);
int reinforceProcIsRunning(void);
void* uiTaskWindowFindById(void*, int, int);
extern char lbl_80371CCC[];
extern char lbl_80371E1C[];
extern char lbl_803712F8[];
}
#if TARGET_PC
struct WA { WF w; FE10_P32(const char) a40; s16 a44; u8 a46; };
#else
struct WA { WF w; const char* a40; s16 a44; u8 a46; };
#endif
#if TARGET_PC
struct Sc { u8 p[0x5c]; FE10_P32(WA) a5c; };
#else
struct Sc { u8 p[0x5c]; WA* a5c; };
#endif
static inline WA* newA(void) {
    WA* a = (WA*)fn_80079150(0x50);
    if (a != NULL) {
        wfInit(&a->w, 0x10, 0x13, 0x250, 0x3b, 0x240, 0x28, 0x1c2, 0x10);
        a->w.vt = lbl_8038CA50;
        a->a40 = 0;
        a->a44 = 0x20;
        a->a46 = 0;
        ((VO0N*)a)->v2C();
        a->w.vt = lbl_8038CA18;
        ((VO0N*)a)->v2C();
    }
    return a;
}
static inline void setHelp(void* s, const char* const& t) {
    HbHelpBar* h = (HbHelpBar*)uiTaskWindowFindById(s, -0x1000, 0);
    if (h != NULL) h->a64 = t;
}
extern "C" {
void eduSkillTitleBarsBuild(Sc* s) {
    {
        WA* r = newA();
        s->a5c = r;
        if (r != NULL) r->w.rc++;
    }
    s->a5c->w.id = 0x80;
    s->a5c->w.a28 = 8;
    s->a5c->a40 = lbl_80371E1C;
    uiSlideTaskInsertEntry(s, s->a5c);
    {
        HbHelpBar* b = new HbHelpBar;
        int one = 1;
        b->id = -0x1000;
        b->s.w[3] = one;
        b->a64 = lbl_80371E1C + 0x18;
        b->flags |= 0x10;
        b->a60 = 0;
        b->a28 = 8;
        uiSlideTaskInsertEntry(s, b);
        if (sallyProcIsRunning() != 0 && reinforceProcIsRunning() != 0) {
            HbHelpBar* h = (HbHelpBar*)uiTaskWindowFindById(s, -0x1000, 0);
            if (h != NULL) h->a60 = one;
        }
    }
    setHelp(s, lbl_80371E1C + 0x19);
}
}
