#include "game/names.h"
#if TARGET_PC
#include "fe10/effect_replay.h"
#endif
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
    FE10_BP32(void) o10;   /* skill record (battleEventSkillRecordForCode): big-endian file data */
    FE10_BP32(const char) o14;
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
FE10_PROTO void unitTurnTowardUnit(p32arg, p32arg, int, int, p32arg);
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
Vec effectActorUnitPosition(Sel* s) {
    Vec v = {0.0f, 0.0f, 0.0f};
    BUnit* u = s->u;
    Actor* a = u ? u->actor : 0;
    if (a) {
        f32 ax;
        f32 ay;
        f32 az;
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

Vec effectActorUnitCentrePos(Sel* s);

Vec unitScreenCentre(Sel* s);
#pragma pop

f32 effectActorUnitFacingAngle(Sel* s) {
    Actor* a = SelActor(s);
    if (a) {
        return 0.015625f * a->hC4;
    }
    return 0.0f;
}

int effectActorUnitAtAnimEvent0(Sel* s) {
    if (gActorHasEventId(SelActor(s)->o28, 0)) {
        return 1;
    }
    {
        void* t = effectTaskFindById(1);
        if (t && effectNodeChainMatchesId(t, 0)) {
            return 1;
        }
    }
    return 0;
}

int effectActorUnitHasNode1(Sel* s) {
    if (gActorHasEventId(SelActor(s)->o28, 1)) {
        return 1;
    }
    {
        void* t = effectTaskFindById(1);
        if (t && effectNodeChainMatchesId(t, 1)) {
            return 1;
        }
    }
    return 0;
}

int effectActorUnitHasNode2(Sel* s) {
    if (gActorHasEventId(SelActor(s)->o28, 2)) {
        return 1;
    }
    return 0;
}

int effectActorUnitHasNodeKey(Sel* s, int k) {
    if (gActorHasEventId(SelActor(s)->o28, k)) {
        return 1;
    }
    return 0;
}

void* effectTaskFindIdOneThunk() { return effectTaskFindById(1); }

#if TARGET_PC
void fe10_bm_weapon_hold(const void* m, int on);   /* battlemodels.cpp */
#endif
void effectActorRestoreUnitWeaponAnim(Sel* s) {
    Actor* a = SelActor(s);
    if (a) {
        unitModelSetWeaponAnimSlot(a, s->h18);
    }
}

void effectActorSaveAndSetUnitWeaponAnim(Sel* s, int k) {
    Actor* a = SelActor(s);
    if (a) {
        s->h18 = a->bD8;
        unitModelSetWeaponAnimSlot(a, unitWeaponAnimKindId(fighterWeaponSlot(s), k));
#if TARGET_PC   /* mod: remember the weapon the fight is fought with */
        fe10_bm_weapon_hold(a, 1);
#endif
    } else {
        s->h18 = -1;
    }
}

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

const char* battleEventEffectRecordFor(Bat* b) {
    Sel* atk = battleActingFighterSlot(b);
    Sel* tgt = BatTarget(b);
    Actor* a;
    if (tgt) {
        a = SelActor(tgt);
    } else {
        a = 0;
    }
    if (battleEventListFirstSkill(b)) {
        BatEntry* e = battleEventSkillRecordForCode(b, battleEventListFirstSkill(b));
        if (e) {
            const char* s = e->o14;
            if (s) {
                return s;
            }
        }
    }
    if (battleEventListHasSkillCode(b)) {
        BatEntry* e = battleEventSkillRecordForCode(b, battleEventListHasSkillCode(b));
        if (e) {
            const char* s = e->o14;
            if (s) {
                return s;
            }
        }
    }
    if (battleEventListContainsCode(b, 0x7E)) {
        return lbl_8036651C;
    }
    switch (b->h2) {
    case 0x6E:
    case 0x6F:
        if (battleEventHasCode6dWithoutExtra(b)) {
            return lbl_8036651C + 0xD;
        }
        break;
    case 0x70:
#if TARGET_PC   /* +0x10 is a big-endian pointer (rE battleSeqHitMotionsChoose CD.v10) */
        if (a && (((u8*)fe10_p32(fe10_ld32((u8*)unitAnimRecordForUnit(a) + 0x10)))[0x10] & 2)) {
#else
        if (a && (((u8*)unitAnimRecordForUnit(a)[4])[0x10] & 2)) {
#endif
            return lbl_8036651C + 0xD;
        }
        break;
    }
    {
        Sel* q = (Sel*)fighterWeaponSlot(atk);
        switch (b->b1) {
        case 1:
        case 3:
        case 4:
        case 5:
        case 7:
            if (q) {
                BUnit* u = q->u;
                const char* s = u ? u->o48 : 0;
                if (s) {
                    return u ? u->o48 : 0;
                }
            }
            switch (b->h2) {
            case 0x6F:
                return lbl_8036651C + 0x17;
            case 0x6E:
                if (battleRoundCountGet(b) > 1) {
                    return lbl_8036651C + 0x21;
                }
                return lbl_8036651C + 0x2B;
            }
            break;
        case 0:
        case 2:
        case 6:
            break;
        }
    }
    return 0;
}

BatEntry* fn_800D64B0Inner(Bat* b, int k);

void* battleEventSkillEffectName(Bat* b, int k) {
    BatEntry* e = battleEventSkillRecordForCode(b, k);
    if (e) {
        return e->o10;
    }
    return 0;
}

void battleEventAveragePoint(Bat* b) {
    int n = 0;
    int i = 0;
    f32 x = 0.0f;
    f32 y = x;
    for (; i < 3; i++) {
        Actor* a = SelActor(battleFighterSlotAddress(b, i));
        if (a) {
            n++;
            x += a->x;
            y += a->y;
        }
    }
    if (n > 0) {
        x /= n;
        y /= n;
        mapCursorSetTilePos(lbl_803CAB38, x, y);
    }
}

void battleEventFilesPreload(Bat* b) {
    Actor* a0;
    Actor* a1;
    Actor* a2;
    onBtVaryFilesPreload();
    effectIconFilesPreload();
    a0 = SelActor(battleFighterSlotAddress(b, 0));
    a1 = SelActor(battleFighterSlotAddress(b, 1));
    a2 = SelActor(battleFighterSlotAddress(b, 2));
    if (a0) {
        unitAnimFilesPreloadByName(a0, lbl_8036651C + 0x35);
    }
    if (a1) {
        unitAnimFilesPreloadByName(a1, lbl_8036651C + 0x35);
    }
    if (a2) {
        unitAnimFilesPreloadByName(a2, lbl_8036651C + 0x35);
    }
}

void battleEventPreloadAllEffects(Bat* b) {
    u8 save[0xC0];
    battleEventRecordCopyFull(save, b);
    do {
        scriptSeqReplay(b);
        {
            const char* s = battleEventEffectRecordFor(b);
            if (s) {
                effectRecordPreload(s);
            }
        }
    } while (b->b9 && battleEventNextSection(b));
    battleEventRecordCopyFull(b, save);
}

void battleEventPreloadWeaponEffects(Bat* b) {
    Sel* s = battleActingFighterSlot(b);
    if (s) {
        switch (b->b1) {
        case 2: {
            void* p = itemEffectRecordAt(fighterWeaponSlot(s), 0);
            if (p) {
                effectRecordPreload((const char*)p);
            }
        }
        case 3:
        case 4:
        case 6: {
            void* p = itemEffectRecordAt(fighterWeaponSlot(s), 1);
            if (p) {
                effectRecordPreload((const char*)p);
            }
            break;
        }
        case 5:
            break;
        }
    }
}

Sel* battleEventCurrentFighterThunk(Bat* b) { return battleActingFighterSlot(b); }

Sel* battleTargetedFighter(Bat* b) { return BatTarget(b); }

Bat* battleEventListGet() { return battleEventRecordTableGet(); }

static inline void CamV(Cam* c, Vec a) { c->v08(a); }

void procOnBtCameraEnd(CamProc* p);

void procOnBtCameraInit(CamProc* p) {
    Bat* b = battleEventRecordTableGet();
    Cam* c = cameraGetActive();
    int lv;
    p->f30 = c->f8;
    p->o60 = c->o1C;
    if (c->f8 < 30.0f) {
        c->f8 = 40.0f;
    }
    lv = -1;
    if (*(u32*)(lbl_803C8E80 + 0x15EC) & 0x20000) {
        lv = 2;
    } else {
        if (battleRoundCountGet(b) >= 5) {
            lv = 1;
        }
        if (battleRoundCountGet(b) >= 10) {
            lv = 2;
        }
    }
    if (lv >= 0) {
        if (c->o1C < lv) {
            cameraSetZoomTier(c, lv);
        }
        battleEventAveragePoint(b);
    }
    c->f68 = 3.0f;
    cameraLock();
    lbl_804CB742 = -8;
}

void procOnBtCameraSpawn(void* parent) {
    if (!(lbl_804CB838 & 2)) {
        procCreate(lbl_80383FB8, parent);
    }
}

void procOnBtCameraKill() { nodeTableDestroyByScript(lbl_80383FB8); }

void procOnBtLightInit(SaveProc* p) {
    void* a = gLightAt(1);
    void* c = gLightAt(2);
    Bat* b;
    int i;
#if TARGET_PC
    fe10_map_lighting(p, 1);
#endif
    gLightArrayCopy(a, c);
    gLightSetArray(c);
    b = battleEventRecordTableGet();
    p->n = 0;
    for (i = 0; i < 3; i++) {
        Actor* x = SelActor(battleFighterSlotAddress(b, i));
        if (x) {
            unitModelSetLightGroup(x, 2);
            p->a[p->n++] = x;
        }
    }
}

void procOnBtLightEnd(SaveProc* p) {
    int i;
    Actor** q;
    for (i = 0; i < p->n; i++) {
        unitModelSetLightGroup(p->a[i], 1);
    }
    gLightSetArray(0);
#if TARGET_PC
    fe10_map_lighting(p, 0);
#endif
    {
        void* t = procBMapVisualizeFind();
        lightChangeStart(0, 0x64, 0x64, 0, 0, t);
        lightChangeStart(1, 0x64, 0x64, 0, 0, t);
        lightChangeStart(2, 0x64, 0x64, 0, 0, t);
        fogChangeStart(0x64, 0x64, 0, t);
    }
}

void procOnBtLightSpawn(void* parent) { procCreate(lbl_80383FD8, parent); }

void procOnBtLightKill() { nodeTableDestroyByScript(lbl_80383FD8); }

void onBtLightFadeMapTo(int a, int b, int c) {
    if (procFindByScript(lbl_80383FD8)) {
        void* t = procBMapVisualizeFind();
        lightChangeStart(0, a, a, b, c, t);
        lightChangeStart(1, a, a, b, c, t);
        lightChangeStart(2, a, 0x64, b, c, t);
        fogChangeStart(a, b, c, t);
    }
}

#pragma use_lmw_stmw off
void onBtTileOverlayDraw(RingProc* p);
#pragma use_lmw_stmw on

void procOnBtTileOverlayInit(RingProc* p) { p->t = 0; }

void procOnBtTileOverlayUpdate(RingProc* p) {
    p->t++;
    gCameraRenderCommandAppend(3, onBtTileOverlayDraw, p);
    if (p->t >= p->d) {
        nodeUnblock(p);
    }
}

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
