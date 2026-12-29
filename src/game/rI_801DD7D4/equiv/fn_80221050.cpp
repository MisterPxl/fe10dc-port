#include "game/names.h"
/* eduExpSelectUnitStep (round 19): state step of the unit-detail screen: waits for the fade counter, then builds
   the help bar, refreshes the unit's derived stats, attaches the four panels and drops the temporary
   widget at 0x58 unless it is still busy, plays the open sound and moves to state 4. */
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_8038C1C0[];
extern char lbl_80371CCC[];
extern int lbl_803CA870[];
int sallyProcIsRunning(void);
int reinforceProcIsRunning(void);
void* uiTaskWindowFindById(void*, int, int);
void procScriptGotoState(void*, int);
int unitEffectiveMaxHp(int);
void unitSetHp(int, s16);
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
#if TARGET_PC
struct WB { WF w; int a40, a44, a48, a4c; u8 a50; f32 a54; s16 a58, a5a, a5c, a5e; int a60; FE10_P32(const char) a64; };
#else
struct WB { WF w; int a40, a44, a48, a4c; u8 a50; f32 a54; s16 a58, a5a, a5c, a5e; int a60; const char* a64; };
#endif
struct Tmp { u8 p[0x48]; int a48; };
#if TARGET_PC
struct Sc { u8 p[0x44]; int a44; FE10_P32(void) a48; FE10_P32(void) a4c; FE10_P32(void) a50; FE10_P32(void) a54; FE10_P32(RO) a58; };
#else
struct Sc { u8 p[0x44]; int a44; void* a48; void* a4c; void* a50; void* a54; RO* a58; };
#endif
static inline WB* newB(void) {
    WB* b = (WB*)fn_80079150(0x68);
    if (b != NULL) {
        wfInit(&b->w, 0, 400, 0x260, 0x1c0, 0x260, 0x30, 0x78, 0x10);
        b->a40 = 0; b->a44 = 0; b->a48 = 0; b->a4c = 0;
        b->a50 = 1;
        b->a5a = 0; b->a5e = 0;
        b->w.vt = lbl_8038C1C0;
        b->a60 = 0; b->a64 = 0;
        b->a58 = 0x30; b->a5c = 0x30;
        b->a54 = 0.75f;
    }
    return b;
}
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
        WB* b = newB();
        int one = 1;
        b->w.id = -0x1000;
        b->a4c = one;
        b->a64 = lbl_80371CCC + 0x18;
        b->w.flags |= 0x10;
        b->a60 = 0;
        b->w.a28 = 8;
        uiSlideTaskInsertEntry(s, b);
        if (sallyProcIsRunning() != 0 && reinforceProcIsRunning() != 0) {
            WB* h = (WB*)uiTaskWindowFindById(s, -0x1000, 0);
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
