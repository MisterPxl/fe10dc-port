#include "game/names.h"
#ifndef RE_800E5DE4_EVPROC_H
#define RE_800E5DE4_EVPROC_H

#include "game/rE_800E5DE4/types.h"

extern char* strcpy(char*, const char*);

extern void* battleEventListGet(void);

extern int battleEffectAttackerSideSelect(void*);

extern int animModeIndexByName(char*);

extern void battleEventSequenceBuild(void*);

extern int battleEventNextSection(void*);

extern void scriptSeqReplay(void*);

extern Handle* battleEventCurrentFighterThunk(void*);

extern Handle* battleTargetedFighter(void*);

extern int unitIsNotHiddenInFog(void*);

extern void procScriptGotoState(void*, int);

extern u8 lbl_803C8E80[];

extern u8 lbl_8036707C[];

extern void* cameraGetActive(void);

extern void cursorMoveToUnit(void*, int);

extern void unitAnimFilesPreload(void*, int);

extern f32 lbl_804CD928;

extern f32 lbl_804CD92C;

#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(void*, int, int, int, void *);

extern FE10_PROTO void unitAnimWaitSpawn(void*, void *, void *, void *);
#else
extern void unitAnimRecordStart(void*, int, int, int, int);

extern void unitAnimWaitSpawn(void*, int, int, int);
#endif

extern void unitCueReplace(void*, void*);

extern void unitModelSetFlag8(void*, int);

extern void nodeUnblock(void*);

extern int unitModelNodeMatches(void*, int);

extern int unitAnimIsIdleOrBlocked(void*);

extern EvCmd* effectNodeCreateByName(char*, void*);

extern void effectSetPosition(EvCmd*, f32, f32, f32);

static inline char* SubStr40(EvSub* s) {
    EvSubObj* o = s->obj;
    return o ? o->str40 : NULL;
}

static inline char* SubStr44(EvSub* s) {
    EvSubObj* o = s->obj;
    return o ? o->str44 : NULL;
}

static inline char* SubStr48(EvSub* s) {
    EvSubObj* o = s->obj;
    return o ? o->str48 : NULL;
}

extern void effectsClearUnkept(void*);

extern int fighterHpDepletedCheck(Handle*);

extern void unitAnimRecordStartOrReset(void*, int);

extern int unitFigureIsShown(void*);

extern int unitCanJoinParty(void*);

extern void muRunAwaySpawn(void*, void*);

extern void procMuDeadSpawn(void*, void*);

extern EvSub* battleUnitSecondSlotPtr(UnitObj*);

extern void effectRecordPreload(char*);

extern Handle* battleFighterSlotAddress(void*, int);

#if TARGET_PC
extern FE10_PROTO void unitTurnTowardUnit(void*, void*, int, int, void *);

extern FE10_PROTO void unitTurnTowardTile(void*, int, int, int, int, void *);
#else
extern void unitTurnTowardUnit(void*, void*, int, int, void*);

extern void unitTurnTowardTile(void*, int, int, int, int, void*);
#endif

extern void namePlatesSpawn(Handle*, Handle*, void*, int);

extern int gAnimChainFirstEventTime(void*, int);

extern int battleRoundCountGet(void*);

extern void effectActorCursorToUnit(Handle*);

extern int effectNodeChainMatchesId(EvCmd*, int);

extern void onBtVaryNodeSpawn(Handle*, int, void*);

extern Vec unitModelCentrePosition(void*);

extern void numberPopupSpawnActive(Vec, int, void*);

extern void unitFlashReplaceSpawn(void*, int, int, void*);

extern void effectEventTimeUpdate(EvCmd*);

extern void effectCameraFramingUpdate(EvCmd*);

extern Vec effectActorUnitCentrePos(Handle*);

extern Vec effectActorUnitPosition(Handle*);

extern void missIconSpawnActive(Vec, void*);

extern void soundSfxStartAt(char*, Vec*, f32);

extern f32 lbl_804CD930;

static inline void PlayAt(Handle* h) {
    Vec v;
    Vec w;
    v = effectActorUnitPosition(h);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    soundSfxStartAt((char*)lbl_8036707C + 3, &w, lbl_804CD930);
}

extern void unitLightStatusSet(void*, void*, int);

extern void mapUnitsAndFogRefresh(void*);

extern void procMapSightChangedSpawn(void*);

extern u8 lbl_803EC898[];

extern void unitAnimFilesPreloadByName(void*, char*);

extern void unitAnimRecordStartByName(void*, char*, int, int, int);

extern EvCmd* effectSpawnByName(char*, EvProc*);

extern void effectSetSlotAlt(EvCmd*, int, void*);

extern void effectAimBetweenUnitRecords(EvCmd*, UnitObj*, UnitObj*);

static inline UnitObj* HandleObj(Handle* h) {
    return h ? h->obj : NULL;
}

static inline void EvCmd_Setup(EvCmd* a, UnitObj* u1, UnitObj* u2) {
    effectSetSlotAlt(a, 0, u1);
    effectSetSlotAlt(a, 1, u2);
    effectAimBetweenUnitRecords(a, u1, u2);
    a->ctl->flags |= 0x400;
}

static inline EvCmd* EvProc_CreateAnim(EvProc* p) {
    EvCmd* a = effectSpawnByName(p->sub ? SubStr44(p->sub) : p->name, p);
    if (a) {
        UnitObj* u1 = HandleObj(p->h1);
        UnitObj* u2 = HandleObj(p->h2);
        EvCmd_Setup(a, u1, u2);
        return a;
    }
    return NULL;
}

/* Event-process factories: allocate a process of the given class (vtable/
 * type descriptor lbl_803843xx) under a parent and initialise it with a
 * finish callback. */
extern EvProc* spriteCreateActive(void* type, void* parent);

extern u8 lbl_80384300[];

extern u8 lbl_80384330[];

extern u8 lbl_80384398[];

extern u8 lbl_803843F8[];

extern u8 lbl_80384428[];

extern u8 lbl_80384488[];

extern u8 lbl_803845B0[];

extern u8 lbl_80384530[];

extern int gActorFindBoneByName(void*, char*);

extern Vec gActorBoneWorldPosition(void*, int);

#if TARGET_PC
extern void effectSetPositionFromVec(EvCmd*, const Vec*);
#else
extern void effectSetPositionFromVec(EvCmd*, Vec);
#endif

typedef struct UnitList {
    s32 count;
    u8 pad4[0x1204];
} UnitList;

extern UnitList lbl_803E7320;

extern void* recordListAt(UnitList*, int);

extern u8* armyUnitRecordFromIndex(void*);

extern f32 lbl_804CD934;

extern f32 unitHeadingToPoint(void*, f32, f32);

#if TARGET_PC
extern FE10_PROTO void unitTurnAnimStart(void*, int, void *, f32, void *);
#else
extern void unitTurnAnimStart(void*, int, int, f32, int);
#endif

extern void effectAimAtUnit(EvCmd*, void*);

extern u8 lbl_803846C0[];

extern void effectSetSlot(EvCmd*, int, int);

extern u8 lbl_80384740[];

extern u8 lbl_80384778[];

extern void onBtLightFadeMapTo(int, int, int);

extern u8 lbl_803847D0[];

extern u8 lbl_80384854[];

#if TARGET_PC
extern FE10_PROTO void mapUnitWarpStart(void*, u16, void *, void *, void*);
#else
extern void mapUnitWarpStart(void*, u16, int, int, void*);
#endif

extern u8 lbl_80384898[];

extern void* sceneryRootGet(void);

extern void* sceneryFindEntryByFlags(void*, int, int, int, int);

extern void procBuildFlashSpawn(void*, void*, GXColor*, int);

extern const GXColor lbl_804CD940;

extern void effectSetPositionOnGround(EvCmd*, int, int);

extern u8 lbl_80384900[];

extern void effectAimAtUnitRecord(EvCmd*, UnitObj*);

extern void effectSetAngleYOrRandom(EvCmd*, f32);

extern void attackEffectUpdate(EvCmd*);

extern u8 lbl_80384980[];

static inline BOOL StateValid(Handle* h, EvProc* p) {
    if (h->unkE < 0) {
        switch (p->u78.b) {
        case 0:
        case 1:
        case 2:
            return 1;
        }
    }
    return 0;
}

static inline void EvProc_ShowState(EvProc* p) {
    Handle* h = p->h2;
    if (StateValid(h, p)) {
        void* a = HandleActor(h);
        if (a) {
            unitAnimFilesPreloadByName(a, (char*)lbl_8036707C + 0x11);
        }
    }
    effectActorCursorToUnit(p->h2);
}

typedef struct ShooterCfg {
    u8 pad0[0x11];
    s8 x;    /* 0x11 */
    s8 y;    /* 0x12 */
    s8 tx;   /* 0x13 */
    s8 ty;   /* 0x14 */
    u8 pad15[0x130 - 0x15];
} ShooterCfg;

extern ShooterCfg lbl_803CA870;

extern u8* sceneryFindAtFlagged(void*, int, int, int, int);

extern char* battleEventEffectRecordFor(void*);

extern f32 angleBetween(f32, f32, f32, f32);

extern void procBuildRotateSpawn(void*, void*, int, f32);

extern void sceneryEntryAnimClampZero(void*);

#if TARGET_PC
extern FE10_PROTO void sceneryEntryApplyAction(void*, void *, int);
#else
extern void sceneryEntryApplyAction(void*, int, int);
#endif

extern void mapCursorSetTilePos(void*, f32, f32);

extern u8 lbl_803CAB38[];

extern int gActorHasEventId(u32*, int);

extern void gActorTrailSetColour(void*, GXColor*);

extern void cameraSetZoomTier(void*, int);

extern void procFocusSpawn(int, int, int, int, EvCmd*);

static inline void SpawnDamageFx(char* name, void* parent, int x, int y, int dmg) {
#if TARGET_PC && defined(__cplusplus)
    EvCmd* c = effectSpawnByName(name, (EvProc*)parent);
#else
    EvCmd* c = effectSpawnByName(name, parent);
#endif
    if (c) {
        effectSetPositionOnGround(c, x, y);
        effectSetAngleYOrRandom(c, dmg);
        c->ctl->onEvent = effectCameraFramingUpdate;
        procFocusSpawn(x, y, 0, 0, c);
    }
}

extern u8 lbl_80384A04[];

extern u8 lbl_80384AB8[];

/* Battle-sequence process (different class from EvProc). */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct BtlProc {
    u8 pad0[0x30];
    FE10_P32(u8) unk30;   FE10_P32(Handle) h1;  FE10_P32(Handle) h2;  /* 0x38 */
    u8 pad3C[4];
    u8 unk40;    /* 0x40 */
    u8 unk41;    /* 0x41 */
    u8 unk42;    /* 0x42 */
    u8 pad43;
    u8 unk44;    /* 0x44 */
    u8 unk45;    /* 0x45 */
    u8 unk46;    /* 0x46 */
    u8 pad47;
    s8 unk48;    /* 0x48 */
} BtlProc;
#else
typedef struct BtlProc {
    u8 pad0[0x30];
    u8* unk30;   /* 0x30 */
    Handle* h1;  /* 0x34 */
    Handle* h2;  /* 0x38 */
    u8 pad3C[4];
    u8 unk40;    /* 0x40 */
    u8 unk41;    /* 0x41 */
    u8 unk42;    /* 0x42 */
    u8 pad43;
    u8 unk44;    /* 0x44 */
    u8 unk45;    /* 0x45 */
    u8 unk46;    /* 0x46 */
    u8 pad47;
    s8 unk48;    /* 0x48 */
} BtlProc;
#endif

extern void namePlatesFadeOut(void);

extern void battleEventCursorReset(void*);

extern void battleEventPreloadAllEffects(void*);

#if TARGET_PC
extern FE10_PROTO int battleActingFighterModel(void*);
#else
extern void* battleActingFighterModel(void*);
#endif

extern u8 lbl_803672A0[];

extern int battleEventHasCode6dWithoutExtra(void*);

extern void battleSeqNoDamageEffectSpawn(BtlProc*);

extern void battleSeqStrikeEffectSpawn(BtlProc*);

extern void battleEventPreloadWeaponEffects(void*);

extern void effectActorRestoreUnitWeaponAnim(Handle*);

extern void procOnBtCameraSpawn(BtlProc*);

extern void procOnBtCameraKill(BtlProc*);

extern void unitDeathPoseOrHide(void*);

extern void unitAnimModeApply(void*, int);

extern u8 lbl_80384B90[];

/* Text/label window process. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct MsgProc {
    u8 pad0[0x30];
    FE10_P32(void) font;   /* 0x30 */
    Vec pos;      /* 0x34 */
    u8 pad40[8];
    f32 offY;     /* 0x48 */
    s32 timer;    /* 0x4C */
    s32 alpha;    /* 0x50 */
    s32 width;    /* 0x54 */
    s32 unk58;    /* 0x58 */
    u8 pad5C[4];
    u8 unk60;     /* 0x60 */
} MsgProc;
#else
typedef struct MsgProc {
    u8 pad0[0x30];
    void* font;   /* 0x30 */
    Vec pos;      /* 0x34 */
    u8 pad40[8];
    f32 offY;     /* 0x48 */
    s32 timer;    /* 0x4C */
    s32 alpha;    /* 0x50 */
    s32 width;    /* 0x54 */
    s32 unk58;    /* 0x58 */
    u8 pad5C[4];
    u8 unk60;     /* 0x60 */
} MsgProc;
#endif

typedef struct Vec2 {
    f32 x, y;
} Vec2;

#if TARGET_PC
extern FE10_PROTO void gCameraProjectPoint(void *, Vec*, Vec*);
#else
extern void gCameraProjectPoint(int, Vec*, Vec*);
#endif

extern void gfxStateBegin(void);

extern void transformSetTranslateScale(f32, f32, f32, f32);

#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, void *, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif

extern void gfxSetAlphaScale(u8);

extern void gfxStateEnd(void);

extern void gfxDrawBegin(int);

extern void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);

extern void drawStateQuadFinish(int);

extern void gfxDrawEnd(void);

extern void gfxResetState(void);

extern f32 lbl_804CD9B8;

extern f32 lbl_804CD9BC;

extern f32 lbl_804CD9C0;

extern f32 lbl_804CD9C4;

extern f32 lbl_804CD9C8;

extern void* sheetLoad(void*);

#if TARGET_PC
extern FE10_PROTO void procAutoSpawn(int, MsgProc*);
#else
extern void procAutoSpawn(void (*)(MsgProc*), MsgProc*);
#endif

extern u8 lbl_80367458[];

extern void sheetHandleRelease(void*);

extern f32 easeOutCurve(int, f32, f32, f32, f32);

extern f32 lerpFloat(f32, f32, f32, f32);

extern f32 lbl_804CD9D8;

extern f32 lbl_804CD9DC;

extern f32 lbl_804CD9E0;

extern f32 lbl_804CD9E4;

extern f32 lbl_804CD9E8;

extern void nodeTableFirstResultForScript(void*, int (*)(MsgProc*, s32*), s32*);

extern void* procCreate(void*, void*);

extern u8 lbl_80384E00[];

static inline void MsgProc_SetPos(MsgProc* m, Vec v) {
    m->pos.x = v.x;
    m->pos.y = v.y;
    m->pos.z = v.z;
}

extern f32 lbl_804CD9EC;

extern f32 lbl_804CD9F0;

extern f32 lbl_804CD9F4;

extern u8 lbl_80384E44[];

extern void numberPopupDraw(MsgProc*);

extern f32 lerpPingPongFloat(int, int, f32, f32);

extern u8 lbl_80384E88[];

extern void filePreloadByName(void*, int);

extern void fileTableIsReady(void*);

extern void namePlateDraw(void*);

typedef struct FadeChild {
    u8 pad0[0x40];
    u8 alpha; /* 0x40 */
    u8 unk41; /* 0x41 */
    u8 unk42; /* 0x42 */
    u8 unk43; /* 0x43 */
    u8 unk44; /* 0x44 */
} FadeChild;

/* Fades two child windows in/out. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct FadeProc {
    u8 pad0[0x31];
    u8 timer;              /* 0x31 */
    u8 pad32[0xE];
    FE10_P32(void) font;            FE10_P32(FadeChild) child[2];   FE10_P32(Handle) owner[2];      /* 0x4C */
} FadeProc;
#else
typedef struct FadeProc {
    u8 pad0[0x31];
    u8 timer;              /* 0x31 */
    u8 pad32[0xE];
    void* font;            /* 0x40 */
    FadeChild* child[2];   /* 0x44 */
    Handle* owner[2];      /* 0x4C */
} FadeProc;
#endif

extern void nodeDestroy(void*);


extern void namePlatesInit(FadeProc*, Handle*, Handle*, int);

extern FadeProc* procFindByScript(void*);

extern u8 lbl_80384EE8[];

static inline FadeChild* FadeProc_Find(FadeProc* q, Handle* h) {
    if (q->owner[0] == h && q->child[0]) {
        return q->child[0];
    }
    if (q->owner[1] == h && q->child[1]) {
        return q->child[1];
    }
    return NULL;
}

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct GaugeProc {
    u8 pad0[0x30];
    FE10_P32(Handle) h;  /* 0x30 */
    u8 pad34[0x10];
    f32 value;  /* 0x44 */
} GaugeProc;
#else
typedef struct GaugeProc {
    u8 pad0[0x30];
    Handle* h;  /* 0x30 */
    u8 pad34[0x10];
    f32 value;  /* 0x44 */
} GaugeProc;
#endif

extern void effectActorSetUnitHp(Handle*);

extern u8 lbl_80384F18[];

extern u8 lbl_803674B4[];

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original; lbl_804CB7C0 is big-endian file data */
typedef struct NameEntry {
    FE10_BP32(char) name;
    u8 pad4[8];
} NameEntry;
#else
typedef struct NameEntry {
    char* name;
    u8 pad4[8];
} NameEntry;
#endif

extern u8* lbl_804CB7C0;

extern int bufReadBE16(u8**);

extern int fn_80291188(char*, char*);

extern u8* lbl_804CB7BC;

#if TARGET_PC
FE10_PROTO extern void* residentSymbolFind(void*);
#else
extern void residentSymbolFind(void*);
#endif

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct PidInfo {   /* character data file: big-endian */
    FE10_BP32(char) name; /* 0x00 */
} PidInfo;
#else
typedef struct PidInfo {
    char* name; /* 0x00 */
} PidInfo;
#endif

/* Unit/character data entry: 0x10 -> PID info, 0x0C -> model suffix. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct CharData {
    u8 pad0[0xC];
    FE10_BP32(char) unkC;     FE10_BP32(PidInfo) pid;   /* 0x10: character data file, big-endian */
} CharData;
#else
typedef struct CharData {
    u8 pad0[0xC];
    char* unkC;     /* 0x0C */
    PidInfo* pid;   /* 0x10 */
} CharData;
#endif

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct Entry8 {   /* lbl_804CB7C4 table (file data): big-endian */
    u8 pad0[4];
    FE10_BP32(char) name; /* 0x04 */
} Entry8;
#else
typedef struct Entry8 {
    u8 pad0[4];
    char* name; /* 0x04 */
} Entry8;
#endif

extern int fn_80290DDC(char*, const char*, ...);

extern char lbl_803E8F98[];

extern u8* lbl_804CB7C4;

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct Tbl30 {
    u8 pad0[0x10];
    FE10_P32(u8) rows; /* 0x10: rows of 0x30 bytes */
} Tbl30;
#else
typedef struct Tbl30 {
    u8 pad0[0x10];
    u8* rows; /* 0x10: rows of 0x30 bytes */
} Tbl30;
#endif

typedef struct Flags16 {
    u8 pad0[0xA];
    u16 flags; /* 0x0A */
} Flags16;

extern void animEventSoundPlay(void*, f32, f32, f32);

typedef struct FxSlot {
    u16 id;  /* 0x0 */
    s16 arg; /* 0x2 */
} FxSlot;

typedef struct FxSpec {
    u8 pad0[0x8C];
    FxSlot slot[4]; /* 0x8C */
} FxSpec;

#if TARGET_PC
extern FE10_PROTO unsigned int effectNameById(u16);
#else
extern char* effectNameById(u16);
#endif

struct SndMgr;

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct SndMgrVt {
    u8 pad0[0xA8];
    FE10_P32(void(struct SndMgr*, u16)) playA8; /* 0xA8 */
    FE10_P32(void(struct SndMgr*)) stopAC;      /* 0xAC */
} SndMgrVt;
#else
typedef struct SndMgrVt {
    u8 pad0[0xA8];
    void (*playA8)(struct SndMgr*, u16); /* 0xA8 */
    void (*stopAC)(struct SndMgr*);      /* 0xAC */
} SndMgrVt;
#endif

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct SndMgr {
    FE10_P32(SndMgrVt) vt;
} SndMgr;
#else
typedef struct SndMgr {
    SndMgrVt* vt;
} SndMgr;
#endif

extern SndMgr* lbl_804CB5B8;

extern u16 gActorEventSlotValue(u32*, int);

/* Functions defined in this region. */
void sceneFirstUnitAnimPreload(EvProc* p);
void useSceneEventInit(EvProc* p);
void useSceneEventUpdate(EvProc* p);
void useSceneFirstUnitModelFlagClear(EvProc* p);
void useSceneEventEnd(EvProc* p);
void useSceneEventDeadStart(EvProc* p);
void useSceneEventAnimInit(EvProc* p);
void useSceneFaceUnitsInit(EvProc* p);
void useSceneFaceFirstUnitInit(EvProc* p);
void useSceneNamePlatesShow(EvProc* p);
void useSceneCameraZoomPrimary(EvCmd* c);
void useSceneTargetHitStep(EvCmd* c);
void useSceneCameraZoomSecondary(EvCmd* c);
void useSceneTargetHitStepNoNumber(EvCmd* c);
void useSceneSightRefreshStep(EvCmd* c);
void useSceneCallbackOnceAtMarkerStep(EvCmd* c);
void sceneUnitAnimPreloadByName(EvCmd* c);
void useSceneBothNumbersStep(EvCmd* c);
void useSceneEffectSpawnZoomSecondary(EvProc* p);
void useSceneEffectSpawnZoomPrimary(EvProc* p);
void useSceneHealCallbackStep(EvProc* p);
void useSceneEffectSpawnSight(EvProc* p);
void useSceneEffectSpawnZoomPrimaryAlt(EvProc* p);
void useSceneEffectSpawnZoomSecondaryAlt(EvProc* p);
void useSceneEffectSpawnBetween(EvProc* p);
void useSceneNamePlatesShowIfEither(EvProc* p);
void useSceneBoneOffsetUpdate(EvCmd* c);
void useSceneEventUpdateWithBone(EvProc* p);
void useSceneEffectSpawnBothNumbers(EvProc* p);
void sceneTurnToTargetListCentre(EvProc* p);
void useSceneEffectSpawnFromName(EvProc* p);
void procRunCallbackOnce(EvProc* p);
void sceneUnitEffectCueStep(EvCmd* c);
void rosterGiveSceneObjects(EvProc* p);
void unitAnimsStopForTargets(EvProc* p);
void useSceneCallbackOnceStep(EvProc* p);
void useSceneEffectSpawnLightRestore(EvProc* p);
void useSceneLightRestoreDefault(EvProc* p);
void evilEyeEffectHitStep(EvCmd* c);
void evilEyeEffectSpawnHandler(EvProc* p);
void unitWarpEffectStart(EvProc* p);
void warpEffectProcSpawn(s8 a, s8 b, void* parent);
void warpEffectProcSpawnAlt(s8 a, s8 b, void* parent);
void recoveryEffectSceneryStep(EvCmd* c);
void recoveryEffectSpawnHandler(EvProc* p);
void recoveryEffect(s8 a, s8 b, void* parent);
void attackEffectSpawnHandler(EvProc* p);
void ballistaSceneStart(EvProc* p);
void ballistaHeadingAndTurnUnits(EvProc* p);
void ballistaHideAndRestoreCursor(EvProc* p);
void ballistaScriptUpdate(EvProc* p);
void ballistaArrowTrailColourSet(EvCmd* c);
void ballistaArrowNearEndCheck(EvProc* p);
void ballistaStep2(EvProc* p);
void* ballistaSceneOpen(void* parent);
void stoneTrailColourSet(EvCmd* c);
void stoneStep(EvProc* p);
void stoneSceneUpdate(EvProc* p);
void stoneSceneEntryApply(EvProc* p);
void stoneSceneProcSpawn(void* parent);
void battleSeqNamePlatesShow(BtlProc* b);
void battleSeqNamePlatesFadeOutUnlessMode2(BtlProc* b);
void battleSeqRunStateStep(BtlProc* b);
void battleSeqReplayStep(BtlProc* b);
void battleSeqStateDispatchStep(BtlProc* b);
void battleSeqLevelCheckStep(BtlProc* b);
void battleSeqClearCounter44(BtlProc* b);
void battleSeqSkillEffectEnd(EvCmd* c);
void battleSeqEffectChooseBegin(BtlProc* b);
void battleSeqSwitchStateThunk(BtlProc* b);
void battleSeqUnitFlag8Set(BtlProc* b);
void battleSeqUnitFlag8Clear(BtlProc* b);
void battleSeqAnimRecordForAll(BtlProc* b);
void battleSeqLightRestoreFast(void);
void battleSeqLightRestoreSlow(void);
void battleSeqCameraSpawnUnlessMode2(BtlProc* b);
void battleSeqCameraKillUnlessMode2(BtlProc* b);
void battleSeqSetFlag41(BtlProc* b);
void battleSeqEventEnd(BtlProc* b);
void* procOnBtSeqSpawn(void* parent);
int battlePopupDepthLimit(MsgProc* m, s32* v);
void effectIconDraw(MsgProc* m);
void effectIconInit(MsgProc* m);
void effectIconSheetRelease(MsgProc* m);
void effectIconBounceUpdate(MsgProc* m);
void effectIconFadeUpdate(MsgProc* m);
void noDamageIconSpawn(Vec* pos, void* parent);
#if TARGET_PC
FE10_PROTO void effectIconSpawnActive(fe10_vec3 pos, void* parent);
#else
void effectIconSpawnActive(Vec* pos, void* parent);
#endif
void missIconDraw(MsgProc* m);
void missIconInit(MsgProc* m);
void missIconEnd(MsgProc* m);
void missIconSlideInUpdate(MsgProc* m);
void missIconFadeUpdate(MsgProc* m);
#if TARGET_PC
FE10_PROTO void missIconSpawn(fe10_vec3 pos, void* parent);
#else
void missIconSpawn(Vec* pos, void* parent);
#endif
void missIconSpawnActive(Vec pos, void* parent);
void numberPopupInit(MsgProc* m);
void numberPopupEnd(MsgProc* m);
void numberPopupPulseUpdate(MsgProc* m);
void numberPopupFadeUpdate(MsgProc* m);
#if TARGET_PC
FE10_PROTO void numberPopupSpawn(const Vec* pos, int n, void* parent);
#else
void numberPopupSpawn(Vec pos, int n, void* parent);
#endif
void numberPopupSpawnActive(Vec pos, int n, void* parent);
void effectIconFilesPreload(void);
void effectIconFilesReadyCond(void);
void namePlateDrawThunk(void* p);
void namePlatesEnd(FadeProc* q);
void namePlatesFadeInUpdate(FadeProc* q);
void namePlatesFadeOutUpdate(FadeProc* q);
void namePlatesSpawn(Handle* a, Handle* b, void* parent, int mode);
void namePlatesFadeOut(void);
BOOL namePlatesActive(void);
void namePlatesShakeForUnit(Handle* h);
void namePlatesShakeNumbersForUnit(Handle* h);
void barEaseEnd(GaugeProc* g);
int onBtVaryNodeFreeForTarget(GaugeProc* g, Handle* key);
BOOL onBtVaryNodeExists(void);
void onBtVaryFilesPreload(void);
char* weaponAnimCodeOf(u32 type);
int animModeIndexByName(char* name);
int animModeAlternateOf(int k);
NameEntry* animModeRecordAt(int i);
u8* animRecordAt(int i);
#if TARGET_PC
FE10_PROTO void* residentRecordFindByName(void* p);
#else
void residentRecordFindByName(void* p);
#endif
char* unitModelFilePathBuild(CharData* c, int k);
char* unitModelBodyPathBuild(CharData* c);
char* unitModelSkeletonPathBuild(CharData* c);
char* unitModelTexturePathBuild(CharData* c);
u8 unitAnimSlotByte(Tbl30* t, int i, int j);
int unitAnimInfoHasFlag1(Flags16* f);
void animEventSoundPlayVec(void* a, Vec* v);
EvCmd* animEventCueEffectSpawn(FxSpec* s, void* parent);
BOOL animEventSlotValueCheck(u32* f);

#endif
