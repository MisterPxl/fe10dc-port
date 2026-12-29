#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Title slide 1: stacked gauge bars, one row per 30 points.
extern "C" {
#if TARGET_PC
struct Title {
    u8 pad[0x50];
    s16 m50, m52;
    u32 m54;
    u32 m58;
    s16 m5c;
    u8 pad5e[6];
    FE10_P32(void) m64;
};
#else
struct Title {
    u8 pad[0x50];
    s16 m50, m52;
    u32 m54;
    u32 m58;
    s16 m5c;
    u8 pad5e[6];
    void* m64;
};
#endif
extern s16 lbl_804CA460;
extern s16 lbl_804CA462;
extern s16 lbl_804CA464;
void gfxStateBegin();
void gfxStateEnd();
#if TARGET_PC
FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
void gfxStateLoadSheetTexture(void*, int, int);
#endif
void gfxDepthAdd(f32);
void gfxDrawEnd();
void gfxDrawBegin(int);
void gfxSetQuadRect(f32, f32, f32, f32);
void gfxSetQuadUvRect(f32, f32, f32, f32);
void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
void drawStateQuadFinish(int);
void gfxSetQuadCorner2Pos(f32, f32);
f32 easeValue(int, f32, f32, f32, f32);
static inline int Cur(Title* t) {
    if (t->m54 == 0) return t->m50;
    if (t->m54 == t->m58) return t->m52;
    return (int)easeValue(0, t->m50, t->m52, t->m54, t->m58);
}
static inline const s16& Min(const s16& a, const s16& b) { return b < a ? b : a; }
void gaugePanelDrawAt(Title* t, s16 x, s16 y) {
int o;
int x2;
s16 y2;
int i;

    s16 a = Cur(t);
    s16 b = t->m5c;
    s16 n = (b - 1) / 30 + 1;
    x2 = x + 4;
    y2 = y - n * 15;
    i = n - 1;
    o = i * 30;
    for (; i >= 0; i--) {
        if (b > o) {
            gfxStateBegin();
            gfxStateLoadSheetTexture(t->m64, 0x13, 0x11);
            gfxStateEnd();
            gfxDrawBegin(1);
            gfxSetQuadRectOffset(x, y2, 0.0f, 0.0f, 4.0f, 16.0f);
            drawStateQuadFinish(0);
            gfxDrawEnd();
            gfxStateBegin();
            gfxStateLoadSheetTexture(t->m64, 0x14, 0x11);
            gfxStateEnd();
            gfxDrawBegin(10);
            gfxSetQuadRect(x2, y2 + 1, Min(b, lbl_804CA460) * 5, 14.0f);
            gfxSetQuadUvRect(0.0f, 0.0f, 5.0f, 14.0f);
            gfxSetQuadCorner2Pos(0.0f, 0.0f);
            gfxDrawEnd();
            gfxStateBegin();
            gfxStateLoadSheetTexture(t->m64, 0x15, 0x11);
            gfxStateEnd();
            gfxDrawBegin(1);
            gfxSetQuadRectOffset(x2 + Min(b, lbl_804CA462) * 5, y2, 0.0f, 0.0f, 7.0f, 16.0f);
            drawStateQuadFinish(0);
            gfxDrawEnd();
            gfxStateBegin();
            gfxDepthAdd(-0.1f);
            gfxStateLoadSheetTexture(t->m64, 0x16, 0x11);
            gfxStateEnd();
            gfxDrawBegin(10);
            gfxSetQuadRect(x2, y2 + 3, Min(a, lbl_804CA464) * 5, 10.0f);
            gfxSetQuadUvRect(0.0f, 0.0f, 5.0f, 10.0f);
            gfxSetQuadCorner2Pos(0.0f, 0.0f);
            gfxDrawEnd();
            gfxStateBegin();
            gfxDepthAdd(0.1f);
            gfxStateEnd();
            a -= 30;
            b -= 30;
        }
        y2 += 15;
        o -= 30;
    }
}
}
