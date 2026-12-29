#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

#if TARGET_PC
class Face {
public:
    u8 pad[0x58];
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void getRect(int i, int* a, int* b, int* c, int* d) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20, i, a, b, c, d); } /* +0x20 */
};
#else
class Face {
public:
    u8 pad[0x58];
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C();
    virtual void getRect(int i, int* a, int* b, int* c, int* d); /* +0x20 */
};
#endif

/* gallery / bonus viewer */
#if TARGET_PC
typedef struct GView {
    u8 pad[0x30];
    FE10_P32(void) x30;     FE10_P32(FE10_P32(Face)) pages;  FE10_P32(void) x38;     FE10_P32(void) tex;     FE10_P32(void) x40;     FE10_P32(void) x44;     FE10_P32(void) x48;     FE10_P32(void) x4C;     FE10_P32(void) x50;     FE10_P32(void) x54;     /* 0x54 */
    s16 x58;
    s16 x5A;
    s16 x5C;
    s16 x5E;
    u8 x60;
    u8 pad61;
    s8 x62;
    u8 x63;
    u8 x64;
    s8 x65;
    u8 x66;
    u8 pad67;
    s16 x68;
    s16 x6A;
    u8 x6C;
    u8 x6D;
    u8 x6E;
    u8 x6F;
} GView;
#else
typedef struct GView {
    u8 pad[0x30];
    void* x30;     /* 0x30 */
    Face** pages;  /* 0x34 */
    void* x38;     /* 0x38 */
    void* tex;     /* 0x3C */
    void* x40;     /* 0x40 */
    void* x44;     /* 0x44 */
    void* x48;     /* 0x48 */
    void* x4C;     /* 0x4C */
    void* x50;     /* 0x50 */
    void* x54;     /* 0x54 */
    s16 x58;
    s16 x5A;
    s16 x5C;
    s16 x5E;
    u8 x60;
    u8 pad61;
    s8 x62;
    u8 x63;
    u8 x64;
    s8 x65;
    u8 x66;
    u8 pad67;
    s16 x68;
    s16 x6A;
    u8 x6C;
    u8 x6D;
    u8 x6E;
    u8 x6F;
} GView;
#endif

extern char lbl_8036DEB0[];
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 w);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void* a, p32arg, int c);
#else
extern void gfxStateLoadSheetTexture(void* a, int b, int c);
#endif
extern void gfxClearStateCallback(void);
extern void gfxSetAlphaScale(int a);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int b);
#else
extern void gfxStateLoadTexture(int a, int b);
#endif
extern void gfxDrawBegin(int a);
extern void gfxSetQuadRectOffset(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern void drawStateQuadFinish(int a);
extern void gfxDrawEnd(void);
extern s8 languageSlotFromSystemConfig(void);
extern void gfxResetState(void);
extern void captionLabelDraw(int a, int b, int c, int d, int e, int f, int g);
extern void cursorArrowBounceDraw(int a, int b, int c);
extern void scrollArrowSetVisible(void* p, int a);
extern void scrollArrowsUpdate(void* p);
extern void scrollGaugeDraw(void* p);
extern void captionPanelDraw(void* p);
extern void fn_80312318(void* m);
extern void fn_80307E48(void* m, int a);
extern void gfxSetCurrentMatrixCached(int a);
#if TARGET_PC
extern FE10_PROTO void screenRectDrawCornerAlpha(int a, int b, int c, int d, p32arg);
#else
extern void screenRectDrawCornerAlpha(int a, int b, int c, int d, int e);
#endif
extern void screenRectDepthFill(f32 z, int a, int b, int c, int d);
extern void scrollbarSetScrollRow(void* p, int a);
extern void nodeUnblock(void* p);
extern f32 easeOutCurve(int m, f32 a, f32 b, f32 c, f32 d);
extern void procScriptGotoState(void* p, int r);
extern void captionPanelSetLabel(void* p, const char* s);

void unitListBackgroundDraw(GView* p) {
    switch (p->x6C) {
    case 1:
    case 2:
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 500.0f, 1.0f);
        gfxStateLoadSheetTexture(p->tex, 5, 0x11);
        gfxClearStateCallback();
        gfxSetAlphaScale(0xFF);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(10.0f, 6.0f, 0.0f, 0.0f, 376.0f, 56.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        break;
    default:
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 500.0f, 1.0f);
        gfxStateLoadSheetTexture(p->tex, 4, 0x11);
        gfxClearStateCallback();
        gfxSetAlphaScale(0xFF);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadRectOffset(10.0f, 6.0f, 0.0f, 0.0f, 320.0f, 56.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        break;
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 600.0f, 1.0f);
    gfxStateLoadSheetTexture(p->tex, 0, 0x11);
    gfxClearStateCallback();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 608.0f, 448.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
}

void unitListPanelFrameDraw(GView* p) {
    int dy = 0;
    int w;
    int h;
    int x0;
    int y0;
    int x1;
    int y1;
    gfxStateBegin();
    transformSetTranslateScale(374.0f, 33.0f, 300.0f, 1.0f);
    gfxStateLoadSheetTexture(p->tex, 3, 0x11);
    gfxClearStateCallback();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    p->pages[p->x66 / 13]->getRect(p->x66 % 13, &x0, &y0, &x1, &y1);
    {
        s8 m = languageSlotFromSystemConfig();
        if (m != 0 && m >= 0 && m < 7) {
            dy = -1;
            y0 = y0 / 20 * 0x17;
            y1 = y1 / 20 * 0x17;
        }
    }
    w = x1 - x0;
    h = y1 - y0;
    gfxDrawBegin(1);
    gfxSetQuadRectOffset((48 - w) / 2, dy, x0, y0, w, h);
    drawStateQuadFinish(3);
    gfxDrawEnd();
    gfxResetState();
}

void scrollListPageDraw(GView* p) {
    int x;
    int y;
    int w;
    int h;
    s16 t = p->x6A;
    if (t % 32 == 0) {
        int tx;
        int ty;
        int tw;
        int th;
        if (p->x62 < 0) {
            tx = *(s16*)((u8*)p->pages[p->x63] + p->x65 * 2 + 0x3E);
            ty = 0x42;
            tw = 0;
            th = 0;
        } else {
            tx = 0x28;
            ty = (s16)((p->x62 << 5) + 0x68 - t);
            tw = 0x1B8;
            th = 0x16;
        }
        p->x58 = (p->x58 + tx) / 2;
        p->x5A = (p->x5A + ty) / 2;
        p->x5C = (p->x5C + tw) / 2;
        p->x5E = (p->x5E + th) / 2;
    }
    x = p->x58;
    y = p->x5A;
    w = p->x5C;
    h = p->x5E;
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    if (p->x62 >= 0) {
        gfxStateBegin();
        transformSetTranslateScale(x + 0x14, y + 5, 300.0f, 1.0f);
        gfxSetAlphaScale(0xFF);
        gfxStateEnd();
        {
            int a;
            int hh;
            int b;
            a = 0.325f * (w + 0x10);
            hh = h / 2;
            b = 0.75f * (w + 0x10);
            captionLabelDraw(a / 2, hh, a, 0x18, 0x19, 0x4B, 1);
            captionLabelDraw(a + b / 2 + 4, hh, b, 0x18, 0x19, 0x4B, 1);
        }
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 50.0f, 1.0f);
    gfxStateLoadTexture(0, 0x11);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    cursorArrowBounceDraw(x, y, 1);
    gfxResetState();
    if (p->x63 != 0) {
        scrollArrowSetVisible(p->x40, 1);
    } else {
        scrollArrowSetVisible(p->x40, 0);
    }
    if (p->x63 < p->x6D - 1) {
        scrollArrowSetVisible(p->x44, 1);
    } else {
        scrollArrowSetVisible(p->x44, 0);
    }
    scrollArrowsUpdate(p->x40);
    scrollArrowsUpdate(p->x44);
    scrollArrowsUpdate(p->x48);
    scrollGaugeDraw(p->x4C);
    captionPanelDraw(p->x50);
}

void modelListClearOverlayDraw(void) {
    char m[0x30];
    fn_80312318(m);
    fn_80307E48(m, 0);
    gfxSetCurrentMatrixCached(0);
    screenRectDrawCornerAlpha(0, 0, 0x260, 0x1C0, 0);
}

void modelListFillBlackDraw(void) {
    char m[0x30];
    fn_80312318(m);
    fn_80307E48(m, 0);
    gfxSetCurrentMatrixCached(0);
    screenRectDepthFill(400.0f, 0, 0, 0x260, 0x1C0);
}

extern void modelListDraw(GView* p);
extern void unitListDrawSortieCaption(GView* p);
extern void unitListRowsDraw(GView* p);
extern void unitListPageContentDraw(Face* f, GView* p, int i);

static inline BOOL IsVisible(GView* p, int i) {
    int b;
    int a = p->x68 / 0x150;
    b = a;
    if (p->x68 % 0x150 != 0) {
        b = a + 1;
    }
    if (i >= a && i <= b) {
        return TRUE;
    }
    return FALSE;
}

static inline void DrawPages(GView* p) {
    for (int i = 0; i < p->x6D; i++) {
        if (IsVisible(p, i)) {
            unitListPageContentDraw(p->pages[i], p, i);
        }
    }
}

void unitListDrawAll(GView* p) {
    unitListBackgroundDraw(p);
    modelListDraw(p);
    unitListDrawSortieCaption(p);
    unitListRowsDraw(p);
    unitListPanelFrameDraw(p);
    DrawPages(p);
    scrollListPageDraw(p);
    p->x6E++;
}

u8 helpListNoSelectKey(void) {
    return 0;
}

#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    u32 rep() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }  void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 held() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } /* +0x48 */
};
#else
class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38();
    virtual u32 rep();  /* +0x3C */
    virtual void v40(); virtual void v44();
    virtual u32 held(); /* +0x48 */
};
#endif
extern Pad* lbl_804CB5B8;
extern void scrollArrowStartNudge(void* p);
extern void soundSfxStart(const char* s, f32 v);

int unitListPageLeft(GView* p) {
    int cur = p->x63;
    if (cur == 0) {
        if (lbl_804CB5B8->held() & 0x100001) {
            p->x63 = p->x6D - 1;
        }
    } else {
        if (lbl_804CB5B8->rep() & 0x100001) {
            p->x63 = p->x63 - 1;
        }
    }
    if (p->x63 == cur) {
        return 0;
    }
    if (p->x62 < 0) {
        p->x65 = *((u8*)p->pages[p->x63] + 0x21) - 1;
    } else {
        p->x65 = 0;
    }
    p->x64 = 0;
    scrollArrowStartNudge(p->x40);
    procScriptGotoState(p, 4);
    soundSfxStart(lbl_8036DEB0 + 0x6F, 0.0f);
    return 1;
}

extern char lbl_8041EC48[];
extern const char* lbl_80389528[];
extern char lbl_804CA8F0[8];
extern void fn_80290DDC(char* out, const char* fmt, ...);
extern void filePreloadByName(const char* path, int a);
extern int fileTableIsReady(const char* path);

static inline const char* LangName(void) {
    s8 m = languageSlotFromSystemConfig();
    if (m >= 0) {
        return lbl_80389528[m];
    }
    return lbl_804CA8F0;
}

void unitListLoadSheet(void) {
    fn_80290DDC(lbl_8041EC48, lbl_8036DEB0 + 0x8B, LangName());
    filePreloadByName(lbl_8041EC48, 0x2080);
}

BOOL unitListSheetPending(void) {
    fn_80290DDC(lbl_8041EC48, lbl_8036DEB0 + 0x8B, LangName());
    if (fileTableIsReady(lbl_8041EC48) != 0) {
        return FALSE;
    }
    return TRUE;
}

void unitListEntryCtor(u32* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
}

void unitListScrollDownStep(GView* p) {
    p->x6A += p->x6F;
    scrollbarSetScrollRow(p->x4C, p->x6A);
    if (p->x6A % 32 == 0) {
        nodeUnblock(p);
    }
}

void unitListScrollUpStep(GView* p) {
    p->x6A -= p->x6F;
    scrollbarSetScrollRow(p->x4C, p->x6A);
    if (p->x6A % 32 == 0) {
        nodeUnblock(p);
    }
}

void unitListSlideToPrevPage(GView* p) {
    p->x64++;
    p->x68 = easeOutCurve(2, (p->x63 + 1) * 0x150, p->x63 * 0x150, 16.0f, p->x64);
    if (p->x64 == 16) {
        p->x64 = 0;
        if (p->x62 < 0) {
            procScriptGotoState(p, 6);
        } else {
            procScriptGotoState(p, 1);
        }
    }
}

void unitListSlideToNextPage(GView* p) {
    p->x64++;
    p->x68 = easeOutCurve(2, (p->x63 - 1) * 0x150, p->x63 * 0x150, 16.0f, p->x64);
    if (p->x64 == 16) {
        p->x64 = 0;
        if (p->x62 < 0) {
            procScriptGotoState(p, 6);
        } else {
            procScriptGotoState(p, 1);
        }
    }
}

void unitListCaptionSetDefault(GView* p) {
    p->x62 = -1;
    if (p->x62 < 0) {
        switch (p->x6C) {
        case 1:
        case 2:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xA3);
            break;
        case 5:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xB4);
            break;
        default:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xC4);
            break;
        }
    } else {
        switch (p->x6C) {
        case 1:
        case 2:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xD3);
            break;
        case 5:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xE4);
            break;
        default:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xF4);
            break;
        }
    }
}


static inline void SetTitle(GView* p) {
    if (p->x62 < 0) {
        switch (p->x6C) {
        case 1:
        case 2:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xA3);
            break;
        case 5:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xB4);
            break;
        default:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xC4);
            break;
        }
    } else {
        switch (p->x6C) {
        case 1:
        case 2:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xD3);
            break;
        case 5:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xE4);
            break;
        default:
            captionPanelSetLabel(p->x50, lbl_8036DEB0 + 0xF4);
            break;
        }
    }
}

void unitListCaptionSetBySelection(GView* p) {
    SetTitle(p);
}

extern void nodeDestroy(void* p);
#if TARGET_PC
extern FE10_PROTO void procXinfoSpawn(ptr32<const void>, GView* p, int m, ptr32<const void>, ptr32<const void>);
#else
extern void procXinfoSpawn(void* a, GView* p, int m, void* cb, GView* q);
#endif
extern u8* gameDataSettingsPtr(void* p);
extern u8 lbl_803CAB38[];
extern void listSelectRowByKey(void* a, GView* p);
#if TARGET_PC
extern FE10_PROTO void* procAutoSpawn(ptr32<const void>, void* arg);
#else
extern void* procAutoSpawn(void* cb, void* arg);
#endif
extern GView* spriteCreateActive(void* cls, void* parent);
extern u8 lbl_80389548[];
extern u8 lbl_80389570[];
extern u8 lbl_8038966C[];
extern u8 lbl_80389758[];
extern u8 lbl_803CA870[];
extern void unitAnimSettingCycle(void* p, void* arg);

void unitListDrawProcStop(GView* p) {
    if (p->x30 != NULL) {
        nodeDestroy(p->x30);
        p->x30 = NULL;
    }
}

#if TARGET_PC
typedef struct GHolder {
    u8 pad[0x18];
    FE10_P32(GView) v;
} GHolder;
#else
typedef struct GHolder {
    u8 pad[0x18];
    GView* v;
} GHolder;
#endif

void unitListXinfoSpawnSelected(GHolder* h) {
    GView* p = h->v;
#if TARGET_PC
    void* e = ((void*)fe10_p32(*(u32*)((u8*)p->x38 + p->x62 * 0x1C)));
#else
    void* e = *(void**)((u8*)p->x38 + p->x62 * 0x1C);
#endif
    switch (p->x6C) {
    case 0:
    case 5:
        procXinfoSpawn(e, p, 0, (void*)unitListDrawProcStop, p);
        break;
    case 1:
    case 2:
    case 3:
        procXinfoSpawn(e, p, 1, (void*)unitListDrawProcStop, p);
        break;
    case 4:
        procXinfoSpawn(e, p, 2, (void*)unitListDrawProcStop, p);
        break;
    }
}

void unitListXinfoStart(GHolder* h) {
    GView* p = h->v;
#if TARGET_PC
    listSelectRowByKey(((void*)fe10_p32(*(u32*)(gameDataSettingsPtr(lbl_803CAB38) + 0x24))), p);
#else
    listSelectRowByKey(*(void**)(gameDataSettingsPtr(lbl_803CAB38) + 0x24), p);
#endif
    if (p->x30 == NULL) {
        p->x30 = procAutoSpawn((void*)unitListDrawAll, p);
    }
}

void procUnitListXinfoSpawn(void* parent) {
    spriteCreateActive(lbl_80389548, parent);
}

void unitListSpawnKind(u8 a, void* parent) {
    GView* p = spriteCreateActive(lbl_80389570, parent);
    p->x60 = a;
    p->x54 = NULL;
    p->x6C = 0;
}

void unitListAnimSettingSpawn(void* parent) {
    GView* p = spriteCreateActive(lbl_80389570, parent);
    p->x60 = 0;
    p->x54 = (void*)unitAnimSettingCycle;
    p->x6C = 5;
}

void unitListWithoutFadeSpawn(void* parent) {
    GView* p = spriteCreateActive(lbl_8038966C, parent);
    p->x54 = NULL;
    p->x6C = 3;
}

void procUnitListWithoutFadeSpawn(u8 a, void* parent) {
    GView* p = spriteCreateActive(lbl_8038966C, parent);
    p->x54 = NULL;
    p->x60 = a;
    p->x6C = 4;
}

void unitListSetHelpText(GView* p) {
    if (lbl_803CA870[0xC] == 0x81) {
        procScriptGotoState(p, 0);
    }
    SetTitle(p);
}

void prepListSpawnMode1(void* a, void* parent) {
    GView* p = spriteCreateActive(lbl_80389758, parent);
    p->x54 = a;
    p->x6C = 1;
}

void prepListSpawnMode2(void* a, void* parent) {
    GView* p = spriteCreateActive(lbl_80389758, parent);
    p->x54 = a;
    p->x6C = 2;
}

void helpListClassAnimColumnRect(void* unused, int m, int* a, int* b, int* c, int* d) {
    switch (m) {
    case 0:
        *b = 0;
        break;
    case 1:
        *b = 0x14;
        break;
    case 2:
        *b = 0x30C;
        break;
    }
    *a = 0;
    *c = 0x38;
    *d = *b + 0x14;
}

extern char lbl_80389B7C[];
extern char lbl_80389B68[];
extern char lbl_80389B54[];

const char* helpListColumnHelpClassAnim(void* unused, int m) {
    switch (m) {
    case 1:
        return lbl_80389B7C;
    case 2:
        return lbl_80389B68;
    default:
        return lbl_80389B54;
    }
}

}
