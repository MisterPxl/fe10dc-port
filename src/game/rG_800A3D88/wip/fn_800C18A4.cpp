#include "game/names.h"
// WIP, does not match: 63 lines, right size: ranks only (ox/oy want r28/r27, a1 r31, fr r30; plain ternaries, inline Rest and reused variables did not reach it), plus f4/f5 in the first conversion.
#include "game/rG_800A3D88/types.h"

// Title slide 1: shaking logo plate, cursor arrow and counters, drawn with the Prim2D helpers.
extern "C" {
struct TtlS { u8 p[0x446]; u8 m446; u8 p447[0x476 - 0x447]; s16 m476; };
#if TARGET_PC
struct Title {
    u8 pad[0x30];
    s16 x, y, m34;
    u8 m36, m37, m38, m39;
    s16 m3a, m3c;
    u8 pad3e[2];
    f32 m40;
    u8 m44;
    u8 pad45[3];
    FE10_P32(TtlS) m48;
    s8 m4c;
    u8 pad4d[3];
    s16 m50, m52;
    u32 m54;
    u32 m58;
    s16 m5c;
    u8 pad5e[2];
    FE10_P32(void) m60;
    FE10_P32(void) m64;
};
#else
struct Title {
    u8 pad[0x30];
    s16 x, y, m34;
    u8 m36, m37, m38, m39;
    s16 m3a, m3c;
    u8 pad3e[2];
    f32 m40;
    u8 m44;
    u8 pad45[3];
    TtlS* m48;
    s8 m4c;
    u8 pad4d[3];
    s16 m50, m52;
    u32 m54;
    u32 m58;
    s16 m5c;
    u8 pad5e[2];
    void* m60;
    void* m64;
};
#endif
void gfxStateBegin();
void gfxStateEnd();
void gfxStateLoadSheetTexture(void*, int, int);
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxDepthAdd(f32);
void gfxSetAlphaScale(int);
void gfxDrawEnd();
void gfxDrawBegin(int);
void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
void gfxSetAlpha(int);
void drawStateQuadFinish(int);
int textLineHeightScaled(int, f32);
void* textColourGet(int);
void numberDrawDigits(int, int, int, void*, int, int, int, int, int, int);
f32 easeValue(int, f32, f32, f32, f32);
double fn_80295940(double);
double fn_80295534(double);
void itemRowDrawIcon(void*, int, int, int);
void itemRowDrawIfPresentGauge(void*, int, int, int);
void gaugePanelDrawAt(Title*, s16, s16);
long long OSGetTime();
#if TARGET_PC
#define BUS (*(u32*)FE10_ABS(0x800000F8))
#else
#define BUS (*(u32*)0x800000F8)
#endif
void gaugePanelDraw(Title* t) {
/*P*/
int a1;
int a2;
int ax;
int a4;
int fr;
int b2;
int ay;
int b4;
int h;
int c4;
int ox;
int oy;
int c1;
int c2;
u32 tk;
int d4;
int e1;
int e2;
int e4;
int e3;
int f5;
int c3;
f32 sx;
f32 sy;
f32 bx;
f32 by;
/*E*/
    fr = t->m38;
    h = (s16)textLineHeightScaled(-1, 1.0f);
    sx = 0.0f; sy = sx; bx = sx; by = sx;
    if (t->m3c > 0) {
        t->m3a++;
        f32 a = easeValue(0, 0.0f, 2.0f * t->m3c, t->m3a, t->m3c);
        if (t->m44 == 0) {
            sx = t->m40 * (3.0f * (f32)fn_80295940(a));
            sy = t->m40 * (2.0f * (f32)fn_80295534(a));
        } else {
            bx = t->m40 * (3.0f * (f32)fn_80295940(a));
            by = t->m40 * (2.0f * (f32)fn_80295534(a));
        }
        if (t->m3c <= t->m3a) t->m3c = 0;
    }
    gfxStateBegin();
    transformSetTranslateScale(t->x + sx, t->y + sy, t->m34, 1.0f);
    gfxStateEnd();
    ox = (s16)(t->m39 == 0 ? 0 : 0x1A);
    oy = (s16)(t->m39 == 0 ? 0 : 0x2E);
    e1 = t->m39 == 0 ? 0x40 : 0x60;
    e2 = t->m39 == 0 ? 0x50 : 0x90;
    a1 = t->m39 == 0 ? 0xB : 6;
    c1 = t->m39 == 0 ? 0xF : 8;
    gfxStateBegin();
    gfxStateLoadSheetTexture(t->m64, a1 + fr, 0x11);
    gfxSetAlphaScale(t->m36);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, e1, e2);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxStateBegin();
    gfxDepthAdd(-0.1f);
    gfxStateLoadSheetTexture(t->m64, c1 + fr, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, e1, e2);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    a2 = t->m39 == 0 ? 0xA : 5;
    b2 = t->m39 == 0 ? 0xE8 : 0x130;
    c2 = t->m39 == 0 ? 0x50 : 0xA0;
    gfxStateBegin();
    gfxDepthAdd(-0.1f);
    gfxStateLoadSheetTexture(t->m64, a2, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, b2, c2);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxStateBegin();
    gfxDepthAdd(-0.1f);
    gfxStateEnd();
    if (t->m60 != NULL) {
        int px = t->m39 == 0 ? 0x42 : 0x48;
        int py = t->m39 == 0 ? 0x42 : 0x44;
        int fl = 0;
        if (t->m48->m446 != 0 && t->m4c > 0) fl = 1;
        ay = py + oy;
        ax = px + ox;
        e3 = ay - h;
        itemRowDrawIcon(t->m60, ax, e3, fl);
        itemRowDrawIfPresentGauge(t->m60, 1, ax, e3);
        tk = OSGetTime() / (BUS / 4 / 1000) % 500;
        f32 w;
        if (tk <= 200) {
            w = easeValue(4, 0.0f, 4.0f, tk, 200.0f);
            c3 = (int)easeValue(4, 128.0f, 255.0f, tk, 200.0f);
        } else {
            w = easeValue(4, 4.0f, 0.0f, tk - 200, 300.0f);
            c3 = (int)easeValue(4, 255.0f, 128.0f, tk - 200, 300.0f);
        }
        e4 = (s16)((h - 0x10 >> 1) + 0x10);
        s16 dir = t->m48->m476;
        if (dir > 0) {
            gfxStateBegin();
            gfxStateLoadSheetTexture(t->m64, 0x1A, 0x11);
            gfxStateEnd();
            gfxStateBegin();
            gfxDepthAdd(-0.1f);
            gfxStateEnd();
            gfxDrawBegin(1);
            gfxSetQuadRectOffset((s16)(ax + 10), (s16)(int)((f32)(ay - e4) - w - 2.0f), 0.0f, 0.0f, 16.0f, 16.0f);
            gfxSetAlpha((u8)c3);
            drawStateQuadFinish(0);
            gfxDrawEnd();
            gfxStateBegin();
            gfxDepthAdd(0.1f);
            gfxStateEnd();
        } else if (dir < 0) {
            gfxStateBegin();
            gfxDepthAdd(-0.1f);
            gfxStateEnd();
            gfxStateBegin();
            gfxStateLoadSheetTexture(t->m64, 0x1B, 0x11);
            gfxStateEnd();
            gfxDrawBegin(1);
            gfxSetQuadRectOffset((s16)(ax + 10), (s16)(int)(2.0f + (w + (f32)(ay - e4))), 0.0f, 0.0f, 16.0f, 16.0f);
            gfxSetAlpha((u8)c3);
            drawStateQuadFinish(0);
            gfxDrawEnd();
            gfxStateBegin();
            gfxDepthAdd(0.1f);
            gfxStateEnd();
        }
    }
    c4 = t->m39 == 0 ? 0x1F : 0x26;
    d4 = t->m39 == 0 ? 0x1A : 0x42;
    b4 = t->m39 == 0 ? 0x33 : 0x45;
    a4 = t->m39 == 0 ? 0x2E : 0x5E;
    t->m54++;
    if (t->m54 > t->m58) t->m54 = t->m58;
    if (t->m54 == 0) f5 = t->m50;
    else if (t->m54 == t->m58) f5 = t->m52;
    else f5 = (int)easeValue(0, t->m50, t->m52, t->m54, t->m58);
    gaugePanelDrawAt(t, ox + 0x36, oy + 0x29);
    gfxStateBegin();
    gfxStateLoadSheetTexture(t->m64, 0x17, 0x11);
    gfxStateEnd();
    numberDrawDigits((int)(c4 + bx), (int)(d4 + by), 2, textColourGet(1), 0, 0, 0x11, 0x17, 0xF, (s16)f5);
    gfxStateBegin();
    gfxStateLoadSheetTexture(t->m64, 0x18, 0x11);
    gfxStateEnd();
    numberDrawDigits(b4, a4, 2, textColourGet(4), 0, 0, 0xB, 0xF, 8, t->m5c);
}
}
