#include "game/names.h"
#include "game/rA_800068A0/types.h"

/* Sally (battle preparation) / bgm-related procs. Strings at lbl_80361118 and
 * lbl_80361260 are the file's string pools. */

typedef unsigned long long u64;

extern "C" {

extern char lbl_80361118[];
extern char lbl_80361260[];

#if TARGET_PC
struct Unit {
    u8 pad[0xE8];
    FE10_P32(Unit) next;   /* +0xE8 */
    u8 pad2[0x1C];
    fe10_wii_u64 flags;    /* +0x108 */
};
#else
struct Unit {
    u8 pad[0xE8];
    Unit* next;   /* +0xE8 */
    u8 pad2[0x1C];
    u64 flags;    /* +0x108 */
};
#endif
#if TARGET_PC
struct UnitList {
    u8 pad[0xC];
    FE10_P32(Unit) c;
    u8 pad2[0x2C];
    FE10_P32(Unit) l3c;
};
#else
struct UnitList {
    u8 pad[0xC];
    Unit* c;
    u8 pad2[0x2C];
    Unit* l3c;
};
#endif
extern UnitList* lbl_804CB814;
extern u8 lbl_804CB818;
extern u32 lbl_804CB700;
extern u8 lbl_803EC898[];

#if TARGET_PC
struct SsoStr {
    union { fe10_msl_lng isLong; fe10_msl_cap pad; };  /* fe10/msl_str.h */
    u32 pad4;
    FE10_P32(char) ptr;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct SsoStr {
    u32 isLong : 1;
    u32 pad : 31;
    u32 pad4;
    char* ptr;
};
#endif
#if TARGET_PC
struct Sally {
    u8 pad[0x40];
    SsoStr s;       FE10_P32(void) p4c;      /* +0x4C */
};
#else
struct Sally {
    u8 pad[0x40];
    SsoStr s;       /* +0x40 */
    void* p4c;      /* +0x4C */
};
#endif

extern void reinforceChosenUnitsFirst(void);
extern void unitsPlaceOnTable(const char*);
extern void infoPanelsHide(void);
extern void mapUnitsAndFogRefresh(void*);
extern void baseCardSheetsRelease(void);
extern void residentFileReleaseRef(void*);
extern void cameraUnlock(void);
extern void fn_80079210(void*);
extern void uiWindowTaskDestroy(void*, int);
extern void cameraLockCountRestore(void);

void reinforceProcExit(Sally* p) {
    Unit* n;
    Unit* u = lbl_804CB814->c;
    while (u != 0) {
        n = u->next;
        u->flags &= ~0x800ULL;
        u = n;
    }
    reinforceChosenUnitsFirst();
#if TARGET_PC
    unitsPlaceOnTable(!p->s.isLong ? (char*)&p->s + 1 : (char*)p->s.ptr);
#else
    unitsPlaceOnTable(!p->s.isLong ? (char*)&p->s + 1 : p->s.ptr);
#endif
    infoPanelsHide();
    mapUnitsAndFogRefresh(lbl_803EC898);
    baseCardSheetsRelease();
    residentFileReleaseRef(p->p4c);
    while (lbl_804CB818 != 0) {
        cameraUnlock();
    }
    if (p != 0) {
        if (&p->s != 0) {
            if (p->s.isLong) {
                fn_80079210(p->s.ptr);
            }
        }
        uiWindowTaskDestroy(p, 0);
    }
    lbl_804CB700 &= ~0x10000;
    cameraLockCountRestore();
}

extern void infoPanelsFadeIn(void);
extern void ctrlInfoStripHideNow(void);
extern void deadCountHide(void);
extern void* rectNodeFindByName(const char*);
extern void rectFadeOut(void*, int);

void reinforceProcStep2(void) {
    void* x;
    while (lbl_804CB818 != 0) {
        cameraUnlock();
    }
    infoPanelsFadeIn();
    ctrlInfoStripHideNow();
    deadCountHide();
    x = rectNodeFindByName(lbl_80361118 + 1);
    if (x != 0) {
        rectFadeOut(x, 4);
    }
}

#if TARGET_PC
struct Mnu {
    u8 pad[0x50];
    FE10_P32(void) p50;
};
#else
struct Mnu {
    u8 pad[0x50];
    void* p50;
};
#endif
extern void procChildCountInc(void*);
extern void* uiTaskWindowFindById(void*, int, int);
extern void uiTaskWindowRemove(void*, void*, int);
extern void procBaseOutfitSpawn(void*);

void reinforceProcStep3(Mnu* p) {
    void* x;
    procChildCountInc(p->p50);
    x = uiTaskWindowFindById(p, -0x1000, 0);
    if (x != 0) {
        uiTaskWindowRemove(p, x, 0);
    }
    procBaseOutfitSpawn(p);
}

extern void cameraLock(void);
extern void* menuObjectSpawn(const char*, void*);
extern void rectFadeProcSpawnIn(void*, int);
struct X28 { u8 pad[0x28]; s16 s28; };
struct Y24 { u8 pad[0x24]; u8 b24; };
#if TARGET_PC
struct Z64 { u8 pad[0x64]; FE10_P32(const char) s64; };
#else
struct Z64 { u8 pad[0x64]; const char* s64; };
#endif
extern u8 lbl_80378EA8[];
extern void* messageTextResolve(void*);
extern Y24* askWindowBuild(void*);
extern void menuNodeCreate(void*, void*, int);

void confirmExitReinforceHelp(void* p) {
    X28* x = (X28*)rectNodeFindByName(lbl_80361118 + 1);
    Y24* y;
    const char* s;
    Z64* z;
    if (x == 0 || x->s28 >= 0) {
        rectFadeProcSpawnIn(menuObjectSpawn(lbl_80361118 + 1, p), 4);
    }
    cameraLock();
    y = askWindowBuild(messageTextResolve(lbl_80378EA8));
    y->b24 = 1;
    menuNodeCreate(y, p, 0);
    s = lbl_80361118 + 0xDC;
    z = (Z64*)uiTaskWindowFindById(p, -0x1000, 0);
    if (z != 0) {
        z->s64 = s;
    }
}

extern int reinforceUnitToggle(void*, Unit*);
extern void prepListSpawnMode2(void*, void*);

void reinforceProcStep5(Mnu* p) {
    void* x;
    prepListSpawnMode2((void*)reinforceUnitToggle, p);
    procChildCountInc(p->p50);
    x = uiTaskWindowFindById(p, -0x1000, 0);
    if (x != 0) {
        uiTaskWindowRemove(p, x, 0);
    }
}

extern u32 lbl_803CA870[];
extern void procLockIncThunk(void*);
#if TARGET_PC
extern FE10_PROTO void procXinfoSpawn(u32, void*, int, ptr32<const void>, ptr32<const void>);
#else
extern void procXinfoSpawn(u32, void*, int, void*, void*);
#endif

void reinforceProcStep8(void* a) {
    procXinfoSpawn(lbl_803CA870[0], a, 0, (void*)procLockIncThunk, a);
}

extern int lbl_803E7320[0x20];

int reinforceUnitToggle(void* unused, Unit* u) {
    int r = 0;
    if (u->flags & 0x400000ULL) {
        u->flags &= ~0x400000ULL;
        return 1;
    }
    if (u->flags & 0x200000ULL) {
        return 0;
    }
    {
        Unit* n = lbl_804CB814->l3c;
        int c = 0;
        while (n != 0) {
            u64 fl = n->flags;
            n = n->next;
            if (fl & 0x400000ULL) {
                c++;
            }
        }
        if (c < lbl_803E7320[0]) {
            *(u32*)((u8*)u + 0x10C) |= 0x400000;
            r = 1;
        }
    }
    return r;
}

void confirmExitReinforce(void* p) {
    Y24* y = askWindowBuild(messageTextResolve(lbl_80378EA8));
    y->b24 = 1;
    menuNodeCreate(y, p, 0);
}

extern u8 lbl_80378E18[];
struct Pos { u8 pad[0x30]; s16 x, y; };
extern void procBasePopupHelpSpawn(void*, void*, f32, f32);

int menuSelectReinforceReposition(void* unused, Pos* a, Pos* b) {
    procBasePopupHelpSpawn(lbl_80378E18, a, a->x + b->x, a->y + b->y);
    return 0x10;
}

#if TARGET_PC
struct Arr { FE10_P32(u32) p; };
#else
struct Arr { u32* p; };
#endif
u32 menuNodeSlot44EntryAt(Arr* a, int i) {
    return a->p[i];
}

extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(u8);
extern int strlen(const char*);
extern void textDrawWithShadowThunk(const char*, int, int, int);
#if TARGET_PC
struct Msg { u8 pad[0x34]; FE10_P32(const char) s; s16 a, d; };
#else
struct Msg { u8 pad[0x34]; const char* s; s16 a, d; };
#endif

void cardStatusMessageFadeStep(Msg* p) {
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 200.0f, 1.0f);
    gfxStateEnd();
    if (p->s != 0 && strlen(p->s) != 0) {
        p->a += p->d;
        if (p->a > 0xFF) {
            p->a = 0xFF;
        }
        if (p->a < 0) {
            p->a = 0;
        }
        gfxStateBegin();
        gfxSetAlphaScale(p->a);
        gfxStateEnd();
        textDrawWithShadowThunk(p->s, 0xFF, 0xFF, 0);
    }
}

struct Cfg { u8 pad[0x11]; u8 b11; };
extern u8 lbl_803CAB38[];
extern Cfg* gameDataSettingsPtr(void*);
extern void sysMessWinOpenConfirm(const char*, int, int, int, void*, int);
#if TARGET_PC
struct Fm { u8 pad[0x28]; s16 t; u8 pad2[0xA]; FE10_P32(void) p34; };
#else
struct Fm { u8 pad[0x28]; s16 t; u8 pad2[0xA]; void* p34; };
#endif

void cardStatusSaveDoneMessageOpen(Fm* p) {
    if (gameDataSettingsPtr(lbl_803CAB38)->b11 == 2) {
        sysMessWinOpenConfirm(lbl_80361260 + 0x56, 0, 0, 0, p, 1);
    } else {
        sysMessWinOpenConfirm(lbl_80361260 + 0x63, 0, 0, 0, p, 1);
    }
    p->t = 0x258;
    p->p34 = messageTextResolve(lbl_80361260 + 0x72);
}

extern void nodeUnblock(void*);
extern void procScriptGotoState(void*, int);

void cardStatusAdvanceByMode(void* p) {
    switch (gameDataSettingsPtr(lbl_803CAB38)->b11) {
    case 0:
    case 1:
    case 3:
        procScriptGotoState(p, 7);
        break;
    }
}

extern void soundBgmStopAll(f32);
extern void fadeOverlayStartMapped(int, int);
extern void nodeTableDestroyByName(const char*);

void cardStatusQuitFadeOut(void) {
    soundBgmStopAll(3000.0f);
    fadeOverlayStartMapped(3, 0x7D0);
    nodeTableDestroyByName(lbl_80361260 + 0x78);
}

extern u8 lbl_804CB728;
extern u8 lbl_80378F80[];
extern void* nodeTableFindByName(const char*);
extern void menuNodesUnblockAll(void*);
extern void* spriteCreateActive(void*, void*);

void cardStatusNodeSpawnUnderPlph(void) {
    void* x;
    if (((u8*)lbl_803CA870)[0xC] != 1 || (lbl_804CB728 & 8)) {
        return;
    }
    x = nodeTableFindByName(lbl_80361260 + 0x86);
    if (x != 0) {
        menuNodesUnblockAll(x);
        spriteCreateActive(lbl_80378F80, x);
    }
}


/* Widget constructors (see region I wfInit). */
extern char lbl_8038CB1C[];
extern char lbl_8038C1C0[];
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WF {
    FE10_P32(void) vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1;
    s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; f32 sx, sy, sz; u32 flags; FE10_P32(void) a3c;
};
#else
struct WF {
    void* vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1;
    s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; f32 sx, sy, sz; u32 flags; void* a3c;
};
#endif
#if TARGET_PC
struct WB { WF w; int a40, a44, a48, a4c; u8 a50; f32 a54; s16 a58, a5a, a5c, a5e; int a60; FE10_P32(const char) a64; };
#else
struct WB { WF w; int a40, a44, a48, a4c; u8 a50; f32 a54; s16 a58, a5a, a5c, a5e; int a60; const char* a64; };
#endif
static inline void wfInit(WF* w, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    w->rc = 0;
    w->vt = lbl_8038CB1C;
    w->id = -1;
    w->x0 = x0; w->y0 = y0; w->x1 = x1; w->y1 = y1;
    w->ix0 = 0; w->iy0 = 0; w->ix1 = ix1; w->iy1 = iy1;
    w->a1a = 0; w->a1c = 0; w->tx = 0; w->ty = 0;
    w->c[0] = 0xff; w->c[1] = 0xff; w->c[2] = 0xff; w->c[3] = 0xff;
    w->a26 = a26; w->a28 = 0;
    w->sx = 1.0f; w->sy = 1.0f; w->sz = 1.0f;
    w->flags = fl; w->a3c = 0;
}
static inline void wbInit(WB* b, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    wfInit(&b->w, x0, y0, x1, y1, ix1, iy1, a26, fl);
    b->a40 = 0; b->a44 = 0; b->a48 = 0; b->a4c = 0;
    b->a50 = 1;
    b->a5a = 0; b->a5e = 0;
    b->w.vt = lbl_8038C1C0;
    b->a60 = 0; b->a64 = 0;
    b->a58 = iy1; b->a5c = iy1;
    b->a54 = 0.75f;
}
extern void* fn_80079150(u32);
extern void uiSlideTaskInsertEntry(void*, void*, int);
extern void procChildCountDec(void*);

static inline void mnuAdd(Mnu* p) {
    WB* b = (WB*)fn_80079150(0x68);
    WB* x;
    if (b != 0) {
        wbInit(b, 0, 0x190, 0x260, 0x1C0, 0x260, 0x30, 0x316, 0x10);
    }
    b->w.id = -0x1000;
    b->a4c = 1;
    b->a64 = lbl_80361118;
    b->w.flags |= 0x10;
    b->a60 = 0;
    b->w.a28 = 8;
    uiSlideTaskInsertEntry(p, b, b->a60);
    x = (WB*)uiTaskWindowFindById(p, -0x1000, 0);
    if (x != 0) {
        x->a60 = 1;
    }
}

void reinforceItemListDone(Mnu* p);

void reinforceSelectDone(Mnu* p);

extern u8 lbl_80378968[];
extern void* procCreate(void*, void*);
extern void cameraLockCountSave(void);
extern int spawnTableDestinationsList(const char*, char*);
extern void pairListInit(void*);
#if TARGET_PC
extern FE10_PROTO void recordListAppendInit(void*, int, int, int, p32arg);
#else
extern void recordListAppendInit(void*, int, int, int, int);
#endif
struct Sub2C { u8 pad[0x2C]; u8 b2C; };
struct Fld { u8 pad[0x21]; u8 b21; u8 b22; u8 pad2[5]; u32 w28; };
extern u8 lbl_804CB140;
#if TARGET_PC
struct SallyM { u8 pad[0x40]; SsoStr s; FE10_P32(void) p4c; FE10_P32(Sub2C) p50; };
#else
struct SallyM { u8 pad[0x40]; SsoStr s; void* p4c; Sub2C* p50; };
#endif

void reinforceProcInit(SallyM* p);

extern s8 lbl_804CB104;
extern void* lbl_804CB108;
extern s8 lbl_804CB10C;
extern void* lbl_804CB110;
extern s8 lbl_804CB114;
extern void* lbl_804CB118;
extern s8 lbl_804CB11C;
extern void* lbl_804CB120;
extern s8 lbl_804CB124;
extern void* lbl_804CB128;
extern s8 lbl_804CB12C;
extern void* lbl_804CB130;
extern s8 lbl_804CB134;
extern u8 lbl_80378CC8[];
extern u8 lbl_80378C70[];
extern u8 lbl_80378C18[];
extern u8 lbl_80378BC0[];
extern u8 lbl_80378B68[];
extern u8 lbl_80378B10[];
extern u8 lbl_80383F28[];
extern u8 lbl_80378984[];
extern u8 lbl_80378D20[];
#if TARGET_PC
struct MsgObj { FE10_P32(void) name; FE10_P32(void) vt; };
#else
struct MsgObj { void* name; void* vt; };
#endif
extern MsgObj lbl_804CB138;
extern void infoPanelsFadeOut(void);
extern void actionStateSet(void*, int);

#define LAZY(g, o, v) if (!g) { g = 1; o = v; }

void reinforceMenuOpen(void* p) {
    X28* x;
    const char* s;
    Z64* z;
    if (lbl_804CB818 == 0) {
        cameraLock();
    }
    infoPanelsFadeOut();
    LAZY(lbl_804CB104, lbl_804CB108, lbl_80378CC8)
    LAZY(lbl_804CB10C, lbl_804CB110, lbl_80378C70)
    LAZY(lbl_804CB114, lbl_804CB118, lbl_80378C18)
    LAZY(lbl_804CB11C, lbl_804CB120, lbl_80378BC0)
    LAZY(lbl_804CB124, lbl_804CB128, lbl_80378B68)
    LAZY(lbl_804CB12C, lbl_804CB130, lbl_80378B10)
    if (!lbl_804CB134) {
        lbl_804CB138.vt = lbl_80383F28;
        lbl_804CB138.name = lbl_80378984;
        lbl_804CB138.vt = lbl_80378D20;
        lbl_804CB134 = 1;
    }
    actionStateSet(lbl_803CA870, 0);
    menuNodeCreate(&lbl_804CB138, p, 0);
    x = (X28*)rectNodeFindByName(lbl_80361118 + 1);
    if (x == 0 || x->s28 >= 0) {
        rectFadeProcSpawnIn(menuObjectSpawn(lbl_80361118 + 1, p), 4);
    }
    s = lbl_80361118 + 0x12;
    z = (Z64*)uiTaskWindowFindById(p, -0x1000, 0);
    if (z != 0) {
        z->s64 = s;
    }
}

/* MSL std::basic_string<char> (libc++-style short string). */
struct E { E() {} char c; };
struct Str {
    union {
#if TARGET_PC   /* MSL string header, Wii byte layout (fe10/msl_str.h) */
        struct { union { fe10_msl_lng lng; fe10_msl_cap cap; }; u32 len; FE10_P32(char) ptr; } l;
#else
        struct { u32 lng : 1; u32 cap : 31; u32 len; char* ptr; } l;
#endif
#if TARGET_PC   /* MSL string header, Wii byte layout (fe10/msl_str.h) */
        struct { union { fe10_msl_slng lng; fe10_msl_slen len; }; char buf[11]; } s;
#else
        struct { u8 lng : 1; u8 len : 7; char buf[11]; } s;
#endif
    };
};
extern u8 __files[];
extern char lbl_80378DB4[];
extern void fn_80290B48(void*, const char*, ...);
extern void fn_80291BD0(void);
extern void* memmove(void*, const void*, u32);
extern void* memcpy(void*, const void*, u32);

#pragma use_lmw_stmw on
void stringReserveGrow(Str* s, u32 n);

extern char lbl_804CA058[1];
extern char lbl_804CA059[1];
static inline u32 dist(const char* f, const char* l) { return l - f; }
static inline const u32& umin(const u32& a, const u32& b) { return b < a ? b : a; }

Str* stringReplaceRange(Str* s, u32 pos, u32 n1, const char* f, const char* last, E a);

#pragma use_lmw_stmw off

extern int unitLinkChainLength(void*);
extern u8 lbl_803789A0[];
extern void* procCreate(void*, void*);
extern void uiWindowTaskInit(void*);
extern char lbl_804CA05C[1];
struct NameProc { u8 pad[0x40]; Str s; u32 a4c; };

NameProc* reinforceSelectCreate(const char* name, void* parent);

extern void sysMessWinRequestClose(void);
extern void saveStartEraseAll(void*);
extern int lbl_804CBFCC;

void cardStatusDispatch(void* p) {
    switch (lbl_804CBFCC) {
    case 0:
        procScriptGotoState(p, 4);
        sysMessWinRequestClose();
        break;
    case -0xF:
    case -5:
        saveStartEraseAll(p);
        procScriptGotoState(p, 2);
        break;
    case -4:
        saveStartEraseAll(p);
        procScriptGotoState(p, 3);
        break;
    case -3:
        procScriptGotoState(p, 1);
        break;
    case -0x80:
    case -0x40:
    case -0xE: case -0xD: case -0xC: case -0xB: case -0xA: case -9: case -8:
    case -6:
    case -2:
    case -1:
        sysMessWinOpenConfirm(lbl_80361260 + 0x20, 0, 0, 1, p, 1);
        ((Fm*)p)->p34 = messageTextResolve(lbl_80361260 + 0x2C);
        procScriptGotoState(p, 5);
        break;
    default:
        procScriptGotoState(p, 4);
        sysMessWinRequestClose();
        break;
    }
}

} /* extern "C" */
