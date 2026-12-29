#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
typedef struct RangeState { FE10_P32(void) x0; } RangeState;
#else
typedef struct RangeState { void* x0; } RangeState;
#endif
extern u8 lbl_803CA870[];
extern char lbl_804CA990[8];
extern char lbl_8036F03C[];
void unitAnimRecordStartByName(void*, const char*, int, int, int);
void unitPanelModelAttach(void*, void*);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void* uiTaskWindowFindById(void*, int, int);
int unitItemListNextSlot(void*, int);
void uiSlideTaskInsertEntry(void*, void*);
void uiTaskWindowRemove(void*, void*, int);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void gridCursorToCellScrolling(void*, int);
void procChildCountDec(void*);
void menuNodeRebuildRows(void*);
void nodeHoldParent(void*);
void* itemSlotAttrsPtr(void*);
#if TARGET_PC
typedef struct Sub { u8 pad[0x40]; FE10_P32(void) x40; } Sub;
#else
typedef struct Sub { u8 pad[0x40]; void* x40; } Sub;
#endif
#if TARGET_PC
typedef struct LM {
    u8 pad[0xa]; s16 xa, xc; u8 p2[0x3e]; u8 x4c; u8 p3[3]; s16 x50; u8 x52; u8 p4[0x11]; FE10_P32(const char) x64; u8 p5[0xc]; FE10_P32(void) x74; u32 x78; u32 x7c;
} LM;
#else
typedef struct LM {
    u8 pad[0xa]; s16 xa, xc; u8 p2[0x3e]; u8 x4c; u8 p3[3]; s16 x50; u8 x52; u8 p4[0x11]; const char* x64; u8 p5[0xc]; void* x74; u32 x78; u32 x7c;
} LM;
#endif
typedef struct Mp { u8 p[0xa6]; s8 xa6; } Mp;
static inline void setA6(Mp* m, s8 v) { m->xa6 = v; }
#if TARGET_PC
typedef struct Proc { u8 pad[0x40]; FE10_P32(void) x40; FE10_P32(Sub) x44; u8 pad48[4]; FE10_P32(LM) x4c; u8 pad50[0xc]; FE10_P32(Mp) x5c; } Proc;
#else
typedef struct Proc { u8 pad[0x40]; void* x40; Sub* x44; u8 pad48[4]; LM* x4c; u8 pad50[0xc]; Mp* x5c; } Proc;
#endif
typedef struct Mp9 { u8 p[0x2c]; u8 x2c; } Mp9;
#if TARGET_PC
typedef struct P9 { u8 p[0x5c]; FE10_P32(Mp) x5c; } P9;
#else
typedef struct P9 { u8 p[0x5c]; Mp* x5c; } P9;
#endif
void* itemSlotCanBeDiscarded(void*);
static inline void help(void* o, const char* s0) {
    const char* s = s0;
    LM* p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
    if (p != NULL) p->x64 = s;
}
static inline void lmOff(LM* m) {
    m->x4c = 0;
    m->x74 = 0;
    m->x78 = 0;
    m->x50 = unitItemListNextSlot(m, 0);
}
void outfitMenuReturnResetList(Proc* o) {
    Mp* m = o->x5c;
    const char* s;
    LM* p;
    procChildCountDec(m);
    {
        int v = m->xa6;
        menuNodeRebuildRows(m);
        setA6(m, v);
    }
    nodeHoldParent(o->x5c);
    { LM* l = o->x4c; lmOff(l); }
    uiSlideTaskMoveEntryToEnd(o, o->x40);
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(lbl_803CA870))))
#else
    if (*(void**)lbl_803CA870)
#endif
    {
#if TARGET_PC
        unitAnimRecordStartByName(((void*)fe10_p32(*(u32*)(lbl_803CA870))), lbl_804CA990, 4, 0, 0);
#else
        unitAnimRecordStartByName(*(void**)lbl_803CA870, lbl_804CA990, 4, 0, 0);
#endif
    }
    if (o->x44 && o->x44->x40) unitPanelModelAttach(o->x44, o->x44->x40);
    s = lbl_8036F03C + 0x4b;
    p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
    if (p != NULL) p->x64 = s;
}
void outfitMenuReturnResetListUnequip(Proc* o) {
    Mp* m = o->x5c;
    const char* s;
    LM* p;
    procChildCountDec(m);
    {
        int v = m->xa6;
        menuNodeRebuildRows(m);
        setA6(m, v);
    }
    nodeHoldParent(o->x5c);
    {
        void* t;
        LM* l = o->x4c;
        t = o->x40;
        lmOff(l);
        uiSlideTaskMoveEntryToEnd(o, t);
    }
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(lbl_803CA870))))
#else
    if (*(void**)lbl_803CA870)
#endif
    {
#if TARGET_PC
        unitAnimRecordStartByName(((void*)fe10_p32(*(u32*)(lbl_803CA870))), lbl_804CA990, 4, 0, 0);
#else
        unitAnimRecordStartByName(*(void**)lbl_803CA870, lbl_804CA990, 4, 0, 0);
#endif
    }
    if (o->x44 && o->x44->x40) unitPanelModelAttach(o->x44, o->x44->x40);
    s = lbl_8036F03C + 0x4b;
    p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
    if (p != NULL) p->x64 = s;
}
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct W7 { FE10_P32(void) vt; int rc; u8 p[2]; s16 xa, xc; u8 p2[0x42]; u8 x50, x51; u8 p3[2]; s16 x54; u8 p4[0x26]; int x7c, x80; } W7;
#else
typedef struct W7 { void* vt; int rc; u8 p[2]; s16 xa, xc; u8 p2[0x42]; u8 x50, x51; u8 p3[2]; s16 x54; u8 p4[0x26]; int x7c, x80; } W7;
#endif
#if TARGET_PC
typedef struct P7 { u8 p[0x40]; FE10_P32(W7) x40; u8 p2[0xc]; FE10_P32(RObj) x50; FE10_P32(W7) x54; FE10_P32(W7) x58; } P7;
#else
typedef struct P7 { u8 p[0x40]; W7* x40; u8 p2[0xc]; RObj* x50; W7* x54; W7* x58; } P7;
#endif
#define REL(fld) { RObj* r = (RObj*)o->fld; if (r) { if (--r->rc == 0 && r) r->destroy(1); o->fld = 0; } }
void itemTradeScreenClose(P7* o) {
    W7* l = o->x40;
    uiSlideTaskInsertEntry(o, l);
    {
        s16 q[2];
        q[0] = l->xa;
        q[1] = 0x1c;
        uiSlideTaskCreateModeB(o, l, q, 0);
    }
    gridCursorToCellScrolling(l, l->x54);
    l->x51 = 0;
    l->x7c = 0;
    l->x80 = 0;
    {
        s16 q[2];
        s16 y = o->x54->xc;
        q[0] = 0x189;
        q[1] = y;
        uiSlideTaskCreateModeC(o, o->x54, q, 1);
    }
    REL(x54);
    {
        s16 q[2];
        s16 y = o->x58->xc;
        q[0] = 0x197;
        q[1] = y;
        uiSlideTaskCreateModeC(o, o->x58, q, 0);
    }
    REL(x58);
    uiTaskWindowRemove(o, o->x50, 0);
    REL(x50);
}
void convoyMenuReturn(P9* o) {
    Mp* m = o->x5c;
    const char* s;
    LM* p;
    {
        int v = m->xa6;
        menuNodeRebuildRows(m);
        setA6(m, v);
    }
    {
        Mp9* n = (Mp9*)o->x5c;
        if (!(n->x2c & 4)) nodeHoldParent(n);
        procChildCountDec(n);
    }
    s = lbl_8036F03C + 0x1bb;
    p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
    if (p != NULL) p->x64 = s;
}
static inline void lmFilter(LM* m, void* f, u32 v) {
    m->x74 = f;
    m->x78 = v;
}
void dropItemListOpen(Proc* o) {
    LM* m = o->x4c;
    const char* s;
    LM* p;
    m->x4c = 1;
    lmFilter(m, itemSlotCanBeDiscarded, *(u32*)lbl_803CA870);
    m->x50 = unitItemListNextSlot(m, 0);
    uiSlideTaskMoveEntryToEnd(o, m);
    s = lbl_8036F03C + 0x252;
    p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
    if (p != NULL) p->x64 = s;
}
}
