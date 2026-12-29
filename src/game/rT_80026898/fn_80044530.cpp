#include "game/names.h"
// Process scripts from 0x80379F58 through 0x8037A1AF. Keeping them as
// separate file statics preserves the original pooled address calculations.
extern "C" {
extern char lbl_80361628[];
extern char lbl_80361638[];
extern char lbl_80361650[];
extern char lbl_8036165C[];
extern char lbl_80361668[];
void mapMainStartSetup();
void unitsRefreshTeamForCurrentArmy();
void unitsStartPhaseReset();
void turnStateSpriteCreate(void* p);
void aiPhaseMainStartForTurn(void* p);
void phaseEndAdvanceToNextArmy();
void phaseCheckAnyUnitOnMap(void* p);
void cursorMoveToArmyHero();
void cursorMoveToLordAtPhaseStart();
#if TARGET_PC
FE10_PROTO void turnHookRun(ptr32<const void>);
#else
void turnHookRun(void* p);
#endif
void chapterConvoyItemsCarryOver();
void chapterChangeUnitFlagsReset();
void chapterAdvance();
void unitsRestoreAllForRestart();
void gameOverReinitArmies();
void soundFadeOutMapAudio();
void mapMusicStep();
#if TARGET_PC
FE10_PROTO void bgmWaitStartUnblock(ptr32<const void>);
FE10_PROTO void bgmWaitEndUnblock(ptr32<const void>);
#else
void bgmWaitStartUnblock(void* p);
void bgmWaitEndUnblock(void* p);
#endif
void cueClear();
void soundFadeOutUnlessFlagSet();
#if TARGET_PC
FE10_PROTO void mapRangeHighlightRefresh(ptr32<const void>);
#else
void mapRangeHighlightRefresh(void* p);
#endif
void cameraStateSave(void* p);
void cameraStateRestore(void* p);
void displayClose();
void mapSceneryRelease(void* p);
void beastTurnTargetsCollect(void* p);
void supportPointsAdjacencyAward();
void turnStartHpChangesCollect(void* p);
void roundStatusCountdownStart(void* p);
void roundStatusCheckNoTick(void* p);
void blessSlotsRegister(void* p);
void equipStaffCureTargetsCollect(void* p);
void mapObjTurnTickStep(void* p);
void heapDestroyCurrent();
void kind3NodeMatchSpawn(void* p);
void kind6NodeMatchSpawn(void* p);
void kind1NodeFlagSpawn(void* p);
void kind2NodeMatchSpawn(void* p);
void gameEndFlagsDispatch();
void unitAnimSystemTeardown();
void scriptMapStep();
void unitsRefreshAnimIfChanged();
void cameraLock();
void mapGroundScrollAdvance();
void procArchieveDispSpawn(void* p);
void procGameOverSpawn(void* p);
void* spriteCreateActive(void*,void*);
void* procCreate(void*,void*);
void gameControllerSetWord60(int);
// 0x80379F58: main process script.
#if TARGET_PC
static FE10_SW mainScript[] =
#else
static void* mainScript[] =
#endif
{
    (void*)0x2003,
    (void*)lbl_80361628,
    (void*)0x2004,
    (void*)soundFadeOutUnlessFlagSet,
    (void*)0x200F,
    (void*)cueClear,
    (void*)0x5100A,
    (void*)0x1001,
    (void*)0x200F,
    (void*)mapMusicStep,
    (void*)0x1100A,
    (void*)0x100C,
    (void*)0x0
};
// 0x80379F8C: child process script.
#if TARGET_PC
static FE10_SW childScript[] =
#else
static void* childScript[] =
#endif
{
    (void*)0x2003,
    (void*)lbl_80361638,
    (void*)0x201A,
    (void*)bgmWaitStartUnblock,
    (void*)0x201A,
    (void*)bgmWaitEndUnblock,
    (void*)0x0
};
// 0x80379FA8: parent process script.
#if TARGET_PC
static FE10_SW parentScript[] =
#else
static void* parentScript[] =
#endif
{
    (void*)0x2003,
    (void*)lbl_80361650,
    (void*)0x54911001,
    (void*)0x100A,
    (void*)0x200F,
    (void*)mapMainStartSetup,
    (void*)0x200F,
    (void*)scriptMapStep,
    (void*)0x200F,
    (void*)unitsRefreshAnimIfChanged,
    (void*)0x200F,
    (void*)cursorMoveToArmyHero,
    (void*)0x1001,
    (void*)0x2025,
    (void*)lbl_8036165C,
    (void*)0x2012,
    (void*)kind3NodeMatchSpawn,
    (void*)0x2012,
    (void*)kind2NodeMatchSpawn,
    (void*)0x2012,
    (void*)kind1NodeFlagSpawn,
    (void*)0x2012,
    (void*)gameEndFlagsDispatch,
    (void*)0x200F,
    (void*)phaseCheckAnyUnitOnMap,
    (void*)0x200F,
    (void*)mapGroundScrollAdvance,
    (void*)0x200F,
    (void*)cursorMoveToLordAtPhaseStart,
    (void*)0x200F,
    (void*)turnHookRun,
    (void*)0x100A,
    (void*)0x1206,
    (void*)0x200F,
    (void*)unitsRefreshTeamForCurrentArmy,
    (void*)0x200F,
    (void*)cameraStateSave,
    (void*)0x2012,
    (void*)blessSlotsRegister,
    (void*)0x2012,
    (void*)equipStaffCureTargetsCollect,
    (void*)0x2012,
    (void*)roundStatusCountdownStart,
    (void*)0x2012,
    (void*)beastTurnTargetsCollect,
    (void*)0x2012,
    (void*)turnStartHpChangesCollect,
    (void*)0x2012,
    (void*)supportPointsAdjacencyAward,
    (void*)0x2012,
    (void*)mapObjTurnTickStep,
    (void*)0x200F,
    (void*)cameraStateRestore,
    (void*)0x100A,
    (void*)0x200F,
    (void*)mapRangeHighlightRefresh,
    (void*)0x200F,
    (void*)cursorMoveToLordAtPhaseStart,
    (void*)0x1206,
    (void*)0x2025,
    (void*)lbl_80361668,
    (void*)0x2012,
    (void*)kind6NodeMatchSpawn,
    (void*)0x41001,
    (void*)0x200F,
    (void*)turnStateSpriteCreate,
    (void*)0x100A,
    (void*)0x200F,
    (void*)aiPhaseMainStartForTurn,
    (void*)0x100A,
    (void*)0x2012,
    (void*)roundStatusCheckNoTick,
    (void*)0x200F,
    (void*)unitsStartPhaseReset,
    (void*)0x51001,
    (void*)0x200F,
    (void*)phaseEndAdvanceToNextArmy,
    (void*)0x100C,
    (void*)0x11001,
    (void*)0x2025,
    (void*)lbl_80361628,
    (void*)0x200F,
    (void*)procArchieveDispSpawn,
    (void*)0x100A,
    (void*)0x16120B,
    (void*)0x200F,
    (void*)chapterConvoyItemsCarryOver,
    (void*)0x200F,
    (void*)chapterAdvance,
    (void*)0x200F,
    (void*)chapterChangeUnitFlagsReset,
    (void*)0x200F,
    (void*)soundFadeOutMapAudio,
    (void*)0x6100C,
    (void*)0x21001,
    (void*)0x2025,
    (void*)lbl_80361628,
    (void*)0x200F,
    (void*)unitsRestoreAllForRestart,
    (void*)0x200F,
    (void*)soundFadeOutMapAudio,
    (void*)0x17120B,
    (void*)0x6100C,
    (void*)0x31001,
    (void*)0x200F,
    (void*)cameraLock,
    (void*)0x28100A,
    (void*)0x2025,
    (void*)lbl_80361628,
    (void*)0x200F,
    (void*)procGameOverSpawn,
    (void*)0x200F,
    (void*)gameOverReinitArmies,
    (void*)0x100A,
    (void*)0x1C120B,
    (void*)0x61001,
    (void*)0x200F,
    (void*)mapSceneryRelease,
    (void*)0x100A,
    (void*)0x200F,
    (void*)unitAnimSystemTeardown,
    (void*)0x200F,
    (void*)displayClose,
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x200F,
    (void*)heapDestroyCurrent,
    (void*)0x200F,
    (void*)heapDestroyCurrent,
    (void*)0x0
};
#if TARGET_PC
extern char lbl_80379F58[];
extern char lbl_80379FA8[];
#endif
void mapMainSpawn(void* parent) {
#if TARGET_PC
    /* Start from the window objects: other code looks the parent up with
       Proc_Find(lbl_80379FA8), which never matches a host copy. */
    (void)mainScript; (void)childScript; (void)parentScript;
    spriteCreateActive(lbl_80379F58 + 0x34, procCreate(lbl_80379F58, spriteCreateActive(lbl_80379FA8, parent)));
#else
    spriteCreateActive(childScript, procCreate(mainScript, spriteCreateActive(parentScript, parent)));
#endif
    gameControllerSetWord60(0x13);
}
}
