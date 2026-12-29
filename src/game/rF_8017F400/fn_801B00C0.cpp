#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

#if TARGET_PC
typedef struct Names1 { FE10_P32(const char) a[5][6]; } Names1;
#else
typedef struct Names1 { const char* a[5][6]; } Names1;
#endif
#if TARGET_PC
typedef struct Names2 { FE10_P32(const char) a[6][2]; } Names2;
#else
typedef struct Names2 { const char* a[6][2]; } Names2;
#endif

typedef struct Lang {
    u8 pad[0x1BC8];
    u8 lang;
} Lang;

typedef struct Save {
    u8 pad[0x11];
    u8 x11;
} Save;

extern Names1 lbl_8036DA88;
extern Names2 lbl_8036DC60;
extern u8 lbl_803CAB38[];
extern Lang* saveSystemBlockAddress(void);
extern Save* gameDataSettingsPtr(void* p);
extern void filePreloadByName(const char* path, int a);
extern int widescreenFlagGet(void);

/* picture list and shared state */
#if TARGET_PC   /* the sorts (listSortBySignedId..) take Cmp, which has a copy ctor: passed by address on arm64 */
struct E { E() {} E(const E& o) : c(o.c) {} char c; };
#else
struct E { E() {} char c; };
#endif

#if TARGET_PC
typedef struct LData {
    FE10_P32(void) res;  FE10_P32(void) x4;   /* 0x04 */
    u8 pad8[0x18 - 8];
    FE10_P32(void) x18;  /* 0x18 */
    int x1C;
    int x20;
    int x24;
    int x28;
    int x2C;
    int x30;
    int x34;
    int x38;
    int x3C;
    int x40;
    int x44;
    int x48;
    int x4C;
    int x50;
    int x54;
    int x58;
    int x5C;
    int x60;
    int x64;
    f32 x68;
} LData;
#else
typedef struct LData {
    void* res;  /* 0x00 */
    void* x4;   /* 0x04 */
    u8 pad8[0x18 - 8];
    void* x18;  /* 0x18 */
    int x1C;
    int x20;
    int x24;
    int x28;
    int x2C;
    int x30;
    int x34;
    int x38;
    int x3C;
    int x40;
    int x44;
    int x48;
    int x4C;
    int x50;
    int x54;
    int x58;
    int x5C;
    int x60;
    int x64;
    f32 x68;
} LData;
#endif

extern LData* lbl_804CB9BC;
extern void* lbl_804CB9B8;
extern int lbl_804CB9C0;
extern int lbl_804CB9C4;
extern int lbl_804CB9C8;
extern void listSortBySignedId(void* p, E e);
extern void listSortBySlotThenByte3(void* p, E e);
extern void listSortByByteAt3(void* p, E e);
extern void tutorialMenuInit(void);

static inline const char* Name1(void) {
    Names1 t = lbl_8036DA88;
    int lang = (s8)saveSystemBlockAddress()->lang;
    return t.a[gameDataSettingsPtr(lbl_803CAB38)->x11][lang];
}

static inline const char* Name2(void) {
    Names2 t = lbl_8036DC60;
    int w = widescreenFlagGet();
    return t.a[(s8)saveSystemBlockAddress()->lang][w];
}

void tutorialMenuPreloadFileForPhase(void) {
    filePreloadByName(Name1(), 0);
    filePreloadByName(Name2(), 0);
}

static inline void Draw0(void* x) { listSortBySignedId(x, E()); }
static inline void Draw1(void* x) { listSortBySlotThenByte3(x, E()); }
static inline void Draw2(void* x) { listSortByByteAt3(x, E()); }

void tutorialMenuSortEntries(void) {
    switch (lbl_804CB9BC->x24) {
    case 0:
        Draw0(lbl_804CB9BC->x18);
        break;
    case 1:
        Draw1(lbl_804CB9BC->x18);
        break;
    case 2:
        Draw2(lbl_804CB9BC->x18);
        break;
    }
}

static inline void Move(int y, int x) {
    lbl_804CB9BC->x54 = lbl_804CB9BC->x4C;
    lbl_804CB9BC->x58 = lbl_804CB9BC->x50;
    lbl_804CB9BC->x5C = x;
    lbl_804CB9BC->x60 = y;
    lbl_804CB9BC->x48 = 0;
}

void tutorialMenuLayoutInit(void) {
    lbl_804CB9BC->x1C = 0x18;
    lbl_804CB9BC->x20 = 0x48;
    lbl_804CB9BC->x24 = 0;
    lbl_804CB9BC->x2C = 0;
    lbl_804CB9BC->x28 = 2;
    lbl_804CB9BC->x3C = 0;
    lbl_804CB9BC->x38 = 0;
    { int x = lbl_804CB9BC->x1C + 0xF5; int y = lbl_804CB9BC->x20 + 0x22; Move(y, x); }
    tutorialMenuInit();
}

void tutorialMenuLayoutReset(void) {
    lbl_804CB9BC->x1C = 0x18;
    lbl_804CB9BC->x20 = 0x48;
    lbl_804CB9BC->x24 = lbl_804CB9C0;
    lbl_804CB9BC->x2C = lbl_804CB9C4;
    lbl_804CB9BC->x38 = lbl_804CB9C8;
    lbl_804CB9BC->x28 = 2;
    {
        int v = lbl_804CB9BC->x38;
        lbl_804CB9BC->x44 = v;
        lbl_804CB9BC->x40 = v;
        lbl_804CB9BC->x3C = v;
    }
    { int x = lbl_804CB9BC->x1C + 0xF5; int y = lbl_804CB9BC->x20 + 0x22 + (lbl_804CB9BC->x2C - lbl_804CB9BC->x38 / 32) * 32; Move(y, x); }
    tutorialMenuInit();
}


extern char lbl_8036DCE0[];
extern const char* messageTextResolve(const char* s);

const char* tutorialMenuTabCaption(void) {
    const char* s;
    switch (lbl_804CB9BC->x28) {
    case 0:
        switch (lbl_804CB9BC->x24) {
        case 0:
            s = lbl_8036DCE0 + 0x2E;
            break;
        case 1:
            s = lbl_8036DCE0 + 0x41;
            break;
        case 2:
            s = lbl_8036DCE0 + 0x55;
            break;
        }
        break;
    case 1:
        s = lbl_8036DCE0 + 0x68;
        break;
    case 2:
        s = lbl_8036DCE0 + 0x73;
        break;
    }
    return messageTextResolve(s);
}

void tutorialMenuCursorUp(void) {
    lbl_804CB9BC->x2C--;
    if (lbl_804CB9BC->x2C - lbl_804CB9BC->x38 / 32 <= 0) {
        lbl_804CB9BC->x38 -= 32;
        if (lbl_804CB9BC->x38 < 0) {
            lbl_804CB9BC->x38 = 0;
        }
    }
}

void tutorialMenuCursorDown(void) {
    int max = (*(int*)lbl_804CB9BC->x18 - 8) * 32;
    lbl_804CB9BC->x2C++;
    if (lbl_804CB9BC->x2C - lbl_804CB9BC->x38 / 32 >= 7) {
        lbl_804CB9BC->x38 += 32;
        if (lbl_804CB9BC->x38 > max) {
            lbl_804CB9BC->x38 = max;
        }
    }
}


extern void* scriptVmGetCurrent(void);
extern void scriptVmLoadByName(void* a, const char* s);
extern void sceneryRootReleaseOrSpawn(void* a, void* b);

void tutorialMenuLoadScript(void) {
    scriptVmLoadByName(scriptVmGetCurrent(), lbl_8036DCE0 + 0xC9);
}

void tutorialMenuSceneryRelease(void) {
    sceneryRootReleaseOrSpawn(lbl_803CAB38, lbl_804CB9B8);
}


extern void gfxDepthAddInState(f32 v);
extern void captionLabelDraw(int a, int b, int c, int d, int e, int f, int g);
extern void cursorArrowBounceDraw(int a, int b, int c);

void tutorialMenuArrowDraw(void) {
    gfxDepthAddInState(-5.0f);
    if (lbl_804CB9BC->x28 == 2) {
        lbl_804CB9BC->x64 = lbl_804CB9BC->x50 + 0xD;
        lbl_804CB9BC->x68 += 0.2f;
        if (lbl_804CB9BC->x68 > 1.0f) {
            lbl_804CB9BC->x68 = 1.0f;
        }
    } else {
        lbl_804CB9BC->x68 -= 0.2f;
    }
    if (lbl_804CB9BC->x68 < 0.0f) {
        lbl_804CB9BC->x68 = 0.0f;
    }
    if (lbl_804CB9BC->x68 > 0.0f) {
        captionLabelDraw(lbl_804CB9BC->x1C + 0x187, lbl_804CB9BC->x64, 290.0f * lbl_804CB9BC->x68, 0x18, 0x19, 0x4B, 1);
    }
    gfxDepthAddInState(-5.0f);
    cursorArrowBounceDraw(lbl_804CB9BC->x4C, lbl_804CB9BC->x50, 1);
    gfxDepthAddInState(10.0f);
}

extern u8 lbl_80389328[];
extern void* spriteCreateActive(void* cls, void* parent);
extern void* heapAllocActive(u32 size, const char* tag, int arg);
extern void memset(void* p, int v, u32 n);
extern void eventRunnerStop(int a);
extern void fadeOverlayStartMapped(int a, int b);
extern void* eventParentFind(void);
extern void procScriptGotoState(void* p, int r);

#if TARGET_PC
typedef struct LProc {
    u8 pad[0x30];
    FE10_P32(LData) d;
} LProc;
#else
typedef struct LProc {
    u8 pad[0x30];
    LData* d;
} LProc;
#endif

static inline void NewProc(void* parent) {
    lbl_804CB9B8 = spriteCreateActive(lbl_80389328, parent);
    ((LProc*)lbl_804CB9B8)->d = (LData*)heapAllocActive(0x6C, lbl_8036DCE0 + 0x147, 0);
    lbl_804CB9BC = ((LProc*)lbl_804CB9B8)->d;
    memset(lbl_804CB9BC, 0, 0x6C);
}

void* tutorialMenuSpawn(void* parent) {
    NewProc(parent);
    return lbl_804CB9B8;
}

void scriptTutorialResume(void) {
    eventRunnerStop(1);
    fadeOverlayStartMapped(1, 0);
    NewProc(eventParentFind());
    procScriptGotoState(lbl_804CB9B8, 3);
}

const char* tutorialFilenameForPhase(void) {
    Names1 t = lbl_8036DA88;
    int lang = (s8)saveSystemBlockAddress()->lang;
    return t.a[gameDataSettingsPtr(lbl_803CAB38)->x11][lang];
}

}
