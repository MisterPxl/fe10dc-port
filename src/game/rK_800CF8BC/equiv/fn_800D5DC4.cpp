#include "game/names.h"
/* unitScreenCentre: world position of the selected unit (its actor if it has one,
   else its map square), transformed by gCameraProjectPoint. Level: slots. Complete now
   (the r20 draft lacked the body): the original inlines effectActorUnitCentrePos, which
   inlines effectActorUnitPosition; both are repeated here as `_i` inline copies (port:
   call the real functions).
   The four Vec temporaries are rotated: original v@0x08, call result @0x14,
   copy @0x20, inner v @0x2c; here 0x14, 0x20, 0x2c, 0x08. One consistent
   mapping, same registers. symcheck --anon flags 9 of 17 blocks, all for that
   reason: blocks 0, 5, 6, 10, 12, 13, 14 and 15 "stack bytes differ" (the same
   values land in the rotated slots; in 15 the value copied to r comes from
   the rotated slot) and block 4 the address passed to unitModelCentrePosition for its
   result. No value or call argument differs otherwise.
   Helpers from equiv/fn_800D5C44.cpp; ax/ay/az declared in reverse so the
   three floats load into f0,f1,f2 as in the original. */
#include "game/rK_800CF8BC/types.h"
#include "game/rH_80112B48/map.h"

#pragma use_lmw_stmw on

extern Map lbl_803EC898;
extern char lbl_8036651C[];
extern u8 lbl_803CAB38[];
extern s8 lbl_804CB742;
extern u8 lbl_803C8E80[];
extern u8 lbl_804CB838;
extern u8 lbl_80383FB8[];
extern u8 lbl_80383FD8[];

struct Actor {
    u8 pad0[4];
    Vec pos;     /* 0x04 */
    u8 pad10[0x18];
    u8 o28[0xC4 - 0x28];
    s16 hC4;     /* 0xC4 */
    u8 padC6[0xD8 - 0xC6];
    s8 bD8;      /* 0xD8 */
    u8 padD9[0x102 - 0xD9];
    s8 x;        /* 0x102 */
    s8 y;        /* 0x103 */
};

#if TARGET_PC
struct BUnit {
    u8 pad0[0x48];
    FE10_P32(const char) o48;
    u8 pad4C[0x102 - 0x4C];
    s8 x;        /* 0x102 */
    s8 y;        /* 0x103 */
    u8 pad104[0x3F0 - 0x104];
    FE10_P32(Actor) actor; /* 0x3F0 */
};
#else
struct BUnit {
    u8 pad0[0x48];
    const char* o48;
    u8 pad4C[0x102 - 0x4C];
    s8 x;        /* 0x102 */
    s8 y;        /* 0x103 */
    u8 pad104[0x3F0 - 0x104];
    Actor* actor; /* 0x3F0 */
};
#endif

#if TARGET_PC
struct Sel {
    FE10_P32(BUnit) u;
    u8 pad4[2];
    s16 x6;
    u8 pad8[0x10];
    s16 h18;
};
#else
struct Sel {
    BUnit* u;
    u8 pad4[2];
    s16 x6;
    u8 pad8[0x10];
    s16 h18;
};
#endif

static inline Actor* SelActor(Sel* s) {
    if (s->u) {
        return s->u->actor;
    }
    return 0;
}

struct Bat {
    u8 b0;
    u8 b1;    /* 0x01 */
    s16 h2;   /* 0x02 */
    u8 pad4[5];
    u8 b9;    /* 0x09 */
};

#if TARGET_PC
struct BatEntry {
    u8 pad[0x10];
    FE10_P32(void) o10;
    FE10_P32(const char) o14;
};
#else
struct BatEntry {
    u8 pad[0x10];
    void* o10;
    const char* o14;
};
#endif

struct CamB {
    u8 pad0[8];
    f32 f8;  /* 0x08 */
    u8 padC[0x1C - 0xC];
    int o1C; /* 0x1C */
    u8 pad20[0x68 - 0x20];
    f32 f68; /* 0x68 */
};
#if TARGET_PC
class Cam : public CamB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08(Vec a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, &a0); }   /* MWCC passes the struct by address (cameraSetOffset(Cam*, Vec*)) */
};
#else
class Cam : public CamB {
public:
    virtual void v08(Vec);
};
#endif

struct CamProc {
    u8 proc[0x30];
    f32 f30;
    u8 pad34[0x60 - 0x34];
    int o60;
};

#if TARGET_PC
struct SaveProc {
    u8 proc[0x30];
    int n;
    FE10_P32(Actor) a[3];
};
#else
struct SaveProc {
    u8 proc[0x30];
    int n;
    Actor* a[3];
};
#endif

struct Color {
    u8 r, g, b, a;
};

struct RingProc {
    u8 proc[0x30];
    int cx;
    int cy;
    int r;
    int t;
    int d;
    Color col;
};

struct Glob {
    u8 pad0[0x3F0];
    u32 u3F0;
    u8 pad3F4[0x48B - 0x3F4];
    u8 b48B;
    u8 pad48C[0x890 - 0x48C];
    u32 u890;
    u8 pad894[0x15EC - 0x894];
    u32 fl;
    u32 u15F0;
    u32 u15F4;
};

extern "C" {
void mapTileQuadDrawSetup();
void gfxSetBlendModeCached(int, int, int, int);
f32 lerpPingPongFloat(int, int, f32, f32);
int fn_8028DB44(int);
int mapCellIsOutside(Map*, int, int);
u8** mapCellTerrainRecord(Map*, int, int);
void mapTileQuadDrawUniform(int, int, Color);
void gSceneDrawPassSet(int);
void gCameraRenderCommandAppend(int, void*, void*);
void nodeUnblock(void*);
void* procFindByScript(u8*);
#if TARGET_PC
FE10_PROTO void unitTurnTowardUnit(p32arg, p32arg, int, int, void*);
#else
void unitTurnTowardUnit(u32, u32, int, int, void*);
#endif
void* effectSpawnByName(const char*, void*);
#if TARGET_PC
FE10_PROTO void effectAimAtPair(void*, p32arg, p32arg);
#else
void effectAimAtPair(void*, u32, u32);
#endif
const char* messageTextResolve(const char*);
int sceneryMapProcGet();
void effectNameBannerSpawn(const char*, int, int);
void triangleAttackTalkOpen(void*);
f32 mapSurfaceHeightAt(Map*, f32, f32);
Vec unitModelCentrePosition(Actor*);
#if TARGET_PC
FE10_PROTO void gCameraProjectPoint(p32arg, Vec*, Vec*);
#else
void gCameraProjectPoint(int, Vec*, Vec*);
#endif
int gActorHasEventId(void*, int);
void* effectTaskFindById(int);
int effectNodeChainMatchesId(void*, int);
void unitModelSetWeaponAnimSlot(Actor*, int);
void unitModelSetLightGroup(Actor*, int);
void* fighterWeaponSlot(Sel*);
int unitWeaponAnimKindId(void*, int);
Sel* battleActingFighterSlot(Bat*);
int battleFlagBit8Test(Bat*);
Sel* battleFighterSlotAddress(Bat*, int);
Sel* battleOtherFighterSlot(Bat*);
int battleEventListFirstSkill(Bat*);
BatEntry* battleEventSkillRecordForCode(Bat*, int);
int battleEventListHasSkillCode(Bat*);
int battleEventListContainsCode(Bat*, int);
int battleEventHasCode6dWithoutExtra(Bat*);
u8** unitAnimRecordForUnit(Actor*);
int battleRoundCountGet(Bat*);
void mapCursorSetTilePos(void*, f32, f32);
void onBtVaryFilesPreload();
void effectIconFilesPreload();
void unitAnimFilesPreloadByName(Actor*, const char*);
void battleEventRecordCopyFull(void*, void*);
void scriptSeqReplay(Bat*);
void effectRecordPreload(const char*);
int battleEventNextSection(Bat*);
void* itemEffectRecordAt(void*, int);
Cam* cameraGetActive();
void cameraSetZoomTier(Cam*, int);
void cameraUnlock();
void cameraLock();
Bat* battleEventRecordTableGet();
void procCreate(u8*, void*);
void nodeTableDestroyByScript(u8*);
void* gLightAt(int);
void gLightArrayCopy(void*, void*);
void gLightSetArray(void*);
void* procBMapVisualizeFind();
void lightChangeStart(int, int, int, int, int, void*);
void fogChangeStart(int, int, int, void*);

#pragma push
#pragma inline_max_size(1000)

/* Local inline copy of fn_800D5B4C_i (matched elsewhere): the original inlines it here. */
static inline Vec fn_800D5B4C_i(Sel* s){
    Vec v = {0.0f, 0.0f, 0.0f};
    BUnit* u = s->u;
    Actor* a = u ? u->actor : 0;
    if (a) {
        f32 az;
        f32 ay;
        f32 ax;
        ax = a->pos.x;
        ay = a->pos.y;
        az = a->pos.z;
        v.x = ax;
        v.y = ay;
        v.z = az;
    } else if (u) {
        v.x = 0.5f + u->x;
        v.y = 0.5f + u->y;
        v.z = mapSurfaceHeightAt(&lbl_803EC898, v.x, v.y);
    }
    return v;
}



#pragma pop

f32 effectActorUnitFacingAngle(Sel* s);

int effectActorUnitAtAnimEvent0(Sel* s);

int effectActorUnitHasNode1(Sel* s);

int effectActorUnitHasNode2(Sel* s);

int effectActorUnitHasNodeKey(Sel* s, int k);

void* effectTaskFindIdOneThunk();

void effectActorRestoreUnitWeaponAnim(Sel* s);

void effectActorSaveAndSetUnitWeaponAnim(Sel* s, int k);


static inline Sel* BatTarget(Bat* b) {
    Sel* s;
    if (battleFlagBit8Test(b)) {
        s = battleFighterSlotAddress(b, 1);
    } else {
        s = battleOtherFighterSlot(b);
        if (s == 0 || SelActor(s) == 0) {
            s = battleActingFighterSlot(b);
        }
    }
    return s;
}
const char* battleEventEffectRecordFor(Bat* b);


BatEntry* fn_800D64B0Inner(Bat* b, int k);
void* battleEventSkillEffectName(Bat* b, int k);

void battleEventAveragePoint(Bat* b);

void battleEventFilesPreload(Bat* b);

void battleEventPreloadAllEffects(Bat* b);

void battleEventPreloadWeaponEffects(Bat* b);

Sel* battleEventCurrentFighterThunk(Bat* b);

Sel* battleTargetedFighter(Bat* b);

Bat* battleEventListGet();


static inline void CamV(Cam* c, Vec a) { c->v08(a); }

void procOnBtCameraEnd(CamProc* p);
void procOnBtCameraInit(CamProc* p);

void procOnBtCameraSpawn(void* parent);

void procOnBtCameraKill();

void procOnBtLightInit(SaveProc* p);

void procOnBtLightEnd(SaveProc* p);

void procOnBtLightSpawn(void* parent);

void procOnBtLightKill();

void onBtLightFadeMapTo(int a, int b, int c);


#pragma use_lmw_stmw off
void onBtTileOverlayDraw(RingProc* p);
#pragma use_lmw_stmw on

void procOnBtTileOverlayInit(RingProc* p);

void procOnBtTileOverlayUpdate(RingProc* p);


static inline void ChatMsg(Glob* g, const char* s) {
    if (g) {
        int t = sceneryMapProcGet();
        if (g->b48B) {
            effectNameBannerSpawn(s, 9, t);
        } else {
            effectNameBannerSpawn(s, 10, t);
        }
    }
}

int triangleAttackEffectStart(void* p);
}

extern "C" {
/* Local inline copy of effectActorUnitCentrePos (equiv/fn_800D5C44.cpp): the original inlines it here. */
static inline Vec fn_800D5C44_i(Sel* s) {
    Vec v = {0.0f, 0.0f, 0.0f};
    Actor* a = SelActor(s);
    if (a) {
        v = unitModelCentrePosition(a);
    } else {
        v = fn_800D5B4C_i(s);
    }
    return v;
}

Vec unitScreenCentre(Sel* s) {
    Vec r = fn_800D5C44_i(s);
    gCameraProjectPoint(0, &r, &r);
    return r;
}
}
