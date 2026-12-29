#include "game/names.h"
/* Sprite sheet objects: a file with a texture and optional palette, the blink
 * draw, and three draw variants that pick a cell from a frame number. */
#include "game/rK_800CF8BC/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration at normal tempo in turbo */
#endif

struct Colr {
    u8 r, g, b, a;
};
#if TARGET_PC
struct SprB {
    FE10_P32(void) h;     /* 0x00 file handle */
    u8 o4[0x20]; /* 0x04 texture */
    u8 o24[0xC]; /* 0x24 source palette */
    u8 o30[0xC]; FE10_P32(u16) tint;   /* 0x3C */
    u8 hasTlut;  /* 0x40 */
};
#else
struct SprB {
    void* h;     /* 0x00 file handle */
    u8 o4[0x20]; /* 0x04 texture */
    u8 o24[0xC]; /* 0x24 source palette */
    u8 o30[0xC]; /* 0x30 tinted palette */
    u16* tint;   /* 0x3C */
    u8 hasTlut;  /* 0x40 */
};
#endif
#if TARGET_PC
class Spr : public SprB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18(int a0, int a1, int a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20(int a0, int a1, int a2, Colr a3) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20, a0, a1, a2, (const Colr*)&a3); }   /* MWCC passes a struct by value as a pointer to a copy */
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    const char* v2C() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x2C); }
    const char* v30() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x30); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    int cols() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); }
    int w() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); }
    int h2() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); }

    void load();
    void blink(int x, int y, int k, int on, u32 a, int period);
    void draw(int x, int y, int frame, const Colr* c);
    void draw2(f32 x, f32 y, int c, int frame);
    void draw3(f32 x, f32 y, f32 z, int a, int t, int frame);
};
#else
class Spr : public SprB {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(int, int, int);
    virtual void v1C();
    virtual void v20(int, int, int, Colr);
    virtual void v24();
    virtual void v28();
    virtual const char* v2C();
    virtual const char* v30();
    virtual void v34();
    virtual void v38();
    virtual int cols();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual int w();
    virtual int h2();

    void load();
    void blink(int x, int y, int k, int on, u32 a, int period);
    void draw(int x, int y, int frame, const Colr* c);
    void draw2(f32 x, f32 y, int c, int frame);
    void draw3(f32 x, f32 y, f32 z, int a, int t, int frame);
};
#endif

extern "C" {
void tplLoadAndBind(void*, const char*);
#if TARGET_PC
struct TexInfo { void* p0; void* p4; };  /* host view of a TPL pair (fe10_tex_pair, fmt_gs.cpp) */
#else
struct TexInfo { u8 pad[4]; void* p4; };
#endif
#if TARGET_PC
FE10_PROTO TexInfo* tplGetEntry(void*, ptr32<const void>);
#else
TexInfo* tplGetEntry(void*, const char*);
#endif
#if TARGET_PC
FE10_PROTO void tplGetCiTextureAndPalette(void*, void*, void*, int, ptr32<const void>);
#else
void tplGetCiTextureAndPalette(void*, void*, void*, int, const char*);
#endif
#if TARGET_PC
FE10_PROTO void tplGetTextureObject(void*, void*, ptr32<const void>);
#else
void tplGetTextureObject(void*, void*, const char*);
#endif
u16 fn_8030604C(void*);
void* heapAllocAligned(int, int);
void fn_80306018(void*, void*, int, u16);
u32 fn_80306040(void*);
#if TARGET_PC
void* fe10_GXGetTlutObjData(const void*);
#define FE10_BS16(...) ((u16)__builtin_bswap16((u16)(__VA_ARGS__)))   /* palettes are big-endian (GX) */
#else
#define FE10_BS16(...) __VA_ARGS__
#endif
f32 easeValue(int, f32, f32, f32, f32);
void gfxStateBegin();
void gfxStateEnd();
void gfxStateLoadTexture(void*, int);
void gfxStateLoadTextureAndPalette(void*, void*, int, int);
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxDrawBegin(int);
void gfxDrawEnd();
void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
void gfxSetAlpha(int);
void gfxSetColour(int, int, int, int);
void DCFlushRange(void*, u32);
s64 OSGetTime();
}

#pragma use_lmw_stmw off

extern "C" void iconSheetLoad(Spr* p) {
    if (p->h == 0) {
        tplLoadAndBind(p, p->v2C());
        if (tplGetEntry(p->h, p->v30())->p4) {
            u16 n;
            void* m;
            p->hasTlut = 1;
            tplGetCiTextureAndPalette(p->h, p->o4, p->o24, 0, p->v30());
            n = fn_8030604C(p->o24);
            m = heapAllocAligned(n * 2, 0x40);
            p->tint = (u16*)m;
            fn_80306018(p->o30, m, 2, n);
        } else {
            u16* z = 0;
            p->hasTlut = (int)z;
            tplGetTextureObject(p->h, p->o4, p->v30());
            p->tint = z;
        }
    }
}

extern "C" void iconSheetDraw(Spr* p, int x, int y, int k) {
    Colr c;
    *(u32*)&c = 0;
    p->v20(x, y, k, c);
}

static inline void blinkDraw(Spr* p, int x, int y, int k, int v) {
    Colr c = {v, v, v, 255};
    p->v20(x, y, k, c);
}

extern "C" void sheetIconDrawPulsing(Spr* p, int x, int y, int k, int on, u32 a, int period) {
    if (on == 0) {
        p->v18(x, y, k);
    } else {
        int half = period >> 1;
#if TARGET_PC
        u32 t = (fe10_calm_time() / (*(u32*)FE10_ABS(0x800000F8) / 4 / 1000)) % period;
#else
        u32 t = (OSGetTime() / (*(u32*)0x800000F8 / 4 / 1000)) % period;
#endif
        int v;
        if (t < half) {
            v = easeValue(0, 0.0f, a, t, half);
        } else {
            v = easeValue(0, a, 0.0f, t - half, half);
        }
        blinkDraw(p, x, y, k, v);
    }
}

extern "C" void sheetIconDrawColoured(Spr* p, int x, int y, int frame, const Colr* c) {
    if (frame != 0) {
        gfxStateBegin();
        if (p->hasTlut) {
            if (c->r == 0 && c->g == 0 && c->b == 0) {
                gfxStateLoadTextureAndPalette(p->o4, p->o24, 0, 0x11);
            } else {
#if TARGET_PC   /* the shim returns the TLUT data pointer itself (no physical address) */
                u16* src = (u16*)fe10_GXGetTlutObjData(p->o24);
#else
                u16* src = (u16*)(fn_80306040(p->o24) + 0x80000000);
#endif
                u16 n = fn_8030604C(p->o24);
                u16 i;
                for (i = 0; i < n; i++) {
                    u16 s = FE10_BS16(src[i]);
                    if (!(s & 0x8000)) {
                        p->tint[i] = FE10_BS16(s);
                    } else {
                        u16 r = (s & 0x7C00) >> 10;
                        u16 g = (s & 0x3E0) >> 5;
                        u16 b = s & 0x1F;
                        r += c->r >> 3;
                        if (r > 0x1F) r = 0x1F;
                        g += c->g >> 3;
                        if (g > 0x1F) g = 0x1F;
                        b += c->b >> 3;
                        if (b > 0x1F) b = 0x1F;
                        p->tint[i] = FE10_BS16((g << 5) | (r << 10) | b | 0x8000);
                    }
                }
                DCFlushRange(p->tint, n * 2);
                gfxStateLoadTextureAndPalette(p->o4, p->o30, 0, 0x11);
            }
        } else {
            gfxStateLoadTexture(p->o4, 0x11);
        }
        gfxStateEnd();
        {
            f32 h, u, v;
            int cw = p->w();
            int m = (frame - 1) % p->cols();
            u = m * cw;
            int ch = p->h2();
            int n2 = (frame - 1) / p->cols();
            v = n2 * ch;
            gfxDrawBegin(1);
            h = p->h2();
            gfxSetQuadRectOffset(x, y, u, v, p->w(), h);
        }
        gfxDrawEnd();
    }
}

extern "C" void sheetIconDraw(Spr* p, f32 x, f32 y, int col, int frame) {
    if (frame != 0) {
        gfxStateBegin();
        if (p->hasTlut) {
            gfxStateLoadTextureAndPalette(p->o4, p->o24, 0, 0x11);
        } else {
            gfxStateLoadTexture(p->o4, 0x11);
        }
        gfxStateEnd();
        {
            f32 h, u, v;
            int cw = p->w();
            int m = (frame - 1) % p->cols();
            u = m * cw;
            int ch = p->h2();
            int n2 = (frame - 1) / p->cols();
            v = n2 * ch;
            gfxDrawBegin(1);
            h = p->h2();
            gfxSetQuadRectOffset(x, y, u, v, p->w(), h);
        }
        gfxSetAlpha(col);
        gfxDrawEnd();
    }
}

extern "C" void sheetIconDrawMatrix(Spr* p, f32 x, f32 y, f32 z, int a, int t, int frame) {
    if (frame != 0) {
        gfxStateBegin();
        transformSetTranslateScale(x, y, z, 1.0f);
        gfxStateLoadTexture(p->o4, t);
        gfxStateEnd();
        {
            f32 h, u, v;
            int cw = p->w();
            int m = (frame - 1) % p->cols();
            u = m * cw;
            int ch = p->h2();
            int n2 = (frame - 1) / p->cols();
            v = n2 * ch;
            gfxDrawBegin(1);
            h = p->h2();
            gfxSetQuadRectOffset(0.0f, 0.0f, u, v, p->w(), h);
        }
        gfxSetColour(0xFF, 0xFF, 0xFF, a);
        gfxDrawEnd();
    }
}

extern "C" int buttonKindToGlyphIndex(u32 k) {
    switch (k) {
    case 0: return 9;
    case 4: return 0xD;
    case 1: return 0xA;
    case 2: return 0xB;
    case 3: return 0xC;
    case 6: return 0x10;
    case 7: return 0x12;
    case 8: return 0x11;
    case 9: return 0x13;
    case 10: return 0x14;
    case 11: return 0xF;
    case 5: return 0xE;
    case 13: return 0xC;
    default: return 0;
    }
}
