#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

extern char lbl_803711E8[];
extern char lbl_803CAB38[];
extern u8 lbl_803CA870[];
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
typedef struct Pt { s16 x, y; } Pt;
#if TARGET_PC
typedef struct W {
    u8 pad[8];
    u8 x8[2];
    s16 xa, xc;
    u8 paxe[0x30 - 0xe];
    f32 x30, x34;
    u8 pad38[4];
    FE10_P32(struct W) x3c;
    u8 pad40[0x4e - 0x40];
    u8 x4e;
    u8 pad4f[0x64-0x4f];
    FE10_P32(const char) x64;
    u8 x68;
} W;
#else
typedef struct W {
    u8 pad[8];
    u8 x8[2];
    s16 xa, xc;
    u8 paxe[0x30 - 0xe];
    f32 x30, x34;
    u8 pad38[4];
    struct W* x3c;
    u8 pad40[0x4e - 0x40];
    u8 x4e;
    u8 pad4f[0x64-0x4f];
    const char* x64;
    u8 x68;
} W;
#endif
#if TARGET_PC
typedef struct Msgs {
    u8 pad[0xc];
    int xc;
    int x10, x14;
    u8 pad18[0x28-0x18];
    int x28, x2c;
    u8 pad30[8];
    int x38;
    u8 pad3c[8];
    int x44, x48;
    u8 pad4c[0x6c-0x4c];
    FE10_P32(const char) x6c;
    u8 pad70[0x7c-0x70];
    FE10_P32(const char) x7c;
} Msgs;
#else
typedef struct Msgs {
    u8 pad[0xc];
    int xc;
    int x10, x14;
    u8 pad18[0x28-0x18];
    int x28, x2c;
    u8 pad30[8];
    int x38;
    u8 pad3c[8];
    int x44, x48;
    u8 pad4c[0x6c-0x4c];
    const char* x6c;
    u8 pad70[0x7c-0x70];
    const char* x7c;
} Msgs;
#endif
#if TARGET_PC
class RO {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    int rc;
};
#else
class RO {
public:
    virtual void destroy(int);
    int rc;
};
#endif
#if TARGET_PC
typedef struct Sc {
    u8 pad[0x4c];
    FE10_P32(W) x4c;
    FE10_P32(W) x50;
    FE10_P32(W) x54;
    FE10_P32(RO) x58;
    u8 pad5c[2];
    u8 x5e;
    u8 pad5f;
    u8 pad60[4];
    FE10_P32(Msgs) x64;
    FE10_P32(void) x68;
} Sc;
#else
typedef struct Sc {
    u8 pad[0x4c];
    W* x4c;
    W* x50;
    W* x54;
    RO* x58;
    u8 pad5c[2];
    u8 x5e;
    u8 pad5f;
    u8 pad60[4];
    Msgs* x64;
    void* x68;
} Sc;
#endif

typedef struct K { u8 pad[8]; s16 x8, xa; u8 pad_c[0x24-0xc]; u8 x24; } K;
K* messageWindowBuildYesNo(const char*, const char*);
void menuNodeCreate(void*, void*, int);
W* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskInsertEntry(void*, void*);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void uiFadeTaskCreate(void*, void*, int);
void uiFadeTaskCreateOut(void*, void*, int);
void uiBrightnessTaskCreate(void*, void*, int, f32);
f32 uiWindowChainAlpha(W*);
f32 uiWindowChainBrightness(W*);
#if TARGET_PC
FE10_PROTO void talkWindowResetForMessage(p32arg);
#else
void talkWindowResetForMessage(int);
#endif
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void rectFadeProcSpawnOut(void*, int);
void soundSfxStart(const char*, f32);
void* gameDataSettingsPtr(void*);
#if TARGET_PC
FE10_PROTO void unitListWindowCursorToEntry(void*, p32arg);
#else
void unitListWindowCursorToEntry(void*, int);
#endif
#if TARGET_PC
FE10_PROTO p32ret unitListWindowEntryAtCursor(void*);
#else
int unitListWindowEntryAtCursor(void*);
#endif

#define setHelp(o, e) { \
    const char* s = e; \
    W* p = uiTaskWindowFindById(o, -0x1000, 0); \
    if (p != NULL) { \
        p->x64 = s; \
    } \
}

#define ASK(fn, a, b) \
void fn(Sc* o) { \
    K* w = messageWindowBuildYesNo(a, b); \
    w->x8 = 0x180; \
    w->xa = 0x1b; \
    w->x24 = 1; \
    menuNodeCreate(w, o, 0); \
    setHelp(o, o->x64->x6c); \
}
static inline void ask2(Sc* o, const char* base) {
    K* w = messageWindowBuildYesNo(base + 0xa2, base + 0xaa);
    w->x8 = 0x180;
    w->xa = 0x1b;
    w->x24 = 1;
    menuNodeCreate(w, o, 0);
    setHelp(o, o->x64->x6c);
}
void shopQuantityAskConfirmShow(Sc* o) { ask2(o, lbl_803711E8); }
void shopSingleAskConfirmShow(Sc* o) { ask2(o, lbl_803711E8); }
void shopQuantityAskConfirmShowSecond(Sc* o) { ask2(o, lbl_803711E8); }
void shopSingleAskConfirmShowSecond(Sc* o) { ask2(o, lbl_803711E8); }
ASK(shopConfirmYesNoOpen, NULL, NULL)
ASK(shopWarehouseAskOpen, NULL, NULL)
ASK(shopConfirmYesNoOpenSecond, NULL, NULL)
ASK(shopWarehouseAskOpenSecond, NULL, NULL)

#define ensure(w, id, f) \
    w = uiTaskWindowFindById(o, id, 0); \
    if (w == NULL) { \
        w = f; \
        uiSlideTaskInsertEntry(o, w); \
    }
static inline void mvA(Sc* o, W* w, s16 x, s16 y) {
    Pt p;
    p.x = x;
    p.y = y;
    uiSlideTaskCreateModeB(o, w, &p, 0);
}
static inline f32 scale30(W* w) {
    f32 f0 = w->x30;
    W* p0 = w->x3c;
    if (p0 != NULL) {
        W* p1 = p0->x3c;
        f32 f1 = p0->x30;
        if (p1 != NULL) {
            W* p2 = p1->x3c;
            f32 f2 = p1->x30;
            if (p2 != NULL) {
                W* p3 = p2->x3c;
                f32 f3 = p2->x30;
                if (p3 != NULL) {
                    f3 = f3 * uiWindowChainAlpha(p3);
                }
                f2 = f2 * f3;
            }
            f1 = f1 * f2;
        }
        f0 = f0 * f1;
    }
    return f0;
}
#define SHOW(fn) \
void fn(Sc* o) { \
    W* w; \
    ensure(w, 0, o->x4c); \
    if (w->xa != 0xe0) { \
        s16 y = w->xc; \
        Pt p; \
        p.x = 0xe0; \
        p.y = y; \
        uiSlideTaskCreateModeB(o, w, &p, 0); \
    } \
    ensure(w, 1, o->x54); \
    if (w->xa != 0x14e) { \
        s16 y = w->xc; \
        Pt p; \
        p.x = 0x14e; \
        p.y = y; \
        uiSlideTaskCreateModeB(o, w, &p, 0); \
    } \
    ensure(w, 2, o->x50); \
    if (1.0f != scale30(w)) { \
        uiFadeTaskCreate(o, w, 0); \
    } \
}

#define STEP5(fn) \
void fn(Sc* o) { \
    switch (lbl_803CA870[0xc]) { \
    case 0x81: \
        talkWindowResetForMessage(o->x64->x28); \
        break; \
    case 0x80: \
        if (o->x58 != NULL) { \
            RO* r = o->x58; \
            if (--r->rc == 0) { \
                if (r != NULL) { \
                    r->destroy(1); \
                } \
            } \
            o->x58 = NULL; \
        } \
        uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, 0, 0)); \
        talkWindowResetForMessage(o->x64->xc); \
        setHelp(o, o->x64->x7c); \
        procScriptGotoState(o, 5); \
        break; \
    } \
}
STEP5(shopSingleConfirmAnswer)
STEP5(shopSingleConfirmAnswerSecond)

#define HIDE(fn) \
void fn(Sc* o) { \
    W* w; \
    { \
        W* a = o->x4c; \
        s16 y = a->xc; \
        Pt p; \
        p.x = 0x134; \
        p.y = y; \
        uiSlideTaskCreateModeC(o, a, &p, 0); \
    } \
    w = uiTaskWindowFindById(o, 1, 0); \
    { \
        s16 y = w->xc; \
        Pt q; \
        q.x = 0x1a2; \
        q.y = y; \
        uiSlideTaskCreateModeC(o, w, &q, 0); \
    } \
    uiFadeTaskCreateOut(o, o->x50, 0); \
    rectFadeProcSpawnOut(o->x68, 0xc); \
}
HIDE(shopPanesSlideOffForRecipients)
HIDE(shopPanesSlideOffForRecipientsSecond)

static inline f32 scale34(W* w) {
    f32 f0 = w->x34;
    W* p0 = w->x3c;
    if (p0 != NULL) {
        W* p1 = p0->x3c;
        f32 f1 = p0->x34;
        if (p1 != NULL) {
            W* p2 = p1->x3c;
            f32 f2 = p1->x34;
            if (p2 != NULL) {
                W* p3 = p2->x3c;
                f32 f3 = p2->x34;
                if (p3 != NULL) {
                    f3 = f3 * uiWindowChainBrightness(p3);
                }
                f2 = f2 * f3;
            }
            f1 = f1 * f2;
        }
        f0 = f0 * f1;
    }
    return f0;
}
#define S34(fn) \
void fn(Sc* o) { \
    W* w = uiTaskWindowFindById(o, 3, 0); \
    if (0.5f != scale34(w)) { \
        uiBrightnessTaskCreate(o, w, 1, 0.5f); \
    } \
    w = uiTaskWindowFindById(o, 4, 0); \
    w->x68 = 1; \
    w->x4e = 0; \
    uiFadeTaskCreateOut(o, uiTaskWindowFindById(o, 7, 0), 0); \
    talkWindowResetForMessage(o->x64->x2c); \
}
S34(shopAskWhomConfirmShow)
S34(shopAskWhomConfirmShowSecond)
#define S34B(fn) \
void fn(Sc* o) { \
    W* w = uiTaskWindowFindById(o, 3, 0); \
    if (0.5f != scale34(w)) { \
        uiBrightnessTaskCreate(o, w, 1, 0.5f); \
    } \
    w = uiTaskWindowFindById(o, 4, 0); \
    w->x68 = 0; \
    uiFadeTaskCreateOut(o, uiTaskWindowFindById(o, 7, 0), 0); \
    talkWindowResetForMessage(o->x64->x48); \
}
S34B(shopAskWarehouseShow)
S34B(shopAskWarehouseShowSecond)

#define BACK(fn) \
void fn(Sc* o) { \
    uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, -0x1000, 0)); \
    if (inputBlocked()) { \
        return; \
    } \
    if (lbl_804CB5B8->v48() & 0xc00) { \
        switch (o->x5e) { \
        case 4: \
            uiSlideTaskMoveEntryToEnd(o, o->x4c); \
            talkWindowResetForMessage(o->x64->x38); \
            break; \
        case 8: \
            uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, 7, 0)); \
            talkWindowResetForMessage(o->x64->x14); \
            break; \
        } \
        soundSfxStart(lbl_803711E8 + 0xb5, 0.0f); \
        procScriptGotoState(o, o->x5e); \
    } \
}
BACK(shopNoMoneyAck)
BACK(shopNoMoneyAckSecond)

void shopItemMaxAck(Sc* o) {
    uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, -0x1000, 0));
    if (inputBlocked()) {
        return;
    }
    if (lbl_804CB5B8->v48() & 0xc00) {
        uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, 3, 0));
        talkWindowResetForMessage(o->x64->x44);
        soundSfxStart(lbl_803711E8 + 0xb5, 0.0f);
        nodeUnblock(o);
    }
}

void shopRosterRefreshAck(Sc* o) {
    uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, -0x1000, 0));
    if (inputBlocked()) {
        return;
    }
    if (lbl_804CB5B8->v48() & 0xc00) {
        uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, 3, 0));
        soundSfxStart(lbl_803711E8 + 0xb5, 0.0f);
        nodeUnblock(o);
    }
}

void shopReturnFromUnitInfo(Sc* o) {
    W* a = uiTaskWindowFindById(o, 3, 0);
    VO0* b = (VO0*)uiTaskWindowFindById(o, 4, 0);
    unitListWindowCursorToEntry(a, *(int*)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x24));
    b->v34(unitListWindowEntryAtCursor(a));
}

void shopWaitAck(Sc* o) {
    if (inputBlocked()) {
        return;
    }
    if (lbl_804CB5B8->v48() & 0xc00) {
        soundSfxStart(lbl_803711E8 + 0xb5, 0.0f);
        nodeUnblock(o);
    }
}

}
