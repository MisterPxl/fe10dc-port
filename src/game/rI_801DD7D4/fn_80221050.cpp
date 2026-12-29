#include "game/names.h"
/* eduExpSelectUnitStep (round 19): state step of the unit-detail screen: waits for the fade counter, then builds
   the help bar, refreshes the unit's derived stats, attaches the four panels and drops the temporary
   widget at 0x58 unless it is still busy, plays the open sound and moves to state 4.
   Exact (check_func.py --symbol-map eduExpSelectUnitStep.symbols.json --strict-references): help bar via game/helpbar.h. */
#include "game/helpbar.h"
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
extern char lbl_80371CCC[];
extern int lbl_803CA870[];
int sallyProcIsRunning(void);
int reinforceProcIsRunning(void);
void* uiTaskWindowFindById(void*, int, int);
void procScriptGotoState(void*, int);
#if TARGET_PC
FE10_PROTO int unitEffectiveMaxHp(p32arg);
FE10_PROTO void unitSetHp(p32arg, s16);
#else
int unitEffectiveMaxHp(int);
void unitSetHp(int, s16);
#endif
void uiFadeTaskCreate(void*, void*, int);
int eduExpPanelCostEnough(void*);
void soundSfxStart(const char*, f32);
}
#if TARGET_PC
class RO { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } int rc; };
#else
class RO { public: virtual void destroy(int); int rc; };
#endif
struct Tmp { u8 p[0x48]; int a48; };
#if TARGET_PC
struct Sc { u8 p[0x44]; int a44; FE10_P32(void) a48; FE10_P32(void) a4c; FE10_P32(void) a50; FE10_P32(void) a54; FE10_P32(RO) a58; };
#else
struct Sc { u8 p[0x44]; int a44; void* a48; void* a4c; void* a50; void* a54; RO* a58; };
#endif
static inline void release(RO*& r) {
    RO* p = r;
    if (p != NULL) {
        if (--p->rc == 0) {
            if (p != NULL) p->destroy(1);
        }
        r = NULL;
    }
}
extern "C" void eduExpSelectUnitStep(Sc* s) {
    if (s->a44 > 0) {
        procScriptGotoState(s, 0xb);
    } else {
        int u = lbl_803CA870[0];
        HbHelpBar* b = new HbHelpBar;
        int one = 1;
        b->id = -0x1000;
        b->s.w[3] = one;
        b->a64 = lbl_80371CCC + 0x18;
        b->flags |= 0x10;
        b->a60 = 0;
        b->a28 = 8;
        uiSlideTaskInsertEntry(s, b);
        if (sallyProcIsRunning() != 0 && reinforceProcIsRunning() != 0) {
            HbHelpBar* h = (HbHelpBar*)uiTaskWindowFindById(s, -0x1000, 0);
            if (h != NULL) h->a60 = one;
        }
        unitSetHp(u, unitEffectiveMaxHp(u));
        ((Tmp*)s->a58)->a48 = 0;
        uiSlideTaskInsertEntry(s, s->a54);
        uiFadeTaskCreate(s, s->a54, 0);
        uiSlideTaskInsertEntry(s, s->a48);
        uiFadeTaskCreate(s, s->a48, 0);
        uiSlideTaskInsertEntry(s, s->a4c);
        uiFadeTaskCreate(s, s->a4c, 0);
        uiSlideTaskInsertEntry(s, s->a50);
        uiFadeTaskCreate(s, s->a50, 0);
        if (eduExpPanelCostEnough(s->a58) == 0) {
#if TARGET_PC
            release(fe10_ref(s->a58));
#else
            release(s->a58);
#endif
            soundSfxStart(lbl_80371CCC + 0x65, 0.0f);
            procScriptGotoState(s, 4);
        }
    }
}
