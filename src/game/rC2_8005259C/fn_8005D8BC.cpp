#include "game/names.h"
/* Menu row draws. `top` is s16 even though it is computed as an int: that alone orders r29/r30. */
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw off
#if TARGET_PC
class ECmd { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void _vpad0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void _vpad1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void _vpad2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void _vpad3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } const char* v18(MenuEntry* e) { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x18, e); } };
#else
class ECmd { public: VPAD(0) VPAD(1) VPAD(2) VPAD(3) virtual const char* v18(MenuEntry* e); };
#endif
#if TARGET_PC
typedef struct MEnt { u8 pad0[0x30]; s16 x; s16 y; FE10_P32(ECmd) cmd; u8 b38; u8 active; } MEnt;
#else
typedef struct MEnt { u8 pad0[0x30]; s16 x; s16 y; ECmd* cmd; u8 b38; u8 active; } MEnt;
#endif
#if TARGET_PC
class SelfD { public:
  uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
  void _vpad0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void _vpad1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void _vpad2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void _vpad3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void _vpad4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void _vpad5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void _vpad6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void _vpad7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
  void _vpad8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void _vpad9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void _vpad10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void _vpad11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void _vpad12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void _vpad13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void _vpad14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void _vpad15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
  void _vpad16() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void _vpad17() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } 
  void v50(Menu* m) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50, m); }
  void v54(MEnt* e) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54, e); }
};
#else
class SelfD { public:
  VPAD(0) VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
  VPAD(8) VPAD(9) VPAD(10) VPAD(11) VPAD(12) VPAD(13) VPAD(14) VPAD(15)
  VPAD(16) VPAD(17) 
  virtual void v50(Menu* m);
  virtual void v54(MEnt* e);
};
#endif
extern "C" {
int textLineHeightScaled(int n, f32 s);
int textWidthEscaped(const char* str, int n, f32 s);
void menuLineHighlightIconsDraw(int a, s16 b, u8 c);
void menuLineHighlightIconsAltDraw(int a, s16 b, u8 c);
void gfxDrawBegin(int n);
void gfxSetQuadPos(f32 x, f32 y);
void gfxTextSetOffsetX(int a, f32 s);
void gfxAppendText(const char* s);
void gfxDrawEnd(void);
}
extern "C" void menuLineLabelDraw(SelfD* self, Menu* m, MEnt* e) {
    const char* s;
    int fh;
    s16 top;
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

extern "C" void menuLineLabelDrawMarked(SelfD* self, Menu* m, MEnt* e) {
    const char* s;
    int fh;
    s16 top;
    int tw;
    s16 w;

    w = m->owner->v50();
    top = (0x1f - textLineHeightScaled(-1, 1.0f)) >> 1;
    s = e->cmd->v18((MenuEntry*)e);
    tw = textWidthEscaped(s, -1, 1.0f);
    menuLineHighlightIconsAltDraw(0, e->y, e->b38);
    self->v50(m);
    gfxDrawBegin(5);
    gfxSetQuadPos((f32)((w - tw) >> 1), (f32)(top + e->y));
    self->v54(e);
    gfxTextSetOffsetX(1, 2.0f);
    gfxAppendText(e->cmd->v18((MenuEntry*)e));
    gfxDrawEnd();
}
