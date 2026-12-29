#include "game/names.h"
#include "game/rS_8023FD30/types.h"
/* Scrolling list window helpers. */
struct ListWin {
    u8 pad00[0xA];
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 v12;
    s16 v14;
    s16 v16;
    s16 v18;
    u8 pad1A[4];
    s16 v1E;
    s16 v20;
    u8 pad22[0x56 - 0x22];
    s16 cursor;
    u8 pad58[4];
    s16 top;
    u8 pad5E[0x6C - 0x5E];
    u32 count;
};
struct Pt16 { s16 x, y; };
#if TARGET_PC
class UObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    const char* v0C() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x0C); }
};
#else
class UObj {
public:
    virtual void v08();
    virtual const char* v0C();
};
#endif
#if TARGET_PC
struct UProc {
    u8 pad00[0x40];
    FE10_P32(const char) v40;
    u32 v44;
    u8 pad48[0x64 - 0x48];
    FE10_P32(const char) v64;
};
#else
struct UProc {
    u8 pad00[0x40];
    const char* v40;
    u32 v44;
    u8 pad48[0x64 - 0x48];
    const char* v64;
};
#endif
struct UWin {
    u8 pad00[8];
    s16 x;
    s16 y;
    u8 pad0C[0x24 - 0xC];
    u8 v24;
};
extern "C" {
extern char lbl_803728A8[];
extern char lbl_80390F88[];
extern char lbl_803910B8[];
u32* uiNodeMapPoint(ListWin*, void*, Pt16*);
UProc* uiTaskWindowFindById(void*, s32, s32);
UObj* conversationListSelectedEntry(UProc*);
void* messageTextResolve(const char* s);
void messageArgSetString(s32, void*);
#if TARGET_PC
FE10_PROTO UWin* messageWindowBuildYesNo(p32arg, p32arg);
#else
UWin* messageWindowBuildYesNo(s32, s32);
#endif
void menuNodeCreate(UWin*, void*, s32);
UProc* spriteCreateActive(void*, void*);
void uiWindowTaskInit(UProc* p);

void conversationListScrollToIndex(ListWin* w, u32 i) {
    u32 n = w->count;
    if (i > n - 1) {
        i = (s16)(n - 1);
    }
    if ((int)i < 0) {
        i = 0;
    }
    if (n <= 7) {
        w->cursor = i;
        w->top = 0;
        return;
    }
    int top = w->top;
    if (n - top < 7) {
        w->cursor = i;
        w->top = n - 7;
        return;
    }
    if (top < (int)i && (int)(i - top) < 6) {
        w->cursor = i;
        return;
    }
    if (i == 0) {
        w->top = i;
        w->cursor = i;
        return;
    }
    w->cursor = i;
    w->top = i - 1;
}
void infoConfirmOpen(void* self) {
    UProc* a = uiTaskWindowFindById(self, 0x81, 0);
    UProc* b = uiTaskWindowFindById(self, 0x80, 0);
    messageArgSetString(0, messageTextResolve(conversationListSelectedEntry(a)->v0C()));
    const char* s = lbl_803728A8;
    b->v40 = s + 0x57;
    UWin* w = messageWindowBuildYesNo(0, 0);
    w->x = 0x180;
    w->y = 0x1B;
    w->v24 = 1;
    menuNodeCreate(w, self, 0);
    const char* h = s + 0x69;
    UProc* c = uiTaskWindowFindById(self, -0x1000, 0);
    if (c) {
        c->v64 = h;
    }
}
UProc* procBaseConversationSpawn(void* parent) {
    UProc* p = spriteCreateActive(lbl_80390F88, parent);
    if (p) {
        uiWindowTaskInit(p);
        p->v40 = lbl_803910B8;
        p->v44 = 0;
    }
    return p;
}
}
