#include "game/names.h"
/* symcheck: r21 review, real but harmless. epilogueDraw: (b) 2 blocks: `a14 + (a18 + w)` against the original's
   `a18 + (a14 + w)`; integer adds wrap, same sum (`--assoc` is clean). See docs/SCHED_REVIEW.md. */
/* r19: copied from wip/fn_80270348_r17.cpp; `sched` level (same instructions per basic block, order differs). */
/* NEAR MISS (round 17): 26 positional lines. Statement order of l/tt fixed the tt sum; l still loads x18 before x14, and two loop blocks keep register ranks. */
/* Soundroom/dialog screen draw: two sides of portraits and text boxes */
#include "game/rN_8025EEF0/calls.h"

struct C4 { u8 r, g, b, a; };
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 s);
void gfxSetAlphaScale(u8 a);
void gfxDepthAdd(f32 v);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int b);
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxStateLoadTexture(int a, int b);
void gfxSetStateCallback(void* f, void* a);
#endif
void gfxClearStateCallback(void);
u8* textColourGet(int i);
u16** tplGetEntry(void* tex, int i);
#if TARGET_PC   /* the definition (rF fn_801BC88C.cpp) takes the colour by value; EABI passed it by address */
FE10_PROTO void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, C4 c, int d, int e);
#define fn_801BC88C(x, y, x2, y2, a, b, w, h, tex, i, c, d, e) tplEntryQuadDraw(x, y, x2, y2, a, b, w, h, tex, i, *(const C4*)(c), d, e)  /* FE10_PROTO */
#else
void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, C4* c, int d, int e);
#endif
void screenScissorSetClamped(void*, void*);
void* unitPortraitNameByPerson(void* p);
void* personFaceImageName(void* p);
u8* portraitCardCreate(void* p, int a);
void faceDrawWithMouthAndEyes(int x, int y, int a, void* o);
void faceReleaseAlt(void* o);
int textLineHeightScaled(int a, f32 s);
const char* personDisplayName(void* u);
const char* personRecordTextByField(void* u);
int fn_80290D04(char* b, int n, const char* f, ...);
void gfxDrawBegin(int t);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4* c);
#endif
void gfxTextSetOffsetX(int a, f32 s);
void textDrawAligned(int x, int y, int a, const char* s);
void gfxDrawEnd(void);
void gfxSetQuadPos(f32 x, f32 y);
void gfxAppendText(const char* s);
void gfxSetAlpha(u8 a);
char* fn_802910CC(char* d, const char* s, int n);
f32 easeValue(f32 a, f32 b, f32 c, f32 d, int e);
int textWidthEscaped(const char* s, int a, f32 v);
extern char lbl_804CAB18[8];

#if TARGET_PC
struct Icon { u8 pad0[4]; int x4; FE10_P32(void) x8; s16 xC; s16 xE; };
#else
struct Icon { u8 pad0[4]; int x4; void* x8; s16 xC; s16 xE; };
#endif
#if TARGET_PC
struct Pt { u8 pad0[4]; int x4; FE10_P32(void) x8; FE10_P32(void) xC; FE10_P32(void) x10; s16 x14; s16 x16; s16 x18; s16 x1A; f32 x1C; s16 x20; s16 x22; s16 x24; s16 x26; };
#else
struct Pt { u8 pad0[4]; int x4; void* x8; void* xC; void* x10; s16 x14; s16 x16; s16 x18; s16 x1A; f32 x1C; s16 x20; s16 x22; s16 x24; s16 x26; };
#endif
#if TARGET_PC
struct TB {
    u8 pad0[0x28];
    int x28;
    char buf[3][0x40];
    FE10_P32(char) w;
    FE10_P32(char) last;
    s16 line;
    u8 padF6[2];
    FE10_P32(u8) xF8;
    FE10_P32(void) xFC;
    s16 x100;
    s16 x102;
    f32 x104;
};
#else
struct TB {
    u8 pad0[0x28];
    int x28;
    char buf[3][0x40];
    char* w;
    char* last;
    s16 line;
    u8 padF6[2];
    u8* xF8;
    void* xFC;
    s16 x100;
    s16 x102;
    f32 x104;
};
#endif
#if TARGET_PC
struct Scr {
    u8 pad0[0x38];
    FE10_P32(void) x38;
    u8 pad3C[0xC];
    FE10_P32(Icon) x48;
    u8 pad4C[4];
    FE10_P32(Pt) x50;
    u8 pad54[4];
    FE10_P32(Pt) x58;
    u8 pad5C[4];
    FE10_P32(TB) x60;
    u8 pad64[4];
    FE10_P32(TB) x68;
};
#else
struct Scr {
    u8 pad0[0x38];
    void* x38;
    u8 pad3C[0xC];
    Icon* x48;
    u8 pad4C[4];
    Pt* x50;
    u8 pad54[4];
    Pt* x58;
    u8 pad5C[4];
    TB* x60;
    u8 pad64[4];
    TB* x68;
};
#endif
}

static inline C4 mk(const u8* p) { C4 c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF; return c; }
static inline void spr(void* tex, int i, f32 x, f32 y, f32 s, int fl, C4& c, C4& a) {
    const u8* p = textColourGet(1);
    c.r = p[0];
    c.g = p[1];
    c.b = p[2];
    c.a = 0xFF;
    u16* d = *tplGetEntry(tex, i);
    f32 w = d[1];
    f32 h = d[0];
    *(u32*)&a = *(u32*)&c;
    tplEntryQuadDraw(x, y, w * s + x, h * s + y, 0.0f, 0.0f, w, h, tex, i, &a, 0x11, fl);
}
static inline void col(C4& c, int i) {
    const u8* p = textColourGet(i);
    c.r = p[0];
    c.g = p[1];
    c.b = p[2];
    c.a = p[3];
    gfxSetColourPacked(&c);
}
static inline void xf(int x, int y, f32 z, f32 s) {
    transformSetTranslateScale(x, y, z, s);
}
static inline BOOL hasP(Pt* p) { return p->xC || p->x10; }
static inline BOOL hasT(TB* t) { return t->xF8 || t->xFC; }

static inline int sx(int v) { return (s16)v; }
static inline int rd4(u8* d) { return *(s16*)d; }
static inline void drawP(Pt* p, u8*& o, int& ox, int& oy) {
    gfxStateBegin();
    xf(p->x14, p->x16, 500.0f, 1.0f);
    gfxSetAlphaScale(255.9f * p->x1C);
    gfxStateEnd();
    gfxStateBegin();
    gfxDepthAdd(-1.1f);
    gfxStateEnd();
    o = portraitCardCreate(p->xC ? unitPortraitNameByPerson(p->xC) : personFaceImageName(p->x10), 0x200);
#if TARGET_PC
    u8* d = ((u8*)fe10_p32(*(u32*)(o + 0x34)));
#else
    u8* d = *(u8**)(o + 0x34);
#endif
#if TARGET_PC
    ox = (s16)fe10_ld16(d + 0x28);   /* facedata.bin, big-endian */
    oy = (s16)fe10_ld16(d + 0x2A);
#else
    ox = rd4(d + 0x28);
    oy = *(s16*)(d + 0x2A);
#endif
    s16 tt = p->x16 + p->x1A - 0x20;
    s16 l = p->x18 + (ox + p->x14);
    p->x20 = l;
    p->x22 = tt;
    p->x24 = l + 0xEC;
    p->x26 = tt + 0xC1;
    gfxStateBegin();
    gfxSetStateCallback((void*)screenScissorSetClamped, &p->x20);
    gfxStateEnd();
    *(u32*)(o + 0x48) &= ~1;
    if (p->x4) {
        *(u32*)(o + 0x48) |= 1;
        ox = (s16)-ox;
    }
    faceDrawWithMouthAndEyes((s16)ox + p->x18 + 0x76, oy + p->x1A + 0xA1, 0xFF, o);
    faceReleaseAlt(o);
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
}
static inline void drawT(TB* t, char* tmp, char* hd, int& z, void*& u, int& y0, const char*& a, int& y, char*& s, char*& q, int& j, int& al, int& x, C4& k0, C4& k1, C4& k2, C4& k3) {
    gfxStateBegin();
    xf(t->x100, t->x102, 499.0f, 1.0f);
    gfxSetAlphaScale(255.9f * t->x104);
    gfxStateEnd();
    gfxStateBegin();
    gfxDepthAdd(-0.2f);
    gfxStateEnd();
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    y0 = (0x20 - textLineHeightScaled(-1, 1.0f)) >> 1;
#if TARGET_PC
    u = t->xF8 ? ((void*)fe10_p32(*(u32*)(t->xF8 + 0xEC))) : (void*)t->xFC;
#else
    u = t->xF8 ? *(void**)(t->xF8 + 0xEC) : t->xFC;
#endif
    hd[0x7F] = 0;
    a = personDisplayName(u);
    fn_80290D04(hd, 0x7F, lbl_804CAB18, personRecordTextByField(u), a);
    gfxDrawBegin(5);
    col(k0, 0x38);
    gfxTextSetOffsetX(1, 2.0f);
    textDrawAligned(0xC4, y0 + 0x1A, 2, hd);
    gfxDrawEnd();
    gfxStateBegin();
    if (widescreenFlagGet()) {
        xf(t->x100 + 0x40, t->x102 + 0x40, 498.8f, 0.9f);
    } else {
        xf(t->x100 + 0x20, t->x102 + 0x40, 498.8f, 0.9f);
    }
    gfxSetAlphaScale(255.9f * t->x104);
    gfxStateEnd();
    y = (0x20 - textLineHeightScaled(2, 1.0f)) >> 1;
    s = t->buf[0];
    q = s;
    for (j = 0; j <= t->line; j++) {
        if (j < t->line || t->x28 <= 0) {
            gfxDrawBegin(6);
            gfxSetQuadPos(z, y);
            col(k1, 1);
            gfxTextSetOffsetX(1, 2.0f);
            gfxAppendText(s);
            gfxDrawEnd();
        } else {
            tmp[0] = z;
            int n = t->last - q;
            if (n > 0) {
                fn_802910CC(tmp, s, n);
                tmp[t->last - q] = z;
                gfxDrawBegin(6);
                gfxSetQuadPos(z, y);
                col(k2, 1);
                gfxTextSetOffsetX(1, 2.0f);
                gfxAppendText(tmp);
                gfxDrawEnd();
            }
            t->x28 = t->x28 - 1;
            al = easeValue(255.0f, 0.0f, t->x28, 8.0f, 0);
            x = (s16)textWidthEscaped(tmp, 2, 1.0f);
            gfxDrawBegin(6);
            gfxSetQuadPos(x, y);
            col(k3, 1);
            gfxSetAlpha(al);
            gfxTextSetOffsetX(1, 2.0f);
            gfxAppendText(t->last);
            gfxDrawEnd();
        }
        s += 0x40;
        q += 0x40;
        y += 0x20;
    }
}

extern "C" void epilogueDraw(Scr* o) {
    char hd2[0x80];
    char hd1[0x80];
    char tmp2[0x40];
    char tmp1[0x40];
    C4 c4C, c48, c44, c40, c3C, c38, c34, c30;
    C4 a2C, c28, a24, c20, a1C, c18, a14, c10, c0C, a08;
/*P*/
    Scr* self;
    int z;
    Pt* p2;
    u8* o2;
    int i;
    u8* o3;
    int ox2;
    int oy2;
    int ox3;
    int oy3;
    const char* a1;
    const char* a2;
    int yd;
    char* s2;
    int al2;
    int j2;
    int al1;
    char* s1;
    char* q1;
    int j1;
    char* q2;
    Pt* p1;
    int yb;
    TB* t2;
    int ya;
    int yc;
    TB* t1;
    Pt* p3;
    int fl1;
    int fl2;
    int k1;
    int k2;
    void* u1;
    void* u2;
    int x1;
    int x2;
    Icon* c0;
/*E*/
    self = o;
    z = 0;
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 800.0f, 1.0f);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    spr(self->x38, 0, 0.0f, 0.0f, 1.0f, 0, c0C, a08);
    for (i = 0; i < 2; i++, self = (Scr*)((u8*)self + 4)) {
        c0 = self->x48;
        if (c0) {
            gfxStateBegin();
            xf(c0->xC, c0->xE, 499.0f, 1.0f);
            gfxSetAlphaScale(0xFF);
            gfxStateEnd();
            k1 = 2;
            if (c0->x4 == 0) k1 = 1;
            spr(c0->x8, k1, 0.0f, 0.0f, 1.0f, 0, c10, a14);
        }
        p1 = self->x50;
        if (p1) {
            gfxStateBegin();
            xf(p1->x14, p1->x16, 500.0f, 1.0f);
            gfxSetAlphaScale(0xFF);
            gfxStateEnd();
            if (p1->x4 == 0) {
                fl1 = p1->x4 ? 1 : 0;
                spr(p1->x8, 5, 44.0f, 10.0f, 1.0f, fl1, c28, a2C);
            } else {
                fl2 = p1->x4 ? 1 : 0;
                spr(p1->x8, 5, 0.0f, 10.0f, 1.0f, fl2, c20, a24);
            }
            gfxStateBegin();
            gfxDepthAdd(-1.5f);
            gfxStateEnd();
            k2 = 4;
            if (p1->x4 == 0) k2 = 3;
            spr(p1->x8, k2, 0.0f, 0.0f, 1.0f, 0, c18, a1C);
            p2 = self->x50;
            if (hasP(p2)) drawP(p2, o2, ox2, oy2);
        }
        t1 = self->x60;
        if (t1 && hasT(t1)) drawT(t1, tmp1, hd1, z, u1, ya, a1, yb, s1, q1, j1, al1, x1, c3C, c38, c34, c30);
        p3 = self->x58;
        if (p3 && hasP(p3)) drawP(p3, o3, ox3, oy3);
        t2 = self->x68;
        if (t2 && hasT(t2)) drawT(t2, tmp2, hd2, z, u2, yc, a2, yd, s2, q2, j2, al2, x2, c4C, c48, c44, c40);
    }
}
