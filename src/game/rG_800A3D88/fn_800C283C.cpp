#include "game/names.h"
#include "game/rG_800A3D88/types.h"
// Title slide 2, second layout: score panels drawn with the Prim2D helpers.
extern "C" {
struct Col { u8 r, g, b, a; };
#if TARGET_PC
struct Title2 {
    u8 pad[0x30];
    s16 m30;
    u8 m32, m33;
    FE10_P32(void) m34;
    FE10_P32(void) m38;
    s8 m3c, m3d;
    s16 m3e, m40, m42, m44, m46, m48, m4a, m4c;
    u8 pad4e[2];
    FE10_P32(void) m50;
};
#else
struct Title2 {
    u8 pad[0x30];
    s16 m30;
    u8 m32, m33;
    void* m34;
    void* m38;
    s8 m3c, m3d;
    s16 m3e, m40, m42, m44, m46, m48, m4a, m4c;
    u8 pad4e[2];
    void* m50;
};
#endif
extern char lbl_80365D94[];
extern int lbl_804CA468;
extern int lbl_804CA46C;
extern int lbl_804CA470;
extern int lbl_804CA474;
void gfxStateBegin();
void gfxStateEnd();
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
#if TARGET_PC
FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
void gfxStateLoadSheetTexture(void*, int, int);
#endif
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxDepthAdd(f32);
void gfxSetAlphaScale(int);
void gfxDrawEnd();
void gfxDrawBegin(int);
void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
void gfxQuadFlipU();
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(Col*);
#endif
void drawStateQuadFinish(int);
int textLineHeightScaled(int, f32);
void numberDrawDigits(int, int, int, const Col*, int, int, int, int, int, int);
void textDrawAligned(int, int, int, const char*);
static inline const int& Max(const int& a, const int& b) { return a < b ? b : a; }
static inline void Cp(Col* d, Col s) { *d = s; }
static const Col kCol283C = {0x7D, 0x85, 0x8A, 0xFF};
static inline void Pan(Title2* t, Col c, int m3e, int m42, int m40, int m44, int m46, int m48, int m4a, int m4c) {
    Col x6, x5, x4; int d2; Col x3, x2, x1; int d1;
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 102.0f, t->m30, 1.0f);
    gfxSetAlphaScale(t->m32);
    gfxStateEnd();
    gfxStateBegin();
    gfxStateLoadSheetTexture(t->m50, 0x1D, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 240.0f, 64.0f);
    drawStateQuadFinish(0);
    gfxQuadFlipU();
    gfxDrawEnd();
    gfxStateBegin();
    gfxStateLoadSheetTexture(t->m50, 0x1C, 0x11);
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(32.0f, 4.0f, 0.0f, 0.0f, 40.0f, 64.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    if (t->m3c > 0) {
        gfxStateBegin();
        gfxStateLoadSheetTexture(t->m50, 0x19, 0x11);
        gfxStateEnd();
        int k = 10;
        numberDrawDigits(0x59, 3, 2, &c, 0, 0, 0xB, 0x10, k, m46);
        d1 = m3e - m44;
        numberDrawDigits(0x59, 0x17, 2, &c, 0, 0, 0xB, 0x10, k, Max(lbl_804CA470, d1));
        numberDrawDigits(0x59, 0x2B, 2, &c, 0, 0, 0xB, 0x10, 10, m4a);
    } else {
        gfxStateBegin();
        gfxStateLoadTexture(0, 0x13);
        gfxStateEnd();
        gfxDrawBegin(5);
        *(u32*)&x1 = *(u32*)&c;
        gfxSetColourPacked(&x1);
        textDrawAligned(0x59, 0, 2, lbl_80365D94);
        gfxDrawEnd();
        gfxDrawBegin(5);
        *(u32*)&x2 = *(u32*)&c;
        gfxSetColourPacked(&x2);
        textDrawAligned(0x59, 0x14, 2, lbl_80365D94);
        gfxDrawEnd();
        gfxDrawBegin(5);
        *(u32*)&x3 = *(u32*)&c;
        gfxSetColourPacked(&x3);
        textDrawAligned(0x59, 0x29, 2, lbl_80365D94);
        gfxDrawEnd();
    }
    gfxStateBegin();
    transformSetTranslateScale(368.0f, 258.0f, t->m30, 1.0f);
    gfxSetAlphaScale(t->m32);
    gfxStateEnd();
    gfxStateBegin();
    gfxStateLoadSheetTexture(t->m50, 0x1D, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 240.0f, 64.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxStateBegin();
    gfxStateLoadSheetTexture(t->m50, 0x1C, 0x11);
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(141.0f, 3.0f, 0.0f, 0.0f, 40.0f, 64.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    if (t->m3d > 0) {
        gfxStateBegin();
        gfxStateLoadSheetTexture(t->m50, 0x19, 0x11);
        gfxStateEnd();
        int k = 10;
        numberDrawDigits(0xC6, 3, 2, &c, 0, 0, 0xB, 0x10, k, m48);
        d2 = m40 - m42;
        numberDrawDigits(0xC6, 0x17, 2, &c, 0, 0, 0xB, 0x10, k, Max(lbl_804CA474, d2));
        numberDrawDigits(0xC6, 0x2B, 2, &c, 0, 0, 0xB, 0x10, 10, m4c);
    } else {
        gfxStateBegin();
        gfxStateLoadTexture(0, 0x13);
        gfxStateEnd();
        gfxDrawBegin(5);
        *(u32*)&x4 = *(u32*)&c;
        gfxSetColourPacked(&x4);
        textDrawAligned(0xC6, 0, 2, lbl_80365D94);
        gfxDrawEnd();
        gfxDrawBegin(5);
        *(u32*)&x5 = *(u32*)&c;
        gfxSetColourPacked(&x5);
        textDrawAligned(0xC6, 0x14, 2, lbl_80365D94);
        gfxDrawEnd();
        gfxDrawBegin(5);
        *(u32*)&x6 = *(u32*)&c;
        gfxSetColourPacked(&x6);
        textDrawAligned(0xC6, 0x29, 2, lbl_80365D94);
        gfxDrawEnd();
    }
}
void compactStatCardPanelsDraw(Title2* t) {
    int m3e, m42, m40, m44, m46, m48, m4a, m4c;
    m3e = t->m3e;
    m42 = t->m42;
    m40 = t->m40;
    m44 = t->m44;
    m46 = t->m46;
    m48 = t->m48;
    m4a = t->m4a;
    m4c = t->m4c;
    Pan(t, kCol283C, m3e, m42, m40, m44, m46, m48, m4a, m4c);
}
}
