#include "game/names.h"
/* Round 20 draft, NOT at a counted level (check_regs.py: other): stringReplaceRange. Self-contained, complete source. Instruction count ours 178 orig 182. What differs: 178 vs 182 instructions; the original saves r19 as well (stmw r19). */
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
void reinforceProcExit(Sally* p);


extern void infoPanelsFadeIn(void);
extern void ctrlInfoStripHideNow(void);
extern void deadCountHide(void);
extern void* rectNodeFindByName(const char*);
extern void rectFadeOut(void*, int);
void reinforceProcStep2(void);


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
void reinforceProcStep3(Mnu* p);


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
void confirmExitReinforceHelp(void* p);


extern int reinforceUnitToggle(void*, Unit*);
extern void prepListSpawnMode2(void*, void*);
void reinforceProcStep5(Mnu* p);


extern u32 lbl_803CA870[];
extern void procLockIncThunk(void*);
#if TARGET_PC
extern FE10_PROTO void procXinfoSpawn(u32, void*, int, ptr32<const void>, ptr32<const void>);
#else
extern void procXinfoSpawn(u32, void*, int, void*, void*);
#endif
void reinforceProcStep8(void* a);


extern int lbl_803E7320[0x20];
int reinforceUnitToggle(void* unused, Unit* u);

void confirmExitReinforce(void* p);


extern u8 lbl_80378E18[];
struct Pos { u8 pad[0x30]; s16 x, y; };
extern void procBasePopupHelpSpawn(void*, void*, f32, f32);
int menuSelectReinforceReposition(void* unused, Pos* a, Pos* b);


#if TARGET_PC
struct Arr { FE10_P32(u32) p; };
#else
struct Arr { u32* p; };
#endif
u32 menuNodeSlot44EntryAt(Arr* a, int i);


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
void cardStatusMessageFadeStep(Msg* p);


struct Cfg { u8 pad[0x11]; u8 b11; };
extern u8 lbl_803CAB38[];
extern Cfg* gameDataSettingsPtr(void*);
extern void sysMessWinOpenConfirm(const char*, int, int, int, void*, int);
#if TARGET_PC
struct Fm { u8 pad[0x28]; s16 t; u8 pad2[0xA]; FE10_P32(void) p34; };
#else
struct Fm { u8 pad[0x28]; s16 t; u8 pad2[0xA]; void* p34; };
#endif
void cardStatusSaveDoneMessageOpen(Fm* p);


extern void nodeUnblock(void*);
extern void procScriptGotoState(void*, int);
void cardStatusAdvanceByMode(void* p);


extern void soundBgmStopAll(f32);
extern void fadeOverlayStartMapped(int, int);
extern void nodeTableDestroyByName(const char*);
void cardStatusQuitFadeOut(void);


extern u8 lbl_804CB728;
extern u8 lbl_80378F80[];
extern void* nodeTableFindByName(const char*);
extern void menuNodesUnblockAll(void*);
extern void* spriteCreateActive(void*, void*);
void cardStatusNodeSpawnUnderPlph(void);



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

void reinforceMenuOpen(void* p);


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
void cardStatusDispatch(void* p);


} /* extern "C" */


#pragma use_lmw_stmw on
/* ---- from rA_800068A0/wip/fn_800250B0.cpp ---- */
extern "C" {
/* stringReplaceRange: near miss, 108 of 178 words differ. Depends on types and helpers from ../fn_800235B8.cpp; goes there in address order. */
Str* stringReplaceRange(Str* s, u32 pos, u32 n1, const char* f, const char* last, E a) {
    u32 lng, cap, size, m, n2, rest, newlen, tail;
    char* data;
    lng = s->l.lng;
    if (!lng) {
        size = s->s.len;
        data = (char*)s + 1;
        cap = 0xB;
    } else {
        data = s->l.ptr;
        cap = s->l.cap;
        size = s->l.len;
    }
    if (pos > size) {
        fn_80290B48(__files + 0xA0, lbl_80361118 + 0x112);
        fn_80291BD0();
    }
    {
        u32 t = size - pos;
        m = umin(n1, t);
    }
    n2 = dist(f, last);
    if (n2 > 0x7FFFFFFE || (rest = size - m) > 0x7FFFFFFE - n2) {
        fn_80290B48(__files + 0xA0, lbl_80361118 + 0x12D);
        fn_80291BD0();
    }
    newlen = n2 + rest;
    tail = size - (pos + m);
    if (newlen >= cap) {
        char* d;
        char* q;
        u32 c = (cap + 0xF) & ~0xF;
        while (c < newlen + 1) {
            c = (c * 2 + 0xF) & ~0xF;
        }
        d = (char*)fn_80079150(c);
        if (d == 0) {
            fn_80290B48(__files + 0xA0, lbl_80378DB4);
            fn_80291BD0();
        }
        if (pos != 0) {
            memcpy(d, data, pos);
        }
        q = d + pos;
        memmove(q, f, last - f);
        if (tail != 0) {
            memcpy(q + n2, data + pos + m, tail);
        }
        d[newlen] = lbl_804CA058[0];
        if (lng) {
            fn_80079210(data);
        } else {
            s->l.lng = 1;
        }
        s->l.ptr = d;
        s->l.len = newlen;
        s->l.cap = c;
    } else {
        Str t;
        *(u32*)&t = 0;
        t.l.len = 0;
        t.l.ptr = 0;
        if (tail != 0 && data + pos + n2 < last && last <= data + size) {
            stringReplaceRange(&t, 0, !t.l.lng ? t.s.len : t.l.len, f, last, E());
#if TARGET_PC   /* ptr32 ternary */
            f = t.l.lng ? (char*)t.l.ptr : (char*)&t + 1;
#else
            f = t.l.lng ? t.l.ptr : (char*)&t + 1;
#endif
        }
        if (tail != 0) {
            memmove(data + pos + n2, data + pos + m, tail);
        }
        memmove(data + pos, f, n2);
        data[newlen] = lbl_804CA059[0];
        if (!lng) {
            s->s.len = newlen;
        } else {
            s->l.len = newlen;
        }
        if (t.l.lng) {
            fn_80079210(t.l.ptr);
        }
    }
    return s;
}
}
