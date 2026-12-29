#include "game/names.h"
#include "game/rS_8023FD30/types.h"
#pragma auto_inline off
struct Col4 { u8 r, g, b, a; };
#if TARGET_PC
class Item {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    const char* v0C() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); }
    int kind;
};
#else
class Item {
public:
    virtual void v08();
    virtual const char* v0C();
    virtual void v10();
    virtual void v14();
    virtual int v18();
    virtual void v1C();
    virtual int v20();
    int kind;
};
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct LW {
    FE10_P32(void) vt;
    u8 pad04[0x12 - 4];
    s16 v12;
    s16 v14;
    s16 v16;
    s16 v18;
    u8 pad1A[0x38 - 0x1A];
    u32 flags;
};
#else
struct LW {
    void* vt;
    u8 pad04[0x12 - 4];
    s16 v12;
    s16 v14;
    s16 v16;
    s16 v18;
    u8 pad1A[0x38 - 0x1A];
    u32 flags;
};
#endif
extern "C" {
extern char lbl_80372780[];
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
void gfxDepthAdd(f32);
int textLineHeightScaled(int, f32);
void textDrawFormattedSimple(int, s16, u8, const char*, ...);
void scrollListRowFrameDraw(int, s16, s16, int);
}
static inline void setCol(Col4 c) { gfxSetColourPacked(&c); }
static inline void pos(int x, int y) { gfxSetQuadPos(x, y); }
extern "C" {
void conversationListDrawEntry(LW* w, int x, int y, Item* it) {
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(w->flags | 3));
    gfxStateEnd();
int d = (0x1E - textLineHeightScaled(-1, 1.0f)) >> 1; bool off = it->v20() == 0; int yy = y + d; textDrawFormattedSimple(x, yy, off, messageTextResolve(it->v0C()));
    Col4 c = {0xFF, 0xBC, 0x75, 0xFF};
    switch (it->kind) {
    case 0:
        gfxDrawBegin(5);
        pos(x + 0x12A, yy);
        setCol(c);
        gfxTextSetOffsetX(2.0f, 1);
        gfxAppendText(messageTextResolve(lbl_80372780 + 0x4F));
        gfxDrawEnd();
        break;
    case 1:
        gfxDrawBegin(5);
        pos(x + 0x12A, yy);
        setCol(c);
        gfxTextSetOffsetX(2.0f, 1);
        switch (it->v18()) {
        case 1:
            gfxAppendText(messageTextResolve(lbl_80372780 + 0x61));
            break;
        case 2:
            gfxAppendText(messageTextResolve(lbl_80372780 + 0x74));
            break;
        case 3:
            gfxAppendText(messageTextResolve(lbl_80372780 + 0x87));
            break;
        }
        gfxDrawEnd();
        break;
    }
    gfxStateBegin();
    gfxDepthAdd(1.8f);
    gfxStateEnd();
    scrollListRowFrameDraw(x, y + 0x16, (s16)(w->v16 - w->v12) - 0x40, 0x10);
    gfxStateBegin();
    gfxDepthAdd(-1.8f);
    gfxStateEnd();
}
}
