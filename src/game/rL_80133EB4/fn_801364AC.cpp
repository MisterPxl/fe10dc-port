#include "game/names.h"
#include "game/rL_80133EB4/types.h"
struct Color { u8 r, g, b, a; };
struct Lit2 { u8 pad[4]; Color c; u8 pad8[0x14 - 8]; Vec dir; };
struct Li { u8 pad[2]; Color c; };
struct MM { u8 pad[0xE4]; u8 xe4[0x30]; };
struct Mtx { f32 m[12]; };
extern "C" {
extern Color lbl_80413BF8[4];
extern Color lbl_80413BE8[4];
extern s16 lbl_804CB840, lbl_804CB842, lbl_804CB844;
extern void gLightsResetAll(void);
extern void matrixCopyWithoutTranslation(void*, void*);
extern Li* gLightAt(int);
extern Lit2* gLightAllocate(Li*, int);
extern void gLightDirectionsBuild(Li*, Mtx*);
extern void gLightArrayCopy(Li*, Li*);

static inline void SetL(Li* l, Color c) { l->c = c; }
static inline void SetD(Lit2* r, Color c) { r->c = c; }
static inline Vec Dir() { Vec v; v.x = lbl_804CB840; v.y = lbl_804CB842; v.z = lbl_804CB844; return v; }
static inline void SetV(Lit2* r, Vec v) { r->dir = v; }

void sceneryLightsInit(MM* mm) {
    Mtx m;
    gLightsResetAll();
    matrixCopyWithoutTranslation(mm->xe4, &m);
    Li* l = gLightAt(0);
    if (l) {
        SetL(l, lbl_80413BF8[0]);
        Lit2* r = gLightAllocate(l, 1);
        SetV(r, Dir());
        SetD(r, lbl_80413BE8[0]);
        gLightDirectionsBuild(l, &m);
    }
    l = gLightAt(1);
    if (l) {
        SetL(l, lbl_80413BF8[1]);
        Lit2* r = gLightAllocate(l, 1);
        SetV(r, Dir());
        SetD(r, lbl_80413BE8[1]);
        gLightDirectionsBuild(l, &m);
        if (gLightAt(2)) gLightArrayCopy(gLightAt(1), gLightAt(2));
    }
    l = gLightAt(3);
    if (l) { Color w = {0xFF, 0xFF, 0xFF, 0xFF}; /* template lbl_804CDE88 */ l->c = w; }
}
}
