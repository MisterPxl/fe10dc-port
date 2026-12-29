#include "game/names.h"
#include "game/rK_800CF8BC/types.h"

/* The script command registrar. Generated from commands.txt; see NOTES.md. */
extern char lbl_80366654[];
extern u8 lbl_80384030[];
extern u8 lbl_804CB878[8];

extern "C" {
void scriptRegisterCommand(const char*, void*, int);
void eventRunnerStop(int);
void buildProcsStopAll();
void nodeTableDestroyByScript(u8*);
void battleEffectTasksDestroyAll();
void infoPanelsKillAll();
void effectsClearUnkept();
void talkStateFlagsReset(u8*);
void scriptSetEventBattle(int a);
void scriptUnitMoveDelete(int a);
void scriptIsUnitMove(int a);
void scriptUnitFocusOff();
void scriptUnitFocusOn();
void scriptUnitWalkPush(int a);
void scriptUnitWalkHold(int a);
void scriptUnitWalkReverse(int a);
#if TARGET_PC
FE10_PROTO void scriptUnitWalkAnim(p32arg);
#else
void scriptUnitWalkAnim(int a);
#endif
void scriptUnitWalkTime(int a);
void scriptUnitWalkSpeed(int a);
void scriptUnitWalkGround(int a);
void scriptUnitWalkManual(int a);
void scriptUnitRotateAnim(int a);
void scriptUnitFadeIn();
void scriptUnitFadeOut();
void scriptUnitFadeOff();
void scriptSetEventCameraPrec(int a);
void scriptGetMapHeightBase(int a, int b);
void scriptGetMapHeight(int a, int b);
void scriptUnitWalkDir(int a);
#if TARGET_PC
FE10_PROTO void scriptUnitWaitAnim(p32arg);
#else
void scriptUnitWaitAnim(int a);
#endif
void scriptSetGrid(int a);
void scriptSetCircle(int a);
void scriptSetUnitIcon(int a);
void scriptSetUnitGauge(int a);
void scriptSetUnitMask(int a);
void scriptSetUnitAlways(int a);
void scriptDispos(int a, int b);
void scriptIdispos(int a, int b);
void scriptDisposGetRankGroup(int a);
void scriptDisposAuxiliary(int a);
#if TARGET_PC
FE10_PROTO void scriptDisposGetGroupCenter(int a, p32arg, p32arg);
FE10_PROTO void scriptIsDispos(int);
FE10_PROTO void scriptDisposGetCount(int);
#else
void scriptDisposGetGroupCenter(int a, int b, int c);
void scriptIsDispos();
void scriptDisposGetCount();
#endif
void scriptDisposGetUnit(int a);
#if TARGET_PC
FE10_PROTO void scriptUnitMoveDir(int a, p32arg);
#else
void scriptUnitMoveDir(int a, int b);
#endif
void scriptUnitMovePos(int a, int b, int c);
#if TARGET_PC
FE10_PROTO void scriptUnitMoveRoute(int a, p32arg);
#else
void scriptUnitMoveRoute(int a, int b);
#endif
void scriptUnitSetPos(int a, int b, int c);
void scriptUnitRotate(int a, int b, int c);
void scriptUnitPosRotate(int a, int b, int c, int d);
void scriptUnitAngleRotate(int a, int b, int c);
void scriptUnitSetScale(int a, int b);
void scriptUnitSetColor(int a, int b, int c, int d, int e);
#if TARGET_PC
FE10_PROTO void scriptUnitSetAnim(int a, p32arg);
FE10_PROTO void scriptUnitSetAID(int a, p32arg);
#else
void scriptUnitSetAnim(int a, int b);
void scriptUnitSetAID(int a, int b);
#endif
void scriptUnitSetOffset(int a, int b, int c, int d);
#if TARGET_PC
FE10_PROTO void scriptUnitAnimPreLoad(int a, p32arg);
#else
void scriptUnitAnimPreLoad(int a, int b);
#endif
void scriptUnitAnimEx(int a, int b, int c, int d, int e);
void scriptUnitAnim(int a, int b);
void scriptUnitHide(int a);
void scriptUnitShow(int a);
void scriptUnitDead(int a);
void scriptUnitRunAway(int a);
void scriptUnitWarpOut(int a);
void scriptUnitTackle(int a, int b, int c);
void scriptUnitPush(int a, int b, int c);
void scriptInstantUnitTransform(int a, int b);
void scriptUnitTransform(int a, int b);
void scriptUnitGetDir(int a);
void scriptUnitGetStrike(int a);
void scriptUnitGetFumble(int a);
void scriptUnitReplace(int a, int b);
void scriptUnitSetScaleAll(int a);
void scriptMapLoad(int a);
void scriptMapFree();
void scriptDisposLoad(void* a);
void scriptDisposFree(void* a);
void scriptMapReload();
void scriptSetOutLink(int a);
void scriptSetSight(int a);
void scriptSetFog(int a, int b, int c, int d, int e, int f);
void scriptSetWeather(int a);
void scriptGetWeather();
void scriptSetAmbient(int a, int b, int c, int d);
void scriptSetDiffuse(int a, int b, int c, int d);
void scriptSetWeatherAlpha(int a, int b, int c);
void scriptSetLisner(int a, int b, int c);
void scriptSetMapCamera(int a, int b, int c);
void scriptInstantSetMapCamera(int a, int b, int c);
void scriptCopyMapCamera();
void scriptPastMapCamera();
void scriptInstantPastMapCamera();
void scriptSetMapCameraWeight(int a);
void scriptCreateEventCamera();
void scriptSetEventCameraAt(int a, int b, int c, int d);
void scriptSetEventCameraEye(int a, int b, int c, int d);
void scriptSetEventCameraRot(int a, int b, int c, int d);
void scriptSetEventCameraUnit(int a, int b);
#if TARGET_PC
FE10_PROTO void scriptSetEventCameraCurve(int a, p32arg);
#else
void scriptSetEventCameraCurve(int a, int b);
#endif
void scriptStartEventCamera(int a);
void scriptClearEventCamera();
void scriptDeleteEventCamera();
void scriptIsEventCamera();
#if TARGET_PC
FE10_PROTO void scriptFileCameraPlay(p32arg, int b, int c, int d);
#else
void scriptFileCameraPlay(int a, int b, int c, int d);
#endif
void scriptIsFileCamera();
void scriptSetCameraDisp();
void scriptBuildInstAnim(int a, int b, int c);
void scriptBuildInstShow(int a, int b);
void scriptBuildInstHide(int a, int b);
void scriptBuildInstReject(int a, int b, int c);
#if TARGET_PC
FE10_PROTO void scriptBuildInstRejectByName(p32arg, int b);
#else
void scriptBuildInstRejectByName(int a, int b);
#endif
void scriptInstantDoorOpen(int a, int b);
void scriptInstantDoorClose(int a, int b);
void scriptDoorOpen(int a, int b);
void scriptDoorClose(int a, int b);
void scriptTBoxOpen(int a, int b);
void scriptInstantRoofOpen(int a, int b);
void scriptInstantRoofClose(int a, int b);
void scriptRoofOpen(int a, int b);
void scriptRoofClose(int a, int b);
void scriptBuildInstTorch(int a, int b, int c, int d);
void scriptBuildInstExtinction(int a, int b, int c);
void scriptBuildInstGetX(int a, int b);
void scriptBuildInstGetY(int a, int b);
void scriptSetMapLamp(int a);
void scriptVisitIn();
void scriptVisitOut(int a, int b, int c);
void scriptSetRoofEnable(int a, int b, int c);
void scriptBuildDestruction(int a, int b);
#if TARGET_PC
FE10_PROTO void scriptSetTerrName(int a, int b, p32arg);
FE10_PROTO void scriptSetTerrData(int a, int b, p32arg);
FE10_PROTO void scriptShowMapCursor(p32arg, p32arg);
#else
void scriptSetTerrName(int a, int b, int c);
void scriptSetTerrData(int a, int b, int c);
void scriptShowMapCursor(int a, int b);
#endif
void scriptHideMapCursor();
#if TARGET_PC
FE10_PROTO void scriptEffectPlay(p32arg);
FE10_PROTO void scriptEffectPlay2D(p32arg);
#else
void scriptEffectPlay(int a);
void scriptEffectPlay2D(int a);
#endif
void scriptEffectPos(int a, int b, int c);
void scriptEffectXYZ(int a, int b, int c, int d);
void scriptEffectRotate(int a, int b, int c, int d);
#if TARGET_PC
FE10_PROTO void scriptEffectUnit(int a, int b, int c, p32arg);
#else
void scriptEffectUnit(int a, int b, int c, int d);
#endif
void scriptEffectCamera(int a, int b);
void scriptEffectLoop(int a, int b);
void scriptEffectCycle(int a, int b);
void scriptEffectScale(int a, int b);
void scriptEffectSpeed(int a, int b);
void scriptEffectDepth(int a, int b);
void scriptEffectPriority(int a, int b);
void scriptEffectDelete(int a);
void scriptEffectFadeOut(int a, int b);
#if TARGET_PC
FE10_PROTO void scriptEffectPreLoad(p32arg);
#else
void scriptEffectPreLoad(int a);
#endif
void scriptIsEffect(int a);
void scriptEventQuake(int a, int b, int c);
void scriptEventQuakeStop();
void scriptSetPullCursor(int a);
void scriptSetCamSuspend(int a);
void scriptSetCamHold(int a);
void scriptSetOnBtFocus(int a);
void scriptUnitSetFixed(int a, int b);
void scriptUnitLooksChange(int a, int b);
void scriptUnitSetHand(int a, int b);
void scriptHidePrim2D(int a);
void scriptGetFukiPosX();
void scriptGetFukiPosY();
void scriptShowPoint(int a, int b, int c, int d, int e);
void scriptHidePoint(int a, int b);
void scriptMapHide(int a);
void scriptMapShow(int a);
void scriptUnitRescue(int a, int b);
void scriptUnitDropOff(int a, int b);
void scriptUnitChildSend(int a, int b);
void scriptPostEffectStart(int a, int b, int c, int d);
void scriptPostEffectColor(int a, int b, int c, int d);
void scriptPostEffectStop(int a, int b);
void scriptGetFragileHP(int a, int b);
void scriptGetFragileMaxHP(int a, int b);
void scriptSetTimeScale(int a);
void scriptShowHealWindow(int a, int b);

void mapEventCommandsRegister() {
    scriptRegisterCommand(lbl_80366654 + 0x1B, (void*)scriptUnitFocusOff, 0);
    scriptRegisterCommand(lbl_80366654 + 0x28, (void*)scriptUnitFocusOn, 0);
    scriptRegisterCommand(lbl_80366654 + 0x34, (void*)scriptUnitFadeIn, 0);
    scriptRegisterCommand(lbl_80366654 + 0x3F, (void*)scriptUnitFadeOut, 0);
    scriptRegisterCommand(lbl_80366654 + 0x4B, (void*)scriptUnitFadeOff, 0);
    scriptRegisterCommand(lbl_80366654 + 0x57, (void*)scriptUnitWalkDir, 1);
    scriptRegisterCommand(lbl_80366654 + 0x63, (void*)scriptUnitMoveDir, 2);
    scriptRegisterCommand(lbl_80366654 + 0x6F, (void*)scriptUnitMovePos, 3);
    scriptRegisterCommand(lbl_80366654 + 0x7B, (void*)scriptUnitMoveRoute, 2);
    scriptRegisterCommand(lbl_80366654 + 0x89, (void*)scriptUnitSetPos, 3);
    scriptRegisterCommand(lbl_80366654 + 0x94, (void*)scriptUnitRotate, 3);
    scriptRegisterCommand(lbl_80366654 + 0x9F, (void*)scriptUnitPosRotate, 4);
    scriptRegisterCommand(lbl_80366654 + 0xAD, (void*)scriptUnitAngleRotate, 3);
    scriptRegisterCommand(lbl_80366654 + 0xBD, (void*)scriptIsUnitMove, 1);
    scriptRegisterCommand(lbl_80366654 + 0xC8, (void*)scriptUnitMoveDelete, 1);
    scriptRegisterCommand(lbl_80366654 + 0xD7, (void*)scriptUnitAnimPreLoad, 2);
    scriptRegisterCommand(lbl_80366654 + 0xE7, (void*)scriptUnitAnim, 2);
    scriptRegisterCommand(lbl_80366654 + 0xF0, (void*)scriptUnitAnimEx, 5);
    scriptRegisterCommand(lbl_80366654 + 0xFB, (void*)scriptUnitHide, 1);
    scriptRegisterCommand(lbl_80366654 + 0x104, (void*)scriptUnitShow, 1);
    scriptRegisterCommand(lbl_80366654 + 0x10D, (void*)scriptUnitDead, 1);
    scriptRegisterCommand(lbl_80366654 + 0x116, (void*)scriptUnitRunAway, 1);
    scriptRegisterCommand(lbl_80366654 + 0x122, (void*)scriptUnitWarpOut, 1);
    scriptRegisterCommand(lbl_80366654 + 0x12E, (void*)scriptUnitTackle, 3);
    scriptRegisterCommand(lbl_80366654 + 0x139, (void*)scriptUnitPush, 3);
    scriptRegisterCommand(lbl_80366654 + 0x142, (void*)scriptUnitTransform, 2);
    scriptRegisterCommand(lbl_80366654 + 0x150, (void*)scriptInstantUnitTransform, 2);
    scriptRegisterCommand(lbl_80366654 + 0x165, (void*)scriptDispos, 2);
    scriptRegisterCommand(lbl_80366654 + 0x16D, (void*)scriptIdispos, 2);
    scriptRegisterCommand(lbl_80366654 + 0x176, (void*)scriptIsDispos, 0);
    scriptRegisterCommand(lbl_80366654 + 0x17F, (void*)scriptDisposGetCount, 0);
    scriptRegisterCommand(lbl_80366654 + 0x18E, (void*)scriptDisposGetUnit, 1);
    scriptRegisterCommand(lbl_80366654 + 0x19C, (void*)scriptDisposGetRankGroup, 1);
    scriptRegisterCommand(lbl_80366654 + 0x1AF, (void*)scriptDisposGetGroupCenter, 3);
    scriptRegisterCommand(lbl_80366654 + 0x1C4, (void*)scriptDisposAuxiliary, 1);
    scriptRegisterCommand(lbl_80366654 + 0x1D4, (void*)scriptMapLoad, 1);
    scriptRegisterCommand(lbl_80366654 + 0x1DC, (void*)scriptMapFree, 0);
    scriptRegisterCommand(lbl_80366654 + 0x1E4, (void*)scriptMapReload, 0);
    scriptRegisterCommand(lbl_80366654 + 0x1EE, (void*)scriptDisposLoad, 1);
    scriptRegisterCommand(lbl_80366654 + 0x1F9, (void*)scriptDisposFree, 1);
    scriptRegisterCommand(lbl_80366654 + 0x204, (void*)scriptInstantDoorOpen, 2);
    scriptRegisterCommand(lbl_80366654 + 0x214, (void*)scriptInstantDoorClose, 2);
    scriptRegisterCommand(lbl_80366654 + 0x225, (void*)scriptDoorOpen, 2);
    scriptRegisterCommand(lbl_80366654 + 0x22E, (void*)scriptDoorClose, 2);
    scriptRegisterCommand(lbl_80366654 + 0x238, (void*)scriptInstantRoofOpen, 2);
    scriptRegisterCommand(lbl_80366654 + 0x248, (void*)scriptInstantRoofClose, 2);
    scriptRegisterCommand(lbl_80366654 + 0x259, (void*)scriptRoofOpen, 2);
    scriptRegisterCommand(lbl_80366654 + 0x262, (void*)scriptRoofClose, 2);
    scriptRegisterCommand(lbl_80366654 + 0x26C, (void*)scriptTBoxOpen, 2);
    scriptRegisterCommand(lbl_80366654 + 0x275, (void*)scriptVisitIn, 3);
    scriptRegisterCommand(lbl_80366654 + 0x27D, (void*)scriptVisitOut, 3);
    scriptRegisterCommand(lbl_80366654 + 0x286, (void*)scriptBuildDestruction, 2);
    scriptRegisterCommand(lbl_80366654 + 0x297, (void*)scriptSetTerrName, 3);
    scriptRegisterCommand(lbl_80366654 + 0x2A3, (void*)scriptSetTerrData, 3);
    scriptRegisterCommand(lbl_80366654 + 0x2AF, (void*)scriptSetOutLink, 1);
    scriptRegisterCommand(lbl_80366654 + 0x2BA, (void*)scriptSetSight, 1);
    scriptRegisterCommand(lbl_80366654 + 0x2C3, (void*)scriptSetWeather, 1);
    scriptRegisterCommand(lbl_80366654 + 0x2CE, (void*)scriptGetWeather, 0);
    scriptRegisterCommand(lbl_80366654 + 0x2D9, (void*)scriptSetWeatherAlpha, 3);
    scriptRegisterCommand(lbl_80366654 + 0x2E9, (void*)scriptSetAmbient, 4);
    scriptRegisterCommand(lbl_80366654 + 0x2F4, (void*)scriptSetDiffuse, 4);
    scriptRegisterCommand(lbl_80366654 + 0x2FF, (void*)scriptSetFog, 6);
    scriptRegisterCommand(lbl_80366654 + 0x306, (void*)scriptSetGrid, 1);
    scriptRegisterCommand(lbl_80366654 + 0x30E, (void*)scriptSetCircle, 1);
    scriptRegisterCommand(lbl_80366654 + 0x318, (void*)scriptSetUnitIcon, 1);
    scriptRegisterCommand(lbl_80366654 + 0x324, (void*)scriptSetUnitGauge, 1);
    scriptRegisterCommand(lbl_80366654 + 0x331, (void*)scriptSetUnitMask, 1);
    scriptRegisterCommand(lbl_80366654 + 0x33D, (void*)scriptSetUnitAlways, 1);
    scriptRegisterCommand(lbl_80366654 + 0x34B, (void*)scriptSetEventBattle, 1);
    scriptRegisterCommand(lbl_80366654 + 0x35A, (void*)scriptSetLisner, 3);
    scriptRegisterCommand(lbl_80366654 + 0x364, (void*)scriptSetMapCamera, 3);
    scriptRegisterCommand(lbl_80366654 + 0x371, (void*)scriptInstantSetMapCamera, 3);
    scriptRegisterCommand(lbl_80366654 + 0x385, (void*)scriptCopyMapCamera, 0);
    scriptRegisterCommand(lbl_80366654 + 0x393, (void*)scriptPastMapCamera, 0);
    scriptRegisterCommand(lbl_80366654 + 0x3A1, (void*)scriptInstantPastMapCamera, 0);
    scriptRegisterCommand(lbl_80366654 + 0x3B6, (void*)scriptSetMapCameraWeight, 1);
    scriptRegisterCommand(lbl_80366654 + 0x3C9, (void*)scriptCreateEventCamera, 0);
    scriptRegisterCommand(lbl_80366654 + 0x3DB, (void*)scriptSetEventCameraAt, 4);
    scriptRegisterCommand(lbl_80366654 + 0x3EC, (void*)scriptSetEventCameraEye, 4);
    scriptRegisterCommand(lbl_80366654 + 0x3FE, (void*)scriptSetEventCameraRot, 4);
    scriptRegisterCommand(lbl_80366654 + 0x410, (void*)scriptSetEventCameraUnit, 2);
    scriptRegisterCommand(lbl_80366654 + 0x423, (void*)scriptSetEventCameraCurve, 2);
    scriptRegisterCommand(lbl_80366654 + 0x437, (void*)scriptStartEventCamera, 1);
    scriptRegisterCommand(lbl_80366654 + 0x448, (void*)scriptClearEventCamera, 0);
    scriptRegisterCommand(lbl_80366654 + 0x459, (void*)scriptDeleteEventCamera, 0);
    scriptRegisterCommand(lbl_80366654 + 0x46B, (void*)scriptIsEventCamera, 0);
    scriptRegisterCommand(lbl_80366654 + 0x479, (void*)scriptSetEventCameraPrec, 1);
    scriptRegisterCommand(lbl_80366654 + 0x48C, (void*)scriptShowMapCursor, 2);
    scriptRegisterCommand(lbl_80366654 + 0x49A, (void*)scriptHideMapCursor, 0);
    scriptRegisterCommand(lbl_80366654 + 0x4A8, (void*)scriptEffectPlay, 1);
    scriptRegisterCommand(lbl_80366654 + 0x4B3, (void*)scriptEffectPlay2D, 1);
    scriptRegisterCommand(lbl_80366654 + 0x4C0, (void*)scriptEffectPos, 3);
    scriptRegisterCommand(lbl_80366654 + 0x4CA, (void*)scriptEffectXYZ, 4);
    scriptRegisterCommand(lbl_80366654 + 0x4D4, (void*)scriptEffectRotate, 4);
    scriptRegisterCommand(lbl_80366654 + 0x4E1, (void*)scriptEffectUnit, 4);
    scriptRegisterCommand(lbl_80366654 + 0x4EC, (void*)scriptEffectCamera, 2);
    scriptRegisterCommand(lbl_80366654 + 0x4F9, (void*)scriptEffectScale, 2);
    scriptRegisterCommand(lbl_80366654 + 0x505, (void*)scriptEffectSpeed, 2);
    scriptRegisterCommand(lbl_80366654 + 0x511, (void*)scriptEffectDepth, 2);
    scriptRegisterCommand(lbl_80366654 + 0x51D, (void*)scriptEffectPriority, 2);
    scriptRegisterCommand(lbl_80366654 + 0x52C, (void*)scriptEffectLoop, 2);
    scriptRegisterCommand(lbl_80366654 + 0x537, (void*)scriptEffectCycle, 2);
    scriptRegisterCommand(lbl_80366654 + 0x543, (void*)scriptEffectDelete, 1);
    scriptRegisterCommand(lbl_80366654 + 0x550, (void*)scriptEffectFadeOut, 2);
    scriptRegisterCommand(lbl_80366654 + 0x55E, (void*)scriptEffectPreLoad, 1);
    scriptRegisterCommand(lbl_80366654 + 0x56C, (void*)scriptIsEffect, 1);
    scriptRegisterCommand(lbl_80366654 + 0x575, (void*)scriptFileCameraPlay, 4);
    scriptRegisterCommand(lbl_80366654 + 0x584, (void*)scriptIsFileCamera, 0);
    scriptRegisterCommand(lbl_80366654 + 0x591, (void*)scriptSetCameraDisp, 1);
    scriptRegisterCommand(lbl_80366654 + 0x59F, (void*)scriptMapHide, 1);
    scriptRegisterCommand(lbl_80366654 + 0x5A7, (void*)scriptMapShow, 1);
    scriptRegisterCommand(lbl_80366654 + 0x5AF, (void*)scriptEventQuake, 3);
    scriptRegisterCommand(lbl_80366654 + 0x5BA, (void*)scriptEventQuakeStop, 0);
    scriptRegisterCommand(lbl_80366654 + 0x5C9, (void*)scriptBuildInstShow, 2);
    scriptRegisterCommand(lbl_80366654 + 0x5D7, (void*)scriptBuildInstHide, 2);
    scriptRegisterCommand(lbl_80366654 + 0x5E5, (void*)scriptBuildInstReject, 3);
    scriptRegisterCommand(lbl_80366654 + 0x5F5, (void*)scriptBuildInstRejectByName, 2);
    scriptRegisterCommand(lbl_80366654 + 0x60B, (void*)scriptBuildInstAnim, 3);
    scriptRegisterCommand(lbl_80366654 + 0x619, (void*)scriptSetRoofEnable, 3);
    scriptRegisterCommand(lbl_80366654 + 0x627, (void*)scriptBuildInstTorch, 4);
    scriptRegisterCommand(lbl_80366654 + 0x636, (void*)scriptBuildInstExtinction, 3);
    scriptRegisterCommand(lbl_80366654 + 0x64A, (void*)scriptBuildInstGetX, 2);
    scriptRegisterCommand(lbl_80366654 + 0x658, (void*)scriptBuildInstGetY, 2);
    scriptRegisterCommand(lbl_80366654 + 0x666, (void*)scriptSetMapLamp, 1);
    scriptRegisterCommand(lbl_80366654 + 0x671, (void*)scriptGetMapHeightBase, 2);
    scriptRegisterCommand(lbl_80366654 + 0x682, (void*)scriptGetMapHeight, 2);
    scriptRegisterCommand(lbl_80366654 + 0x68F, (void*)scriptSetPullCursor, 1);
    scriptRegisterCommand(lbl_80366654 + 0x69D, (void*)scriptSetCamSuspend, 1);
    scriptRegisterCommand(lbl_80366654 + 0x6AB, (void*)scriptSetCamHold, 1);
    scriptRegisterCommand(lbl_80366654 + 0x6B6, (void*)scriptSetOnBtFocus, 1);
    scriptRegisterCommand(lbl_80366654 + 0x6C3, (void*)scriptUnitSetFixed, 2);
    scriptRegisterCommand(lbl_80366654 + 0x6D0, (void*)scriptUnitSetScale, 2);
    scriptRegisterCommand(lbl_80366654 + 0x6DD, (void*)scriptUnitSetColor, 5);
    scriptRegisterCommand(lbl_80366654 + 0x6EA, (void*)scriptUnitSetAnim, 2);
    scriptRegisterCommand(lbl_80366654 + 0x6F6, (void*)scriptUnitSetAID, 2);
    scriptRegisterCommand(lbl_80366654 + 0x701, (void*)scriptUnitSetOffset, 4);
    scriptRegisterCommand(lbl_80366654 + 0x70F, (void*)scriptUnitWalkHold, 1);
    scriptRegisterCommand(lbl_80366654 + 0x71C, (void*)scriptUnitWalkPush, 1);
    scriptRegisterCommand(lbl_80366654 + 0x729, (void*)scriptUnitWalkReverse, 1);
    scriptRegisterCommand(lbl_80366654 + 0x739, (void*)scriptUnitWalkAnim, 1);
    scriptRegisterCommand(lbl_80366654 + 0x746, (void*)scriptUnitWalkTime, 1);
    scriptRegisterCommand(lbl_80366654 + 0x753, (void*)scriptUnitWalkSpeed, 1);
    scriptRegisterCommand(lbl_80366654 + 0x761, (void*)scriptUnitWaitAnim, 1);
    scriptRegisterCommand(lbl_80366654 + 0x76E, (void*)scriptUnitWalkGround, 1);
    scriptRegisterCommand(lbl_80366654 + 0x77D, (void*)scriptUnitWalkManual, 1);
    scriptRegisterCommand(lbl_80366654 + 0x78C, (void*)scriptUnitRotateAnim, 1);
    scriptRegisterCommand(lbl_80366654 + 0x79B, (void*)scriptUnitSetScaleAll, 1);
    scriptRegisterCommand(lbl_80366654 + 0x7AB, (void*)scriptUnitLooksChange, 2);
    scriptRegisterCommand(lbl_80366654 + 0x7BB, (void*)scriptUnitSetHand, 2);
    scriptRegisterCommand(lbl_80366654 + 0x7C7, (void*)scriptHidePrim2D, 1);
    scriptRegisterCommand(lbl_80366654 + 0x7D2, (void*)scriptGetFukiPosX, 0);
    scriptRegisterCommand(lbl_80366654 + 0x7DE, (void*)scriptGetFukiPosY, 0);
    scriptRegisterCommand(lbl_80366654 + 0x7EA, (void*)scriptShowPoint, 5);
    scriptRegisterCommand(lbl_80366654 + 0x7F4, (void*)scriptHidePoint, 2);
    scriptRegisterCommand(lbl_80366654 + 0x7FE, (void*)scriptUnitRescue, 2);
    scriptRegisterCommand(lbl_80366654 + 0x809, (void*)scriptUnitDropOff, 2);
    scriptRegisterCommand(lbl_80366654 + 0x815, (void*)scriptUnitChildSend, 2);
    scriptRegisterCommand(lbl_80366654 + 0x823, (void*)scriptUnitGetDir, 1);
    scriptRegisterCommand(lbl_80366654 + 0x82E, (void*)scriptUnitReplace, 2);
    scriptRegisterCommand(lbl_80366654 + 0x83A, (void*)scriptUnitGetStrike, 1);
    scriptRegisterCommand(lbl_80366654 + 0x848, (void*)scriptUnitGetFumble, 1);
    scriptRegisterCommand(lbl_80366654 + 0x856, (void*)scriptPostEffectStart, 4);
    scriptRegisterCommand(lbl_80366654 + 0x866, (void*)scriptPostEffectColor, 4);
    scriptRegisterCommand(lbl_80366654 + 0x876, (void*)scriptPostEffectStop, 2);
    scriptRegisterCommand(lbl_80366654 + 0x885, (void*)scriptGetFragileHP, 2);
    scriptRegisterCommand(lbl_80366654 + 0x892, (void*)scriptGetFragileMaxHP, 2);
    scriptRegisterCommand(lbl_80366654 + 0x8A2, (void*)scriptSetTimeScale, 1);
    scriptRegisterCommand(lbl_80366654 + 0x8AF, (void*)scriptShowHealWindow, 2);
}

void tutorialEffectsReset() {
    eventRunnerStop(0);
    buildProcsStopAll();
    nodeTableDestroyByScript(lbl_80384030);
    battleEffectTasksDestroyAll();
    infoPanelsKillAll();
    effectsClearUnkept();
    talkStateFlagsReset(lbl_804CB878);
}
}
