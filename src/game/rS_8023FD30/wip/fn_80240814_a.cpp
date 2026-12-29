#include "game/names.h"
#include "game/rS_8023FD30/types.h"
/* List window: cursor item, list walk, row draw. */
struct Pt16 { s16 x, y; };
#if TARGET_PC
struct LNode { FE10_P32(LNode) prev; FE10_P32(LNode) next; FE10_P32(void) val; };
#else
struct LNode { LNode* prev; LNode* next; void* val; };
#endif
#if TARGET_PC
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
    u8 pad22[0x38 - 0x22];
    u32 flags;
    u8 pad3C[0x56 - 0x3C];
    s16 cursor;
    u8 pad58[4];
    s16 top;
    u8 pad5E[0x6C - 0x5E];
    u32 count;
    FE10_P32(LNode) last;
    FE10_P32(LNode) first;
};
#else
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
    u8 pad22[0x38 - 0x22];
    u32 flags;
    u8 pad3C[0x56 - 0x3C];
    s16 cursor;
    u8 pad58[4];
    s16 top;
    u8 pad5E[0x6C - 0x5E];
    u32 count;
    LNode* last;
    LNode* first;
};
#endif
extern "C" {
u32* uiNodeMapPoint(ListWin*, void*, Pt16*);

static inline LNode* adv(LNode* it, s16 n) {
    if (n >= 0) {
        for (; n > 0; n--) {
            it = it->next;
        }
    } else {
        for (; n < 0; n++) {
            it = it->prev;
        }
    }
    return it;
}
struct R4 { s16 a, b, c, d; };
static inline void setR(ListWin* w, s16 a, s16 b, s16 c, s16 d) { w->v12 = a; w->v14 = b; w->v16 = c; w->v18 = d; }
static inline s16 cur(ListWin* w) { return w->cursor - w->top; }
static inline s16 rowH(ListWin* w) { return 0x1E; }
struct Pt { s16 x, y; Pt() {} Pt(s16 a, s16 b) { x = a; y = b; } };
static inline u32* get(ListWin* w, void* t, Pt p);
u32 conversationListCursorPoint(ListWin* w) {
    u32 tmp; Pt16 p; s16 c = cur(w); p.x = w->v1E; p.y = c * 0x1E + w->v20; return *uiNodeMapPoint(w, &tmp, &p);
}
void* conversationListSelectedEntry(ListWin* w) {
    if (w->count == 0) {
        return 0;
    }
    return adv(w->first, w->cursor)->val;
}
void conversationFrameLayout(ListWin* w) {
    setR(w, 6, 3, (s16)(w->x1 - w->x0) - 6, (s16)(w->y1 - w->y0) - 3);
    w->v1E = 0x10;
    w->v20 = 0;
}
}
