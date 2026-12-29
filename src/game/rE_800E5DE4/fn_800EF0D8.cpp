#include "game/names.h"
/* Round 23 (r23b), exact: namePlateDrawFrame. From wip/r18_fn_800EF0D8.cpp; the only change is the callee prototype from
   docs/signatures/CATALOG.tsv, gfxStateLoadSheetTexture(void*, void*, u16): with it 'ori r5,r30,1' schedules before 'mr r4,r31'.
   The old draft's comment follows. */
/* namePlateDrawFrame (round 18): NOT at regs level (class other): same 97 instructions, one pair swapped. The original has
   'ori r5,r30,1' before 'mr r4,r31' in the gfxStateLoadSheetTexture call; ours schedules mr first. 30 spellings of the two arguments tried.
   The ternary as the fifth argument of gfxSetQuadRectOffset is what fixed the float argument schedule. Functionally the same code. */
/* namePlateDrawFrame: battle gauge frame sprite (the wide or narrow variant by b47), optionally as the glow pass. */
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
#if TARGET_PC
typedef struct GProc { u8 pad[0x3C]; FE10_P32(void) font; u8 pad40[7]; u8 b47; } GProc;
#else
typedef struct GProc { u8 pad[0x3C]; void* font; u8 pad40[7]; u8 b47; } GProc;
#endif
extern "C" {
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxStateLoadSheetTexture(void*, void*, u16);
extern void gfxSetAlphaScale(u8);
extern void gfxResetState(void);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);
static inline int GW(GProc* p) { int c = 0xF0; if (p->b47 == 0) c = 0xE8; return c; }
static inline int GH(GProc* p) { int d = 0x58; if (p->b47 == 0) d = 0x48; return d; }
void namePlateDrawFrame(f32 x, f32 y, GProc* p, int alpha, int flag) {
    int a;
    int f2;
    int fl;
    s16 ofs;
    f32 z = 404.0f;
    fl = 0x10;
    if (flag) {
        fl = 0x20;
        z -= 1.0f;
    }
    ofs = p->b47 == 0 ? 0 : -8;
    a = 5;
    if (p->b47 == 0) a = 0xA;
    gfxStateBegin();
    transformSetTranslateScale(x + ofs, y, z, 1.0f);
    gfxStateLoadSheetTexture(p->font, (void*)a, fl | 1);
    gfxSetAlphaScale(alpha);
    gfxStateEnd();
    gfxDrawBegin(1);
    {
        int d = 0x58;
        if (p->b47 == 0) d = 0x48;
        gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, p->b47 == 0 ? 0xE8 : 0xF0, d);
    }
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxResetState();
}
}
