#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
extern char lbl_80371B80[];
extern u8 lbl_803CAB38[];
int unitExpUntilLevelCap(void*);
f32 unitBonusExpCost(void*, int);
f32 gameDataBonusExpGet(void*);
void soundSfxStart(const char*, f32);
u8 unitGetExperience(void*);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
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
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Un { u8 p[0xf0]; struct Un_af0_t { u8 p[0xfb]; u8 afb; }; FE10_P32(Un_af0_t) af0; u8 pf4[0xa]; s8 afe; };
#else
struct Un { u8 p[0xf0]; struct { u8 p[0xfb]; u8 afb; }* af0; u8 pf4[0xa]; s8 afe; };
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct E28 { FE10_P32(void) vt; u8 p4[8]; u8 ac, ad; u8 pe[6]; s16 a14; u8 p16[0x12]; };
#else
struct E28 { void* vt; u8 p4[8]; u8 ac, ad; u8 pe[6]; s16 a14; u8 p16[0x12]; };
#endif
#if TARGET_PC
class EV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C(u32 a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C, a0); } };
#else
class EV { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(u32); };
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Ctx { u8 p[0x2d]; u8 a2d; u8 a2e; u8 p2f[5]; int a34; struct Ctx_a38_t { u8 p[8]; FE10_P32(void) a8; }; FE10_P32(Ctx_a38_t) a38; };
#else
struct Ctx { u8 p[0x2d]; u8 a2d; u8 a2e; u8 p2f[5]; int a34; struct { u8 p[8]; void* a8; }* a38; };
#endif
#if TARGET_PC
class BO { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; u8 p3c[4]; FE10_P32(Un) a40; f32 a44; int a48; E28 e[4]; u8 pec[0]; E28 f; };
#else
class BO { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; u8 p3c[4]; Un* a40; f32 a44; int a48; E28 e[4]; u8 pec[0]; E28 f; };
#endif
static inline BOOL ctxBusy(Ctx* c) { BOOL b = FALSE; if (c->a2d != 0 || c->a2e != 0) b = TRUE; return b; }
static inline void* ctxTop(Ctx* c) { return c->a34 != 0 ? c->a38->a8 : NULL; }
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
static inline s16 gy(BO* o) { return o->ty; }
#define LV d + w0
static inline int ad(int a, int b) { return a + b; }
static inline int ad2(const int& a, const int& b) { return a + b; }
static inline int ad3(s8 a, int b) { return a + b; }
static inline int ad4(int b, s8 a) { return a + b; }
static inline bool dn1(BO* o, int m) { return o->a48 > 0 && m; }
static inline BOOL dn2(BO* o, int m) { BOOL b = o->a48 > 0; if (b) b = m != 0; return b; }
static inline bool dn3(BO* o, int m) { return o->a48 > 0 && m != 0; }
static inline BOOL dn4(BO* o) { return o->a48 > 0; }
static inline f32 costB(Un* u, int k) {
    f32 r;
    if (k == 0) {
        r = 0.0f;
    } else {
        r = unitBonusExpCost(u, k);
        if (r < 1.0f) r = 1.0f;
    }
    return r;
}
static inline f32 costC(Un* u, int k) {
    if (k == 0) return 0.0f;
    f32 v = unitBonusExpCost(u, k);
    if (v < 1.0f) v = 1.0f;
    return v;
}
static inline void upd(BO* o, f32 c) { o->a44 = gameDataBonusExpGet(lbl_803CAB38) - c; }
static inline BOOL canUpB(BO* o) {
    int v = o->a48;
    BOOL b = unitExpUntilLevelCap(o->a40) - v > 0;
    if (b) { f32 c = cost(o->a40, o->a48 + 1); b = gameDataBonusExpGet(lbl_803CAB38) >= c; }
    return b;
}
static inline BOOL canUpC(BO* o) {
    int v = o->a48;
    BOOL b = unitExpUntilLevelCap(o->a40) - v > 0;
    if (b) b = gameDataBonusExpGet(lbl_803CAB38) >= costB(o->a40, o->a48 + 1);
    return b;
}
static inline BOOL canUpD(BO* o) {
    int v = o->a48;
    BOOL b = unitExpUntilLevelCap(o->a40) - v > 0;
    if (b) b = gameDataBonusExpGet(lbl_803CAB38) >= costC(o->a40, o->a48 + 1);
    return b;
}
static inline BOOL canUpE(BO* o) { return canUp(o); }
static inline BOOL dnc(const BO* o) { return o->a48 > 0; }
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
            while (canUp(o)) {
                o->a44 = gameDataBonusExpGet(lbl_803CAB38) - cost(o->a40, ++o->a48);
                if (lvSum(o, o->a40) % 100 == 0) break;
            }
            sfx();
            o->e[3].ad = 1;
            o->e[3].a14 = 0x1e;
        } else if (o->a48 > 0 && (k & 0x100001)) {
            while (o->a48 > 0) {
                o->a44 = gameDataBonusExpGet(lbl_803CAB38) - cost(o->a40, --o->a48);
                if (lvSum(o, o->a40) % 100 == 0) break;
            }
            sfx();
            o->e[2].ad = 1;
            o->e[2].a14 = 0x1e;
        }
    }
}
}
