#include "game/names.h"
/* r19, `sched` level (lbl_804CF21C/lbl_804CF218 written as the literals 8.0f/291.0f). wip/fn_801B2150.cpp with the row loop written `for (row = 0; row < 9; row++, n++)` (fixes the loop-tail order)
   and the row statements reordered. Still `other`: 10 diff lines, all scheduling inside the first block of the row
   loop (original load order x3C, x20, x24, list, x1C and y built in its own register: addi r22,r7,0x22; subf r22,r0,r22;
   ours always loads x1C before list). All 720 orders of the six statements and five spellings of y were tried. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* movie/picture list window draw */
struct C4 { u8 r, g, b, a; };
struct TexH { u16 x0, x2; };
#if TARGET_PC
struct PInfo { s8 id; s8 x1; s8 x2; u8 x3; s8 x4; u8 pad[7]; FE10_BP32(const char) xC; };   /* picture list file: big-endian */
#else
struct PInfo { s8 id; s8 x1; s8 x2; u8 x3; s8 x4; u8 pad[7]; const char* xC; };
#endif
#if TARGET_PC
struct LNode { FE10_P32(LNode) prev; FE10_P32(LNode) next; FE10_P32(PInfo) val; };
#else
struct LNode { LNode* prev; LNode* next; PInfo* val; };
#endif
struct PList { u32 x0; LNode s; };
#if TARGET_PC
typedef struct LData { FE10_P32(void) arch; u8 p4[4]; FE10_P32(FE10_BP32(const char)) x8; FE10_P32(FE10_BP32(const char)) xC; FE10_P32(FE10_BP32(const char)) x10; u8 p14[4]; FE10_P32(PList) list; int x1C; int x20; int x24; u8 p28[0x14]; int x3C; } LData;
#else
typedef struct LData { void* arch; u8 p4[4]; const char** x8; const char** xC; const char** x10; u8 p14[4]; PList* list; int x1C; int x20; int x24; u8 p28[0x14]; int x3C; } LData;
#endif
#if TARGET_PC
struct N3 { FE10_P32(const char) a[3]; };
#else
struct N3 { const char* a[3]; };
#endif
struct I0 { LNode* n; }; struct It { I0 i; };
extern LData* lbl_804CB9BC;
/* lbl_804CF21C = 8.0f, lbl_804CF218 = 291.0f */
extern u8 lbl_803CAB38[];
extern const N3 lbl_8036DCC0;
extern s8 lbl_804CB9CC;
extern u16 lbl_804CB9D0[4];
extern void tutorialMenuScissorSetRect(void* p, void* arg);
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern void* tplGetEntry(void*, int);
extern const u8* textColourGet(int);
#if TARGET_PC
extern FE10_PROTO void tplEntryQuadDraw(void* a, int b, fe10_rgba, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_801BC88C(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12) tplEntryQuadDraw(a0, a1, *(const fe10_rgba*)(a2), a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)  /* FE10_PROTO */
#else
extern void tplEntryQuadDraw(void* a, int b, C4* c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
#endif
extern const char* messageTextResolve(const char*);
extern int textWidthEscaped(const char*, int, f32);
extern void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void gfxClearStateCallback(void);
#if TARGET_PC
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
extern void gfxSetStateCallback(void (*)(void*, void*), u16*);
#endif
extern void gfxDrawBegin(int);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetColour(int, int, int, int);
extern void gfxDrawEnd(void);
extern void rankPromptFrameDraw(int, int, int, int);
extern void infoCardFrameDraw(int, int, int, int);

static inline TexH* TexOf(int tile) { return *(TexH**)tplGetEntry(lbl_804CB9BC->arch, tile); }
#define Fix(tile, fl, xi, yi, W, H) do { \
    f32 fx_; f32 fy_; fy_ = yi; \
    fx_ = xi; \
    C4 t_; \
    C4 c_; \
    const u8* p_ = textColourGet(1); \
    c_.r = p_[0]; c_.g = p_[1]; c_.b = p_[2]; c_.a = 0xFF; \
    TexH** q_ = (TexH**)tplGetEntry(lbl_804CB9BC->arch, tile); \
    { u16 tw = (*q_)->x2, th = (*q_)->x0; *(u32*)&t_ = *(u32*)&c_; tplEntryQuadDraw(lbl_804CB9BC->arch, tile, &t_, 0x11, fl, fx_, fy_, fx_ + W, fy_ + H, 0.0f, 0.0f, tw, th); } \
} while (0)
#define Auto(tile, fl, xi, yi, W, H) do { \
    f32 fx_; f32 fy_; fy_ = yi; \
    fx_ = xi; \
    C4 c_; \
    C4 t_; \
    TexH** q_ = (TexH**)tplGetEntry(lbl_804CB9BC->arch, tile); \
    W = (*q_)->x2; \
    H = (*q_)->x0; \
    const u8* p_ = textColourGet(1); \
    c_.r = p_[0]; c_.g = p_[1]; c_.b = p_[2]; c_.a = 0xFF; \
    q_ = (TexH**)tplGetEntry(lbl_804CB9BC->arch, tile); \
    { u16 tw = (*q_)->x2, th = (*q_)->x0; *(u32*)&t_ = *(u32*)&c_; tplEntryQuadDraw(lbl_804CB9BC->arch, tile, &t_, 0x11, fl, fx_, fy_, fx_ + W, fy_ + H, 0.0f, 0.0f, tw, th); } \
} while (0)
static inline u32 Lk(u32* w, u32 k) {
    while (k >= 32) { k -= 32; w++; }
    return *w & (1 << k);
}
static inline int Dist(LNode* a, LNode* b) { int n = 0; while (a != b) { a = a->next; n++; } return n; }
#define FIND_(N,P,F) static inline int P(PInfo* p, s8 v) { int ok = 0; if (p->id >= 0 && v == p->F) ok = 1; return ok; } \
 static inline It N(LNode* first, LNode* last, LNode* it) { s8 v = it->val->F; while (first != last && !P(first->val, v)) first = first->next; It r; r.i.n = first; return r; }
FIND_(F2,P2,x2) FIND_(F1,P1,x1) FIND_(F4,P4,x4)

static inline void Rows(int bx) {
    It found;

    LNode* it;
    int y;
    int x;
    int n;
    int row;
    LNode* e0;
    const char* s;
/*E*/
    PList* l;
    n = lbl_804CB9BC->x3C / 32;
    l = lbl_804CB9BC->list;
    it = l->s.next;
    e0 = &l->s;
    {
    int k2 = n;
    if (n >= 0) {
        for (; k2 > 0; k2--) it = it->next;
    } else {
        for (; k2 < 0; k2++) it = it->prev;
    }
    }
    for (row = 0; row < 9; row++, n++) {
        if (it == e0) break;
        {
        LData* d = lbl_804CB9BC;
        int mode; LNode* end; LNode* beg;
        beg = d->list->s.next;
        y = row * 0x20 + d->x20 + 0x22; y -= d->x3C % 32;
        x = d->x1C + 0xF5;
        end = &d->list->s;
        mode = d->x24;
        switch (mode) {
        case 0: found = F2(beg,end,it); break;
        case 1: found = F1(beg,end,it); break;
        case 2: found = F4(beg,end,it); break;
        }
        if (n == Dist(beg, found.i.n)) {
            switch (mode) {
            case 0: s = messageTextResolve(d->x8[it->val->x2]); break;
            case 1: s = messageTextResolve(d->xC[it->val->x1]); break;
            case 2: s = messageTextResolve(d->x10[it->val->x4]); break;
            }
            rankPromptFrameDraw(bx + 0x18, y - 2, 0x70, 0x1C);
            gfxSelectScreenMatrix();
            textDrawFormattedSized(1.0f, 0.0f, bx + 0x50 - textWidthEscaped(s, -1, 1.0f) / 2, y, 0x34, 1, 0, s);
        }
        infoCardFrameDraw(x, y + 0x12, 0x123, 0x80);
        gfxDepthAddInState(-1.0f);
        s = messageTextResolve(it->val->xC);
        {
        u8 c;
        if (Lk((u32*)(lbl_803CAB38 + 0xDC), it->val->id) == 0) c = 0;
        else c = Lk((u32*)(lbl_803CAB38 + 0xF0), it->val->id) ? 1 : 0x14;
        textDrawFormattedSized(1.0f, 0.0f, x + 8, y, c, 1, 0, s);
        }
        gfxDepthAddInState(1.0f);
        }
        it = it->next;
    }
}
#pragma use_lmw_stmw off
void tutorialMenuDrawTabs(void) {

    int by;
    int xx;
    int yy;
    int h2;
    int w2;
    int x;
    int y;
    int col;
    int i;
    u16 w;
    int bx;
    u16 h;
    const char* s;
/*E*/
    gfxDepthAddInState(-1.0f);
    {
    N3 names = lbl_8036DCC0;
    for (i = 0; i < 3; i++) {
        LData* d = lbl_804CB9BC;
        f32 f;
        x = d->x1C;
        y = i * 0x1C + d->x20 + 10;
        if (d->x24 == i) { f = 2.0f; col = 0x35; } else { f = 0.0f; col = 0; }
        gfxDepthAddInState(-(1.4f - 0.2f * i) - f);
        Auto(1, 0, x, y, w, h);
        gfxDepthAddInState(-0.1f);
        gfxSelectScreenMatrix();
        {
        s = messageTextResolve(names.a[i]);
        textDrawFormattedSized(1.0f, 0.0f, x + 0x34 - textWidthEscaped(s, -1, 1.0f) / 2, y + 4, col, 1, 0, s);
        }
        gfxDepthAddInState(0.1f + ((1.4f - 0.2f * i) + f));
    }
    }
    {
    bx = lbl_804CB9BC->x1C + 0x61;
    by = lbl_804CB9BC->x20;
    {
    w2 = 0x72;
    h2 = 0x104;
    gfxDepthAddInState(-1.0f);
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(bx, by + 0xC, 458.0f, 291.0f);
    gfxSetColour(0x35, 0x2D, 0x23, 0xFF);
    gfxDrawEnd();
    gfxDepthAddInState(-1.0f);
    Auto(6, 0, bx, by, w, h);
    Auto(7, 0, bx, by + 0x12F, w, h);
    Fix(8, 0, bx, by + 0xC, 8.0f, 291.0f);
    Fix(8, 0, bx + 0x1CA, by + 0xC, 8.0f, 291.0f);
    {
    xx = bx + 0xF;
    yy = by + 0x14;
    Auto(2, 0, xx, yy, w, h);
    Fix(3, 0, xx + 8, yy, w2, 8.0f);
    Auto(2, 1, xx + 0x7A, yy, w, h);
    Fix(4, 0, xx, yy + 8, 8.0f, h2);
    Fix(5, 0, xx + 8, yy + 8, w2, h2);
    Fix(4, 1, xx + 0x7A, yy + 8, 8.0f, h2);
    Auto(2, 2, xx, yy + 0x10C, w, h);
    Fix(3, 2, xx + 8, yy + 0x10C, w2, 8.0f);
    Auto(2, 3, xx + 0x7A, yy + 0x10C, w, h);
    }
    gfxDepthAddInState(-1.0f);
    gfxDepthAddInState(-2.0f);
    if (!lbl_804CB9CC) lbl_804CB9CC = 1;
    lbl_804CB9D0[0] = bx; lbl_804CB9D0[1] = by + 0x20; lbl_804CB9D0[2] = 0x1C0; lbl_804CB9D0[3] = 0x100;
    gfxStateBegin();
    gfxSetStateCallback(tutorialMenuScissorSetRect, lbl_804CB9D0);
    gfxStateEnd();
    Rows(bx);
    }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    gfxDepthAddInState(6.0f);
}
}
