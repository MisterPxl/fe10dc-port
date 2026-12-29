#include "game/names.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;
extern "C" {
extern u32 lbl_804CB700;
extern char lbl_803E7290[];
extern char lbl_803C8E80[];
void* unitFindSupportTargetUnit(void*);
int textLineHeightScaled(int, f32);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void gfxDepthAdd(f32);
void battleInitFromTableSingle(void*, void*, int);
int unitSupportIndexOfUnit(void*, void*);
int affinityIconIndex(int);
const char* personDisplayName(void*);
void textDrawFormattedSimple(int, int, int, const char*, ...);
u8 unitSupportRankAt(void*, int);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void textDrawAligned(int, int, int, const char*);
void unitStatusStripFrameDraw(int, int, int, int);
void scrollListRowFrameDraw(int, int, int, int);
void unitSupportBonusCollect(void*, void*, int);
const char* messageTextResolve(const char*);
void textDrawFormattedSized(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);
struct GXC { u8 r, g, b, a; };
u8* textColourGet(int i);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(GXC*);
#endif
void textDrawNumberAligned(int, int, int, int, int);
int unitSupportAtThreshold(void*, int);
}
#pragma pool_strings on
struct DB { u8 pad[0x44]; };
#if TARGET_PC
class DV : public DB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); }
    int v18(int a0, int a1, int a2) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0, a1, a2); }
    int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); }
    int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); }
};
#else
class DV : public DB {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14();
    virtual int v18(int, int, int);
    virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48();
    virtual int v4C(); virtual int v50();
};
#endif
#if TARGET_PC
class MV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C, a0); } };
#else
class MV { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(int); };
#endif
struct TU { u8 p[0xe1]; u8 xe1; };
#if TARGET_PC
struct TT { u8 p[0xec]; FE10_P32(TU) xec; u8 p2[0x118 - 0xf0]; u8 x118; };
#else
struct TT { u8 p[0xec]; TU* xec; u8 p2[0x118 - 0xf0]; u8 x118; };
#endif
#if TARGET_PC
struct WB { u8 pad[0x12]; s16 x12, x14, x16; u8 p18[6]; s16 x1e, x20; u8 p22[0x38 - 0x22]; u32 x38; u8 p3c[4]; FE10_P32(void) x40; MV m44; u8 p48[8]; u8 x50; };
#else
struct WB { u8 pad[0x12]; s16 x12, x14, x16; u8 p18[6]; s16 x1e, x20; u8 p22[0x38 - 0x22]; u32 x38; u8 p3c[4]; void* x40; MV m44; u8 p48[8]; u8 x50; };
#endif
class WO : public WB { };
#if TARGET_PC
struct WV { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } };
#else
struct WV { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual int v30(); };
#endif
struct BONUS { int x; s8 v[6]; };
#define ALPHA(f) { gfxStateBegin(); gfxDepthAdd(f); gfxStateEnd(); }
#define ZS(o) { gfxStateBegin(); gfxStateLoadTexture(0, (u16)(o->x38 | 3)); gfxStateEnd(); }
#define SEP(yy) { ALPHA(1.8f); scrollListRowFrameDraw(x, (s16)(yy + V->v30() - 8), w, 0x10); ALPHA(-1.8f); }
#define HDR(yy, s) { yy2 = (s16)yy + r30; \
   textDrawFormattedSized(x, (s16)yy2, 1, 1, 0, 1.0f, 0.0f, messageTextResolve("MD_SPT")); }
#define VAL(i, yy) { GXC c; gfxDrawBegin(5); c = *(GXC*)textColourGet(b.v[i] > 0 ? 4 : 1); gfxSetColourPacked(&c); s8 vv = b.v[i]; textDrawNumberAligned((x + w), yy, 0, vv > 0, vv); gfxDrawEnd(); }
#define ROWV(yv, s, i, first) { yv = (s16)r25 + r30; \
   textDrawFormattedSized(x, (s16)yv, 1, 1, 0, 1.0f, 0.0f, messageTextResolve("MD_SPT")); \
   if (first) xm = x + (w >> 1); \
   textDrawFormattedSized((s16)xm, (s16)yv, 0x1d, 1, 0, 1.0f, 0.0f, messageTextResolve(s)); \
   VAL(i, yv); SEP(r25); }
#define ROWE2(s, first) { y2e = (s16)r25e + r30; \
   textDrawFormattedSized(x, (s16)y2e, 1, 1, 0, 1.0f, 0.0f, messageTextResolve("MD_SPT")); \
   if (first) xme = x + (w >> 1); \
   textDrawFormattedSized((s16)xme, (s16)y2e, 0x1d, 1, 0, 1.0f, 0.0f, messageTextResolve(s)); \
   gfxDrawBegin(5); textDrawAligned(xwe, y2e, 0, "\x81\x7c\x81\x7c"); gfxDrawEnd(); SEP(r25e); }
static inline void bon(BONUS* b) {
    u32 fl = (*(volatile u32*)&lbl_804CB700) & 0x10000;
    b->v[5] = 0; b->v[4] = 0; b->v[3] = 0; b->v[2] = 0; b->v[1] = 0; b->v[0] = 0;
    lbl_804CB700 = (*(volatile u32*)&lbl_804CB700) & ~fl;
    unitSupportBonusCollect(lbl_803C8E80, b, 1);
    lbl_804CB700 |= fl;
}

static inline int cen(s16 a, int b) { return (a - b) >> 1; }
static inline int cen2(s16 a, const int& b) { int c = a - b; return c >> 1; }
static inline int cen4(WV* V) { s16 a = V->v30(); return (a - ((DV*)lbl_803E7290)->v50()) >> 1; }
static inline int cen5(WV* V) { s16 a = V->v30(); return (a - textLineHeightScaled(-1, 1.0f)) >> 1; }
static inline int cen3(WV* V, int k) { s16 a = V->v30(); int b = k ? textLineHeightScaled(-1, 1.0f) : ((DV*)lbl_803E7290)->v50(); return (a - b) >> 1; }
static inline int cs(int a) { return (s16)a; }
static inline u8 clsOf(TT* t) { u8 v = t->x118; if ((s8)v == -1) return t->xec->xe1; return v; }
#pragma inline_max_size(4000)
extern "C" void supportPartnerBonusPanelDraw(WO* o) {
    /*P*/
    int y4;
    int r31;
    int r30;
    void* u;
    s16 x;
    s16 y;
    int xme;
    int yy;
    int y2;
    int y2e;
    TT* t;
    const char* nm;
    int xm;
    int xwe;
    int r25;
    int r25e;
    s16 w;
    s8 k;
/*E*/
    WV* V = (WV*)o;
    BONUS b;
    V->v18();
    u = o->x40;
    t = (TT*)unitFindSupportTargetUnit(u);
    x = o->x1e;
    y = o->x20;
    r31 = cen4(V);
    r30 = cen5(V);
    w = (s16)(o->x16 - o->x12) - o->x1e * 2;
    ALPHA(-1.1f);
    if (t != 0) {
        battleInitFromTableSingle(lbl_803C8E80, u, -1);
        k = unitSupportIndexOfUnit(u, t);
        ((DV*)lbl_803E7290)->v18(x, y + r31, affinityIconIndex(clsOf(t)));
        ZS(o);
        y2 = y + r30;
        {
            nm = personDisplayName(t->xec);
            textDrawFormattedSimple((s16)(x + ((DV*)lbl_803E7290)->v4C() + 2), (s16)y2, 0x1d, "#E%s", nm);
        }
        {
            u8 lv = unitSupportRankAt(u, k);
            switch (lv) {
            case 0:
                gfxDrawBegin(5);
                textDrawAligned((x + w), y2, 0, "\x81\x7c\x81\x7c");
                gfxDrawEnd();
                break;
            default:
                unitStatusStripFrameDraw((s16)(x + w), (s16)(y - 8), lv, 0x10);
                break;
            }
        }
        ALPHA(1.8f);
        scrollListRowFrameDraw(x, (s16)(y + V->v30() - 8), w, 0x10);
        ALPHA(-1.8f);
        r25 = y + V->v30();
        ZS(o);
        {
            bon(&b);
        }
        ROWV(yy, "MP_ATK", 0, 1);
        r25 += V->v30();
        ROWV(y2, "MP_GUARD", 1, 0);
        r25 += V->v30();
        ROWV(y2, "MP_HIT", 2, 0);
        r25 += V->v30();
        ROWV(y4, "MP_AVO", 3, 0);
        o->x50 = unitSupportAtThreshold(u, k);
        o->m44.v2C(o->x38);
    } else {
        ZS(o);
        y2e = y + r30;
        textDrawFormattedSimple(x, (s16)y2e, 1, "\x81\x7c\x81\x7c\x81\x7c");
        gfxDrawBegin(5);
        xwe = x + w;
        textDrawAligned(xwe, y2e, 0, "\x81\x7c\x81\x7c");
        gfxDrawEnd();
        ALPHA(1.8f);
        scrollListRowFrameDraw(x, (s16)(y + V->v30() - 8), w, 0x10);
        ALPHA(-1.8f);
        r25e = y + V->v30();
        ZS(o);
        ROWE2("MP_ATK", 1);
        r25e += V->v30();
        ROWE2("MP_GUARD", 0);
        r25e += V->v30();
        ROWE2("MP_HIT", 0);
        r25e += V->v30();
        ROWE2("MP_AVO", 0);
        o->x50 = 0;
        o->m44.v2C(o->x38);
    }
}
