#include "game/names.h"
#include "game/rK_800CF8BC/types.h"
#if TARGET_PC   /* a 32-bit pointer slot read through a host pointer type (side lists lbl_804CB814) */
#define FE10_SL(T, ...) ((T*)fe10_p32(*(u32*)&(__VA_ARGS__)))
#else
#define FE10_SL(T, ...) __VA_ARGS__
#endif
#include "game/rH_80112B48/map.h"
#include "game/rH_80112B48/unit.h"

#pragma use_lmw_stmw on

extern Map lbl_803EC898;
extern u32 lbl_804CB700;
extern u8 lbl_80384018[];
extern u8 lbl_80384030[];
extern u8 lbl_803CAB38[];
extern u8 lbl_804CB838;
extern u8 lbl_804CB73C;
extern u8 lbl_804CB73D;
extern u8 lbl_804CB73E;
extern u8 lbl_804CB73F;
extern u8 lbl_804CB740;
extern u8* lbl_804CB814;
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4EC;
#else
extern u32 lbl_804CA4EC;
#endif

/* Script-side map option block: created on demand by every setter. */
struct OptProc {
    u8 proc[0x30];
    union {
        u16 fl;   /* 0x30 */
        struct {
            u16 flHi : 12;
            u16 flLo : 4;
        };
    };
    s16 x32;
    s16 x34;
    s16 x36;
    s16 x38;
    u8 b3A;
    u8 b3B;
    u8 b3C;
    u8 b3D;
    u8 b3E;
    u8 b3F;
    u8 b40;
    u8 b41;
    u8 b42;
    u8 b43;
    u8 b44;
    u8 b45;
    u8 pad46[2];
    int o48;
    u8 b4C;
    u8 b4D;
    u8 b4E;
};

struct UColor {
    u8 r, g, b, a;
};

/* Fields of a unit not named in rH's Unit. */
struct UX {
    u16 h0;
    u8 pad2[0xE];
    f32 f10;
    f32 f14;
    f32 f18;
    u8 pad1C[0xC4 - 0x1C];
    s16 hC4;
    u8 bC6;
    u8 padC7[0xDA - 0xC7];
    s16 hDA;
};

struct FCam {
    u8 pad0[4];
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    u8 pad18[0x38 - 0x18];
    Vec v38;
    u8 pad44[0x68 - 0x44];
    f32 f68;
};

#if TARGET_PC
struct MapCtl {
    u8 pad0[0x18];
    FE10_P32(void) o18;
    u8 pad1C[0x6C - 0x1C];
    f32 f6C;
    f32 f70;
    f32 f74;
};
#else
struct MapCtl {
    u8 pad0[0x18];
    void* o18;
    u8 pad1C[0x6C - 0x1C];
    f32 f6C;
    f32 f70;
    f32 f74;
};
#endif

struct SavedCam {
    u8 valid;
    u8 pad1[3];
    f32 f4;
    f32 f8;
    f32 fC;
    Vec v10;
    s16 h1C;
    s16 h1E;
};
extern SavedCam lbl_803E8F78;
extern u8 lbl_804CA4AC;
extern char lbl_80366654[];
extern u8 lbl_80384110[];
extern u8 lbl_803CB770[];

#if TARGET_PC
struct MapCtl2 {
    u8 pad0[0xC];
    FE10_P32(u8) tiles;   /* 0x0C */
    u8 pad10[0x52 - 0x10];
    s16 n;       /* 0x52 */
};
#else
struct MapCtl2 {
    u8 pad0[0xC];
    u8* tiles;   /* 0x0C */
    u8 pad10[0x52 - 0x10];
    s16 n;       /* 0x52 */
};
#endif

struct TileEv {
    u8 pad0;
    s8 x;
    s8 y;
};

#if TARGET_PC
struct ObjData {
    FE10_P32(u32) o0;
    u16 h4;
    s16 h6;
    s16 h8;
    u8 padA[2];
    u8 bC;
    u8 padD[2];
    u8 bF;
    u8 pad10[8];
    u32 fl18;
    u8 pad1C[0x68 - 0x1C];
    u8 m68[0x34];
    FE10_P32(void) o9C;
};
#else
struct ObjData {
    u32* o0;
    u16 h4;
    s16 h6;
    s16 h8;
    u8 padA[2];
    u8 bC;
    u8 padD[2];
    u8 bF;
    u8 pad10[8];
    u32 fl18;
    u8 pad1C[0x68 - 0x1C];
    u8 m68[0x34];
    void* o9C;
};
#endif
#if TARGET_PC
struct ObjH {
    u8 pad0[0x30];
    FE10_P32(ObjData) d;
};
#else
struct ObjH {
    u8 pad0[0x30];
    ObjData* d;
};
#endif
struct LoadProc {
    u8 proc[0x30];
    char name[0x20];
    u16 h50;
    u8 b52;
};
#if TARGET_PC
struct PairProc {
    u8 proc[0x30];
    FE10_P32(void) a;
    FE10_P32(void) b;
};
#else
struct PairProc {
    u8 proc[0x30];
    void* a;
    void* b;
};
#endif
extern u8 lbl_80384138[];
extern u8 lbl_803C8E80[];
extern u8 lbl_80384188[];
extern u8 lbl_803841AC[];
extern u8 lbl_803841C8[];

struct PointProc {
    u8 proc[0x30];
    s16 x;
    s16 y;
    u8 r, g, b;
};
struct MapHide {
    u8 pad0[0xB4];
    u32 flB4;
};
struct PfxData {
    u8 pad0[0x25];
    u8 b25;
    u8 pad26[2];
    s16 h28;
    u8 pad2A;
    u8 c2B, c2C, c2D, c2E;
};
#if TARGET_PC
struct PfxObj {
    u8 pad0[0x30];
    FE10_P32(PfxData) d;
    u8 pad34[8];
    u16 id3C;
};
#else
struct PfxObj {
    u8 pad0[0x30];
    PfxData* d;
    u8 pad34[8];
    u16 id3C;
};
#endif
extern u8 lbl_80384170[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5A8;
#else
extern u32 lbl_804CA5A8;
#endif
extern u8 lbl_80384158[];

#if TARGET_PC
struct EffProc {
    u8 proc[0x30];
    FE10_P32(u8) eff;      /* 0x30 */
    char name[0x40]; /* 0x34 */
    f32 x;        /* 0x74 */
    f32 y;
    f32 z;
};
#else
struct EffProc {
    u8 proc[0x30];
    u8* eff;      /* 0x30 */
    char name[0x40]; /* 0x34 */
    f32 x;        /* 0x74 */
    f32 y;
    f32 z;
};
#endif
extern u8 lbl_804CB834;
extern UColor lbl_80413BF8[];
extern UColor lbl_80413BE8[];

extern "C" {
OptProc* procFindByScript(u8*);
void* eventParentGet();
void* procTutEventFind();
OptProc* procCreate(u8*, void*);
void nodeTableDestroyByScript(u8*);
void nodeDestroy(void*);
void fogBufferRebuild();
void effectsClearUnkept();
#if TARGET_PC
FE10_PROTO void procMapSightChangedSpawn(p32arg);
#else
void procMapSightChangedSpawn(int a);
#endif
void unitProcsDestroyAll();
int unitIsScriptMovable(Unit*);
void unitProcNodesDestroyForUnit(Unit*);
int unitProcsAnyActive();
int unitHasActiveProc(Unit*);
int animModeIndexByName(const char*);
f32 mapSurfaceHeightAt(Map*, f32, f32);
f32 mapHeightAt(Map*, f32, f32);
#if TARGET_PC
FE10_PROTO void disposLoadByName(p32arg, int, void*);
#else
void disposLoadByName(int, int, void*);
#endif
u8* gameDataSettingsPtr(u8*);
#if TARGET_PC
FE10_PROTO void disposRankNameForKind(p32arg, int);
FE10_PROTO void unitsPlaceOnTable(p32arg);
#else
void disposRankNameForKind(int, int);
void unitsPlaceOnTable(int);
#endif
void unitMoveToStateList(Unit*, int);
void unitMapPositionRefresh(Unit*);
#if TARGET_PC
FE10_PROTO void spawnTableDestinationAverage(p32arg, s8*, s8*);
#else
void spawnTableDestinationAverage(int, s8*, s8*);
#endif
u8* disposIdListPtr(int);
void unitSetTilePosition(Unit*, int, int);
void unitAnimModeApply(Unit*, int);
#if TARGET_PC
FE10_PROTO void unitTurnByDirection(Unit*, int, p32arg, p32arg, p32arg);
#else
void unitTurnByDirection(Unit*, int, int, int, int);
#endif
void muWalkSpawnForPath(Unit*, void*, int, void*);
void mapUnitsAndFogRefresh(Map*);
#if TARGET_PC
FE10_PROTO void* unitRouteToFreeTile(Unit*, s8*, s8*, p32arg, p32arg);
#else
void* unitRouteToFreeTile(Unit*, s8*, s8*, int, int);
#endif
int unitTurnStepCompute(Unit*, f32);
#if TARGET_PC
FE10_PROTO void unitTurnAnimStart(Unit*, int, p32arg, float, void *);
#else
void unitTurnAnimStart(Unit*, int, u8, void*, f32);
#endif
f32 unitHeadingToPoint(Unit*, f32, f32);
void unitFigureTintSet(Unit*, UColor);
int weaponAnimSetIndexByName(const char*);
void unitModelSetWeaponAnimSlot(Unit*, int);
s16* residentRecordFindByName(const char*);
void unitModelSetAnimRecordId(Unit*, int);
void unitModelRestartIfChanged(Unit*, int);
void unitAnimFilesPreloadByName(Unit*, const char*);
int unitAnimLowHpModeCheck(Unit*);
int unitAnimRecordHasSlot(Unit*, int);
void unitAnimRecordSpawn(Unit*, int, int, u16, void*, f32);
int scriptUnitAnimEx(int, int, int, int, int);
void procMuDeadSpawn(Unit*, void*);
void muRunAwaySpawn(Unit*, void*);
void unitFigureTintApply(Unit*, int);
#if TARGET_PC
FE10_PROTO void mapUnitWarpStart(Unit*, int, p32arg, p32arg, void*);
#else
void mapUnitWarpStart(Unit*, int, int, int, void*);
#endif
void muTackleSpawn(Unit*, Unit*, int, int, void*);
void muShoveSpawn(Unit*, int, int, void*);
void unitSwapToAlternateClass(Unit*);
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, u32);
#endif
#if TARGET_PC
FE10_PROTO void* procDelaySpawn(ptr32<const void>, ptr32<const void>, int, void*);
#else
void* procDelaySpawn(void*, Unit*, int, void*);
#endif
void muTransformSpawnAlt(Unit*, void*);
u32 headingQuadrantBit(Unit*);
int unitModelNodeMatches(Unit*, int);
#if TARGET_PC
FE10_PROTO void mapLoadChapterData(u8*, p32arg);
#else
void* mapLoadChapterData(u8*, int);
#endif
void* sceneryRootReleaseOrSpawn(u8*, void*);
u8* scriptVmGetCurrent();
void disposFilesLoad(void* a);
void disposFilesFree(void* a);
void mapViewSettingsSaveToBuffer();
void mapViewSettingsLoadFromBuffer();
void hudPresetPlain(u8*);
void mapCursorSetTilePos(u8*, f32, f32);
void cameraSnapFocusAndEye();
void* sceneryRootGet();
void sceneryReloadLinks(void*, int);
void mapSightSet(int);
void sceneryApplySightMode(void*);
void unitsRefreshMapPositionsActiveArmies();
void mapHazeSet(int, int, int, UColor);
void sceneryFogApply(void*);
void sceneryApplyWeather(void*);
void sceneryLightsInit(void*);
void procWeatherAlphaSpawn(void*, int, int, int);
void mapLoadSoundData(void*);
void sceneryApplyListener(void*);
FCam* cameraGetActive();
void cameraClassifyZoomTier(FCam*);
void cameraSnapDistance(FCam*, f32);
void eventCameraCreate(void*);
#if TARGET_PC
FE10_PROTO void eventCameraAddKey(int, int, ptr32<const void>, f32, f32, f32);
#else
void eventCameraAddKey(int, int, void*, f32, f32, f32);
#endif
void eventCameraStart(int a);
void eventCameraClearKeys();
void eventCameraDelete();
void eventCameraIsActive();
void* gActorCreate();
void gActorMaterialsReplace(void*, void*);
void gActorSkeletonReplace(void*, void*);
#if TARGET_PC
FE10_PROTO void* stringConcatShared(char*, const char*, p32arg);
#else
void* stringConcatShared(char*, const char*, int);
#endif
void gActorBuffersAllocate(void*);
int fn_80290DDC(char*, const char*, ...);
void gActorClipSwap(void*, char*);
void fn_80312654(void*, f32, int);
void fn_803128AC(void*, f32, f32, f32);
void fn_80312378(void*, void*, void*);
void gActorDestroy(void*);
void gAnimClockAdvance(void*);
void gActorPoseUpdate(void*);
#if TARGET_PC
FE10_PROTO void gCameraAnimEvaluate(void*, p32arg);
#else
void gCameraAnimEvaluate(void*, int);
#endif
void nodeUnblock(void*);
char* strcpy(char*, const char*);
void* sceneryFindEntryByFlags(void*, int, int, int, int);
u8* mapObjFindOrInsert(u8*, int, int, int, int);
void mapObjRemoveAt(u8*, int, int, int);
void sceneryEntryApplyAction(void*, void*, u8);
void sceneryEntrySetVisible(void*, int);
void sceneryRefreshTerrainAfterChange(void*, int);
void sceneryEntrySetRejected(void*, int);
int fn_80291188(const char*, const char*);
int sceneryEntryIsOpen(void*);
int sceneryEntryIsClosed(void*);
u8* mapObjFindAt(u8*, int, int, int);
void sceneryEntryDoorOpenInstant(void*, int);
void sceneryEntryDoorCloseInstant(void*, int);
void* sceneryFindAtFlagged(void*, int, int, int, int);
#if TARGET_PC
int sceneryCollectAdjacentFresh(void*, void*, ptr32<void>*);
#else
int sceneryCollectAdjacentFresh(void*, void*, void**);
#endif
void sceneryEntryOpenInstant(void*, int);
void sceneryEntryCloseInstant(void*, int);
u8** mapCellTerrainRecord(Map*, int, int);
void* effectSpawnByName(const char*, void*);
f32 mapGridCellHeightAverage(Map*, int, int);
void procBuildDoorOpenSpawn(void*, void*);
void procBuildDoorCloseSpawn(void*, void*);
void procBuildTBoxSpawn(void*, void*);
void buildRoofOpenStart(void*, void*);
void buildRoofCloseStart(void*, void*);
#if TARGET_PC
FE10_PROTO void fireSceneryStart(int, int, int, int, p32arg);
#else
void fireSceneryStart(int, int, int, int, int);
#endif
void fogBufferRebuild();
int scriptInstantDoorOpen(int, int);
int scriptInstantDoorClose(int, int);
#if TARGET_PC
FE10_PROTO void fireSceneryStop(int, int, int, p32arg);
#else
void fireSceneryStop(int, int, int, int);
#endif
void* sceneryHitElement(void*, int, int);
void sceneryEntrySetLampLevel(void*, int, int);
void sceneryLampLightingUpdate(void*);
void sceneryEntryAnimClampEnd(void*);
void buildDestructionProcSpawn(int, int, int, void*);
u8 databaseTerrainIdFind(const char*);
#if TARGET_PC
FE10_PROTO void mapCursorStartAt(ptr32<const void>, ptr32<const void>);
#else
void mapCursorStartAt(void*, void*);
#endif
int effectRecordIsLoaded(char*);
#if TARGET_PC
FE10_PROTO void* effectNodeCreateByNameOnScreen(char*, p32arg);
FE10_PROTO void* effectNodeCreateByName(char*, p32arg);
#else
void* effectNodeCreateByNameOnScreen(char*, int);
void* effectNodeCreateByName(char*, int);
#endif
void* procTreeSpawn(void*);
void procLeafSpawn(void*, void*);
int effectIdAllocate();
void* procChildSpawnByPriority(u8*, void*);
void effectRecordPreload(const char*);
void* effectTaskFindById(int);
int effectIsScreenSpace(void*);
void effectSetPosition(void*, f32, f32, f32);
void matrixFromEulerDegrees(void*, int, f32, f32, f32);
void fn_80312344(void*, void*);
int unitModelFindBone(Unit*, const char*);
int unitModelBoneIndex(Unit*, const char*);
void effectAimAtUnit(void*, Unit*);
void effectSetAngleYOrRandom(void*, f32);
void effectSetSlotAlt(void*, int, void*);
void effectSetSlot(void*, int, int);
void effectFollowUnitBoneStep(void*);
void effectFollowCameraStep(void*);
void fadeOverlayStartMapped(int, int);
void* spriteCreateActive(u8*, void*);
void* postEffectCreate(int, void*);
void postEffectFadeToOn(void*, int);
void* postEffectFindByTagNumber(u16);
void procPostEffectKill();
void postEffectFadeToOff(void*, int);
void animTimeScaleSet(f32);
void battleInitFromTableWithUnit(u8*, Unit*, int);
void battleActionPrepare(u8*);
void battleHpChangeFirst(u8*, s16);
void eventListEnd(u8*);
#if TARGET_PC
FE10_PROTO void useSceneHealStaffCallback(void*, p32arg);
#else
void useSceneHealStaffCallback(void*, int);
#endif
void effectSetUniformSize(void*, f32);
void effectFadeOutStart(void*, int);
int effectTasksAnyActive();
void procMapQuakeSpawn(f32, int, int, void*);
void procMapQuakeKill();
#if TARGET_PC
FE10_PROTO void skillTableAddByName(void*, p32arg, int, int);
FE10_PROTO void skillTableRemoveByName(void*, p32arg);
#else
void skillTableAddByName(void*, u32, int, int);
void skillTableRemoveByName(void*, u32);
#endif
void skillTableCompact(void*);
void unitAnimStateRebuild(Unit*);
void gfxSetGlobalAlpha(int);
int unitInfoPanelPos(int*, int*);

static inline OptProc* OptGet() {
    OptProc* p = procFindByScript(lbl_80384018);
    if (p) {
        return p;
    }
    p = procCreate(lbl_80384018, eventParentGet());
    p->fl = 0x2C0;
    p->x32 = -1;
    p->x34 = -1;
    p->x36 = -1;
    p->x38 = -1;
    p->b3A = 1;
    p->o48 = 1;
    p->b3B = 0;
    p->b3C = 0;
    p->b3D = 0;
    p->b3E = 0;
    p->b3F = 0;
    p->b40 = 0;
    p->b41 = 0;
    p->b42 = 0;
    p->b43 = 0;
    p->b44 = 0;
    p->b45 = 1;
    p->b4C = 0;
    p->b4D = 0;
    p->b4E = 0;
    return p;
}

u8 eventStateIsBattle() {
    OptProc* p = procFindByScript(lbl_80384018);
    if (p) {
        return p->b3C;
    }
    return 0;
}

int scriptSetEventBattle(u8 v) {
    OptGet()->b3C = v;
    return 1;
}

void muEventInstLateUpdate(void* p) {
    if (lbl_804CB700 & 0x8001) {
        nodeDestroy(p);
        fogBufferRebuild();
        unitsRefreshMapPositionsActiveArmies();
    }
    if (lbl_804CB700 & 1) {
        effectsClearUnkept();
    }
}

void muEventInstInit(int a) { procMapSightChangedSpawn(a); }

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* lbl_80384030: class of the option process (name lbl_803665B0, muEventInstLateUpdate,
 * muEventInstInit), at its place in the TU's .data (before scriptUnitMoveDir's jump
 * table). As bytes (the build links at the original addresses), since every file
 * declares it as u8[]: {0x2003, lbl_803665B0, 0x2005, muEventInstLateUpdate, 0x100A,
 * 0x200F, muEventInstInit, 0x100A, 0}. */
u8 lbl_80384030[0x24] = {0x00, 0x00, 0x20, 0x03, 0x80, 0x36, 0x65, 0xB0, 0x00, 0x00, 0x20, 0x05, 0x80, 0x0D, 0x7E, 0x74, 0x00, 0x00, 0x10, 0x0A, 0x00, 0x00, 0x20, 0x0F, 0x80, 0x0D, 0x7E, 0xB8, 0x00, 0x00, 0x10, 0x0A, 0x00, 0x00, 0x00, 0x00};
#endif

static inline void* Parent30() {
    void* q = procTutEventFind();
    if (q == 0) {
        q = eventParentGet();
    }
    return q;
}

static inline OptProc* Get30() {
    OptProc* p = procFindByScript(lbl_80384030);
    if (p) {
        return p;
    }
    return procCreate(lbl_80384030, Parent30());
}

void unitMoveProcEnsure() {
    switch ((int)procFindByScript(lbl_80384030)) {
    case 0:
        procCreate(lbl_80384030, Parent30());
    }
}

static inline Unit* UnitId(int id) {
    id = (u8)id;
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}

int scriptUnitMoveDelete(int x) {
    if (x < 0) {
        nodeTableDestroyByScript(lbl_80384030);
        unitProcsDestroyAll();
    } else {
        Unit* u = UnitId(x);
        if (u && unitIsScriptMovable(u)) {
            unitProcNodesDestroyForUnit(u);
        }
    }
    return 1;
}

static inline BOOL Has30() {
    return procFindByScript(lbl_80384030) != 0;
}

int scriptIsUnitMove(int x) {
    if (!(lbl_804CB700 & 0x8001)) {
        if (x < 0) {
            if (Has30()) {
                return 1;
            }
            if (unitProcsAnyActive()) {
                return 1;
            }
        } else {
            Unit* u = UnitId(x);
            if (u && unitIsScriptMovable(u) && unitHasActiveProc(u)) {
                return 1;
            }
        }
    }
    return 0;
}

int scriptUnitFocusOff() {
    OptProc* p = OptGet();
    p->fl &= ~0x40;
    return 1;
}

int scriptUnitFocusOn() {
    OptProc* p = OptGet();
    p->fl |= 0x40;
    return 1;
}

#define BITSET(name, m) \
    int name(int v) { \
        OptProc* p = OptGet(); \
        if (v) { \
            p->fl |= m; \
        } else { \
            p->fl &= ~m; \
        } \
        return 1; \
    }

BITSET(scriptUnitWalkPush, 0x200)
BITSET(scriptUnitWalkHold, 0x100)
BITSET(scriptUnitWalkReverse, 0x800)

int scriptUnitWalkAnim(const char* s) {
    OptProc* p = OptGet();
    if (s && s[0]) {
        p->x32 = animModeIndexByName(s);
    } else {
        p->x32 = -1;
    }
    return 1;
}

s16 scriptUnitWalkAnimGet() {
    OptProc* p = procFindByScript(lbl_80384018);
    if (p) {
        return p->x32;
    }
    return -1;
}

int scriptUnitWalkTime(int v) {
    OptGet()->x34 = v;
    return 1;
}

s16 scriptUnitWalkTimeGet() {
    OptProc* p = procFindByScript(lbl_80384018);
    if (p) {
        return p->x34;
    }
    return -1;
}

int scriptUnitWalkSpeed(int v) {
    OptGet()->x36 = v;
    return 1;
}

s16 scriptUnitWalkSpeedGet() {
    OptProc* p = procFindByScript(lbl_80384018);
    if (p) {
        return p->x36;
    }
    return -1;
}

BITSET(scriptUnitWalkGround, 0x1000)

int scriptUnitWalkManual(int v) {
    OptProc* p = OptGet();
    if (v) {
        p->fl &= ~0x80;
    } else {
        p->fl |= 0x80;
    }
    return 1;
}

int scriptUnitRotateAnim(int v) {
    OptProc* p = OptGet();
    p->b45 = v != 0;
    return 1;
}

int scriptUnitFadeIn() {
    OptProc* p = OptGet();
    p->fl = (p->fl & ~0x30) | 0x10;
    return 1;
}

int scriptUnitFadeOut() {
    OptProc* p = OptGet();
    p->fl = (p->fl & ~0x30) | 0x20;
    return 1;
}

int scriptUnitFadeOff() {
    OptProc* p = OptGet();
    p->fl &= ~0x30;
    return 1;
}

int scriptSetEventCameraPrec(int v) {
    OptGet()->o48 = v;
    return 1;
}

int scriptGetMapHeightBase(s8 x, s8 y) { return 100.0f * mapSurfaceHeightAt(&lbl_803EC898, x, y); }
int scriptGetMapHeight(s8 x, s8 y) { return 100.0f * mapHeightAt(&lbl_803EC898, x, y); }

int scriptUnitWalkDir(int v) {
    OptProc* p = OptGet();
    p->fl = (v & 0xF) | (p->fl & 0xFFF0);
    return 1;
}

u16 scriptUnitMoveFlagsGet() {
    OptProc* p = procFindByScript(lbl_80384018);
    if (p) {
        return p->fl;
    }
    return 0x2C0;
}

int scriptUnitWaitAnim(const char* s) {
    OptProc* p = OptGet();
    if (s && s[0]) {
        p->x38 = animModeIndexByName(s);
    } else {
        p->x38 = -1;
    }
    return 1;
}

s16 scriptUnitWaitAnimGet() {
    OptProc* p = procFindByScript(lbl_80384018);
    if (p) {
        return p->x38;
    }
    return -1;
}

int scriptSetGrid(int v) {
    OptGet();
    lbl_804CB838 = v ? (lbl_804CB838 & ~0x10) : (lbl_804CB838 | 0x10);
    return 1;
}

#define GLOBSET(name, g) \
    int name(int v) { \
        OptGet(); \
        g = v != 0; \
        return 1; \
    }

GLOBSET(scriptSetCircle, lbl_804CB73C)
GLOBSET(scriptSetUnitIcon, lbl_804CB73D)
GLOBSET(scriptSetUnitGauge, lbl_804CB73E)
GLOBSET(scriptSetUnitMask, lbl_804CB73F)
GLOBSET(scriptSetUnitAlways, lbl_804CB740)

int scriptDispos(int a, int b) {
    disposLoadByName(a, b, Get30());
    return 1;
}

int scriptIdispos(int a, int b) {
    disposLoadByName(a, b, 0);
    return 1;
}

void scriptDisposGetRankGroup(int a) {
    u8* q = gameDataSettingsPtr(lbl_803CAB38);
    disposRankNameForKind(a, q[0x11]);
}

int scriptDisposAuxiliary(int a) {
    Unit* next;
    int n;
    Unit* u;
    unitsPlaceOnTable(a);
    n = 0;
#if TARGET_PC
    u = ((Unit*)fe10_p32(*(u32*)(lbl_804CB814 + 0x3C)));
#else
    u = FE10_SL(Unit, *(Unit**)(lbl_804CB814 + 0x3C));
#endif
    while (u) {
        next = u->next;
        if (u->flags & 0x400000ULL) {
            u->flags &= ~1ULL;
            unitMoveToStateList(u, 0);
            unitMapPositionRefresh(u);
            n++;
        }
        u = next;
    }
    if (n > 0) {
        disposLoadByName(a, 2, Get30());
    }
    return 1;
}

int scriptDisposGetGroupCenter(int a, int* ox, int* oy) {
    s8 x;
    s8 y;
    spawnTableDestinationAverage(a, &x, &y);
    *ox = x;
    *oy = y;
    return 0;
}

int scriptIsDispos(int a) {
    u8* p = disposIdListPtr(a);
    if (p && p[0] == 0) {
        return 1;
    }
    return 0;
}

u16 scriptDisposGetCount(int a) {
    u8* p = disposIdListPtr(a);
    if (p) {
        return *(u16*)(p + 2);
    }
    return 0;
}

u16 scriptDisposGetUnit(int i) {
    u8* p = disposIdListPtr(i);
    if (p) {
        return ((u16*)(p + 4))[i];
    }
    return 0;
}

static inline u16 OptFlags() {
    OptProc* p = procFindByScript(lbl_80384018);
    if (p) {
        return p->fl;
    }
    return 0x2C0;
}

static inline int OptX38() {
    OptProc* p = procFindByScript(lbl_80384018);
    if (p) {
        return p->x38;
    }
    return -1;
}

int scriptUnitMoveDir(int id, const char* s) {
    Unit* u = UnitId(id);
    u16 fl;
    u8 buf[0x100];
    if (u == 0 || u->person == 0) {
        return 0;
    }
    if (unitIsScriptMovable(u) == 0) {
        return 0;
    }
    fl = OptFlags();
    {
        int x = u->x;
        int y = u->y;
        u8* o = buf;
        while (*s) {
            switch (*s++) {
            case '8':
                *o++ = 8;
                y--;
                break;
            case '2':
                *o++ = 4;
                y++;
                break;
            case '4':
                *o++ = 1;
                x--;
                break;
            case '6':
                *o++ = 2;
                x++;
                break;
            case 'U':
                fl |= 8;
                break;
            case 'D':
                fl |= 4;
                break;
            case 'L':
                fl |= 1;
                break;
            case 'R':
                fl |= 2;
                break;
            }
        }
        *o = 0x40;
        unitSetTilePosition(u, (s8)x, (s8)y);
    }
    if (lbl_804CB700 & 0x8001) {
        unitAnimModeApply(u, OptX38());
        unitTurnByDirection(u, fl & 0xF, 0, 0, 0);
        unitMapPositionRefresh(u);
    } else {
        muWalkSpawnForPath(u, buf, fl, Get30());
    }
    mapUnitsAndFogRefresh(&lbl_803EC898);
    return 1;
}

int scriptUnitMovePos(int id, int ax, int ay);

int scriptUnitMoveParseInt(const char** ps, int def);

int scriptUnitMoveRoute(int id, const char* s);

int scriptUnitSetPos(int id, int x, int y) {
    Unit* u = UnitId(id);
    if (u == 0 || u->person == 0) {
        return 0;
    }
    if (unitIsScriptMovable(u) == 0) {
        return 0;
    }
    unitSetTilePosition(u, (s8)x, (s8)y);
    mapUnitsAndFogRefresh(&lbl_803EC898);
    unitMapPositionRefresh(u);
    if (procFindByScript(lbl_80384030) == 0) {
        procCreate(lbl_80384030, Parent30());
    }
    return 1;
}

#define UNIT_CHECK(u) \
    if (u == 0 || u->person == 0) { \
        return 0; \
    } \
    if (unitIsScriptMovable(u) == 0) { \
        return 0; \
    }

static inline BOOL TurnSnap(Unit* u) {
    OptProc* p = procFindByScript(lbl_80384018);
    if (p && p->b45 == 0) {
        return 0;
    }
    return (((UX*)u)->h0 & 0xC000) == 0;
}

static inline int TurnFrames(Unit* u, int angle, int dur) {
    if (dur < 0) {
        return unitTurnStepCompute(u, angle);
    }
    return dur / 16.666666f;
}

int scriptUnitRotate(int id, int dir, int dur);

int scriptUnitPosRotate(int id, int x, int y, int dur);

int scriptUnitAngleRotate(int id, int a, int dur);

int scriptUnitSetScale(int id, u8 v) {
    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    OptGet()->b3D = 1;
    ((UX*)u)->bC6 = v;
    return 1;
}

int scriptUnitSetColor(int id, u8 r, u8 g, u8 b, u8 al) {
    Unit* u = UnitId(id);
    UColor c;
    UNIT_CHECK(u)
    {
        OptProc* p = OptGet();
        c.r = r;
        c.g = g;
        c.b = b;
        c.a = al;
        p->b3E = 1;
    }
    unitFigureTintSet(u, c);
    return 1;
}

int scriptUnitSetAnim(int id, const char* s) {
    int k;
    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    k = -1;
    if (s && s[0]) {
        k = weaponAnimSetIndexByName(s);
    }
    OptGet()->b3F = 1;
    unitModelSetWeaponAnimSlot(u, k);
    return 1;
}

int scriptUnitSetAID(int id, const char* s) {
    Unit* u = UnitId(id);
    int k;
    UNIT_CHECK(u)
    k = -1;
    if (s && s[0]) {
        s16* q = residentRecordFindByName(s);
        if (q == 0) {
            return 0;
        }
#if TARGET_PC   /* CharData record (character data file): big-endian */
        k = (s16)fe10_ld16(&q[4]);
#else
        k = q[4];
#endif
    }
    if (k != ((UX*)u)->hDA) {
        unitModelSetAnimRecordId(u, k);
        unitModelRestartIfChanged(u, 0);
        unitMapPositionRefresh(u);
        OptGet()->b40 = 1;
    }
    return 1;
}

#pragma use_lmw_stmw off
int scriptUnitSetOffset(int id, int a, int b, int c) {
    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    {
        OptProc* p = OptGet();
        f32 fa = a / 100.0f;
        f32 fb = b / 100.0f;
        f32 fc = c / 100.0f;
        p->b41 = 1;
        ((UX*)u)->f10 = fa;
        ((UX*)u)->f14 = fb;
        ((UX*)u)->f18 = fc;
    }
    return 1;
}

int scriptUnitAnimEx(int id, int s, int scale, int dur, int x);
#pragma use_lmw_stmw on

int scriptUnitAnimPreLoad(int id, const char* s) {
    Unit* u;
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    u = UnitId(id);
    UNIT_CHECK(u)
    unitAnimFilesPreloadByName(u, s);
    return 1;
}

int scriptUnitAnim(int id, int k) { return scriptUnitAnimEx(id, k, -1, -1, 0); }

int scriptUnitHide(int id) {
    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    OptGet()->b42 = 1;
    ((UX*)u)->h0 |= 0x20;
    return 1;
}

int scriptUnitShow(int id) {
    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    ((UX*)u)->h0 &= ~0x20;
    return 1;
}

int scriptUnitDead(int id) {
    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    procMuDeadSpawn(u, Get30());
    return 1;
}

int scriptUnitRunAway(int id) {
    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    if (lbl_804CB700 & 0x8001) {
        unitFigureTintApply(u, 3);
        return 0;
    }
    muRunAwaySpawn(u, Get30());
    return 1;
}

int scriptUnitWarpOut(int id) {
    Unit* u;
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    u = UnitId(id);
    UNIT_CHECK(u)
    mapUnitWarpStart(u, 2, -1, -1, Get30());
    return 1;
}

int scriptUnitTackle(int aid, int bid, int d) {
    Unit* a = UnitId(aid);
    Unit* b = UnitId(bid);
    int x;
    int y;
    if (a == 0 || unitIsScriptMovable(a) == 0) {
        return 0;
    }
    if (b == 0 || unitIsScriptMovable(b) == 0) {
        return 0;
    }
    x = b->x;
    y = b->y;
    if (x > a->x) {
        x += d;
    }
    if (x < a->x) {
        x -= d;
    }
    if (y > a->y) {
        y += d;
    }
    if (y < a->y) {
        y -= d;
    }
    unitSetTilePosition(b, (s8)x, (s8)y);
    if (lbl_804CB700 & 0x8001) {
        unitMapPositionRefresh(b);
        return 0;
    }
    muTackleSpawn(a, b, x, y, Get30());
    return 1;
}

int scriptUnitPush(int id, int dir, int d) {
    Unit* u = UnitId(id);
    int x;
    int y;
    UNIT_CHECK(u)
    x = u->x;
    y = u->y;
    {
        int k;
        switch ((u8)dir) {
        case 1:
            k = -1;
            break;
        case 2:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        x += d * k;
    }
    {
        int k;
        switch ((u8)dir) {
        case 4:
            k = 1;
            break;
        case 8:
            k = -1;
            break;
        default:
            k = 0;
            break;
        }
        y += d * k;
    }
    unitSetTilePosition(u, (s8)x, (s8)y);
    mapUnitsAndFogRefresh(&lbl_803EC898);
    muShoveSpawn(u, x, y, Get30());
    return 1;
}

void scriptUnitSwapClassThunk(Unit* u) { unitSwapToAlternateClass(u); }

int scriptInstantUnitTransform(int id, int v) {
    Unit* u = UnitId(id);
    if (u == 0 || u->person == 0) {
        return 0;
    }
    if (v) {
        if (skillTableHasName(u->skills, lbl_804CA4EC) == 0) {
            unitSwapToAlternateClass(u);
        }
    } else {
        if (skillTableHasName(u->skills, lbl_804CA4EC)) {
            unitSwapToAlternateClass(u);
        }
    }
    if (unitIsScriptMovable(u)) {
        unitModelRestartIfChanged(u, 0);
        unitMapPositionRefresh(u);
    }
    return 1;
}

int scriptUnitTransform(int id, int v) {
    Unit* u;
    if (lbl_804CB700 & 0x8001) {
        u = UnitId(id);
        if (u && u->person) {
            if (v) {
                if (skillTableHasName(u->skills, lbl_804CA4EC) == 0) {
                    unitSwapToAlternateClass(u);
                }
            } else {
                if (skillTableHasName(u->skills, lbl_804CA4EC)) {
                    unitSwapToAlternateClass(u);
                }
            }
            if (unitIsScriptMovable(u)) {
                unitModelRestartIfChanged(u, 0);
                unitMapPositionRefresh(u);
            }
        }
        return 0;
    }
    u = UnitId(id);
    UNIT_CHECK(u)
    if (v) {
        if (skillTableHasName(u->skills, lbl_804CA4EC)) {
            return 0;
        }
    } else {
        if (skillTableHasName(u->skills, lbl_804CA4EC) == 0) {
            return 0;
        }
    }
    {
        void* q = Get30();
        muTransformSpawnAlt(u, procDelaySpawn(scriptUnitSwapClassThunk, u, 1, q));
    }
    return 1;
}

u8 scriptUnitGetDir(int id) {
    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    return headingQuadrantBit(u);
}

int scriptUnitGetStrike(int id) {
    Unit* u;
    if (lbl_804CB700 & 0x8001) {
        return 1;
    }
    u = UnitId(id);
    if (u == 0 || unitIsScriptMovable(u) == 0) {
        return 1;
    }
    if (unitModelNodeMatches(u, 0)) {
        return 1;
    }
    return unitHasActiveProc(u) == 0;
}

int scriptUnitGetFumble(int id) {
    Unit* u;
    if (lbl_804CB700 & 0x8001) {
        return 1;
    }
    u = UnitId(id);
    if (u == 0 || unitIsScriptMovable(u) == 0) {
        return 1;
    }
    if (unitModelNodeMatches(u, 1)) {
        return 1;
    }
    return unitHasActiveProc(u) == 0;
}

static inline void SceneDirty() {
    u8* s = scriptVmGetCurrent();
    s[0x1C] = 1;
}

int scriptUnitReplace(int aid, int bid) {
    Unit* a = UnitId(aid);
    Unit* b = UnitId(bid);
    if (a == 0 || unitIsScriptMovable(a) == 0) {
        return 0;
    }
    if (b == 0 || unitIsScriptMovable(b) == 0) {
        return 0;
    }
    if (a == b) {
        return 0;
    }
    {
        f32 fa = 0.015625f * ((UX*)a)->hC4;
        f32 fb = 0.015625f * ((UX*)b)->hC4;
        int x = a->x;
        int y = a->y;
        unitSetTilePosition(a, b->x, (s8)*(u8*)&b->y);
        ((UX*)a)->hC4 = 64.0f * fb;
        unitSetTilePosition(b, x, y);
        ((UX*)b)->hC4 = 64.0f * fa;
    }
    mapUnitsAndFogRefresh(&lbl_803EC898);
    unitMapPositionRefresh(a);
    unitMapPositionRefresh(b);
    if (procFindByScript(lbl_80384030) == 0) {
        procCreate(lbl_80384030, Parent30());
    }
    return 1;
}

int scriptUnitSetScaleAll(u8 v) {
    OptGet()->b3D = 1;
    lbl_804CA4AC = v;
    return 1;
}

int scriptMapLoad(int a) {
    mapLoadChapterData(lbl_803CAB38, a);
    SceneDirty();
    return 1;
}

int scriptMapFree() {
    sceneryRootReleaseOrSpawn(lbl_803CAB38, eventParentGet());
    SceneDirty();
    return 1;
}

int scriptDisposLoad(void* a) {
    disposFilesLoad(a);
    return 1;
}

int scriptDisposFree(void* a) {
    disposFilesFree(a);
    return 1;
}

int scriptMapReload() {
    mapViewSettingsSaveToBuffer();
    mapLoadChapterData(lbl_803CAB38, 0);
    mapViewSettingsLoadFromBuffer();
    hudPresetPlain(lbl_803CAB38);
    mapCursorSetTilePos(lbl_803CAB38, (s8)lbl_803CAB38[0x9A], (s8)lbl_803CAB38[0x9B]);
    cameraSnapFocusAndEye();
    return 1;
}

int scriptSetOutLink(int v) {
    void* m = sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    {
        OptProc* p = OptGet();
        if (v) {
            p->b3A = 1;
            lbl_804CB700 &= ~0x1000;
            sceneryReloadLinks(m, 1);
        } else {
            p->b3A = 0;
            lbl_804CB700 |= 0x1000;
            sceneryReloadLinks(m, 0);
        }
    }
    return 1;
}

int scriptSetSight(int v) {
    void* m = sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    mapSightSet(v);
    mapUnitsAndFogRefresh(&lbl_803EC898);
    sceneryApplySightMode(m);
    unitsRefreshMapPositionsActiveArmies();
    return 1;
}

static inline void MapTint(int a, int b, int c, UColor col) {
    mapHazeSet(a, b, c, col);
}

int scriptSetFog(int a, int b, int c, u8 r, u8 g, u8 bl);

int scriptSetWeather(u8 v) {
    void* m = sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    lbl_804CB834 = v;
    sceneryApplyWeather(m);
    SceneDirty();
    return 1;
}

u8 scriptGetWeather() { return lbl_804CB834; }

static inline void ColSet(UColor* d, UColor c) {
    d->r = c.r;
    d->g = c.g;
    d->b = c.b;
    d->a = c.a;
}

int scriptSetAmbient(int i, u8 r, u8 g, u8 b) {
    void* m = sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    {
        UColor c = {r, g, b, 0xFF};
        ColSet(&lbl_80413BF8[i], c);
    }
    sceneryLightsInit(m);
    SceneDirty();
    return 1;
}

int scriptSetDiffuse(int i, u8 r, u8 g, u8 b) {
    void* m = sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    {
        UColor c = {r, g, b, 0xFF};
        ColSet(&lbl_80413BE8[i], c);
    }
    sceneryLightsInit(m);
    SceneDirty();
    return 1;
}

int scriptSetWeatherAlpha(int a, int b, int d) {
    MapCtl* m = (MapCtl*)sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    procWeatherAlphaSpawn(m->o18, a, b, d / 16.666666f);
    return 1;
}

int scriptSetLisner(int a, int b, int c) {
    MapCtl* m = (MapCtl*)sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    mapLoadSoundData(m);
    if (a >= 0) {
        m->f6C = a;
    }
    if (b >= 0) {
        m->f70 = b;
    }
    if (c >= 0) {
        m->f74 = c;
    }
    sceneryApplyListener(m);
    OptGet()->b4D = 1;
    return 1;
}

int scriptSetMapCamera(int a, int b, int c) {
    FCam* m = cameraGetActive();
    if (m == 0) {
        return 0;
    }
    if (a <= -10000) {
        a = 0;
    }
    if (b <= -10000) {
        b = 0x28;
    }
    if (c <= -10000) {
        c = 0x10;
    }
    m->f4 = a;
    m->f8 = b;
    m->fC = c;
    m->f68 = 2.0f;
    cameraClassifyZoomTier(m);
    return 1;
}

int scriptInstantSetMapCamera(int a, int b, int c);

int scriptSetMapCameraWeight(int v) {
    FCam* m = cameraGetActive();
    if (m == 0) {
        return 0;
    }
    m->f68 = v;
    return 1;
}

int scriptCreateEventCamera() {
    eventCameraCreate(eventParentGet());
    return 1;
}

static inline int OptO48() {
    OptProc* p = procFindByScript(lbl_80384018);
    if (p) {
        return p->o48;
    }
    return 1;
}

#define TINT(name, k) \
    int name(int a, int b, int c, int d) { \
        f32 w = OptO48(); \
        eventCameraAddKey(k, a, 0, b / w, c / w, d / w); \
        return 1; \
    }

TINT(scriptSetEventCameraAt, 0)
TINT(scriptSetEventCameraEye, 1)
TINT(scriptSetEventCameraRot, 2)

int scriptSetEventCameraUnit(int a, int v) {
    if (v < 0) {
        eventCameraAddKey(3, a, 0, 0.0f, 0.0f, 0.0f);
        return 1;
    }
    {
        Unit* u = UnitId(v);
        if (u && unitIsScriptMovable(u)) {
            eventCameraAddKey(3, a, u, 0.0f, 0.0f, 0.0f);
            return 1;
        }
    }
    return 0;
}

int scriptSetEventCameraCurve(int a, void* u) {
    eventCameraAddKey(4, a, u, 0.0f, 0.0f, 0.0f);
    return 0;
}

int scriptStartEventCamera(int a) {
    eventCameraStart(a);
    return 1;
}

int scriptClearEventCamera() {
    eventCameraClearKeys();
    return 1;
}

int scriptDeleteEventCamera() {
    eventCameraDelete();
    return 1;
}

void scriptIsEventCamera() { eventCameraIsActive(); }

void procFileCameraInit(EffProc* p) {
    char buf[0x40];
    u8 m1[0x30];
    u8 m2[0x30];
    fn_80290DDC(buf, lbl_80366654);
    p->eff = (u8*)gActorCreate();
    gActorMaterialsReplace(p->eff, stringConcatShared(buf, lbl_80366654 + 9, 0));
    gActorSkeletonReplace(p->eff, stringConcatShared(buf, lbl_80366654 + 0xD, 0));
    gActorBuffersAllocate(p->eff);
    fn_80290DDC(buf, lbl_80366654 + 0x10, p->name);
    gActorClipSwap(p->eff, buf);
    lbl_804CB838 |= 4;
    fn_80312654(m2, 4.712389f, 'x');
    fn_803128AC(m1, p->x, p->y, p->z);
    fn_80312378(m1, m2, p->eff + 0x10);
}

void procFileCameraEnd(EffProc* p) {
    gActorDestroy(p->eff);
    p->eff = 0;
    lbl_804CB838 &= ~4;
}

void procFileCameraUpdate(EffProc* p) {
    gAnimClockAdvance(p->eff);
    gActorPoseUpdate(p->eff);
    gCameraAnimEvaluate(p->eff, 0);
    if (*(u32*)p->eff & 2) {
        nodeUnblock(p);
    }
}

#pragma use_lmw_stmw off
int scriptFileCameraPlay(const char* name, int x, int y, int z) {
    EffProc* p = (EffProc*)procCreate(lbl_80384110, eventParentGet());
    strcpy(p->name, name);
    p->x = 0.5f + x;
    p->y = 0.5f + y;
    p->z = z;
    p->eff = 0;
    return 1;
}
#pragma use_lmw_stmw on

static inline BOOL EffBusy() {
    return procFindByScript(lbl_80384110) != 0;
}

int scriptIsFileCamera() {
    if (lbl_804CB700 & 0x8001) {
        nodeTableDestroyByScript(lbl_80384110);
        return 0;
    }
    return EffBusy();
}

int scriptSetCameraDisp() { return 0; }

int scriptBuildInstAnim(int x, int y, int t) {
    void* m = sceneryRootGet();
    void* e;
    if (m == 0) {
        return 0;
    }
    e = sceneryFindEntryByFlags(m, x, y, 0x200, 0x410);
    if (e == 0) {
        return 0;
    }
    switch (t) {
    case 0:
    case 4:
        mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x28, 0);
        break;
    case 1:
    case 3:
        mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)y, 0x28);
        break;
    case 2:
        break;
    }
    switch (t) {
    case 0:
        if (lbl_804CB700 & 0x8001) {
            t = 4;
        }
        break;
    case 1:
        if (lbl_804CB700 & 0x8001) {
            t = 3;
        }
        break;
    case 2:
        if (lbl_804CB700 & 0x8001) {
            return 0;
        }
        break;
    }
    switch (t) {
    case 0:
    case 1:
    case 2:
        sceneryEntryApplyAction(e, Get30(), t);
        break;
    case 3:
    case 4:
        sceneryEntryApplyAction(e, 0, t);
        break;
    }
    return 1;
}

int scriptBuildInstShow(int x, int y) {
    void* m = sceneryRootGet();
    void* e;
    if (m == 0) {
        return 0;
    }
    e = sceneryFindEntryByFlags(m, x, y, 0x80000, 0x10);
    if (e == 0) {
        return 0;
    }
    mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)y, 0x29);
    sceneryEntrySetVisible(e, 1);
    sceneryRefreshTerrainAfterChange(m, 1);
    unitsRefreshMapPositionsActiveArmies();
    return 1;
}

int scriptBuildInstHide(int x, int y) {
    void* m = sceneryRootGet();
    void* e;
    if (m == 0) {
        return 0;
    }
    e = sceneryFindEntryByFlags(m, x, y, 0x80000, 0x10);
    if (e == 0) {
        return 0;
    }
    mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x29, 0);
    sceneryEntrySetVisible(e, 0);
    sceneryRefreshTerrainAfterChange(m, 1);
    unitsRefreshMapPositionsActiveArmies();
    return 1;
}

int scriptBuildInstReject(int x, int y, int v) {
    void* m = sceneryRootGet();
    void* e;
    if (m == 0) {
        return 0;
    }
    e = sceneryFindEntryByFlags(m, x, y, 0x80000, 0x10);
    if (e == 0) {
        return 0;
    }
    sceneryEntrySetRejected(e, v);
    OptGet()->b4C = 1;
    return 1;
}

int scriptBuildInstRejectByName(const char* name, int v) {
    MapCtl2* m = (MapCtl2*)sceneryRootGet();
    u8* e;
    int off;
    int n;
    int i;
    if (m == 0) {
        return 0;
    }
    n = 0;
    i = 0;
    off = 0;
    for (; i < m->n; off += 0xD0, i++) {
        u32** q;
        e = m->tiles + off;
#if TARGET_PC   /* Mesh +0x10: 32-bit owner slot */
        q = (u32**)fe10_p32(*(u32*)(e + 0x10));
#else
        q = (u32**)*(u32**)(e + 0x10);
#endif
        if (((u32*)q)[0xB8 / 4] & 0x80000) {
#if TARGET_PC
            if (fn_80291188(((const char*)fe10_p32(*(u32*)(q))), name) == 0)
#else
            if (fn_80291188(*(const char**)q, name) == 0)
#endif
            {
                sceneryEntrySetRejected(e, v);
                n++;
            }
        }
    }
    if (n > 0) {
        OptGet()->b4C = 1;
    }
    return n;
}

static inline void NotifyOpen(void* e2) {
#if TARGET_PC
    ptr32<void> list[16];
#else
    void* list[16];
#endif
    void* mm = sceneryRootGet();
    if (mm) {
        int n = sceneryCollectAdjacentFresh(mm, e2, list);
#if TARGET_PC
        ptr32<void>* q = list;
#else
        void** q = list;
#endif
        int i = 0;
        for (; i < n; q++, i++) {
            void* t = *q;
            if (sceneryEntryIsOpen(t) == 0) {
                sceneryEntryOpenInstant(t, 0);
            }
        }
    }
}

static inline void NotifyClose(void* e2) {
#if TARGET_PC
    ptr32<void> list[16];
#else
    void* list[16];
#endif
    void* mm = sceneryRootGet();
    if (mm) {
        int n = sceneryCollectAdjacentFresh(mm, e2, list);
#if TARGET_PC
        ptr32<void>* q = list;
#else
        void** q = list;
#endif
        int i = 0;
        for (; i < n; q++, i++) {
            void* t = *q;
            if (sceneryEntryIsClosed(t) == 0) {
                sceneryEntryCloseInstant(t, 0);
            }
        }
    }
}

int scriptInstantDoorOpen(int x, int y) {
    void* m = sceneryRootGet();
    void* e;
    if (m == 0) {
        return 0;
    }
    e = sceneryFindEntryByFlags(m, x, y, 0x1000, 0x10);
    if (e == 0) {
        return 0;
    }
    if (sceneryEntryIsOpen(e) && mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 0x21)) {
        return 0;
    }
    mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x21, 0);
    {
        u8* q = mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 4);
        if (q) {
            q[4] = 0;
        }
    }
    sceneryEntryDoorOpenInstant(e, 0);
    e = sceneryFindAtFlagged(m, x, y, 0x800, 0);
    if (e) {
        NotifyOpen(e);
    }
    sceneryRefreshTerrainAfterChange(m, 1);
    unitsRefreshMapPositionsActiveArmies();
    return 1;
}

int scriptInstantDoorClose(int x, int y) {
    void* m = sceneryRootGet();
    void* e;
    if (m == 0) {
        return 0;
    }
    e = sceneryFindEntryByFlags(m, x, y, 0x1000, 0x10);
    if (e == 0) {
        return 0;
    }
    if (sceneryEntryIsClosed(e) && mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 0x21) == 0) {
        return 0;
    }
    mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)y, 0x21);
    {
        u8* q = mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 4);
        if (q) {
            q[4] = q[5];
        }
    }
    sceneryEntryDoorCloseInstant(e, 0);
    e = sceneryFindAtFlagged(m, x, y, 0x800, 0);
    if (e) {
        NotifyClose(e);
    }
    sceneryRefreshTerrainAfterChange(m, 1);
    unitsRefreshMapPositionsActiveArmies();
    return 1;
}

#pragma use_lmw_stmw off
int scriptDoorOpen(int x, int y) {
    void* m = sceneryRootGet();
    void* v;
    void* e;
    if (m == 0) {
        return 0;
    }
    if (lbl_804CB700 & 0x8001) {
        scriptInstantDoorOpen(x, y);
        return 0;
    }
    e = sceneryFindEntryByFlags(m, x, y, 0x1000, 0x10);
    if (e == 0) {
        return 0;
    }
    if (sceneryEntryIsOpen(e) && mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 0x21)) {
        return 0;
    }
    mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x21, 0);
    {
        u8* q = mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 4);
        if (q) {
            q[4] = 0;
        }
    }
    {
        u8** t = mapCellTerrainRecord(&lbl_803EC898, (s8)x, (s8)y);
        if (t) {
#if TARGET_PC
            const char* s = (const char*)fe10_p32(fe10_ld32((u8*)fe10_p32(fe10_ld32((u8*)t + 8)) + 8)); /* terrain record +8 and its +8: BE */
#else
            const char* s = *(const char**)(t[2] + 8);
#endif
            if (s) {
                v = effectSpawnByName(s, eventParentGet());
                if (v) {
                    f32 h = mapGridCellHeightAverage(&lbl_803EC898, (s8)x, (s8)y);
                    effectSetPosition(v, 0.5f + x, 0.5f + y, h);
                }
            }
        }
    }
    procBuildDoorOpenSpawn(e, eventParentGet());
    SceneDirty();
    return 1;
}
#pragma use_lmw_stmw on

int scriptDoorClose(int x, int y) {
    void* m = sceneryRootGet();
    void* e;
    if (m == 0) {
        return 0;
    }
    if (lbl_804CB700 & 0x8001) {
        scriptInstantDoorClose(x, y);
        return 0;
    }
    e = sceneryFindEntryByFlags(m, x, y, 0x1000, 0x10);
    if (e == 0) {
        return 0;
    }
    if (sceneryEntryIsClosed(e) && mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 0x21) == 0) {
        return 0;
    }
    mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)y, 0x21);
    {
        u8* q = mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 4);
        if (q) {
            q[4] = q[5];
        }
    }
    procBuildDoorCloseSpawn(e, eventParentGet());
    SceneDirty();
    return 1;
}

int scriptTBoxOpen(int x, int y) {
    void* m = sceneryRootGet();
    void* e;
    if (m == 0) {
        return 0;
    }
    e = sceneryFindEntryByFlags(m, x, y, 0x200, 0x410);
    if (e == 0) {
        return 0;
    }
    procBuildTBoxSpawn(e, eventParentGet());
    mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x23, 0);
    SceneDirty();
    return 1;
}

int scriptInstantRoofOpen(int x, int y) {
    void* m = sceneryRootGet();
    void* e;
    if (m == 0) {
        return 0;
    }
    e = sceneryFindEntryByFlags(m, x, y, 0x800, 0x10);
    if (e == 0) {
        return 0;
    }
    mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x22, 0);
    NotifyOpen(e);
    sceneryRefreshTerrainAfterChange(m, 1);
    unitsRefreshMapPositionsActiveArmies();
    return 1;
}

int scriptInstantRoofClose(int x, int y) {
    void* m = sceneryRootGet();
    void* e;
    if (m == 0) {
        return 0;
    }
    e = sceneryFindEntryByFlags(m, x, y, 0x800, 0x10);
    if (e == 0) {
        return 0;
    }
    mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)y, 0x22);
    NotifyClose(e);
    sceneryRefreshTerrainAfterChange(m, 1);
    unitsRefreshMapPositionsActiveArmies();
    return 1;
}

int scriptRoofOpen(int x, int y);

int scriptRoofClose(int x, int y);

int scriptBuildInstTorch(int a, int b, int c, int d) {
    if (lbl_804CB700 & 0x8001) {
        d = 0;
    }
    fireSceneryStart(a, b, c, d / 16.666666f, 0);
    if (d == 0) {
        mapUnitsAndFogRefresh(&lbl_803EC898);
        fogBufferRebuild();
    } else {
        SceneDirty();
    }
    return 1;
}

int scriptBuildInstExtinction(int a, int b, int d) {
    if (lbl_804CB700 & 0x8001) {
        d = 0;
    }
    fireSceneryStop(a, b, d / 16.666666f, 0);
    if (d == 0) {
        mapUnitsAndFogRefresh(&lbl_803EC898);
        fogBufferRebuild();
    } else {
        SceneDirty();
    }
    return 1;
}

int scriptBuildInstGetX(int x, int y) {
    void* m = sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    {
        TileEv* e = (TileEv*)sceneryHitElement(m, x, y);
        if (e) {
            return e->x;
        }
    }
    return x;
}

int scriptBuildInstGetY(int x, int y) {
    void* m = sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    {
        TileEv* e = (TileEv*)sceneryHitElement(m, x, y);
        if (e) {
            return e->y;
        }
    }
    return y;
}

int scriptSetMapLamp(int v);

int scriptVisitIn() { return 1; }

int scriptVisitOut(int a, int x, int y) {
    void* m = sceneryRootGet();
    TileEv* e;
    if (m == 0) {
        return 0;
    }
    e = (TileEv*)sceneryFindAtFlagged(m, x, y, 0x40000, 0x10);
    if (e == 0) {
        return 0;
    }
    mapObjFindOrInsert(lbl_803CB770, e->x, (s8)*(u8*)&e->y, 0x24, 0);
    if (lbl_804CB700 & 0x8001) {
        sceneryEntryAnimClampEnd(e);
        return 0;
    }
    sceneryEntryApplyAction(e, eventParentGet(), 0);
    SceneDirty();
    return 1;
}

int scriptSetRoofEnable(int x, int y, int v) {
    void* m = sceneryRootGet();
    u8* e;
    if (m == 0) {
        return 0;
    }
    e = (u8*)sceneryFindEntryByFlags(m, x, y, 0x800, 0x10);
    if (e == 0) {
        return 0;
    }
    if (v) {
        *e &= ~8;
    } else {
        *e |= 8;
    }
    sceneryRefreshTerrainAfterChange(m, 1);
    unitsRefreshMapPositionsActiveArmies();
    return 1;
}

int scriptBuildDestruction(int x, int y);

int scriptSetTerrName(int x, int y, const char* s) {
    if (s && s[0]) {
        u8* q = mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x10, 0);
        q[4] = databaseTerrainIdFind(s);
    } else {
        mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)y, 0x10);
    }
    return 1;
}

int scriptSetTerrData(int x, int y, const char* s) {
    if (s && s[0]) {
        u8* q = mapObjFindOrInsert(lbl_803CB770, (s8)x, (s8)y, 0x11, 0);
        q[4] = databaseTerrainIdFind(s);
    } else {
        mapObjRemoveAt(lbl_803CB770, (s8)x, (s8)y, 0x11);
    }
    {
        void* m = sceneryRootGet();
        if (m) {
            sceneryRefreshTerrainAfterChange(m, 0);
        }
    }
    return 1;
}

void mapCursorProcUpdate(PairProc* p) { mapCursorStartAt(p->a, p->b); }

int scriptShowMapCursor(void* a, void* b) {
    PairProc* q = (PairProc*)procCreate(lbl_80384138, eventParentGet());
    q->a = a;
    q->b = b;
    return 1;
}

int scriptHideMapCursor() {
    nodeTableDestroyByScript(lbl_80384138);
    return 1;
}

int procEffectPlayStep(LoadProc* p) {
    if (lbl_804CB700 & 1) {
        return 0;
    }
    if (effectRecordIsLoaded(p->name)) {
        ObjH* q;
        if (p->b52) {
            q = (ObjH*)effectNodeCreateByNameOnScreen(p->name, 4);
        } else {
            q = (ObjH*)effectNodeCreateByName(p->name, 4);
        }
        if (q) {
            q->d->h4 = p->h50;
            q->d->bC = 1;
            procLeafSpawn(procTreeSpawn(eventParentGet()), q);
        }
        return 0;
    }
    return 1;
}

int scriptEffectPlay(const char* s) {
    if (lbl_804CB700 & 1) {
        return 0;
    }
    {
        u16 id = effectIdAllocate();
#if TARGET_PC
        LoadProc* q = (LoadProc*)procChildSpawnByPriority(lbl_80384158, ((void*)fe10_p32(*(u32*)(scriptVmGetCurrent() + 0x20))));
#else
        LoadProc* q = (LoadProc*)procChildSpawnByPriority(lbl_80384158, *(void**)(scriptVmGetCurrent() + 0x20));
#endif
        strcpy(q->name, s);
        q->h50 = id;
        q->b52 = 0;
        effectRecordPreload(s);
        SceneDirty();
        return id;
    }
}

int scriptEffectPlay2D(const char* s) {
    u16 id = effectIdAllocate();
#if TARGET_PC
    LoadProc* q = (LoadProc*)procChildSpawnByPriority(lbl_80384158, ((void*)fe10_p32(*(u32*)(scriptVmGetCurrent() + 0x20))));
#else
    LoadProc* q = (LoadProc*)procChildSpawnByPriority(lbl_80384158, *(void**)(scriptVmGetCurrent() + 0x20));
#endif
    strcpy(q->name, s);
    q->h50 = id;
    q->b52 = 1;
    effectRecordPreload(s);
    SceneDirty();
    return id;
}

static inline void* ObjGet(u32 id) {
    if (id == 0) {
        return 0;
    }
    if (id >= 0x10000) {
        return 0;
    }
    return effectTaskFindById((u16)id);
}

int scriptEffectPos(u32 id, int x, int y) {
    void* o = ObjGet(id);
    if (o == 0) {
        return 0;
    }
    {
        f32 fx = x;
        f32 fy = y;
        f32 z = 0.0f;
        if (effectIsScreenSpace(o) == 0) {
            fx += 0.5f;
            fy += 0.5f;
            z = mapHeightAt(&lbl_803EC898, fx, fy);
        }
        effectSetPosition(o, fx, fy, z);
    }
    return 1;
}

int scriptEffectXYZ(u32 id, int x, int y, int z) {
    void* o = ObjGet(id);
    if (o == 0) {
        return 0;
    }
    {
        f32 fx = x / 100.0f;
        f32 fy = y / 100.0f;
        f32 fz = z / 100.0f;
        fz += mapHeightAt(&lbl_803EC898, fx, fy);
        effectSetPosition(o, fx, fy, fz);
    }
    return 1;
}

int scriptEffectRotate(u32 id, int a, int b, int c) {
    ObjH* o = (ObjH*)ObjGet(id);
    u8 m[0x30];
    if (o == 0) {
        return 0;
    }
    matrixFromEulerDegrees(m, 1, a, b, c);
    fn_80312344(m, o->d->m68);
    return 1;
}

#pragma use_lmw_stmw off
int scriptEffectUnit(u32 id, int uid, int t, const char* s);
#pragma use_lmw_stmw on

int scriptEffectCamera(u32 id, int v) {
    ObjH* o = (ObjH*)ObjGet(id);
    if (o == 0) {
        return 0;
    }
    o->d->o9C = effectFollowCameraStep;
    effectSetPosition(o, 0.0f, 0.0f, v);
    return 1;
}

int scriptEffectLoop(u32 id, int v);

int scriptEffectCycle(u32 id, int v) {
    ObjH* o = (ObjH*)ObjGet(id);
    if (o == 0) {
        return 0;
    }
    {
        u32* q = &o->d->fl18;
        if (v) {
            if (q) {
                *q |= 0x2000;
            }
        } else {
            if (q) {
                *q &= ~0x2000;
            }
        }
    }
    return 1;
}

int scriptEffectScale(u32 id, int v) {
    void* o = ObjGet(id);
    if (o == 0) {
        return 0;
    }
    effectSetUniformSize(o, v / 100.0f);
    return 1;
}

int scriptEffectSpeed(u32 id, u8 v) {
    ObjH* o = (ObjH*)ObjGet(id);
    if (o == 0) {
        return 0;
    }
    o->d->bF = v;
    return 1;
}

int scriptEffectDepth(u32 id, int v) {
    ObjH* o = (ObjH*)ObjGet(id);
    if (o == 0) {
        return 0;
    }
    o->d->h8 = v;
    return 1;
}

int scriptEffectPriority(u32 id, int v) {
    ObjH* o = (ObjH*)ObjGet(id);
    if (o == 0) {
        return 0;
    }
    if (v < 0) {
        v = 0x98;
    }
    o->d->h6 = v;
    return 1;
}

int scriptEffectDelete(int id) {
    if (id < 0) {
        effectsClearUnkept();
        return 1;
    }
    {
        void* o = ObjGet(id);
        if (o) {
            nodeDestroy(o);
            return 1;
        }
    }
    return 0;
}

int scriptEffectFadeOut(u32 id, int d) {
    void* o = ObjGet(id);
    if (o) {
        effectFadeOutStart(o, d / 16.666666f);
        return 1;
    }
    return 0;
}

int scriptEffectPreLoad(const char* s) {
    if (lbl_804CB700 & 1) {
        return 0;
    }
    effectRecordPreload(s);
    return 1;
}

int scriptIsEffect(int id) {
    if (lbl_804CB700 & 1) {
        return 0;
    }
    if (id < 0) {
        if (effectTasksAnyActive() == 0) {
            return 0;
        }
    } else if (ObjGet(id) == 0) {
        return 0;
    }
    return 1;
}

int scriptEventQuake(int a, int b, int c) {
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    {
        void* q = eventParentGet();
        procMapQuakeSpawn(a, b / 16.666666f, c, q);
    }
    return 1;
}

int scriptEventQuakeStop() {
    procMapQuakeKill();
    return 1;
}

int scriptSetPullCursor(int v) {
    lbl_804CB838 = v ? (lbl_804CB838 & 0xFE) : (lbl_804CB838 | 1);
    return 1;
}

int scriptSetCamSuspend(int v) {
    lbl_804CB838 = v ? (lbl_804CB838 | 4) : (lbl_804CB838 & ~4);
    return 1;
}

int scriptSetCamHold(int v) {
    lbl_804CB838 = v ? (lbl_804CB838 | 8) : (lbl_804CB838 & ~8);
    return 1;
}

int scriptSetOnBtFocus(int v) {
    lbl_804CB838 = v ? (lbl_804CB838 & ~2) : (lbl_804CB838 | 2);
    return 1;
}

int scriptUnitSetFixed(int id, int v) {
    Unit* u = UnitId(id);
    if (u == 0 || u->person == 0) {
        return 0;
    }
    if (v) {
        u->flags |= 1ULL;
    } else {
        u->flags &= ~1ULL;
    }
    return 1;
}

int scriptUnitLooksChange(int id, int v) {
    Unit* u = UnitId(id);
    if (u == 0 || u->person == 0) {
        return 0;
    }
    if (v) {
        if (skillTableHasName(u->skills, lbl_804CA5A8) == 0) {
            skillTableAddByName(u->skills, lbl_804CA5A8, 2, 0);
        }
    } else {
        if (skillTableHasName(u->skills, lbl_804CA5A8)) {
            skillTableRemoveByName(u->skills, lbl_804CA5A8);
            skillTableCompact(u->skills);
        }
    }
    unitAnimStateRebuild(u);
    return 1;
}

int scriptUnitSetHand(int id, int v) {
    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    if (v) {
        ((UX*)u)->h0 |= 0x800;
    } else {
        ((UX*)u)->h0 &= ~0x800;
    }
    OptGet()->b43 = 1;
    return 1;
}

void procPrim2DHideUpdate() { gfxSetGlobalAlpha(0); }

int scriptHidePrim2D(int v) {
    if (v) {
        procCreate(lbl_80384170, eventParentGet());
    } else {
        nodeTableDestroyByScript(lbl_80384170);
    }
    return 1;
}

int scriptGetFukiPosX() {
    int x;
    int y;
    if (unitInfoPanelPos(&x, &y)) {
        return x;
    }
    return 0;
}

int scriptGetFukiPosY() {
    int x;
    int y;
    if (unitInfoPanelPos(&x, &y)) {
        return y;
    }
    return 0;
}

int scriptShowPoint(int x, int y, u8 r, u8 g, u8 b) {
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    {
        PointProc* p = (PointProc*)procCreate(lbl_80384188, eventParentGet());
        p->x = x;
        p->y = y;
        p->r = r;
        p->g = g;
        p->b = b;
    }
    return 1;
}

void mapHideProcInit() {
    MapHide* m = (MapHide*)sceneryRootGet();
    if (m) {
        m->flB4 |= 0x80000000;
    }
}

int scriptMapHide(int d) {
    MapHide* m = (MapHide*)sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    if ((lbl_804CB700 & 0x8001) || d == 0) {
        m->flB4 |= 0x80000000;
    } else {
        fadeOverlayStartMapped(7, d);
        spriteCreateActive(lbl_803841AC, eventParentGet());
        SceneDirty();
    }
    return 1;
}

void mapShowProcInit() {
    MapHide* m = (MapHide*)sceneryRootGet();
    if (m) {
        m->flB4 &= 0x7FFFFFFF;
    }
}

int scriptMapShow(int d) {
    MapHide* m = (MapHide*)sceneryRootGet();
    if (m == 0) {
        return 0;
    }
    if ((lbl_804CB700 & 0x8001) || d == 0) {
        m->flB4 &= 0x7FFFFFFF;
    } else {
        fadeOverlayStartMapped(7, d);
        spriteCreateActive(lbl_803841C8, eventParentGet());
        SceneDirty();
    }
    return 1;
}

#pragma use_lmw_stmw off
int scriptPostEffectStart(int a, s16 b, u8 c, int d) {
    int id;
    int t = d / 16.666666f;
    PfxObj* o;
    if (lbl_804CB700 & 0x8001) {
        t = 0;
    }
    o = (PfxObj*)postEffectCreate(a, eventParentGet());
    if (o) {
        id = effectIdAllocate();
        o->d->h28 = b;
        o->d->b25 = c;
        postEffectFadeToOn(o, t);
        o->id3C = id;
        return (u16)id;
    }
    return 0;
}
#pragma use_lmw_stmw on

int scriptPostEffectStop(int id, int d) {
    int t = d / 16.666666f;
    if (lbl_804CB700 & 0x8001) {
        t = 0;
    }
    if (id < 0) {
        procPostEffectKill();
    } else {
        void* o = postEffectFindByTagNumber(id);
        if (o) {
            postEffectFadeToOff(o, t);
            return 1;
        }
    }
    return 0;
}

u8 scriptGetFragileHP(s8 x, s8 y) {
    u8* q = mapObjFindAt(lbl_803CB770, x, y, 4);
    if (q) {
        return q[4];
    }
    return 0;
}

u8 scriptGetFragileMaxHP(s8 x, s8 y) {
    u8* q = mapObjFindAt(lbl_803CB770, x, y, 4);
    if (q) {
        return q[5];
    }
    return 0;
}

int scriptSetTimeScale(int v) {
    animTimeScaleSet(0.01f * v);
    OptGet()->b44 = 1;
    return 1;
}

int scriptShowHealWindow(int id, int v) {
    Unit* u = UnitId(id);
    if (u == 0) {
        return 0;
    }
    battleInitFromTableWithUnit(lbl_803C8E80, u, -1);
    battleActionPrepare(lbl_803C8E80);
    battleHpChangeFirst(lbl_803C8E80, v);
    eventListEnd(lbl_803C8E80 + 0xDE0);
    useSceneHealStaffCallback(eventParentGet(), 0);
    SceneDirty();
    return 1;
}
}
