#include "game/names.h"
/* wip near misses for fn_801F9938.cpp (whole file kept so declarations stay together):
   outfitMenuIsActiveDrop: size 0x44, want 0x3C; 9 of 15 words differ
   outfitIconPanelCallbackSet: size 0x30, want 0x1C; 7 of 7 words differ
   shopTextPanelLayout: 4 of 14 words differ
   convoyCaptionPanelLayout: 4 of 14 words differ
   shopItemSlotPanelLayout: 13 of 17 words differ
*/
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off

extern "C" {

#if TARGET_PC
typedef struct RangeState { FE10_P32(void) x0; u8 pad[0x12c]; } RangeState;
#else
typedef struct RangeState { void* x0; u8 pad[0x12c]; } RangeState;
#endif
extern RangeState lbl_803CA870;
extern char lbl_803CAB38[];
extern char lbl_8036F03C[];
extern char lbl_8038D254[];
extern char lbl_8038DF6C[];
extern char lbl_8038DF60[];
extern char lbl_8038DF48[];
extern char lbl_8038DF2C[];
extern char lbl_8038DF10[];
extern char lbl_8038DEC4[];
extern char lbl_8038DEB4[];
extern char lbl_8038DE94[];
extern char lbl_8038DE78[];
extern char lbl_8038DE6C[];
extern char lbl_8038DE50[];
extern char lbl_8038DE44[];
extern char lbl_804CA980[8];
extern char lbl_804CA978[8];
extern char lbl_804CA970[8];
extern char lbl_804CA968[8];
void uiSlideTaskMoveEntryToEnd(void*, void*);
void* uiTaskWindowFindById(void*, int, int);
int unitItemListNextSlot(void*, int);
void procChildCountInc(void*);
void procScriptGotoState(void*, int);
void unitSwapToAlternateClass(void*);
void* procFindByScript(void*);
void unitPanelModelAttach(void*, void*);
int outfitNothingToDrop(void*);
int messageTextResolve(const char*);
int gameDataHasConvoy(void*);
void menuNodeCloseDestroy(void*, void*);
void menuNodeOpenResetActionState(void);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void gfxSetRgbScale(int);

#if TARGET_PC
typedef struct LM {
    u8 pad[0x4c];
    u8 x4c;
    u8 pad4d[3];
    s16 x50;
    u8 pad52[0x64 - 0x52];
    FE10_P32(const char) x64;
} LM;
#else
typedef struct LM {
    u8 pad[0x4c];
    u8 x4c;
    u8 pad4d[3];
    s16 x50;
    u8 pad52[0x64 - 0x52];
    const char* x64;
} LM;
#endif
#if TARGET_PC
typedef struct Sub { u8 pad[0x40]; FE10_P32(void) x40; } Sub;
#else
typedef struct Sub { u8 pad[0x40]; void* x40; } Sub;
#endif
#if TARGET_PC
typedef struct Proc {
    u8 pad[0x44];
    FE10_P32(Sub) x44;
    u8 pad48[4];
    FE10_P32(LM) x4c;
    u8 pad50[4];
    FE10_P32(u8) x54;
    u8 pad58[4];
    FE10_P32(void) x5c;
    u8 pad60[0x68 - 0x60];
    FE10_P32(void) x68;
    u8 x6c;
} Proc;
#else
typedef struct Proc {
    u8 pad[0x44];
    Sub* x44;
    u8 pad48[4];
    LM* x4c;
    u8 pad50[4];
    u8* x54;
    u8 pad58[4];
    void* x5c;
    u8 pad60[0x68 - 0x60];
    void* x68;
    u8 x6c;
} Proc;
#endif

void convoyListActivate(Proc* o) { o->x54[0x51] = 1; }

void convoyTakeListShow(Proc* o) {
    uiSlideTaskMoveEntryToEnd(o, o->x54);
    {
        const char* s = lbl_8036F03C + 0x1d3;
        LM* p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
        if (p != NULL) {
            p->x64 = s;
        }
    }
}

void itemListActivate(Proc* o) {
    LM* m = o->x4c;
    m->x4c = 1;
    m->x50 = unitItemListNextSlot(m, 0);
}

void convoyStoreListShow(Proc* o) {
    uiSlideTaskMoveEntryToEnd(o, o->x4c);
    {
        const char* s = lbl_8036F03C + 0x216;
        LM* p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
        if (p != NULL) {
            p->x64 = s;
        }
    }
}

void outfitMenuPauseForConvoy(Proc* o) { procChildCountInc(o->x5c); }
void outfitMenuPauseForDrop(Proc* o) { procChildCountInc(o->x5c); }
void outfitProcJumpToSavedLabel(Proc* o) { procScriptGotoState(o, o->x6c); }
void transformItemSwitchClassStepOutfit(void) { unitSwapToAlternateClass(lbl_803CA870.x0); }
void outfitProcNopEnd(void) {}

void outfitModelStash(void) {
    Proc* p = (Proc*)procFindByScript(lbl_8038D254);
    if (p != NULL) {
        p->x68 = NULL;
        if (p->x44 != NULL) {
            p->x68 = p->x44->x40;
            unitPanelModelAttach(p->x44, NULL);
        }
    }
}

int outfitMenuIsActiveDrop(void) {
    int t = !outfitNothingToDrop(lbl_803CA870.x0);
    return t ? 0 : 2;
}

void* outfitMenuHelpDrop(void) { return lbl_8038DF6C; }
int outfitMenuCaptionDrop(void) { return messageTextResolve(lbl_8038DF60); }
void* outfitMenuHelpUse(void) { return lbl_804CA980; }
int outfitMenuCaptionUse(void) { return messageTextResolve(lbl_8038DF48); }
void* outfitMenuHelpUnequip(void) { return lbl_804CA978; }
int outfitMenuCaptionUnequip(void) { return messageTextResolve(lbl_8038DF2C); }
void* outfitMenuHelpEquip(void) { return lbl_804CA970; }
int outfitMenuCaptionEquip(void) { return messageTextResolve(lbl_8038DF10); }
void* outfitMenuHelpStoreAll(void) { return lbl_8038DEC4; }
int outfitMenuCaptionStoreAll(void) { return messageTextResolve(lbl_8038DEB4); }

int outfitMenuIsActiveTransport(void) {
    return gameDataHasConvoy(lbl_803CAB38) != 0 ? 0 : 2;
}

void* outfitMenuHelpTransport(void) { return lbl_804CA968; }
int outfitMenuCaptionTransport(void) { return messageTextResolve(lbl_8038DE94); }
void* outfitMenuHelpListTrade(void) { return lbl_8038DE78; }
int outfitMenuCaptionListTrade(void) { return messageTextResolve(lbl_8038DE6C); }
int outfitMenuIsActiveItemTrade(void) { return 0; }
void* outfitMenuHelpItemTrade(void) { return lbl_8038DE50; }
int outfitMenuCaptionItemTrade(void) { return messageTextResolve(lbl_8038DE44); }

typedef struct Lst { u8 pad[0xa6]; s8 sel; } Lst;
typedef struct ProcS { u8 pad[0x64]; s8 x64; } ProcS;

void outfitMenuOnClose(void* o, Lst* l) {
    ProcS* p = (ProcS*)procFindByScript(lbl_8038D254);
    p->x64 = l->sel;
    menuNodeCloseDestroy(o, l);
}

void outfitMenuOnOpen(void* o, Lst* l) {
    s8 v;
    menuNodeOpenResetActionState();
    v = ((ProcS*)procFindByScript(lbl_8038D254))->x64;
    if (v >= 0) {
        l->sel = v;
    }
}

void outfitConvoyMenuDraw(VO4* o) {
    o->v94();
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}

int outfitConvoyMenuRowHeight(void) { return 0x20; }
int outfitConvoyMenuCloseCue(void) { return 0; }
int outfitConvoyMenuOpenCue(void) { return 0; }

void* outfitConvoyMenuDestroy(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

void panelPairRuleBarDraw(int, int, int);
void outfitOwnerPanelRuleDraw(int, int, int);
void gfxStateLoadTexture(int, int);
void scrollListBorderFrameDraw(int, int, int, int);
void captionLabelDraw(int, int, int, int, int, int, int);
extern char lbl_8038DFD4[];
extern char lbl_8038DFC8[];
extern char lbl_8038DF94[];
extern char lbl_8038DF88[];
extern void* lbl_804CBEF8;

void gfxScreenMatrixDimmed(void) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}

void* outfitMenuHelpCheck(void) { return lbl_8038DFD4; }
int outfitMenuCaptionCheck(void) { return messageTextResolve(lbl_8038DFC8); }
void* outfitMenuHelpStore(void) { return lbl_8038DF94; }
int outfitMenuCaptionStore(void) { return messageTextResolve(lbl_8038DF88); }

void outfitCapacityPanelDrawFrame(VO0* o) {
    o->v14();
    panelPairRuleBarDraw(0, 0, 0x10);
}

void outfitOwnerPanelDrawFrame(VO0* o) {
    o->v14();
    outfitOwnerPanelRuleDraw(0, 0, 0x10);
}

void outfitScrollListInit(RList* l) {
    LNode* e = (LNode*)&l->prev;
    l->size = 0;
    l->next = e;
    l->prev = e;
}

void* outfitOwnerPanelDtor(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

void* outfitCapacityPanelDtor(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

void* menuNodeGridDestroy(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

void* outfitIconPanelAltDtor(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

typedef struct Tri { int a, b, c; } Tri;

void outfitIconPanelCallbackSet(u8* o, Tri* t) {
    Tri c = *t;
    *(Tri*)(o + 0x44) = c;
}

#if TARGET_PC
class Win2 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30, a0); }
    u8 pad4[6];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
};
#else
class Win2 {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30(void*);
    u8 pad4[6];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
};
#endif

#if TARGET_PC
void* outfitScrollListGetListNumber(u8* o) { return *(void**)(((u8*)fe10_p32(*(u32*)(o + 0x138))) + 0x40); }
#else
void* outfitScrollListGetListNumber(u8* o) { return *(void**)(*(u8**)(o + 0x138) + 0x40); }
#endif
void outfitScrollListRestoreListNumber(Win2* o) { o->v30(lbl_804CBEF8); }
void outfitScrollListSetListNumber(u8* o, void* v) {
#if TARGET_PC
    *(u32*)(((u8*)fe10_p32(*(u32*)(o + 0x138))) + 0x40) = fe10_c32((const void*)(v));
#else
    *(void**)(*(u8**)(o + 0x138) + 0x40) = v;
#endif
    lbl_804CBEF8 = v;
}

s16 outfitScrollListInnerWidth(Win2* o) { return o->x16 - o->x12; }
int outfitScrollListRowHeight(void) { return 0x1c; }

void* outfitIconPanelDtor(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

BOOL outfitScrollListRowSelectable(u8* o, void* x) {
#if TARGET_PC
    u8 (*fp)(void*, void*) = ((u8 (*)(void*, void*))fe10_p32(*(u32*)(o + 0x130)));
#else
    u8 (*fp)(void*, void*) = *(u8 (**)(void*, void*))(o + 0x130);
#endif
    if (fp != NULL) {
#if TARGET_PC
        return fp(x, ((void*)fe10_p32(*(u32*)(o + 0x134)))) != 0;
#else
        return fp(x, *(void**)(o + 0x134)) != 0;
#endif
    }
    return 1;
}

void outfitScrollListCursorBarDraw(void* o, int x, int y, int w, int h, int k) {
    captionLabelDraw(x + (w >> 1), y + (h >> 1), w, 0x17, 0x19, 0x4c, k);
}

void outfitScrollListBorderDraw(Win2* o) {
    o->v14();
    scrollListBorderFrameDraw(0, 0, (s16)(o->xe - o->xa), 0x10);
}

void outfitIconPanelDrawCursor(Win2* o) { o->v18(); }
void outfitIconPanelUpdate(Win2* o) { o->v24(); }

typedef struct Tgt { u8 pad[0x50]; u8 x50; u8 pad51[0x94 - 0x51]; s16 x94, x96; } Tgt;
typedef struct Seq { u8 pad[0x34]; RList list; } Seq;
void* uiWindowTaskDestroy(void*, int);
void shopPanelFrameDraw(int, int, int);
void convoyCaptionPanelRuleDraw(int, int, int);
void shopTextPanelRuleDraw(int, int, int);
u32* uiNodeMapPoint(void*, s16*, s16*);

void procBaseOutfitListPageFlipDtor(Seq* o) {
    Tgt* t = o->list.size != 0 ? (Tgt*)o->list.prev->val : NULL;
    t->x50 = 0;
    t->x94 = 0;
    t->x96 = 0;
    if (o != NULL) {
        uiWindowTaskDestroy(o, 0);
    }
}

void procBaseOutfitListPageFlipReset(u8* o) { *(s16*)(o + 0x40) = 0; }

void shopHavePanelDrawFrame(Win2* o) {
    o->v14();
    shopPanelFrameDraw(0, 0, 0x10);
}

void shopCostPanelDrawFrame(Win2* o) {
    o->v14();
    shopPanelFrameDraw(0, 0, 0x10);
}

u32 shopItemSlotPanelCursorPoint(Win2* o) {
    s16 q[2];
    s16 p[2];
    p[0] = 0;
    p[1] = 0;
    return *uiNodeMapPoint(o, q, p);
}

void shopItemSlotPanelDrawFrame(Win2* o) { o->v14(); }

u32 shopCountPanelCursorPoint(Win2* o) {
    s16 q[2];
    s16 p[2];
    p[0] = 0;
    p[1] = 0;
    return *uiNodeMapPoint(o, q, p);
}

void shopCountPanelMarkerDraw(void* o, int x, int y, int w, int h, int k) {
    captionLabelDraw(x + (w >> 1), y + (h >> 1), w, 0x17, 0x19, 0x4c, k);
}

void shopCountPanelDrawFrame(Win2* o) { o->v14(); }

void shopCountPanelUpdate(Win2* o) {
    if (*(int*)((u8*)o + 0x40) == 1) {
        o->v24();
    }
}

void convoyCaptionPanelDrawFrame(Win2* o) {
    o->v14();
    convoyCaptionPanelRuleDraw(0, 0, 0x10);
}

void shopTextPanelDrawFrame(Win2* o) {
    o->v14();
    shopTextPanelRuleDraw(0, 0, 0x10);
}

typedef struct LS {
    u8 pad[0xa];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
    u8 pad1a[4];
    s16 x1e, x20;
} LS;

static inline void lsSet(LS* o, s16 a, s16 b, s16 c, s16 d, s16 e, s16 f) {
    o->x12 = a;
    o->x14 = b;
    o->x16 = c;
    o->x18 = d;
    o->x1e = e;
    o->x20 = f;
}

void shopTextPanelLayout(LS* o) {
    lsSet(o, 0, 0, o->xe - o->xa, o->x10 - o->xc, 0, 0);
}

void* shopTextPanelDtor(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

void convoyCaptionPanelLayout(LS* o) {
    lsSet(o, 0, 0, o->xe - o->xa, o->x10 - o->xc, 0, 0);
}

void* convoyCaptionPanelDtor(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

void shopItemSlotPanelLayout(LS* o) {
    s16 h = o->x10 - o->xc;
    lsSet(o, 0, 4, o->xe - o->xa, h - 4, 0, 0);
}

void* shopItemSlotPanelDtor(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

}
