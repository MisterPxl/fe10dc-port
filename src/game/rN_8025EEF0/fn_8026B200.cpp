#include "game/names.h"
/* Title intro: unit profile screen */
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

class Info { public: virtual void v8(); };

extern "C" {

extern char lbl_8037307C[];
extern u8 lbl_803E7290[];
struct InfoB { u8 pad[0x44]; };
#if TARGET_PC
class InfoT : public InfoB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void vC() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18(int x, int y, int s) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, x, y, s); }
};
#else
class InfoT : public InfoB {
public:
    virtual void v8(); virtual void vC(); virtual void v10(); virtual void v14();
    virtual void v18(int x, int y, int s);
};
#endif
void gfxSetRgbScale(int a);
void gfxSetQuadRect(f32 a, f32 b, f32 c, f32 d);
#if TARGET_PC
FE10_PROTO void gfxSetVertexColours(fe10_rgba, fe10_rgba, fe10_rgba, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080940(a0, a1, a2, a3) gfxSetVertexColours(*(const fe10_rgba*)(a0), *(const fe10_rgba*)(a1), *(const fe10_rgba*)(a2), *(const fe10_rgba*)(a3))  /* FE10_PROTO */
#else
void gfxSetVertexColours(C4* a, C4* b, C4* c, C4* d);
#endif
void gfxSetColour(int r, int g, int b, int a);
void introStatRowDraw(void* tex, const char* s, int x, int y, int a, int n, int v);
u16 buttonKindToGlyphIndex(int k);
u8 languageSlotFromSystemConfig(void);
int fxEntityAnimDone(void* a);
int fxEntityNodeMatchesId(void* a, int b);
void fxEntityMotionStartByKey(void* a, void* b, int c, u16 d);

#if TARGET_PC
struct Prof {
    u8 pad[0x40];
    FE10_P32(void) m40;
    u8 pad44[0x1C];
    s16 m60;
    u8 pad62[4];
    s16 m66;
    FE10_P32(u8) unit;
    FE10_P32(void) tex;
    FE10_P32(void) tex2;
    FE10_P32(u8) m74;
};
#else
struct Prof {
    u8 pad[0x40];
    void* m40;
    u8 pad44[0x1C];
    s16 m60;
    u8 pad62[4];
    s16 m66;
    u8* unit;
    void* tex;
    void* tex2;
    u8* m74;
};
#endif

static inline C4 rgba(u8 r, u8 g, u8 b, u8 a) { C4 c = {r, g, b, a}; return c; }
static inline void grad(C4 a, C4 b, C4 c, C4 d) { gfxSetVertexColours(&a, &b, &c, &d); }
static inline void pos(f32 z) {
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, z, 1.0f);
    gfxStateEnd();
}
static inline void* at(u8* t, int i) {
    if (i < 0 || i >= 5) return 0;
#if TARGET_PC
    return ((void*)fe10_p32(fe10_ld32(t + i * 4 + 0x2C)));   /* intro table entry (introJapaneseMaterialTextureBind): file data, big-endian */
#else
    return *(void**)(t + i * 4 + 0x2C);
#endif
}

void procIntroDraw(Prof* o) {
/*P*/
    void* a;
    int x;
    s16 n;
    int i;
    int k;
    int i2;
    int off;
    u8* t;
    int i3;
    int o3;
    int i4;
    int o4;
    void* m;
/*E*/
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 109.0f, 1.0f);
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(3);
    gfxSetQuadRect(0.0f, 0.0f, 608.0f, 448.0f);
    drawStateQuadFinish(0);
    {
        C4 a3, t3, a2, t2, a1, t1, a0, t0;
        *(u32*)&t0 = 0;
        t0.r = 0x18; t0.g = 0x10; t0.b = 0;
        *(u32*)&a0 = *(u32*)&t0;
        t1.r = 0x18; t1.g = 0x10; t1.b = 0; t1.a = 0xC0;
        *(u32*)&a1 = *(u32*)&t1;
        *(u32*)&t2 = 0;
        t2.r = 0x18; t2.g = 0x10; t2.b = 0;
        *(u32*)&a2 = *(u32*)&t2;
        t3.r = 0x18; t3.g = 0x10; t3.b = 0; t3.a = 0xC0;
        *(u32*)&a3 = *(u32*)&t3;
        gfxSetVertexColours(&a3, &a2, &a1, &a0);
    }
    gfxDrawEnd();
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 103.0f, 1.0f);
    gfxStateLoadSheetTexture(o->tex, 0, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 21.0f, 0.0f, 0.0f, 608.0f, 80.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    n = o->m60;
    if (n > 100) n = 100;
    introStatRowDraw(o->tex, lbl_8037307C + 0x7C, 0x29, 0x6B, n, 0x14, *(s8*)(o->unit + 0xFD));
    introStatRowDraw(o->tex, lbl_8037307C + 0x83, 0x29, 0x87, n, 0x14, *(s8*)(o->unit + 0xFE));
    introStatRowDraw(o->tex, lbl_8037307C + 0x8B, 0x29, 0xA3, n, 0x14, *(s8*)(o->unit + 0xFF));
    introStatRowDraw(o->tex, lbl_8037307C + 0x93, 0x29, 0xBF, n, 0x14, *(s8*)(o->unit + 0x100));
    introStatRowDraw(o->tex, lbl_8037307C + 0x9C, 0x29, 0xDB, n, 0x14, *(s8*)(o->unit + 0x102));
    introStatRowDraw(o->tex, lbl_8037307C + 0xA3, 0x29, 0xF7, n, 0x14, *(s8*)(o->unit + 0x103));
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 106.0f, 1.0f);
    gfxStateLoadSheetTexture(o->tex, 4, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(36.0f, 270.0f, 0.0f, 0.0f, 236.0f, 37.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    pos(102.0f);
    i = 0;
    x = 0x80;
    for (; i < 0xC; i++) {
        if (*(s16*)(o->unit + (u8)i * 2 + 0xB8) > 0) {
            { int c = buttonKindToGlyphIndex((u8)i); ((InfoT*)lbl_803E7290)->v18(x, 0x114, c); }
            x += 0x20;
        }
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 108.0f, 1.0f);
    gfxStateLoadSheetTexture(o->tex, 1, 0x11);
    gfxStateEnd();
    for (i2 = 0, off = 0x13F; i2 < 3; i2++, off += 0x20) {
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(0.0f, off, 0.0f, 0.0f, 280.0f, 32.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 108.0f, 1.0f);
    gfxStateLoadSheetTexture(o->tex, 2, 0x11);
    gfxStateEnd();
    for (i3 = 0, o3 = 0x13F; i3 < 3; i3++, o3 += 0x20) {
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(280.0f, o3, 0.0f, 0.0f, 88.0f, 32.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 107.0f, 1.0f);
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    for (i4 = 0, o4 = 0x13F; i4 < 4; i4++, o4 += 0x20) {
        gfxDrawBegin(1);
        gfxSetQuadRect(0.0f, o4, 368.0f, 1.0f);
        drawStateQuadFinish(0);
        gfxSetColour(0xA0, 0xA0, 0xA0, 0x60);
        gfxDrawEnd();
    }
    {
        k = (u8)languageSlotFromSystemConfig();
        switch (k) {
        case 0:
            gfxStateBegin();
            transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
            gfxStateLoadSheetTexture(o->tex2, 0, 0x11);
            gfxStateEnd();
            gfxDrawBegin(1);
            gfxSetQuadRectOffset(60.0f, 26.0f, 0.0f, 0.0f, 176.0f, 56.0f);
            drawStateQuadFinish(0);
            gfxDrawEnd();
            gfxStateBegin();
            transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
            gfxStateLoadSheetTexture(o->tex2, 1, 0x11);
            gfxStateEnd();
            gfxDrawBegin(1);
            gfxSetQuadRectOffset(341.0f, 35.0f, 0.0f, 0.0f, 200.0f, 40.0f);
            drawStateQuadFinish(0);
            gfxDrawEnd();
            break;
        case 1: case 2: case 3: case 4: case 5: case 6:
            gfxStateBegin();
            transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
            {
                int f;
                switch (k) {
                case 0: f = 0; break;
                case 1: f = 2; break;
                case 2: f = 3; break;
                case 3: f = 4; break;
                case 4: f = 5; break;
                case 5: f = 6; break;
                case 6: f = 7; break;
                default: f = 2; break;
                }
                gfxStateLoadSheetTexture(o->tex2, f, 0x11);
            }
            gfxStateEnd();
            gfxDrawBegin(1);
            gfxSetQuadRectOffset(248.0f, 24.0f, 0.0f, 0.0f, 288.0f, 56.0f);
            drawStateQuadFinish(3);
            gfxDrawEnd();
            break;
        }
    }
    m = o->m40;
    t = o->m74;
    a = at(t, o->m66);
    if (a != 0) {
        if (fxEntityAnimDone(m) != 0 || (at(t, o->m66 + 1) != 0 && fxEntityNodeMatchesId(m, 5) != 0)) {
            { int z = 0x10000; fxEntityMotionStartByKey(m, a, -1, z - 1); }
            o->m66++;
        }
    }
}

}
