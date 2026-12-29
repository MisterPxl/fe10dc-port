#include "game/names.h"
#include "game/rS_8023FD30/types.h"
/* Column headers of the talk list. */
struct Col4 { u8 r, g, b, a; };
#if TARGET_PC
class DrawW {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    u8 pad04[0x1E - 4];
    s16 x;
    s16 y;
    u8 pad22[0x38 - 0x22];
    u32 flags;
};
#else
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
#endif
extern "C" {
void gfxStateBegin(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u16);
#else
void gfxStateLoadTexture(s32, u16);
#endif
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
extern "C" {
void conversationListDrawHeader(DrawW* w, void* a) {
    /*P*/
    const char* s;
    int x;
    int y;
    int yy;
/*E*/
    Col4 t1; Col4 t2;
    w->v30();
    w->v18(a);
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(w->flags | 3));
    gfxStateEnd();
    Col4 c = {0xA2, 0x7A, 0x5C, 0xFF};
    x = w->x; y = w->y;
    gfxDrawBegin(5); yy = y + 1;
    pos(x, yy); *(u32*)&t1 = *(u32*)&c; gfxSetColourPacked(&t1);
    gfxTextSetOffsetX(2.0f, 1); gfxSetQuadCorner1Y(0.75f); s = lbl_80372780; gfxAppendText(messageTextResolve(s)); gfxDrawEnd();
    gfxDrawBegin(5);
    pos(x + 0x108, yy);
    *(u32*)&t2 = *(u32*)&c; gfxSetColourPacked(&t2);
    gfxTextSetOffsetX(2.0f, 1); gfxSetQuadCorner1Y(0.75f); gfxAppendText(messageTextResolve(lbl_80372780 + 0x15)); gfxDrawEnd();
}
}
