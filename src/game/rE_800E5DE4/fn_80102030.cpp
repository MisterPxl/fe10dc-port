#include "game/names.h"
/* Round 20, exact (check_regs.py: exact): transformEffectModelSwap. Self-contained. check_func.py --strict-references: MATCH. fn_80100760.cpp with exported bodies removed plus the draft from wip/fn_80101EEC.cpp. Key: the halved fade time is an inline with a local constant (int x = 0x10; return x >> 1;) compiled under #pragma opt_propagation off, which keeps the original's li r0,0x10; srawi r28,r0,1. */
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

#if TARGET_PC
typedef struct Opt { u8 pad[4]; u32 rest : 24; u32 mode : 2; u32 hi : 6; } Opt;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct Opt { u8 pad[4]; u32 hi : 6; u32 mode : 2; u32 rest : 24; } Opt;
#endif

#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    u32 Held() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); }
};
#else
class Pad {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual u32 Held();
};
#endif

#if TARGET_PC && defined(__cplusplus)   /* Wii layout: 4-byte slots */
typedef union PSlot {
    s32 i;
    u32 u;
    f32 f;
    u16 h;
    GXColor c;
    FE10_P32(void) p;
    FE10_P32(MapUnit) m;
} PSlot;
#else
typedef union PSlot {
    s32 i;
    u32 u;
    f32 f;
    u16 h;
    GXColor c;
    void* p;
    MapUnit* m;
} PSlot;
#endif

#if TARGET_PC
typedef struct UProc {
    u8 pad0[0x30];
    FE10_P32(MapUnit) unit; /* 0x30 */
    PSlot s34;     /* 0x34 */
    PSlot s38;     /* 0x38 */
    PSlot s3C;     /* 0x3C */
    PSlot s40;     /* 0x40 */
} UProc;
#else
typedef struct UProc {
    u8 pad0[0x30];
    MapUnit* unit; /* 0x30 */
    PSlot s34;     /* 0x34 */
    PSlot s38;     /* 0x38 */
    PSlot s3C;     /* 0x3C */
    PSlot s40;     /* 0x40 */
} UProc;
#endif

#if TARGET_PC
typedef struct Probe { u8 pad[0x30]; FE10_P32(void) a; } Probe;
#else
typedef struct Probe { u8 pad[0x30]; void* a; } Probe;
#endif

extern "C" {
extern u8 lbl_803CAB38[];
extern Pad* lbl_804CB5B8;
extern Opt* gameDataSettingsPtr(void*);
extern void gAnimSetSpeed(void*, f32);
extern void unitModelRestartIfChanged(MapUnit*, int);
extern int skillTableHasName(void*, void*);
extern void procScriptGotoState(void*, int);
extern void soundSfxStartAt(const char*, const Vec&, f32);
extern void* lbl_804CA58C;

extern u8 lbl_80385120[];
extern u8 lbl_80385148[];
extern u8 lbl_80367D50[];
extern UProc* procChildSpawnByPriority(void*, void*);
extern void* nodeTableFirstResultForScript(void*, void*, Probe*);
#if TARGET_PC
extern FE10_PROTO UProc* procCreate(void*, p32arg);
#else
extern UProc* procCreate(void*, int);
#endif
extern void unitProcNodeSameUnitDestroy(void* a, void* b);
#if TARGET_PC
extern FE10_PROTO ptr32<void> animModeIndexByName(char*);
#else
extern void* animModeIndexByName(char*);
#endif
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(MapUnit*, i32arg, int, int, p32arg);
#else
extern void unitAnimRecordStart(MapUnit*, void*, int, int, int);
#endif
extern GXColor unitTintColourAt(int);
extern int gActorHasEventId(void*, int);


#pragma pool_strings on
void pool_7d50() {
    const char* volatile s;
    s = "\x95""\xe0""\x82""\xab"""; /* 0x0 */
    s = "\x88""\xda""\x93""\xae"""; /* 0x5 */
    s = ""; /* 0xa */
    s = "\x93""o\x82""\xe8"""; /* 0xb */
    s = "\x8d""~\x82""\xe8"""; /* 0x10 */
    s = "\x83""_\x83""\x81""\x81""[\x83""W"; /* 0x15 */
    s = "EID_SMITE"; /* 0x1e */
    s = "EID_TACKLE"; /* 0x28 */
    s = "\x91""\xcc""\x93""\x96""\x82""\xbd""\x82""\xe8"""; /* 0x33 */
    s = "SFX_BMP_DAMAGE_TACKLE1"; /* 0x3c */
    s = "EID_QUICK_REWARP_F1"; /* 0x53 */
    s = "EID_QUICK_REWARP_T1"; /* 0x67 */
    s = "EID_QUICK_REWARP_W1"; /* 0x7b */
    s = "EID_QUICK_REWARP1"; /* 0x8f */
    s = "EID_RESCUE1"; /* 0xa1 */
    s = "EID_QUICK_REWARP_F2"; /* 0xad */
    s = "EID_QUICK_REWARP_T2"; /* 0xc1 */
    s = "EID_QUICK_REWARP_W2"; /* 0xd5 */
    s = "EID_QUICK_REWARP2"; /* 0xe9 */
    s = "EID_RESCUE2"; /* 0xfb */
    s = "\x95""\xcf""\x90""g"; /* 0x107 */
    s = "EID_INCARNATION"; /* 0x10c */
    s = "\x8e""\x80""\x96""S"; /* 0x11c */
    s = "SFX_BMP_FADE_DIE_AWAY1"; /* 0x121 */
    s = "\x91""\xd2""\x8b""@"; /* 0x138 */
}

static inline void Play(MapUnit* u, char* n) {
    unitAnimRecordStart(u, animModeIndexByName(n), 2, 0, 0);
}
static inline UProc* Fade(MapUnit* u, int i, int n, void* parent) {
    Probe s;
    UProc* q;
    s.a = u;
    nodeTableFirstResultForScript(lbl_80385148, unitProcNodeSameUnitDestroy, &s);
    q = procChildSpawnByPriority(lbl_80385148, parent);
    q->unit = u;
    q->s3C.i = n;
    q->s38.c = unitTintColourAt(i);
    q->s34.c = u->color;
    return q;
}
static inline UProc* Fade2(MapUnit* u, int i, int n, int pri) {
    Probe s;
    UProc* q;
    s.a = u;
    nodeTableFirstResultForScript(lbl_80385120, unitProcNodeSameUnitDestroy, &s);
    q = procCreate(lbl_80385120, pri);
    q->unit = u;
    q->s40.i = n;
    q->s38.c = unitTintColourAt(i);
    return q;
}
void procMuShoveStep(UProc* p);


#if TARGET_PC
typedef struct Task { u8 pad[0x18]; FE10_P32(UProc) owner; u8 pad1c[0x14]; FE10_P32(FE10_P32(MapUnit)) ctl; } Task;   /* ctl points at a 32-bit unit slot */
#else
typedef struct Task { u8 pad[0x18]; UProc* owner; u8 pad1c[0x14]; MapUnit** ctl; } Task;
#endif
void warpSourceFlashStart(Task* t);

void warpTargetFlashStart(Task* t);

void procMuDeadFlash(UProc* p);

#if TARGET_PC
FE10_PROTO UProc* unitFlashReplaceSpawn(MapUnit* u, int i, int n, p32arg);
#else
UProc* unitFlashReplaceSpawn(MapUnit* u, int i, int n, int pri);
#endif


#if TARGET_PC
typedef struct R2438 { u8 pad[0x30]; FE10_P32(MapUnit) u; u8 b34; u8 b35; u8 b36; } R2438;
#else
typedef struct R2438 { u8 pad[0x30]; MapUnit* u; u8 b34; u8 b35; u8 b36; } R2438;
#endif
#if TARGET_PC
typedef struct Task2 { u8 pad[0x30]; FE10_P32(MapUnit) ctl; } Task2;
#else
typedef struct Task2 { u8 pad[0x30]; MapUnit* ctl; } Task2;
#endif
#if TARGET_PC
typedef struct Ctl { FE10_P32(MapUnit) m; u8 pad[0xA0]; FE10_P32(R2438) owner; } Ctl;
#else
typedef struct Ctl { MapUnit* m; u8 pad[0xA0]; R2438* owner; } Ctl;
#endif
static inline BOOL Boost(R2438* p) {
    if (p->b36) {
        if (lbl_804CB5B8->Held() & 0xFFF0) return 1;
        if (FE10_GAMESPEED(gameDataSettingsPtr(lbl_803CAB38)->mode) == 2) return 1;
    }
    return 0;
}
void procMuDeadFadeStart(R2438* p);


typedef struct Tile8 { u8 pad[7]; u8 b7; } Tile8;
#if TARGET_PC
typedef struct Tile { u8 pad[8]; FE10_BP32(Tile8) v8; } Tile;
#else
typedef struct Tile { u8 pad[8]; Tile8* v8; } Tile;
#endif
#if TARGET_PC
typedef struct MapData { u8 pad[0xD]; u8 g0[0x3000]; u8 g1[0x12183]; FE10_P32(s16) g2; } MapData;
#else
typedef struct MapData { u8 pad[0xD]; u8 g0[0x3000]; u8 g1[0x12183]; s16* g2; } MapData;
#endif
extern MapData lbl_803EC898;
extern u8 lbl_80385290[];
extern void unitProcNodeSameUnitFind(void* a, void* b);
extern void unitMoveRangeCompute(MapUnit*);
extern u8 headingOppositeOctant(MapUnit*);
extern int mapSquareInBounds(void*, int, int);
extern Tile* mapCellTerrainRecord(void*, int, int);
extern void* mapPathDownhillWalkFrom(void*, int, int);
extern void* spriteCreateActive(void*, void*);
extern void muWalkProcSetup(void*, MapUnit*, int);
extern void muWalkRouteAppend(void*, void*);
extern void directionListHeightsSample(void*);

static inline u8 DirBit(int i) {
    switch (i) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 4;
    case 3: return 8;
    }
    return 0x40;
}
static inline int DirX(u8 d) {
    switch (d) {
    case 1: return -1;
    case 2: return 1;
    }
    return 0;
}
static inline int DirY(u8 d) {
    switch (d) {
    case 4: return 1;
    case 8: return -1;
    }
    return 0;
}
#pragma use_lmw_stmw on

void* muRunAwaySpawn(MapUnit* u, void* parent);

#pragma use_lmw_stmw off
}

#pragma use_lmw_stmw off
#pragma opt_propagation off
/* ---- from rE_800E5DE4/wip/fn_80101EEC.cpp ---- */
extern "C" {
/* transformEffectFlashStart, transformEffectModelSwap: 1 word differs in each. Structs and helpers are in ../fn_80100760.cpp.
 * The original has `li r0,0x10; srawi r28,r0,1` (same as procUnitAwayUpdate with 0xC). Half(const int&) with a
 * literal gets everything right except it loads the constant with `lwz r0,@sda21` instead of `li`.
 * Every other form tried folds to `li r28,8` or gives `srawi r28,r28,1`: see NOTES.md. */
static inline int Half(void) { int x = 0x10; return x >> 1; }
void transformEffectModelSwap(Task2* t) {
    Ctl* c = (Ctl*)t->ctl;
    R2438* o = c->owner;
    MapUnit* m = c->m;
    int n = 0x10;
    gAnimSetSpeed(m, 2.0f);
    if (Boost(o)) {
        gAnimSetSpeed(m, 4.0f);
        n = Half();
    }
    if (gActorHasEventId(m, 0)) {
        o->u->flags |= 4;
        unitModelRestartIfChanged(o->u, 0);
        o->u->flags &= ~4;
        Fade(o->u, 0, n, o);
        o->b35 = 1;
    }
}
}
