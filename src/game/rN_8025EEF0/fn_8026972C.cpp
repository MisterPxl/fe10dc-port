#include "game/names.h"
/* Unit slot menu: unit info window */
#pragma inline_max_size(4000)
#include "game/rN_8025EEF0/calls.h"
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int b);
#else
void gfxStateLoadTexture(int a, int b);
#endif
void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 s);
void gfxSetAlphaScale(u8 alpha);
}

struct GXC { u8 r, g, b, a; };

extern "C" {

extern s8 lbl_804CC031;
extern char lbl_804CAB00[8], lbl_804CAAFC[4], lbl_804CAAF4[8], lbl_804CAAF0[4], lbl_804CAAE8[8];
extern u8 lbl_803E7290[];
struct InfoB { u8 pad[0x44]; };
#if TARGET_PC
class Info : public InfoB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void vC() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18(int x, int y, const char* s) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, x, y, s); }
};
#else
class Info : public InfoB {
public:
    virtual void v8(); virtual void vC(); virtual void v10(); virtual void v14();
    virtual void v18(int x, int y, const char* s);
};
#endif
#if TARGET_PC
struct InfoWin {
    u8 pad[0x34];
    FE10_P32(void) tex;
    FE10_P32(void) m38;
    FE10_P32(u8) unit;
    f32 m40, m44, m48, m4C, m50;
};
#else
struct InfoWin {
    u8 pad[0x34];
    void* tex;
    void* m38;
    u8* unit;
    f32 m40, m44, m48, m4C, m50;
};
#endif
void gfxSetRgbScale(int a);
void gfxDepthAdd(f32 v);
u16** tplGetEntry(void* tex, int i);
u8* textColourGet(int i);
#if TARGET_PC   /* the definition (rF fn_801BC88C.cpp) takes the colour by value; EABI passed it by address */
#ifndef FE10_BC88C_BYVAL
#define FE10_BC88C_BYVAL
FE10_PROTO void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC c, int d, int e);
#define fn_801BC88C(x, y, x2, y2, a, b, w, h, tex, i, c, d, e) tplEntryQuadDraw(x, y, x2, y2, a, b, w, h, tex, i, *(const GXC*)(c), d, e)  /* FE10_PROTO */
#endif
#else
void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC* c, int d, int e);
#endif
void faceMiniIconDrawByName(void* a, void* b, int x, int y, int al, int f);
void* unitGetFaceId(void* u);
void infoCardFrameDraw(int x, int y, int a, int b);
void gfxSelectScreenMatrix(void);
void textDrawFormattedSimple(s16 x, s16 y, int c, const char* s, ...);
const char* personDisplayName(void* u);
const char* recordDisplayName(void* u);
#if TARGET_PC
FE10_PROTO ptr32<const char> affinityIconIndex(u8 k);
#else
const char* affinityIconIndex(u8 k);
#endif
int unitEffectiveMaxHp(void* u);

static inline void mkc(GXC& t, const u8* p, u8 al) { t.r = p[0]; t.g = p[1]; t.b = p[2]; t.a = al; }
static inline void spr(void* tex, int i, f32 x, f32 y, f32 w, f32 h, f32 s, GXC& t, GXC& a, int rot) {
    u16* d = *tplGetEntry(tex, i);
    f32 tw = d[1];
    f32 th = d[0];
    *(u32*)&a = *(u32*)&t;
    tplEntryQuadDraw(x, y, w * s + x, h * s + y, 0.0f, 0.0f, tw, th, tex, i, &a, 0x11, rot);
}

static inline void frame(InfoWin* o, f32 x, f32 y, f32 w, f32 h) {
    void* t;
    GXC a1; GXC t1;
    GXC a2; GXC t2;
    GXC a3; GXC t3;
    GXC a4; GXC t4;
    GXC a5; GXC t5;
    GXC a6; GXC t6;
    GXC a7; GXC t7;
    GXC a8; GXC t8;
    GXC a9; GXC t9;
    t = o->tex;
    mkc(t1, textColourGet(1), 0xC4);
    spr(t, 6, x, y, w, h, 1.0f, t1, a1, 0);
    gfxStateBegin();
    gfxDepthAdd(-0.1f);
    gfxStateEnd();
    t = o->tex;
    mkc(t2, textColourGet(1), 0xFF);
    spr(t, 3, x, y, 8.0f, 16.0f, 1.0f, t2, a2, 5);
    t = o->tex;
    mkc(t3, textColourGet(1), 0xFF);
    spr(t, 4, 8.0f + x, y, w - 16.0f, 8.0f, 1.0f, t3, a3, 0);
    t = o->tex;
    mkc(t4, textColourGet(1), 0xFF);
    spr(t, 3, (x + w) - 8.0f, y, 8.0f, 16.0f, 1.0f, t4, a4, 8);
    t = o->tex;
    mkc(t5, textColourGet(1), 0xFF);
    spr(t, 5, x, 16.0f + y, 8.0f, h - 32.0f, 1.0f, t5, a5, 4);
    t = o->tex;
    mkc(t6, textColourGet(1), 0xFF);
    spr(t, 5, (x + w) - 8.0f, 16.0f + y, 8.0f, h - 32.0f, 1.0f, t6, a6, 8);
    t = o->tex;
    mkc(t7, textColourGet(1), 0xFF);
    spr(t, 3, x, (y + h) - 16.0f, 8.0f, 16.0f, 1.0f, t7, a7, 4);
    t = o->tex;
    mkc(t8, textColourGet(1), 0xFF);
    spr(t, 4, 8.0f + x, (y + h) - 8.0f, w - 16.0f, 8.0f, 1.0f, t8, a8, 2);
    t = o->tex;
    mkc(t9, textColourGet(1), 0xFF);
    spr(t, 3, (x + w) - 8.0f, (y + h) - 16.0f, 8.0f, 16.0f, 1.0f, t9, a9, 9);
}

static inline u8 cls(u8* u) {
#if TARGET_PC
    if (*(s8*)(u + 0x118) == -1) return (((u8*)fe10_p32(*(u32*)(u + 0xEC))))[0xE1];
#else
    if (*(s8*)(u + 0x118) == -1) return (*(u8**)(u + 0xEC))[0xE1];
#endif
    return u[0x118];
}

static inline void body(InfoWin* o) {
/*P*/
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    u8* u;
    int i;
    int k;
/*E*/
    if (lbl_804CC031 > 0) return;
    gfxStateBegin();
    transformSetTranslateScale(o->m40 + o->m48, o->m44, o->m50, 1.0f);
    gfxStateLoadTexture(0, 0x12);
    gfxSetAlphaScale(255.9f * o->m4C);
    gfxSetRgbScale(0x80);
    gfxStateEnd();
    if (o->unit == 0) return;
    x = 0.0f;
    y = x;
    w = 286.0f;
    h = 88.0f;
    frame(o, x, y, w, h);
    for (i = 0, k = 0; i < 3; i++, k += 0x1A) {
        infoCardFrameDraw((int)(24.0f + (64.0f + x)), (int)((18.0f + (5.0f + y)) + (f32)k), 0xB8, 0xA0);
    }
    gfxStateBegin();
    gfxDepthAdd(-0.1f);
    gfxStateEnd();
    u = o->unit;
    faceMiniIconDrawByName(o->m38, unitGetFaceId(u), (int)(12.0f + x), (int)(12.0f + y), (int)(255.9f * o->m4C), 0);
    x += 88.0f;
    y += 5.0f;
    gfxSelectScreenMatrix();
#if TARGET_PC
    textDrawFormattedSimple(24.0f + x, y, 1, personDisplayName(((void*)fe10_p32(*(u32*)(u + 0xEC)))));
#else
    textDrawFormattedSimple(24.0f + x, y, 1, personDisplayName(*(void**)(u + 0xEC)));
#endif
    {
        const char* s = affinityIconIndex(cls(u));
        ((Info*)lbl_803E7290)->v18((int)x, (int)y, s);
    }
    y += 26.0f;
    gfxSelectScreenMatrix();
#if TARGET_PC
    textDrawFormattedSimple(x, y, 1, recordDisplayName(((void*)fe10_p32(*(u32*)(u + 0xF0)))));
#else
    textDrawFormattedSimple(x, y, 1, recordDisplayName(*(void**)(u + 0xF0)));
#endif
    y += 26.0f;
    textDrawFormattedSimple(x, y, 9, messageTextResolve(lbl_804CAB00));
    textDrawFormattedSimple(28.0f + x, y, 1, lbl_804CAAFC, *(s8*)(u + 0xFE));
    textDrawFormattedSimple(62.0f + x, y, 9, messageTextResolve(lbl_804CAAF4));
    textDrawFormattedSimple(94.0f + x, y, 1, lbl_804CAAF0, *(s8*)(u + 0x114));
    textDrawFormattedSimple(136.0f + x, y, 0xC, lbl_804CAAE8, (s16)unitEffectiveMaxHp(u));
}

void procUnitInfoDraw(InfoWin* o) { body(o); }

}
