#include "game/names.h"
/* Round 23 (r23b), exact: scriptUnitAngleRotate. From equiv/fn_800DA430.cpp with the turn duration `d2` typed u32 (was int;
   found by a local type search): dur and flag go to the original r29/r30. */
/* scriptUnitAngleRotate: functionally equal (regs, 8 of 123 words differ in registers only). Helpers from fn_800D7D74.cpp (exported bodies removed), body from wip/round12.cpp. */
#include "game/rK_800CF8BC/types.h"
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
void unitTurnAnimStart(Unit*, int, u8, void*, f32);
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
u8 eventStateIsBattle();

int scriptSetEventBattle(u8 v);

void muEventInstLateUpdate(void* p);

void muEventInstInit(int a);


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
void unitMoveProcEnsure();


static inline Unit* UnitId(int id) {
    id = (u8)id;
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}
int scriptUnitMoveDelete(int x);


static inline BOOL Has30() {
    return procFindByScript(lbl_80384030) != 0;
}
int scriptIsUnitMove(int x);

int scriptUnitFocusOff();

int scriptUnitFocusOn();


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

int scriptUnitWalkAnim(const char* s);

s16 scriptUnitWalkAnimGet();

int scriptUnitWalkTime(int v);

s16 scriptUnitWalkTimeGet();

int scriptUnitWalkSpeed(int v);

s16 scriptUnitWalkSpeedGet();

int scriptUnitWalkManual(int v);

int scriptUnitRotateAnim(int v);

int scriptUnitFadeIn();

int scriptUnitFadeOut();

int scriptUnitFadeOff();

int scriptSetEventCameraPrec(int v);

int scriptGetMapHeightBase(s8 x, s8 y);

int scriptGetMapHeight(s8 x, s8 y);

int scriptUnitWalkDir(int v);

u16 scriptUnitMoveFlagsGet();

int scriptUnitWaitAnim(const char* s);

s16 scriptUnitWaitAnimGet();

int scriptSetGrid(int v);


#define GLOBSET(name, g) \
    int name(int v) { \
        OptGet(); \
        g = v != 0; \
        return 1; \
    }

int scriptDispos(int a, int b);

int scriptIdispos(int a, int b);

void scriptDisposGetRankGroup(int a);

int scriptDisposAuxiliary(int a);

int scriptDisposGetGroupCenter(int a, int* ox, int* oy);

int scriptIsDispos(int a);

u16 scriptDisposGetCount(int a);

u16 scriptDisposGetUnit(int i);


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
int scriptUnitMoveDir(int id, const char* s);


int scriptUnitMovePos(int id, int ax, int ay);

int scriptUnitMoveParseInt(const char** ps, int def);

int scriptUnitMoveRoute(int id, const char* s);
int scriptUnitSetPos(int id, int x, int y);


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
int scriptUnitSetScale(int id, u8 v);

int scriptUnitSetColor(int id, u8 r, u8 g, u8 b, u8 al);

int scriptUnitSetAnim(int id, const char* s);

int scriptUnitSetAID(int id, const char* s);


#pragma use_lmw_stmw off

int scriptUnitSetOffset(int id, int a, int b, int c);


int scriptUnitAnimEx(int id, int s, int scale, int dur, int x);
#pragma use_lmw_stmw on

int scriptUnitAnimPreLoad(int id, const char* s);

int scriptUnitAnim(int id, int k);

int scriptUnitHide(int id);

int scriptUnitShow(int id);

int scriptUnitDead(int id);

int scriptUnitRunAway(int id);

int scriptUnitWarpOut(int id);

int scriptUnitTackle(int aid, int bid, int d);

int scriptUnitPush(int id, int dir, int d);

void scriptUnitSwapClassThunk(Unit* u);

int scriptInstantUnitTransform(int id, int v);

int scriptUnitTransform(int id, int v);

u8 scriptUnitGetDir(int id);

int scriptUnitGetStrike(int id);

int scriptUnitGetFumble(int id);


static inline void SceneDirty() {
    u8* s = scriptVmGetCurrent();
    s[0x1C] = 1;
}
int scriptUnitReplace(int aid, int bid);

int scriptUnitSetScaleAll(u8 v);

int scriptMapLoad(int a);

int scriptMapFree();

int scriptDisposLoad(void* a);

int scriptDisposFree(void* a);

int scriptMapReload();

int scriptSetOutLink(int v);

int scriptSetSight(int v);


static inline void MapTint(int a, int b, int c, UColor col) {
    mapHazeSet(a, b, c, col);
}

int scriptSetFog(int a, int b, int c, u8 r, u8 g, u8 bl);
int scriptSetWeather(u8 v);

u8 scriptGetWeather();


static inline void ColSet(UColor* d, UColor c) {
    d->r = c.r;
    d->g = c.g;
    d->b = c.b;
    d->a = c.a;
}
int scriptSetAmbient(int i, u8 r, u8 g, u8 b);

int scriptSetDiffuse(int i, u8 r, u8 g, u8 b);

int scriptSetWeatherAlpha(int a, int b, int d);

int scriptSetLisner(int a, int b, int c);

int scriptSetMapCamera(int a, int b, int c);


int scriptInstantSetMapCamera(int a, int b, int c);
int scriptSetMapCameraWeight(int v);

int scriptCreateEventCamera();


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

int scriptSetEventCameraUnit(int a, int v);

int scriptSetEventCameraCurve(int a, void* u);

int scriptStartEventCamera(int a);

int scriptClearEventCamera();

int scriptDeleteEventCamera();

void scriptIsEventCamera();

void procFileCameraInit(EffProc* p);

void procFileCameraEnd(EffProc* p);

void procFileCameraUpdate(EffProc* p);


#pragma use_lmw_stmw off

int scriptFileCameraPlay(const char* name, int x, int y, int z);

#pragma use_lmw_stmw on

static inline BOOL EffBusy() {
    return procFindByScript(lbl_80384110) != 0;
}
int scriptIsFileCamera();

int scriptSetCameraDisp();

int scriptBuildInstAnim(int x, int y, int t);

int scriptBuildInstShow(int x, int y);

int scriptBuildInstHide(int x, int y);

int scriptBuildInstReject(int x, int y, int v);

int scriptBuildInstRejectByName(const char* name, int v);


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
int scriptInstantDoorOpen(int x, int y);

int scriptInstantDoorClose(int x, int y);


#pragma use_lmw_stmw off

int scriptDoorOpen(int x, int y);

#pragma use_lmw_stmw on

int scriptDoorClose(int x, int y);

int scriptTBoxOpen(int x, int y);

int scriptInstantRoofOpen(int x, int y);

int scriptInstantRoofClose(int x, int y);


int scriptRoofOpen(int x, int y);

int scriptRoofClose(int x, int y);
int scriptBuildInstTorch(int a, int b, int c, int d);

int scriptBuildInstExtinction(int a, int b, int d);

int scriptBuildInstGetX(int x, int y);

int scriptBuildInstGetY(int x, int y);


int scriptSetMapLamp(int v);
int scriptVisitIn();

int scriptVisitOut(int a, int x, int y);

int scriptSetRoofEnable(int x, int y, int v);


int scriptBuildDestruction(int x, int y);
int scriptSetTerrName(int x, int y, const char* s);

int scriptSetTerrData(int x, int y, const char* s);

void mapCursorProcUpdate(PairProc* p);

int scriptShowMapCursor(void* a, void* b);

int scriptHideMapCursor();

int procEffectPlayStep(LoadProc* p);

int scriptEffectPlay(const char* s);

int scriptEffectPlay2D(const char* s);


static inline void* ObjGet(u32 id) {
    if (id == 0) {
        return 0;
    }
    if (id >= 0x10000) {
        return 0;
    }
    return effectTaskFindById((u16)id);
}
int scriptEffectPos(u32 id, int x, int y);

int scriptEffectXYZ(u32 id, int x, int y, int z);

int scriptEffectRotate(u32 id, int a, int b, int c);


#pragma use_lmw_stmw off
int scriptEffectUnit(u32 id, int uid, int t, const char* s);
#pragma use_lmw_stmw on

int scriptEffectCamera(u32 id, int v);


int scriptEffectLoop(u32 id, int v);
int scriptEffectCycle(u32 id, int v);

int scriptEffectScale(u32 id, int v);

int scriptEffectSpeed(u32 id, u8 v);

int scriptEffectDepth(u32 id, int v);

int scriptEffectPriority(u32 id, int v);

int scriptEffectDelete(int id);

int scriptEffectFadeOut(u32 id, int d);

int scriptEffectPreLoad(const char* s);

int scriptIsEffect(int id);

int scriptEventQuake(int a, int b, int c);

int scriptEventQuakeStop();

int scriptSetPullCursor(int v);

int scriptSetCamSuspend(int v);

int scriptSetCamHold(int v);

int scriptSetOnBtFocus(int v);

int scriptUnitSetFixed(int id, int v);

int scriptUnitLooksChange(int id, int v);

int scriptUnitSetHand(int id, int v);

void procPrim2DHideUpdate();

int scriptHidePrim2D(int v);

int scriptGetFukiPosX();

int scriptGetFukiPosY();

int scriptShowPoint(int x, int y, u8 r, u8 g, u8 b);

void mapHideProcInit();

int scriptMapHide(int d);

void mapShowProcInit();

int scriptMapShow(int d);


#pragma use_lmw_stmw off

int scriptPostEffectStart(int a, s16 b, u8 c, int d);

#pragma use_lmw_stmw on

int scriptPostEffectStop(int id, int d);

u8 scriptGetFragileHP(s8 x, s8 y);

u8 scriptGetFragileMaxHP(s8 x, s8 y);

int scriptSetTimeScale(int v);

int scriptShowHealWindow(int id, int v);

}

/* ---- from build/tmp/r18egkr/r12b_frag.cpp ---- */
extern "C" {
/* scriptUnitAngleRotate (fn_800D7D74.cpp): 8 words: dur and flag swap r29/r30 */
int scriptUnitAngleRotate(int id, int a, int dur) {
    /*P*/
    int fl;
    u32 d2;
    Unit* u;
/*E*/
    id = (u8)id;
    if (id) {
        u = &lbl_804CB810[id - 1];
    } else {
        u = 0;
    }
    UNIT_CHECK(u)
    d2 = TurnFrames(u, a, dur);
    fl = 0;
    if (TurnSnap(u)) {
        fl |= 1;
    }
    if ((lbl_804CB700 & 0x8001) || d2 == 0) {
        unitTurnAnimStart(u, 0, fl, 0, a);
    } else {
        unitTurnAnimStart(u, d2, fl, Get30(), a);
    }
    return 1;
}

/* scriptUnitRotate (fn_800D7D74.cpp): 16 words: unit, dir and flag rotate */
static inline int fn_800D9FA8_i(int id, int dir, int dur) {

    Unit* u = UnitId(id);
    int a;
    UNIT_CHECK(u)
    switch ((u8)dir) {
    case 4:
        a = 0;
        break;
    case 6:
        a = 0x2D;
        break;
    case 2:
        a = 0x5A;
        break;
    case 10:
        a = 0x87;
        break;
    case 8:
        a = 0xB4;
        break;
    case 9:
        a = 0xE1;
        break;
    case 1:
        a = 0x10E;
        break;
    case 5:
        a = 0x13B;
        break;
    default:
        a = 0;
        break;
    }
    dur = TurnFrames(u, a, dur);
    dir = 0;
    if (TurnSnap(u)) {
        dir |= 1;
    }
    if ((lbl_804CB700 & 0x8001) || dur == 0) {
        unitTurnAnimStart(u, 0, dir, 0, a);
    } else {
        unitTurnAnimStart(u, dur, dir, Get30(), a);
    }
    return 1;
}




/* scriptUnitPosRotate (fn_800D7D74.cpp): 13 words: y and dur swap r28/r30 */
static inline int fn_800DA1FC_i(int id, int x, int dur, int y) {

    Unit* u = UnitId(id);
    UNIT_CHECK(u)
    y = unitHeadingToPoint(u, 0.5f + x, 0.5f + y);
    dur = TurnFrames(u, y, dur);
    x = 0;
    if (TurnSnap(u)) {
        x |= 1;
    }
    if ((lbl_804CB700 & 0x8001) || dur == 0) {
        unitTurnAnimStart(u, 0, x, 0, y);
    } else {
        unitTurnAnimStart(u, dur, x, Get30(), y);
    }
    return 1;
}
}
