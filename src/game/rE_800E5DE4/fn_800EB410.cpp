#include "game/names.h"
// Register the event-process classes in their original order.
// Initialized descriptor words and pointers reproduce the data pool at
// 0x80384300; separate statics retain the original base-relative addressing.
extern "C" {
extern char lbl_80366F90[];
extern char lbl_80366FA0[];
extern char lbl_80366FB0[];
extern char lbl_80366FBC[];
extern char lbl_80366FCC[];
extern char lbl_80366FD8[];
extern char lbl_80366FE8[];
extern char lbl_80366FF8[];
extern char lbl_80367004[];
extern char lbl_80367014[];
extern char lbl_80367020[];
extern char lbl_80367030[];
extern char lbl_8036703C[];
extern char lbl_8036704C[];
extern char lbl_80367058[];
extern char lbl_80367064[];
extern char lbl_80367070[];
extern char lbl_804CD990[];
void battleTalkSpawn(void* p);
#if TARGET_PC
FE10_PROTO void kind9NodeSpawn(ptr32<const void>);
#else
void kind9NodeSpawn(void* p);
#endif
void procOnBtCameraSpawn(void* p);
void procOnBtCameraKill();
void procOnBtLightSpawn(void* p);
void procOnBtLightKill();
void sceneFirstUnitAnimPreload(void* p);
void useSceneEventInit(void* p);
void useSceneEventUpdate(void* p);
void useSceneFirstUnitModelFlagClear(void* p);
void useSceneEventEnd(void* p);
void useSceneEventDeadStart(void* p);
void useSceneEventAnimInit(void* p);
void useSceneFaceUnitsInit(void* p);
void useSceneFaceFirstUnitInit(void* p);
void useSceneNamePlatesShow(void* p);
void useSceneEffectSpawnZoomSecondary(void* p);
void useSceneEffectSpawnZoomPrimary(void* p);
void useSceneHealCallbackStep(void* p);
void useSceneEffectSpawnSight(void* p);
void useSceneEffectSpawnZoomPrimaryAlt(void* p);
void useSceneEffectSpawnZoomSecondaryAlt(void* p);
void useSceneEffectSpawnBetween(void* p);
void useSceneNamePlatesShowIfEither(void* p);
void useSceneEventUpdateWithBone(void* p);
void useSceneEffectSpawnBothNumbers(void* p);
void sceneTurnToTargetListCentre(void* p);
void useSceneEffectSpawnFromName(void* p);
void procRunCallbackOnce(void* p);
void rosterGiveSceneObjects(void* p);
#if TARGET_PC
FE10_PROTO void unitAnimsStopForTargets(struct EvProc *);
#else
void unitAnimsStopForTargets();
#endif
void useSceneCallbackOnceStep(void* p);
void useSceneEffectSpawnLightRestore(void* p);
#if TARGET_PC
FE10_PROTO void useSceneLightRestoreDefault(struct EvProc *);
#else
void useSceneLightRestoreDefault();
#endif
void evilEyeEffectSpawnHandler(void* p);
void unitWarpEffectStart(void* p);
void recoveryEffectSpawnHandler(void* p);
void attackEffectSpawnHandler(void* p);
void ballistaSceneStart(void* p);
void ballistaHeadingAndTurnUnits(void* p);
void ballistaHideAndRestoreCursor(void* p);
void ballistaScriptUpdate(void* p);
void ballistaMeasureAndStart(void* p);
void ballistaArrowNearEndCheck(void* p);
void ballistaStep2(void* p);
void ballistaHitReact(void* p);
void onagerSceneStart(void* p);
void onagerAimAndTurnUser(void* p);
void stoneStep(void* p);
void stoneSceneUpdate(void* p);
void stoneMeasureAndStart(void* p);
void stoneSceneEffectUpdate(void* p);
void stoneSceneEntryApply(void* p);
void effectIconFilesPreload();
void namePlatesFadeOut();
void namePlatesActive();
void onBtVaryNodeExists();
void onBtVaryFilesPreload();
void unitProcsAnyActive();
#if TARGET_PC
FE10_PROTO void procFrameWaitAnyKeySpawn(ptr32<const void>, int a);
#else
void procFrameWaitAnyKeySpawn(void* p, int a);
#endif
void procGrowSeqSpawn(void* p);
void nodeTableDestroyByScript(void*);
#if TARGET_PC
/* host: nodeTableDestroyByScript ends the processes whose script has this address: use the scripts of the
   game data (fn_800E5DE4.c and fn_800E7E70.c start them there), not copies of them */
extern unsigned char lbl_80384300[];
#define descriptor000 lbl_80384300
extern unsigned char lbl_80384330[];
#define descriptor030 lbl_80384330
extern unsigned char lbl_803843F8[];
#define descriptor0F8 lbl_803843F8
extern unsigned char lbl_80384428[];
#define descriptor128 lbl_80384428
extern unsigned char lbl_80384488[];
#define descriptor188 lbl_80384488
extern unsigned char lbl_80384530[];
#define descriptor230 lbl_80384530
extern unsigned char lbl_803845B0[];
#define descriptor2B0 lbl_803845B0
extern unsigned char lbl_803846C0[];
#define descriptor3C0 lbl_803846C0
extern unsigned char lbl_80384778[];
#define descriptor478 lbl_80384778
extern unsigned char lbl_803847D0[];
#define descriptor4D0 lbl_803847D0
extern unsigned char lbl_80384898[];
#define descriptor598 lbl_80384898
extern unsigned char lbl_80384980[];
#define descriptor680 lbl_80384980
extern unsigned char lbl_80384A04[];
#define descriptor704 lbl_80384A04
extern unsigned char lbl_80384AB8[];
#define descriptor7B8 lbl_80384AB8
#else
// Original address: 0x80384300.
static void* descriptor000[] =
{
    (void*)0x2003,
    (void*)lbl_80366F90,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x1110,
    (void*)0x200F,
    (void*)useSceneEffectSpawnZoomSecondary,
    (void*)0x0,
    (void*)0x0
};
// Original address: 0x80384330.
static void* descriptor030[] =
{
    (void*)0x2003,
    (void*)lbl_80366FA0,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x200F,
    (void*)onBtVaryFilesPreload,
    (void*)0x200F,
    (void*)effectIconFilesPreload,
    (void*)0x1110,
    (void*)0x200F,
    (void*)useSceneNamePlatesShow,
    (void*)0x200F,
    (void*)useSceneEffectSpawnZoomPrimary,
    (void*)0x2014,
    (void*)onBtVaryNodeExists,
    (void*)0x1E2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x200F,
    (void*)namePlatesFadeOut,
    (void*)0x2014,
    (void*)namePlatesActive,
    (void*)0x631001,
    (void*)0x0,
    (void*)0x2003,
    (void*)lbl_80366FB0,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)onBtVaryFilesPreload,
    (void*)0x200F,
    (void*)effectIconFilesPreload,
    (void*)0x1110,
    (void*)0x200F,
    (void*)useSceneNamePlatesShow,
    (void*)0x200F,
    (void*)useSceneHealCallbackStep,
    (void*)0x2014,
    (void*)onBtVaryNodeExists,
    (void*)0x1E2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x200F,
    (void*)namePlatesFadeOut,
    (void*)0x2014,
    (void*)namePlatesActive,
    (void*)0x631001,
    (void*)0x0
};
// Original address: 0x803843F8.
static void* descriptor0F8[] =
{
    (void*)0x2003,
    (void*)lbl_80366FBC,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x1110,
    (void*)0x200F,
    (void*)useSceneEffectSpawnSight,
    (void*)0x631001,
    (void*)0x0
};
// Original address: 0x80384428.
static void* descriptor128[] =
{
    (void*)0x2003,
    (void*)lbl_80366FCC,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x200F,
    (void*)sceneFirstUnitAnimPreload,
    (void*)0x1110,
    (void*)0x200F,
    (void*)useSceneEventInit,
    (void*)0x201A,
    (void*)useSceneEventUpdate,
    (void*)0x200F,
    (void*)useSceneEffectSpawnSight,
    (void*)0x200F,
    (void*)useSceneFirstUnitModelFlagClear,
    (void*)0x200F,
    (void*)procGrowSeqSpawn,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x631001,
    (void*)0x0
};
// Original address: 0x80384488.
static void* descriptor188[] =
{
    (void*)0x2003,
    (void*)lbl_80366FD8,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)onBtVaryFilesPreload,
    (void*)0x200F,
    (void*)effectIconFilesPreload,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x200F,
    (void*)sceneFirstUnitAnimPreload,
    (void*)0x200F,
    (void*)useSceneFaceUnitsInit,
    (void*)0xA2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x1110,
    (void*)0x200F,
    (void*)useSceneNamePlatesShow,
    (void*)0x200F,
    (void*)useSceneEventInit,
    (void*)0x201A,
    (void*)useSceneEventUpdate,
    (void*)0x200F,
    (void*)useSceneEffectSpawnZoomPrimaryAlt,
    (void*)0x200F,
    (void*)useSceneFirstUnitModelFlagClear,
    (void*)0x2014,
    (void*)onBtVaryNodeExists,
    (void*)0x1E2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x200F,
    (void*)namePlatesFadeOut,
    (void*)0x2014,
    (void*)namePlatesActive,
    (void*)0x200F,
    (void*)procGrowSeqSpawn,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x631001,
    (void*)0x0
};
// Original address: 0x80384530.
static void* descriptor230[] =
{
    (void*)0x2003,
    (void*)lbl_80366FE8,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)onBtVaryFilesPreload,
    (void*)0x200F,
    (void*)effectIconFilesPreload,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x200F,
    (void*)sceneFirstUnitAnimPreload,
    (void*)0x200F,
    (void*)useSceneFaceUnitsInit,
    (void*)0xA2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x1110,
    (void*)0x200F,
    (void*)useSceneEventInit,
    (void*)0x201A,
    (void*)useSceneEventUpdate,
    (void*)0x200F,
    (void*)useSceneEffectSpawnZoomSecondaryAlt,
    (void*)0x200F,
    (void*)useSceneFirstUnitModelFlagClear,
    (void*)0x200F,
    (void*)procGrowSeqSpawn,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x631001,
    (void*)0x0
};
// Original address: 0x803845B0.
static void* descriptor2B0[] =
{
    (void*)0x2003,
    (void*)lbl_80366FF8,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x200F,
    (void*)sceneFirstUnitAnimPreload,
    (void*)0x1110,
    (void*)0xA2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x200F,
    (void*)useSceneEventInit,
    (void*)0x201A,
    (void*)useSceneEventUpdate,
    (void*)0x200F,
    (void*)useSceneEffectSpawnBetween,
    (void*)0x200F,
    (void*)useSceneFirstUnitModelFlagClear,
    (void*)0x200F,
    (void*)procGrowSeqSpawn,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x631001,
    (void*)0x0,
    (void*)0x2003,
    (void*)lbl_80367004,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)onBtVaryFilesPreload,
    (void*)0x200F,
    (void*)effectIconFilesPreload,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x200F,
    (void*)sceneFirstUnitAnimPreload,
    (void*)0x200F,
    (void*)useSceneFaceUnitsInit,
    (void*)0xA2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x1110,
    (void*)0x200F,
    (void*)useSceneNamePlatesShowIfEither,
    (void*)0x200F,
    (void*)useSceneEventInit,
    (void*)0x201A,
    (void*)useSceneEventUpdateWithBone,
    (void*)0x200F,
    (void*)useSceneEffectSpawnBothNumbers,
    (void*)0x200F,
    (void*)useSceneFirstUnitModelFlagClear,
    (void*)0x2014,
    (void*)onBtVaryNodeExists,
    (void*)0x1E2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x200F,
    (void*)namePlatesFadeOut,
    (void*)0x2014,
    (void*)namePlatesActive,
    (void*)0x200F,
    (void*)procGrowSeqSpawn,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x631001,
    (void*)0x0
};
// Original address: 0x803846C0.
static void* descriptor3C0[] =
{
    (void*)0x2003,
    (void*)lbl_80367014,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x200F,
    (void*)procOnBtCameraSpawn,
    (void*)0x100A,
    (void*)0x200F,
    (void*)sceneTurnToTargetListCentre,
    (void*)0x200F,
    (void*)sceneFirstUnitAnimPreload,
    (void*)0x1110,
    (void*)0xA2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x200F,
    (void*)useSceneEventInit,
    (void*)0x201A,
    (void*)useSceneEventUpdate,
    (void*)0x200F,
    (void*)useSceneEffectSpawnFromName,
    (void*)0x200F,
    (void*)useSceneFirstUnitModelFlagClear,
    (void*)0x200F,
    (void*)procRunCallbackOnce,
    (void*)0x200F,
    (void*)procGrowSeqSpawn,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x631001,
    (void*)0x200F,
    (void*)procOnBtCameraKill,
    (void*)0x0,
    (void*)0x2003,
    (void*)lbl_80367020,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x1110,
    (void*)0x200F,
    (void*)rosterGiveSceneObjects,
    (void*)0x200F,
    (void*)unitAnimsStopForTargets,
    (void*)0x0,
    (void*)0x0
};
// Original address: 0x80384778.
static void* descriptor478[] =
{
    (void*)0x2003,
    (void*)lbl_80367030,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)sceneFirstUnitAnimPreload,
    (void*)0x200F,
    (void*)useSceneFaceUnitsInit,
    (void*)0x1110,
    (void*)0x200F,
    (void*)useSceneEventInit,
    (void*)0x201A,
    (void*)useSceneEventUpdate,
    (void*)0x200F,
    (void*)useSceneCallbackOnceStep,
    (void*)0x200F,
    (void*)useSceneFirstUnitModelFlagClear,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x631001,
    (void*)0x0
};
// Original address: 0x803847D0.
static void* descriptor4D0[] =
{
    (void*)0x2003,
    (void*)lbl_8036703C,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)kind9NodeSpawn,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x200F,
    (void*)sceneFirstUnitAnimPreload,
    (void*)0x1110,
    (void*)0x200F,
    (void*)procOnBtLightSpawn,
    (void*)0x200F,
    (void*)procOnBtCameraSpawn,
    (void*)0x200F,
    (void*)useSceneEventInit,
    (void*)0x201A,
    (void*)useSceneEventUpdate,
    (void*)0x200F,
    (void*)useSceneEffectSpawnLightRestore,
    (void*)0x200F,
    (void*)useSceneFirstUnitModelFlagClear,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x200F,
    (void*)useSceneLightRestoreDefault,
    (void*)0x200F,
    (void*)procOnBtCameraKill,
    (void*)0x200F,
    (void*)procOnBtLightKill,
    (void*)0x0,
    (void*)0x2003,
    (void*)lbl_8036704C,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x200F,
    (void*)useSceneFaceFirstUnitInit,
    (void*)0x1110,
    (void*)0x200F,
    (void*)evilEyeEffectSpawnHandler,
    (void*)0x200F,
    (void*)procGrowSeqSpawn,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x0
};
// Original address: 0x80384898.
static void* descriptor598[] =
{
    (void*)0x2003,
    (void*)lbl_80367058,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)useSceneFaceUnitsInit,
    (void*)0x200F,
    (void*)sceneFirstUnitAnimPreload,
    (void*)0xA2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x1110,
    (void*)0x200F,
    (void*)useSceneEventInit,
    (void*)0x201A,
    (void*)useSceneEventUpdate,
    (void*)0x200F,
    (void*)unitWarpEffectStart,
    (void*)0x200F,
    (void*)useSceneFirstUnitModelFlagClear,
    (void*)0x200F,
    (void*)procGrowSeqSpawn,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x631001,
    (void*)0x0,
    (void*)0x2003,
    (void*)lbl_80366FE8,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)onBtVaryFilesPreload,
    (void*)0x200F,
    (void*)effectIconFilesPreload,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x200F,
    (void*)sceneFirstUnitAnimPreload,
    (void*)0x200F,
    (void*)useSceneFaceUnitsInit,
    (void*)0xA2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x1110,
    (void*)0x200F,
    (void*)useSceneEventInit,
    (void*)0x201A,
    (void*)useSceneEventUpdate,
    (void*)0x200F,
    (void*)recoveryEffectSpawnHandler,
    (void*)0x200F,
    (void*)useSceneFirstUnitModelFlagClear,
    (void*)0x200F,
    (void*)procGrowSeqSpawn,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x631001,
    (void*)0x0
};
// Original address: 0x80384980.
static void* descriptor680[] =
{
    (void*)0x2003,
    (void*)lbl_80367064,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)onBtVaryFilesPreload,
    (void*)0x200F,
    (void*)effectIconFilesPreload,
    (void*)0x200F,
    (void*)useSceneEventAnimInit,
    (void*)0x1110,
    (void*)0x1206,
    (void*)0x200F,
    (void*)useSceneNamePlatesShow,
    (void*)0x200F,
    (void*)attackEffectSpawnHandler,
    (void*)0x2014,
    (void*)onBtVaryNodeExists,
    (void*)0x1E2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x200F,
    (void*)namePlatesFadeOut,
    (void*)0x2014,
    (void*)namePlatesActive,
    (void*)0x2014,
    (void*)unitProcsAnyActive,
    (void*)0x200F,
    (void*)battleTalkSpawn,
    (void*)0x200F,
    (void*)useSceneEventDeadStart,
    (void*)0x631001,
    (void*)0x0
};
// Original address: 0x80384A04.
static void* descriptor704[] =
{
    (void*)0x2003,
    (void*)lbl_80367070,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)ballistaSceneStart,
    (void*)0x200F,
    (void*)onBtVaryFilesPreload,
    (void*)0x200F,
    (void*)effectIconFilesPreload,
    (void*)0x1110,
    (void*)0x1206,
    (void*)0x200F,
    (void*)procOnBtCameraSpawn,
    (void*)0x200F,
    (void*)useSceneNamePlatesShow,
    (void*)0x200F,
    (void*)ballistaHeadingAndTurnUnits,
    (void*)0x1E100A,
    (void*)0x200F,
    (void*)ballistaHideAndRestoreCursor,
    (void*)0x201A,
    (void*)ballistaScriptUpdate,
    (void*)0x200F,
    (void*)ballistaMeasureAndStart,
    (void*)0x201A,
    (void*)ballistaArrowNearEndCheck,
    (void*)0x200F,
    (void*)ballistaHitReact,
    (void*)0x1E2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x2014,
    (void*)onBtVaryNodeExists,
    (void*)0x1206,
    (void*)0x200F,
    (void*)ballistaStep2,
    (void*)0x200F,
    (void*)namePlatesFadeOut,
    (void*)0x2014,
    (void*)namePlatesActive,
    (void*)0x631001,
    (void*)0x200F,
    (void*)procOnBtCameraKill,
    (void*)0x0
};
// Original address: 0x80384AB8.
static void* descriptor7B8[] =
{
    (void*)0x2003,
    (void*)lbl_804CD990,
    (void*)0x2004,
    (void*)useSceneEventEnd,
    (void*)0x100A,
    (void*)0x200F,
    (void*)onagerSceneStart,
    (void*)0x1110,
    (void*)0x1206,
    (void*)0x200F,
    (void*)procOnBtCameraSpawn,
    (void*)0x200F,
    (void*)onagerAimAndTurnUser,
    (void*)0x1E100A,
    (void*)0x200F,
    (void*)stoneStep,
    (void*)0x201A,
    (void*)stoneSceneUpdate,
    (void*)0x200F,
    (void*)stoneMeasureAndStart,
    (void*)0x201A,
    (void*)stoneSceneEffectUpdate,
    (void*)0x200F,
    (void*)stoneSceneEntryApply,
    (void*)0x1E2016,
    (void*)procFrameWaitAnyKeySpawn,
    (void*)0x1206,
    (void*)0x631001,
    (void*)0x200F,
    (void*)procOnBtCameraKill,
    (void*)0x0,
    (void*)0x0
};
#endif
void battleEffectTasksDestroyAll() {
    nodeTableDestroyByScript(descriptor000);
    nodeTableDestroyByScript(descriptor030);
    nodeTableDestroyByScript(descriptor0F8);
    nodeTableDestroyByScript(descriptor128);
    nodeTableDestroyByScript(descriptor188);
    nodeTableDestroyByScript(descriptor230);
    nodeTableDestroyByScript(descriptor2B0);
    nodeTableDestroyByScript(descriptor3C0);
    nodeTableDestroyByScript(descriptor478);
    nodeTableDestroyByScript(descriptor4D0);
    nodeTableDestroyByScript(descriptor598);
    nodeTableDestroyByScript(descriptor680);
    nodeTableDestroyByScript(descriptor704);
    nodeTableDestroyByScript(descriptor7B8);
}
}
