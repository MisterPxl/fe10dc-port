#include "game/names.h"
#ifndef RC2_8005259C_DECLS_H
#define RC2_8005259C_DECLS_H
#include "game/rC2_8005259C/types.h"
#include "game/rC2_8005259C/labels.h"

extern u8 lbl_804CB3F8;
extern u8 lbl_804CB550;

/* 0x68-byte screen object created by the prepOutfitBackdropWindowBuild family (base vtable lbl_8038CB1C,
 * derived vtable lbl_8038C1C0). Constructed inline after operator new (fn_80079150). */
#if TARGET_PC && defined(__cplusplus)   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct Spr {
    FE10_P32(void) vt;       /* 0x00 */
    int f4;         /* 0x04 */
    s16 f8;         /* 0x08 */
    s16 fa;
    s16 fc;
    s16 fe;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1a;
    s16 f1c;
    s16 f1e;
    s16 f20;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    s16 f26;
    s16 f28;
    u8 pad2a[2];
    f32 f2c;
    f32 f30;
    f32 f34;
    u32 f38;
    int f3c;
    int f40;
    int f44;
    int f48;
    int f4c;
    u8 f50;
    u8 pad51[3];
    f32 f54;
    s16 f58;
    s16 f5a;
    s16 f5c;
    s16 f5e;
    int f60;
    FE10_P32(const char) f64;
} Spr;
#else
typedef struct Spr {
    void* vt;       /* 0x00 */
    int f4;         /* 0x04 */
    s16 f8;         /* 0x08 */
    s16 fa;
    s16 fc;
    s16 fe;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1a;
    s16 f1c;
    s16 f1e;
    s16 f20;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    s16 f26;
    s16 f28;
    u8 pad2a[2];
    f32 f2c;
    f32 f30;
    f32 f34;
    u32 f38;
    int f3c;
    int f40;
    int f44;
    int f48;
    int f4c;
    u8 f50;
    u8 pad51[3];
    f32 f54;
    s16 f58;
    s16 f5a;
    s16 f5c;
    s16 f5e;
    int f60;
    const char* f64;
} Spr;
#endif

extern u8 lbl_8038CB1C[44];
extern u8 lbl_8038C1C0[48];
extern char lbl_80361F9C[316];

/* Global game state at lbl_803CAB38 (0x988 bytes; region rC calls it FlagTable). */
typedef struct GDPair { u8 a; u8 b; } GDPair;
typedef struct GameData {
    u8 pad0[0x10 - 0x0];
    u8 b10; /* 0x10 chapter/map id? */
    u8 b11; /* 0x11 */
    u8 pad12[0x91 - 0x12];
    u8 b91; /* 0x91 */
    u8 b92; /* 0x92 */
    u8 pad93[0x9c - 0x93];
    u8 b9c; /* 0x9C */
    u8 b9d; /* 0x9D */
    u8 pad9e[0xa0 - 0x9e];
    u64 t_a0; /* 0xA0 play time counters (u64) */
    u64 t_a8; /* 0xA8 */
    u8 padb0[0x104 - 0xb0];
    u32 w104[12]; /* 0x104 */
    u8 pad134[0x934 - 0x134];
    f32 f934; /* 0x934 */
    f32 f938; /* 0x938 */
    u8 pad93c[0x944 - 0x93c];
    f32 f944; /* 0x944 */
    f32 f948; /* 0x948 */
    u8 pad94c[0x954 - 0x94c];
    s8 n954; /* 0x954 number of pairs */
    GDPair p955[25]; /* 0x955 */
    u8 pad987[0x988 - 0x987];
} GameData;
extern GameData lbl_803CAB38;

#if TARGET_PC && defined(__cplusplus)
typedef struct NamedThing {   /* chapter record (FE10Data): big-endian */
    FE10_BP32(const char) name;
    u8 pad4[0x89 - 4];
    u8 b89;           /* 0x89 */
    u8 pad8a[0xa8 - 0x8a];
    u8 aA8[4];        /* 0xA8 */
    u8 aAC[4];        /* 0xAC */
} NamedThing;
#else
typedef struct NamedThing {
    const char* name;
    u8 pad4[0x89 - 4];
    u8 b89;           /* 0x89 */
    u8 pad8a[0xa8 - 0x8a];
    u8 aA8[4];        /* 0xA8 */
    u8 aAC[4];        /* 0xAC */
} NamedThing;
#endif

/* Rank stats (same object as GameData, viewed by the end-of-chapter scoring functions). */
typedef struct RankData {
    u8 pad0[0x10];
    u8 b10;
    u8 b11;
    s16 h12;
    u8 pad14[4];
    int w18;
    int w1c;
    int w20;
} RankData;

extern u8 lbl_8037DD18[48];
extern u8 lbl_8037DE64[188];
extern u8 lbl_8037DF90[184];
extern u8 lbl_8037E048[176];

/* Unit as seen by this region: same layout as Unit with more named fields. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct Unit2 {
    u8 pad0[0xe4];
    FE10_P32(struct Unit2) next4; FE10_P32(struct Unit2) next;  FE10_P32(struct UnitPers) pers; /* 0x0EC */
    u8 padf0[4];
    FE10_P32(struct UnitSub) f4;  FE10_P32(struct Unit2) f8;    /* 0x0F8 */
    u8 padfc[0x102 - 0xfc];
    s8 x102;
    s8 y103;
    u8 pad104[0x108 - 0x104];
    fe10_wii_u64 flags108;        /* 0x108 (low word = Unit.flags10c) */
    u8 pad110[0x12c - 0x110];
    u8 x12c[0x382 - 0x12c]; /* 0x12C */
    u16 h382;
    u8 pad384[0x3f0 - 0x384];
    FE10_P32(struct Unit2) link3f0; /* 0x3F0 */
} Unit2;
#else
typedef struct Unit2 {
    u8 pad0[0xe4];
    struct Unit2* next4; /* 0x0E4 */
    struct Unit2* next;  /* 0x0E8 */
    struct UnitPers* pers; /* 0x0EC */
    u8 padf0[4];
    struct UnitSub* f4;  /* 0x0F4 */
    struct Unit2* f8;    /* 0x0F8 */
    u8 padfc[0x102 - 0xfc];
    s8 x102;
    s8 y103;
    u8 pad104[0x108 - 0x104];
    u64 flags108;        /* 0x108 (low word = Unit.flags10c) */
    u8 pad110[0x12c - 0x110];
    u8 x12c[0x382 - 0x12c]; /* 0x12C */
    u16 h382;
    u8 pad384[0x3f0 - 0x384];
    struct Unit2* link3f0; /* 0x3F0 */
} Unit2;
#endif
typedef struct UnitPers {
    u8 pad0[0xdc];
    int wdc;
} UnitPers;

/* Options returned by gameDataSettingsPtr. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct Opt44 {
    u32 pad0b : 13;
    u32 b18 : 1;
    u32 pad0 : 18;
    u32 pad4b : 28;
    u32 c2 : 2;
    u32 pad4 : 2;
} Opt44;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct Opt44 {
    u32 pad0 : 18;
    u32 b18 : 1;
    u32 pad0b : 13;
    u32 pad4 : 2;
    u32 c2 : 2;
    u32 pad4b : 28;
} Opt44;
#endif

/* lbl_803C8E80 (0x1648 bytes). */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct BigState {
    u8 pad0[0x3f0];
    FE10_P32(struct Unit2) p3f0;
    u8 pad3f4[0x448 - 0x3f4];
    s16 h448;
    u8 pad44a[0x44e - 0x44a];
    s16 h44e;
    u8 pad450[0x454 - 0x450];
    s16 h454;
    u8 pad456[0x15ec - 0x456];
    u32 f15ec;
    u8 pad15f0[0x1648 - 0x15f0];
} BigState;
#else
typedef struct BigState {
    u8 pad0[0x3f0];
    struct Unit2* p3f0;
    u8 pad3f4[0x448 - 0x3f4];
    s16 h448;
    u8 pad44a[0x44e - 0x44a];
    s16 h44e;
    u8 pad450[0x454 - 0x450];
    s16 h454;
    u8 pad456[0x15ec - 0x456];
    u32 f15ec;
    u8 pad15f0[0x1648 - 0x15f0];
} BigState;
#endif
extern BigState lbl_803C8E80;

/* Generic object with a vptr at +4. */
#if TARGET_PC
class Obj4 {
public:
    u32 f0;
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void _vpad0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void _vpad1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void _vpad2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void _vpad3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void _vpad4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void _vpad5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void _vpad6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void _vpad7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void _vpad8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void _vpad9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void _vpad10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void _vpad11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void _vpad12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void _vpad13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void _vpad14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void _vpad15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void _vpad16() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void _vpad17() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    s16 v50() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x50); }                                 
    void _vpad19() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void _vpad20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void _vpad21() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } void _vpad22() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); } void _vpad23() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); }
    void _vpad24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); } void _vpad25() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void _vpad26() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void _vpad27() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); } void _vpad28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void _vpad29() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); } void _vpad30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); } void _vpad31() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); }
    void _vpad32() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); } void _vpad33() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); }
    void v90() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); }                                
};
#else
class Obj4 {
public:
    u32 f0;
    VPAD(0) VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
    VPAD(8) VPAD(9) VPAD(10) VPAD(11) VPAD(12) VPAD(13) VPAD(14) VPAD(15)
    VPAD(16) VPAD(17)
    virtual s16 v50();                       /* 0x50 */
    VPAD(19) VPAD(20) VPAD(21) VPAD(22) VPAD(23)
    VPAD(24) VPAD(25) VPAD(26) VPAD(27) VPAD(28) VPAD(29) VPAD(30) VPAD(31)
    VPAD(32) VPAD(33)
    virtual void v90();                      /* 0x90 */
};
#endif

typedef struct Entry16 {
    u8 b0;
    u8 pad1;
    u16 h2;
    u32 w4;
    u8 pad8[8];
} Entry16;

typedef struct NameTable {
    u8 pad0[0x30];
    char a30[3][12];   /* 0x30 */
    char a54[3][12];   /* 0x54 */
    u8 pad78[0xb8 - 0x78];
    s16 hb8;
    s16 hba;
} NameTable;

/* Script interpreter context passed to script-command handlers: +4 is the command pointer. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct ScriptCtx {
    u32 f0;
    FE10_P32(u32) pc;           /* 0x04 */
} ScriptCtx;
#else
typedef struct ScriptCtx {
    u32 f0;
    u32* pc;           /* 0x04 */
} ScriptCtx;
#endif

extern u32 lbl_804CB700;
extern u8 lbl_8037E248[1352];
extern u8 lbl_803CB770[16];
extern u8 lbl_803EC898[88167];
typedef struct Word { int i0; u8 pad[0x1204]; } Word;
extern Word lbl_803E7320;

extern u8 lbl_8041EB20[296];

typedef struct Entry16b {
    u8 b0;
    u8 pad1;
    u16 h2;
    u32 w4;
    s16 h8;
    u8 pada[2];
    u32 wc;
} Entry16b;

typedef struct Sys40 {
    u8 pad0[0x40];
    u32 w40;
} Sys40;

typedef struct PairList {
    u8 b0;
    u8 b1;
} PairList;

extern char lbl_80361B8C[180];
extern u8 lbl_804CB728;
extern char lbl_803620E4[116];
extern void* lbl_804CB554;

extern u8 lbl_8037F7B0[48];
extern u8 lbl_804CB558[8];

typedef struct Vec3 { f32 x, y, z; } Vec3;

typedef struct Obj40 {
    u8 pad0[0x40];
    int state40;
} Obj40;

/* Menu command object with a vptr at +0: v58 returns the command id, vC the label. */
class Cmd0 {
public:
    VPAD(0)
    virtual const char* vC();                /* 0x0C */
    VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
    VPAD(8) VPAD(9) VPAD(10) VPAD(11) VPAD(12) VPAD(13) VPAD(14) VPAD(15)
    VPAD(16) VPAD(17) VPAD(18) VPAD(19)
    virtual int v58();                       /* 0x58 */
};

typedef struct ObjB4 {
    u32 f0;
    u8 b4;
} ObjB4;

extern u8 lbl_8037E0F8[16];
extern u8* lbl_804CB814;
typedef struct Color4 { u8 r, g, b, a; } Color4;

extern u8 lbl_804CB818;
extern void* lbl_804CA4D8;

typedef struct MenuBox {
    u8 pad0[0x30];
    s16 x;
    s16 y;
} MenuBox;

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct Obj4CB2 {
    u8 pad0[0x4c];
    FE10_P32(void) p4c;
} Obj4CB2;
#else
typedef struct Obj4CB2 {
    u8 pad0[0x4c];
    void* p4c;
} Obj4CB2;
#endif

/* Lazily built statics used by the main-menu effect callbacks. Lazy2 is a
 * derived object: the dead store of the base vtable lbl_80383F28 is kept because
 * the compiler keeps it too. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct Lazy2 { FE10_P32(void) a; FE10_P32(void) b; } Lazy2;
#else
typedef struct Lazy2 { void* a; void* b; } Lazy2;
#endif
extern u8 lbl_80383F28[];
#define LAZY1(g, p, v) if (!g) { g = 1; p = v; }
#define LAZY2(g, o, v0, v1) if (!g) { o.b = lbl_80383F28; o.a = v0; o.b = v1; g = 1; }


/* Help popup position: entry position plus the owner's origin. */
#define HELP_XY() \
        s16 ex = e->x; \
        int ox = m->owner->v60(); \
        f32 x = ox + ex; \
        s16 ey = e->y; \
        int oy = m->owner->v64(); \
        f32 y = oy + ey

extern "C" {
void* fn_80079150(u32 size);
Spr* uiTaskWindowFindById(void* proc, int id, int n);
void uiSlideTaskInsertEntry(void* proc, Spr* s);
void uiTaskWindowRemove(void* proc, Spr* s, int n);
void procBaseOutfitSpawn(void* proc);
void nodeUnblock(void* proc);
void procBaseConversationSpawn(void* proc);
void procBaseSellShopSpawn(void* proc);
void procBaseForgeShopSpawn(void* proc);
#if TARGET_PC
FE10_PROTO void procBaseEduExpSpawn(ptr32<const void>);
FE10_PROTO void procBaseAssignSkillSpawn(ptr32<const void>);
FE10_PROTO void procBaseSupportSpawn(ptr32<const void>);
#else
void procBaseEduExpSpawn(void* proc);
void procBaseAssignSkillSpawn(void* proc);
void procBaseSupportSpawn(void* proc);
#endif
void resultReportSpawn(void* proc);
void dictionaryStartListView(void* proc);
void dictionaryStartChartView(void* proc);
NamedThing* chapterDataFind(u8 id);
NamedThing* gameDataCurrentChapterRecord(GameData* g);
int fn_80290D04(char* buf, u32 n, const char* fmt, ...);
void procBaseWeaponShopSpawn(void* proc, const char* s);
void procBaseItemShopSpawn(void* proc, const char* s);
int convoyListForCurrentArmy(void* p);
void moveSessionCommit(UnitCmdState* s, int n);
void bgmMuteFlagClear(void);
void scriptTableSlotSet(int n, void* p);
int statusRecoveryTargetsCollect(void* p, u8 n);
void unitExperienceAwardWithGrowth(void* a, void* b, u8 c, void* d, int e);
void battleResultsWriteBack(BigState* b);
void* spriteCreateActive(void* script, void* parent);
void procChildCountDec(void* p);
void procChildCountInc(void* p);
void procLockInc(void* p);
#if TARGET_PC
FE10_PROTO void procXinfoSpawn(ptr32<const void>, void* a, int b, ptr32<const void>, ptr32<const void>);
#else
void procXinfoSpawn(Unit* u, void* a, int b, void (*cb)(void*), void* c);
#endif
void mapLoadChapterData(GameData* g, void* p);
Sys40* saveGameBlockAddress(void);
void chapterStartInit(GameData* g);
void fn_802910CC(char* d, const char* s, u32 n);
void procLockIncCallback(void* p);
int mapVisualizeIsUnheld(void);
void mapCursorUpdate(void);
void mapCursorAnimateAndPlace(void);
void procScriptGotoState(void* p, int n);
void actionResultApplyByKind(UnitCmdState* s, void* p);
Word* recordListCurrent(Word* w);
u8* armyUnitRecordFromIndex(void* p);
#if TARGET_PC
FE10_PROTO void muTransformSpawn(void* p, p32arg);
#else
void muTransformSpawn(void* p, int a);
#endif
void unitSwapToAlternateClass(void* p);
#if TARGET_PC
FE10_PROTO void mapObjTurnTick(void* m, ptr32<const void>);
#else
void mapObjTurnTick(void* m, void* p);
#endif
Obj40* procFindByScript(void* cls);
void nodeDestroy(void* p);
void unitInfoFadeIn(void);
void mapUnitsAndFogRefresh(void* p);
#if TARGET_PC
FE10_PROTO void procMapSightChangedSpawn(p32arg);
#else
void procMapSightChangedSpawn(int n);
#endif
void procJyokyoSpawn(void* p);
void* procLockDec(void* p);
void infoPanelsHide(void* p);
void procConfigModeSpawn(void* p);
void* gameControllerSetWord60(int n);
void gameControllerRunStep60(void* p);
u8 shopPersonLookupForge(void* p);
int helpWindowIsOpen(void* p);
#if TARGET_PC
FE10_PROTO struct Sc * sceneryRootGet(void);
#else
int sceneryRootGet(void);
#endif
#if TARGET_PC
void sceneryEntriesApplyOnLoad(void* mm);
#else
void sceneryEntriesApplyOnLoad(void);
#endif
void cameraSnapFocusAndEye(void);
u8 shopPersonLookupSell(void* p);
u8 shopPersonLookupItem(void* p);
u8 shopPersonLookupWeapon(void* p);
void cursorPathSelectTileThunk(s8 x, s8 y);
void cursorPathArrowDrawRegister(void);
void procBMapMenuSeqSpawn(void* p);
void ctrlInfoStripStartHideDelayed(void);
void noticePopupAdd(const char* s, int a, int b, int c);
int cameraFocusIsOffTarget(int n);
void eventListEnd(void* p);
void unitTimersTick(void* p, u8 n);
#if TARGET_PC
FE10_PROTO void unitAnimRecordStart(void* p, int a, int b, int c, p32arg);
#else
void unitAnimRecordStart(void* p, int a, int b, int c, int d);
#endif
void unitSetTilePosition(void* p, s8 x, s8 y);
void unitMapPositionRefresh(void* p);
void* outfitModelStash(void* p);
void uiWindowsDrawLockInc(void* p);
void* rectNodeFindByName(const char* s);
u8* askWindowBuild(const char* s);
void gCameraRenderCommandAppend(int n, void (*cb)(void*), void* p);
void sortieTilesDraw(void* p);
void fileMenuSpawnSave(void* p);
void prepListSpawnMode1(void (*cb)(void*), void* p);
void unitDeployToggle(void* p, void* u);
void* saveSystemBlockAddress(void);
int saveSystemHeaderIsValid(void* p);
int warRecordFirstFreeSlot(void* p);
int fn_802912A4(const char* a, const char* b, u32 n);
u64 gameTimeElapsedTicks(void);
u8 chapterAffinityIndex(NamedThing* t);
f32 mapSurfaceHeightAt(void* map, f32 x, f32 y);
void* procBMapVisualizeKill(void);
void sceneryRootFree(void* p);
#if TARGET_PC
FE10_PROTO void* procChildSpawnByPriority(void* script, void* p);
#else
void procChildSpawnByPriority(void* script, void* p);
#endif
void armyTeamBytesSet(void* p, int n);
Unit* unitAtCursor(void);
#if TARGET_PC
void activeUnitMoveRangeShow(Unit* u);
#else
void activeUnitMoveRangeShow(void);
#endif
s8 unitEffectiveMovement(Unit* u);
void cursorPathBegin(s8 x, s8 y, s8 z);
void unitTeamRefreshFromBlock(Unit* u);
void battleInitFromTableWithUnit(BigState* b, u8* p, int n);
void battleActionPrepare(BigState* b);
void stateRecoverEffect(void* p, void (*cb)(void));
void listUnitStatusTimersTick(void);
void equipStaffStatusCureApply(void);
void mapCursorSetTilePos(GameData* g, f32 x, f32 y);
void* infoPanelsFadeIn(void);
void* ctrlInfoStripHideNow(void* p);
void deadCountHide(void* p);
void prepSortieTilesDrawHook(void* p);
void nodeSetFrameHook(void* p, void (*cb)(void*));
void rectFadeOut(void* p, int n);
void cameraUnlock(void);
int conversationAnyAvailable(void);
void* gameDataArmyOrders(GameData* g, u32 k);
Color4* textColourGet(int n);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(Color4* c);
#endif
void moveSessionSetTile(UnitCmdState* s, s8 x, s8 y);
#if TARGET_PC
FE10_PROTO struct Unit * armyNextActionableUnit(p32arg);
#else
int armyNextActionableUnit(int n);
#endif
void unitAnimRecordStartOrReset(Unit2* u, int n);
Unit2* battleDownedCombatant(BigState* b);
void unitFindDropTile(Unit2* u, s8* x, s8* y);
#if TARGET_PC
FE10_PROTO void muThrowSpawn(Unit2* u, int a, int b, int c, int d, p32arg);
#else
void muThrowSpawn(Unit2* u, int a, int b, int c, int d, int e);
#endif
void unitDropCarriedPartner(Unit2* u, s8 x, s8 y, int n);
void neighbourUnitsOpenVisit(void* l, s8 x, s8 y);
void unitPartnerNotifyIfPresent(void* l, Unit2* u);
void stoneTargetsScan(s8 x, s8 y);
void stoneSceneProcSpawn(void* p);
s8 unitSupportIndexOfPerson(Unit2* a, UnitPers* p);
void supportPointsAwardPair(Unit2* a, Unit2* b, int n);
void* outfitModelRestore(void* p);
void uiWindowsDrawLockDec(void* p);
int soundMapBgmPrepFind(NamedThing* t);
#if TARGET_PC
FE10_PROTO s8 soundBgmFindByName(p32arg);
FE10_PROTO void soundBgmStartInSlot(int a, p32arg, f32 v);
#else
s8 soundBgmFindByName(int t);
void soundBgmStartInSlot(int a, int t, f32 v);
#endif
void* baseCardSheetsPreload(void);
void* basesRectFileNameByLanguage(void* p);
void filePreloadByName(void* p, int n);
char* strcpy(char* d, const char* s);
Opt44* gameDataSettingsPtr(GameData* g);
void* menuObjectSpawn(const char* s, void* p);
void rectFadeProcSpawnIn(void* p, int n);
void cameraLock(void);
void hudPresetPlain(GameData* g);
void unitsStartModelsActiveArmies(void);
void unitsRefreshMapPositionsActiveArmies(void);
int skillTableHasName(void* list, void* key);
void cursorMoveToUnit(Unit2* u, int n);
#if TARGET_PC
FE10_PROTO void * residentSymbolFind(const char* s);
#else
int residentSymbolFind(const char* s);
#endif
int gameDataAnyFlagBit3To5(GameData* g);
void procBasePopupHelpSpawn(const char* s, void* m, f32 x, f32 y);
#if TARGET_PC
FE10_PROTO struct Proc * nodeTableFindByName(const char* s);
#else
int nodeTableFindByName(const char* s);
#endif
u8 shopPersonLookup(void);
}
#endif
