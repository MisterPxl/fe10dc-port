#include "game/names.h"
/* NEAR MISS: 4 of 82 words (menuLineLabelDrawMarked differs only in the callee menuLineHighlightIconsAltDraw). `w` wants r29 and
 * `top` r30, ours are swapped. Declaration order, an inline for the centring and an int w did not help. */
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw off
class ECmd { public: VPAD(0) VPAD(1) VPAD(2) VPAD(3) virtual const char* v18(MenuEntry* e); };
#if TARGET_PC
typedef struct MEnt { u8 pad0[0x30]; s16 x; s16 y; FE10_P32(ECmd) cmd; u8 b38; u8 active; } MEnt;
#else
typedef struct MEnt { u8 pad0[0x30]; s16 x; s16 y; ECmd* cmd; u8 b38; u8 active; } MEnt;
#endif
class SelfD { public:
  VPAD(0) VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
  VPAD(8) VPAD(9) VPAD(10) VPAD(11) VPAD(12) VPAD(13) VPAD(14) VPAD(15)
  VPAD(16) VPAD(17) 
  virtual void v50(Menu* m);
  virtual void v54(MEnt* e);
};
extern "C" {
int textLineHeightScaled(int n, f32 s);
int textWidthEscaped(const char* str, int n, f32 s);
void menuLineHighlightIconsDraw(int a, s16 b, u8 c);
void gfxDrawBegin(int n);
void gfxSetQuadPos(f32 x, f32 y);
void gfxTextSetOffsetX(int a, f32 s);
void gfxAppendText(const char* s);
void gfxDrawEnd(void);
}
extern "C" void menuLineLabelDraw(SelfD* self, Menu* m, MEnt* e) {
        const char* s;
    int fh;
    int top;
    int tw;
    s16 w;

    w = m->owner->v50();
    top = (0x1f - textLineHeightScaled(-1, 1.0f)) >> 1;
    s = e->cmd->v18((MenuEntry*)e);
    tw = textWidthEscaped(s, -1, 1.0f);
    menuLineHighlightIconsDraw(0, e->y, e->b38);
    self->v50(m);
    gfxDrawBegin(5);
    gfxSetQuadPos((f32)((w - tw) >> 1), (f32)(top + e->y));
    self->v54(e);
    gfxTextSetOffsetX(1, 2.0f);
    gfxAppendText(e->cmd->v18((MenuEntry*)e));
    gfxDrawEnd();
}
/* SOLVED: see ../fn_8005D8BC.cpp (declare top as s16). Kept only for history. */
