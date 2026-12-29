#include "game/names.h"
#include "game/rS_8023FD30/types.h"
/* Column headers of the talk list. */
struct Col4 { u8 r, g, b, a; };
class DrawW {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(void*);
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    u8 pad04[0x1E - 4];
    s16 x;
    s16 y;
    u8 pad22[0x38 - 0x22];
    u32 flags;
};
extern "C" {
void gfxStateBegin(void);
void gfxStateLoadTexture(s32, u16);
void gfxStateEnd(void);
void gfxDrawBegin(s32);
void gfxSetQuadPos(f32, f32);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(Col4*);
#endif
void gfxTextSetOffsetX(f32, s32);
void gfxSetQuadCorner1Y(f32);
const char* messageTextResolve(const char*);
void gfxAppendText(const char*);
void gfxDrawEnd(void);
extern char lbl_80372780[];
}
static inline void setCol(Col4 c) { gfxSetColourPacked(&c); }
static inline void pos(int x, int y) { gfxSetQuadPos(x, y); }
static inline void txt(const char* s) {
    gfxTextSetOffsetX(2.0f, 1);
    gfxSetQuadCorner1Y(0.75f);
    gfxAppendText(messageTextResolve(s));
    gfxDrawEnd();
}
extern "C" {
void conversationListDrawHeader(DrawW* w, void* a) {
    w->v30();
    w->v18(a);
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(w->flags | 3));
    gfxStateEnd();
    Col4 c = {0xA2, 0x7A, 0x5C, 0xFF};
    int x = w->x;
    int y0 = w->y;
    gfxDrawBegin(5);
    pos(x, y0 + 1);
    setCol(c);
    txt(lbl_80372780);
    gfxDrawBegin(5);
    pos(x + 0x108, y0 + 1);
    setCol(c);
    txt(lbl_80372780 + 0x15);
}
}
/* WIP: column header draw. Calls and order fit. The colour local belongs at 0x8 and its two by-value
   copies at 0x10 and 0xC, and the y load should reuse r31 with y+1 in r29. */
