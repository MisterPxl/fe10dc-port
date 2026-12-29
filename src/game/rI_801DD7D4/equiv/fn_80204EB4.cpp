#include "game/names.h"
/* iconButtonsFramedDraw: draw of the weapon-type tab strip (8 icons, the selected one lit) followed by the
   selected type's name centred in the remaining width. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
void gfxDepthAdd(f32);
void iconCellDraw(s16, s16, int, int, int, int);
void windowFrameThreePartDraw(s16, s16, s16, int);
int textLineHeightScaled(f32, int);
int textWidthEscaped(f32, const char*, int);
const char* messageTextResolve(const char*);
void textDrawFormattedSized(f32, f32, s16, s16, int, int, int, const char*, ...);
extern char lbl_804CAA00[8], lbl_804CA9F8[8], lbl_804CA9F0[8], lbl_804CA9E8[8], lbl_804CA9E0[8], lbl_804CA9D8[8], lbl_804CA9D0[8], lbl_804CA9C8[8], lbl_804CA9C0[8];
}
#if TARGET_PC
struct Nd { u8 p[8]; FE10_P32(void) x8; };
#else
struct Nd { u8 p[8]; void* x8; };
#endif
#if TARGET_PC
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2f[5]; int x34; FE10_P32(Nd) x38; };
#else
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2f[5]; int x34; Nd* x38; };
#endif
#if TARGET_PC
class Tab { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(Ctx* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; int sel;
};
#else
class Tab { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(Ctx*);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; int sel;
};
#endif
static inline void* front(Ctx* c) { if (c->x34 != 0) return c->x38->x8; return 0; }
static inline BOOL lit(Tab* o, Ctx* c) {
    BOOL r = FALSE;
    BOOL b = FALSE;
    if (c->x2d == 0 && c->x2e == 0 && o->parent != 0) b = TRUE;
    if (b) {
        void* p = o->parent;
        if (front(c) == p) r = TRUE;
    }
    return r;
}
extern "C" void iconButtonsFramedDraw(Tab* o, Ctx* c) {
    f32 x, y;
    int i;
    int icon;
    s16 w, h;
    s16 rem;
    int ty;
    const char* s;
    o->v18(c);
    x = 0.0f;
    y = x;
    for (i = 0; i < 8; i++) {
        gfxStateBegin();
        gfxDepthAdd(0.01f);
        gfxStateEnd();
        switch (i) {
        case 0: icon = 0xb; break;
        case 1: icon = 0xc; break;
        case 2: icon = 0xd; break;
        case 3: icon = 0xe; break;
        case 4: icon = 0xf; break;
        case 5: icon = 0x10; break;
        case 6: icon = 0x16; break;
        case 7: icon = 0x17; break;
        default: icon = 0xb; break;
        }
        iconCellDraw((int)x, (int)y, icon, i == o->sel, lit(o, c), 0x10);
        x += 20.0f;
    }
    w = o->x1 - o->x0;
    h = o->iy1 - o->iy0;
    rem = w - x;
    ty = (h - textLineHeightScaled(1.0f, -1)) >> 1;
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    switch (o->sel) {
    case 0: s = messageTextResolve(lbl_804CAA00); break;
    case 1: s = messageTextResolve(lbl_804CA9F8); break;
    case 2: s = messageTextResolve(lbl_804CA9F0); break;
    case 3: s = messageTextResolve(lbl_804CA9E8); break;
    case 4: s = messageTextResolve(lbl_804CA9E0); break;
    case 5: s = messageTextResolve(lbl_804CA9D8); break;
    case 6: s = messageTextResolve(lbl_804CA9D0); break;
    case 7: s = messageTextResolve(lbl_804CA9C8); break;
    default: s = lbl_804CA9C0; break;
    }
    textDrawFormattedSized(0.8f, 0.0f, (int)(x + ((rem - textWidthEscaped(0.8f, s, -1)) >> 1)), (int)(y + ty - 1.0f), 1, 1, 0, s);
    windowFrameThreePartDraw((int)x, (int)y, rem, 0x10);
}
