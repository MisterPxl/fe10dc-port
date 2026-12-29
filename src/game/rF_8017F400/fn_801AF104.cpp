#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* title bars and caption */
#if TARGET_PC
typedef struct PData { u8 pad[0x10]; FE10_P32(void) x10; } PData;
#else
typedef struct PData { u8 pad[0x10]; void* x10; } PData;
#endif
extern char lbl_8036D68C[];
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxDrawBegin(int);
extern void gfxSetQuadCorner0(f32, f32, f32, f32);
extern void gfxSetQuadCorner1(f32, f32, f32, f32);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);
extern const char* messageTextResolve(const char*);
extern int textWidthEscaped(const char* s, int n, f32 scale);
extern void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, int c, int d, int e, const char* fmt, ...);
void trialResultDrawTitle(PData* d) {
    int b = 0x4A;
    int a = 0x12;
    gfxDepthAddInState(-1.0f);
    gfxStateBegin();
    gfxStateLoadSheetTexture(d->x10, 1, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorner0(304.0f, a, 0.0f, 0.0f);
    gfxSetQuadCorner1(608.0f, b, 304.0f, 56.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorner0(0.0f, a, 304.0f, 0.0f);
    gfxSetQuadCorner1(304.0f, b, 0.0f, 56.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    {
        const char* t = messageTextResolve(lbl_8036D68C + 0x1BD);
        f32 w = textWidthEscaped(t, -1, 1.2f);
        textDrawFormattedSized(1.2f, 0.0f, 304.0f - 0.5f * w, 0x1E, 2, 0, 0, t);
    }
    gfxDepthAddInState(2.0f);
}
}
