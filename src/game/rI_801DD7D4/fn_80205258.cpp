#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u16);
#else
void gfxStateLoadTexture(int, u16);
#endif
void iconCellDraw(s16, s16, int, int, int, int);
int textLineHeightScaled(f32, int);
int textWidthEscaped(f32, const char*, int);
const char* itemSlotNameText(void*);
void uiTextDrawColour(s16, s16, int, const char*, ...);
const char* messageTextResolve(void*);
void textDrawFormattedSimple(s16, s16, int, const char*, ...);
void gfxDrawBegin(int);
typedef struct C4 { u8 r, g, b, a; } C4;
const C4* textColourGet(int);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4*);
#endif
void gfxTextSetOffsetXColour(int, const C4*, f32);
void textDrawNumberAligned(int, int, int, int, int);
void gfxDrawEnd(void);
extern u8 lbl_8036F328[];
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2[5]; int x34; struct Ctx_x38_t { u8 p[8]; FE10_P32(void) x8; }; FE10_P32(Ctx_x38_t) x38; };
#else
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2[5]; int x34; struct { u8 p[8]; void* x8; }* x38; };
#endif
#if TARGET_PC
struct VD { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); } };
#else
struct VD { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(void*); };
#endif
#if TARGET_PC
struct T5 { u8 p[0x3c]; FE10_P32(void) x3c; u32 x40; };
#else
struct T5 { u8 p[0x3c]; void* x3c; u32 x40; };
#endif
void uiIconButtonsDraw(T5* o, Ctx* a) {
    int i;
    f32 x, step, y;
    ((VD*)o)->v18(a);
    x = 0.0f;
    y = x;
    step = 20.0f;
    for (i = 0; i < 8; i++) {
        int k;
        gfxStateBegin();
        gfxDepthAdd(0.01f);
        gfxStateEnd();
        switch (i) {
        case 0: k = 0xb; break;
        case 1: k = 0xc; break;
        case 2: k = 0xd; break;
        case 3: k = 0xe; break;
        case 4: k = 0xf; break;
        case 5: k = 0x10; break;
        case 6: k = 0x16; break;
        case 7: k = 0x17; break;
        default: k = 0xb; break;
        }
        int hl = 0;
        int b = 0;
        if (!a->x2d && !a->x2e && o->x3c) b = 1;
        if (b) {
            void* t;
            void* c = o->x3c;
            if (a->x34) t = a->x38->x8; else t = 0;
            if (t == c) hl = 1;
        }
        iconCellDraw((s16)x, (s16)y, k, (u32)i == o->x40, hl, 0x10);
        x += step;
    }
}
}
