#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
struct TexH { u16 x0, x2; };
#if TARGET_PC
struct Bar { u8 pad[0x32]; u8 x32; u8 p33[9]; s16 x3C, x3E; u8 p40[4]; FE10_P32(const char) x44; };
#else
struct Bar { u8 pad[0x32]; u8 x32; u8 p33[9]; s16 x3C, x3E; u8 p40[4]; const char* x44; };
#endif
extern void* lbl_804CB58C;
extern u8 lbl_804CF0D8[8];
extern void* tplGetEntry(void*, int);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetColour(int, int, int, int);
extern void gfxDrawEnd(void);
extern void drawStateQuadFinish(int);
struct W { u32 v; };
extern void gfxSetVertexColours(C4, W, C4, W);
extern void gfxDepthAddInState(f32);
extern const char* messageTextResolve(const char*);
extern int textWidthEscaped(const char*, int, f32);
extern void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);

static const C4 kA = {0, 0, 0, 160};
static const C4 kB = {0, 0, 0, 160};
void popupCaptionBoxDraw(Bar* p) {
    void* arch = lbl_804CB58C;
#if TARGET_PC
    fe10_menu_begin(p, p, FE10_CAPTION);
#endif
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 9.0f, 1.0f);
    gfxSetAlphaScale(p->x32);
    gfxStateEnd();
    {
    TexH* q = *(TexH**)tplGetEntry(arch, 2);
    u16 w;
    u16 h;
    h = q->x0 - 4;
    w = q->x2;
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(p->x3C, p->x3E, w, h);
    gfxSetColour(0, 0, 0, 0xA0);
    gfxDrawEnd();
    gfxDrawBegin(3);
    gfxSetQuadRect(p->x3C + w, p->x3E, 32.0f, h);
    drawStateQuadFinish(0);
    }
    {
    W w;
    w.v = 0;
    gfxSetVertexColours(kA, w, kB, w);
    }
    gfxDrawEnd();
    gfxDepthAddInState(-0.1f);
    {
    int wd = textWidthEscaped(messageTextResolve(p->x44), -1, 1.0f);
    f32 fw = wd;
    int x = (int)((f32)(p->x3C + 0x4E) - 0.5f * fw);
    s16 y = p->x3E;
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    textDrawFormattedSized(1.0f, 0.0f, x, y, 0xD, 0, 0, messageTextResolve(p->x44));
    }
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
