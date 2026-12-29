#include "game/names.h"
/* triangleAttackEffectStart: exact (round m10). Triangle-attack check: three effect spawns in a loop, then the chat message.
 * Lever: `void* p2 = p;` right before the loop. The copy is coalesced away, but it sits in the loop preheader
 * when the block is scheduled and so decides the li / addi@l tie (li r29,0 before addi r31,r31,lbl@l).
 * Helpers from fn_800D5B4C.cpp (exported bodies removed). */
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

struct BUnit {
    u8 pad0[0x48];
    const char* o48;
    u8 pad4C[0x102 - 0x4C];
    s8 x;        /* 0x102 */
    s8 y;        /* 0x103 */
    u8 pad104[0x3F0 - 0x104];
    Actor* actor; /* 0x3F0 */
};

struct Sel {
    BUnit* u;
    u8 pad4[2];
    s16 x6;
    u8 pad8[0x10];
    s16 h18;
};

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

struct BatEntry {
    u8 pad[0x10];
    void* o10;
    const char* o14;
};

struct CamB {
    u8 pad0[8];
    f32 f8;  /* 0x08 */
    u8 padC[0x1C - 0xC];
    int o1C; /* 0x1C */
    u8 pad20[0x68 - 0x20];
    f32 f68; /* 0x68 */
};
class Cam : public CamB {
public:
    virtual void v08(Vec);
};

struct CamProc {
    u8 proc[0x30];
    f32 f30;
    u8 pad34[0x60 - 0x34];
    int o60;
};

struct SaveProc {
    u8 proc[0x30];
    int n;
    Actor* a[3];
};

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
void unitTurnTowardUnit(u32, u32, int, int, void*);
void* effectSpawnByName(const char*, void*);
void effectAimAtPair(void*, u32, u32);
const char* messageTextResolve(const char*);
int sceneryMapProcGet();
void effectNameBannerSpawn(const char*, int, int);
void triangleAttackTalkOpen(void*);
f32 mapSurfaceHeightAt(Map*, f32, f32);
Vec unitModelCentrePosition(Actor*);
void gCameraProjectPoint(int, Vec*, Vec*);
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

Vec effectActorUnitPosition(Sel* s);


Vec effectActorUnitCentrePos(Sel* s);

Vec unitScreenCentre(Sel* s);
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


int triangleAttackEffectStart(void* p) {
    Glob* g = (Glob*)lbl_803C8E80;
    u32 u[4];
    int i;
    u32 b;
    if (!(g->fl & 0x1000)) {
        return 0;
    }
    u[0] = g->u3F0;
    u[1] = g->u15F0;
    u[2] = g->u15F4;
    u[3] = b = g->u890;
    if (u[0] == 0) {
        return 0;
    }
    if (u[1] == 0) {
        return 0;
    }
    if (u[2] == 0) {
        return 0;
    }
    if (b == 0) {
        return 0;
    }
    void* p2 = p;
    for (i = 0; i < 3; i++) {
        void* q;
        unitTurnTowardUnit(u[i], b, 0x18, 0, p2);
        q = effectSpawnByName(lbl_8036651C + 0x3A, p2);
        if (q) {
            effectAimAtPair(q, u[i], b);
        }
    }
    ChatMsg((Glob*)lbl_803C8E80, messageTextResolve(lbl_8036651C + 0x47));
    triangleAttackTalkOpen(p);
    return 1;
}
}
