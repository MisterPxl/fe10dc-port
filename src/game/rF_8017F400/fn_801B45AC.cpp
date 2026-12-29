#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

#if TARGET_PC
typedef struct LNode {
    FE10_P32(struct LNode) prev;
    FE10_P32(struct LNode) next;
    FE10_P32(void) val;
} LNode;
#else
typedef struct LNode {
    struct LNode* prev;
    struct LNode* next;
    void* val;
} LNode;
#endif

extern u32 lbl_804CB700;
extern double fn_80295CF0(double x);

#if TARGET_PC   /* callers pass a Wii-layout list (size word at +0): return the 32-bit word */
void* gameListSize(void** it) {
    return (void*)(uintptr_t)*(u32*)it;
}
#else
void* gameListSize(void** it) {
    return *it;
}
#endif

void listIterBegin(void** out, u8* list) {
#if TARGET_PC
    *out = ((void*)fe10_p32(*(u32*)(list + 8)));
#else
    *out = *(void**)(list + 8);
#endif
}

void
#if TARGET_PC
* *
#endif
listIterCopy(void** out, void** src) {
    *out = *src;
#if TARGET_PC
    return out;
#endif
}

u32 inputSuspendedOnly(void) {
    u32 a = *(volatile u32*)&lbl_804CB700;
    u32 b = *(volatile u32*)&lbl_804CB700;
    u32 r = 0;
    if (a & 0x10) {
        if (!(b & 0x20)) {
            r = 1;
        }
    }
    return r;
}

void helpWindowHideArrow(u32* p) {
    *p |= 2;
}

double mathSqrtOfUnsigned(u32 v) {
    return fn_80295CF0(v);
}

void listAdvanceNodes(LNode** it, u32 n) {
    for (; n != 0; n--) {
        *it = (*it)->next;
    }
}

/* cursor-unit info window */
#if TARGET_PC
typedef struct UWin {
    u8 pad[0x30];
    FE10_P32(u8) unit;  /* 0x30 */
    s16 x34;   /* 0x34 */
    s16 x36;   /* 0x36 */
    u8 alpha;  /* 0x38 */
    u8 t;      /* 0x39 */
    u8 maxA;   /* 0x3A */
    u8 dur;    /* 0x3B */
    u8 pad3C[4];
    FE10_P32(void) tex; /* 0x40 */
    s16 x44;   /* 0x44 */
    s16 x46;   /* 0x46 */
} UWin;
#else
typedef struct UWin {
    u8 pad[0x30];
    u8* unit;  /* 0x30 */
    s16 x34;   /* 0x34 */
    s16 x36;   /* 0x36 */
    u8 alpha;  /* 0x38 */
    u8 t;      /* 0x39 */
    u8 maxA;   /* 0x3A */
    u8 dur;    /* 0x3B */
    u8 pad3C[4];
    void* tex; /* 0x40 */
    s16 x44;   /* 0x44 */
    s16 x46;   /* 0x46 */
} UWin;
#endif

extern char lbl_8036DE44[];
extern u8 lbl_803CAB38[];
extern u8 lbl_803EC898[];
extern u8* lbl_804CB810;
extern u8 lbl_80389480[];
extern void pathBuildLanguage(const char* a, const char* b, char* out);
extern void* sheetLoadWithPalette(const char* path, int a);
#if TARGET_PC
extern FE10_PROTO void procPreLoadSpawn(const char* path, ptr32<const void>, void* arg, int z);
extern FE10_PROTO void* procAutoSpawn(ptr32<const void>, void* arg);
#else
extern void procPreLoadSpawn(const char* path, void* cb, void* arg, int z);
extern void* procAutoSpawn(void* cb, void* arg);
#endif
extern void speechBubbleDrawUnitInfo(void* p);
extern void sheetHandleRelease(void* p);
extern void procScriptGotoState(void* p, int r);
extern f32 lerpFloat(f32 a, f32 b, f32 c, f32 d);
extern void nodeUnblock(void* p);
extern void* procCreate(void* cls, void* parent);
extern void nodeTableDestroyByScript(void* cls);
extern void* procFindByScript(void* cls);
extern void fn_803080DC(int a, int b, int c, int d);

void speechBubbleSheetPreload(UWin* p) {
    char path[0x60];
    pathBuildLanguage(lbl_8036DE44 + 0xD, lbl_8036DE44 + 0x26, path);
    p->tex = sheetLoadWithPalette(path, 0x80);
}

void speechBubbleLoadSheet(UWin* p) {
    char path[0x60];
    p->x36 = -1;
    p->alpha = 0;
    p->t = 0;
    p->maxA = 0xFF;
    p->dur = 4;
    p->x34 = 0;
    p->unit = NULL;
    p->x44 = -1;
    p->x46 = -1;
    p->tex = NULL;
    pathBuildLanguage(lbl_8036DE44 + 0xD, lbl_8036DE44 + 0x26, path);
    procPreLoadSpawn(path, (void*)speechBubbleSheetPreload, p, 0x80);
    procAutoSpawn((void*)speechBubbleDrawUnitInfo, p);
}

void procUnitInfoDtor(UWin* p) {
    if (p->tex != NULL) {
        sheetHandleRelease(p->tex);
    }
    p->tex = NULL;
}

void unitInfoHide(UWin* p) {
    p->t = 0;
    p->alpha = 0;
    p->x36 = -1;
    p->unit = NULL;
}

static inline u8* CursorUnit(void) {
    s8 y = *(f32*)(lbl_803CAB38 + 0x938);
    s8 x = *(f32*)(lbl_803CAB38 + 0x934);
    u8 id = *(lbl_803EC898 + (x + (y << 6)) + 0xD);
    if (id != 0) {
        return lbl_804CB810 + (id - 1) * 0x3F0;
    }
    return NULL;
}

void unitInfoSnapToCursorUnit(UWin* p) {
    u8* u = CursorUnit();
    if (u != NULL) {
        p->t = p->dur;
        p->alpha = p->maxA;
        p->unit = u;
    } else {
        p->t = 0;
        p->alpha = 0;
        p->unit = NULL;
    }
}

void unitInfoFollowCursor(UWin* p) {
    u8* u = CursorUnit();
    if (u != NULL) {
        if (p->unit == NULL) {
            procScriptGotoState(p, 2);
        }
        if (p->unit != u) {
            p->x36 = -1;
        }
        p->unit = u;
    } else if (p->unit != NULL) {
        procScriptGotoState(p, 3);
    }
}

void unitInfoOpenAtCursorUnit(UWin* p) {
    u8* u = CursorUnit();
    p->unit = u;
    p->x36 = -1;
    if (u == NULL) {
        procScriptGotoState(p, 6);
    }
}

void unitInfoFadeInUpdate(UWin* p) {
    if (p->t < p->dur) {
        p->t++;
    }
    p->alpha = lerpFloat(0.0f, p->maxA, p->dur, p->t);
    if (p->t == p->dur) {
        nodeUnblock(p);
    }
}

void unitInfoRefreshCursorUnit(UWin* p) {
    u8* u = CursorUnit();
    p->unit = u;
    if (u == NULL) {
        procScriptGotoState(p, 7);
    }
}

void unitInfoFadeOutUpdate(UWin* p) {
    if (p->t != 0) {
        p->t--;
    }
    p->alpha = lerpFloat(0.0f, p->maxA, p->dur, p->t);
    if (p->t == 0) {
        nodeUnblock(p);
        p->unit = NULL;
    }
}

void procUnitInfoSpawn(void* parent) {
    procCreate(lbl_80389480, parent);
}

void procUnitInfoKill(void) {
    nodeTableDestroyByScript(lbl_80389480);
}

void unitInfoFadeIn(void) {
    void* p = procFindByScript(lbl_80389480);
    if (p != NULL) {
        procScriptGotoState(p, 4);
    }
}

void unitInfoFadeOut(void) {
    void* p = procFindByScript(lbl_80389480);
    if (p != NULL) {
        procScriptGotoState(p, 5);
    }
}

void unitInfoHideNow(void) {
    void* p = procFindByScript(lbl_80389480);
    if (p != NULL) {
        procScriptGotoState(p, 7);
    }
}

int unitInfoPanelPos(int* x, int* y) {
    UWin* p = (UWin*)procFindByScript(lbl_80389480);
    if (p != NULL) {
        *x = p->x44;
        *y = p->x46;
        return 1;
    }
    return 0;
}

void unitListSetScissorRightPane(void) { fn_803080DC(0xE0, 0x68, 0x150, 0x120); }
void unitListSetScissorBand(void) { fn_803080DC(0, 0x68, 0x260, 0x120); }
void unitListSetScissorRightFull(void) { fn_803080DC(0xE0, 0, 0x150, 0x1C0); }
void unitListSetScissorLeftBand(void) { fn_803080DC(0, 0x60, 0x80, 0x128); }
void unitListSetScissorLeftNarrow(void) { fn_803080DC(0, 0, 0x78, 0x1C0); }
void unitListSetScissorLeftFull(void) { fn_803080DC(0, 0, 0x80, 0x1C0); }

}
