#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
extern VO0N* lbl_804CB5B8;
extern char lbl_80371B80[];
extern u8 lbl_803CAB38[];
int unitExpUntilLevelCap(void*);
f32 unitBonusExpCost(void*, int);
f32 gameDataBonusExpGet(void*);
void soundSfxStart(const char*, f32);
u8 unitGetExperience(void*);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxStateLoadTexture(int, u32);
void gfxDepthAdd(f32);
int textLineHeightScaled(f32, int);
const char* messageTextResolve(const char*);
int textWidthEscaped(f32, const char*, int);
void textDrawFormattedSized(f32, f32, int, int, int, int, int, const char*, ...);
int fn_80290D04(char*, int, const char*, ...);
char* strcpy(char*, const char*);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void gfxSetQuadPos(f32, f32);
void gfxSetColourPacked(C4);
void gfxSetQuadCorner1Y(f32);
void gfxAppendText(const char*);
int widescreenFlagGet(void);
int unitCanChangeClass(void*, int, int);
struct Un { u8 p[0xf0]; struct { u8 p[0xfb]; u8 afb; }* af0; u8 pf4[0xa]; s8 afe; };
struct E28 { void* vt; u8 p4[8]; u8 ac, ad; u8 pe[6]; s16 a14; u8 p16[0x12]; };
class EV { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(u32); };
struct Ctx { u8 p[0x2d]; u8 a2d; u8 a2e; u8 p2f[5]; int a34; struct { u8 p[8]; void* a8; }* a38; };
class BO { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; u8 p3c[4]; Un* a40; f32 a44; int a48; E28 e[4]; u8 pec[0]; E28 f; };
static inline f32 cost(Un* u, int k) {
    f32 r;
    if (k == 0) {
        r = 0.0f;
    } else {
        f32 v = unitBonusExpCost(u, k);
        if (v < 1.0f) v = 1.0f;
        r = v;
    }
    return r;
}
static inline BOOL canUp(BO* o) {
    int v = ((const BO*)o)->a48;
    BOOL b = unitExpUntilLevelCap(o->a40) - v > 0;
    if (b) b = gameDataBonusExpGet(lbl_803CAB38) >= cost(o->a40, o->a48 + 1);
    return b;
}
static inline void sfx(void) { soundSfxStart(lbl_80371B80 + 0x95, 0.0f); }
static inline int lvSum(BO* o, Un* u) { int n = o->a48; int k = unitGetExperience(u); return k + n; }
static inline void upLoop(BO* o) {
    while (canUp(o)) {
        o->a44 = gameDataBonusExpGet(lbl_803CAB38) - cost(o->a40, ++o->a48);
        if (lvSum(o, o->a40) % 100 == 0) break;
    }
}
static inline void dnLoop(BO* o) {
    while (o->a48 > 0) {
        o->a44 = gameDataBonusExpGet(lbl_803CAB38) - cost(o->a40, --o->a48);
        if (lvSum(o, o->a40) % 100 == 0) break;
    }
}
void eduExpPanelInput(BO* o) {
    if (!inputBlocked()) {
        int k = lbl_804CB5B8->v3C();
        int q = lbl_804CB5B8->v44();
        if (canUp(o) && (q & 0x800008)) {
            o->a44 = gameDataBonusExpGet(lbl_803CAB38) - cost(o->a40, ++o->a48);
            sfx();
            o->e[0].ad = 1;
            o->e[0].a14 = 0x1e;
        } else if (((const BO*)o)->a48 > 0 && (q & 0x400004)) {
            o->a44 = gameDataBonusExpGet(lbl_803CAB38) - cost(o->a40, --o->a48);
            sfx();
            o->e[1].ad = 1;
            o->e[1].a14 = 0x1e;
        } else if (canUp(o) && (k & 0x200002)) {
            upLoop(o);
            sfx();
            o->e[3].ad = 1;
            o->e[3].a14 = 0x1e;
        } else if (o->a48 > 0 && (k & 0x100001)) {
            dnLoop(o);
            sfx();
            o->e[2].ad = 1;
            o->e[2].a14 = 0x1e;
        }
    }
}
}
