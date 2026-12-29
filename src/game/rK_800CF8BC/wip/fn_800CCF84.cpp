#include "game/names.h"
/* Near miss from fn_800CCF84.cpp, same declarations.
 * gameControllerModeSwitch: 10 words. Only the mapCursorSetTilePos argument block: the lbl_803CAB38 base
 * should be r3 and 0x4330 r4, but they swap with every spelling tried. */
static inline SaveData* XY(SaveData* s) { return s; }
void gameControllerModeSwitch() {
    ChapReq* r = saveGameBlockAddress();
    fileCachePurgeMem2();
    messageLogClear();
    switch (r->kind) {
    case 0:
        break;
    case 10:
        gameDataSettingsPtr(&lbl_803CAB38)->kind = 1;
        gameDataChapterSet(&lbl_803CAB38, r->chapter);
        unitsChapterResultsReset(&lbl_803CAB38);
    case 4:
    case 9:
        SetState(0xB);
        break;
    case 11:
        mapHeapSetupFromChapter();
        chapterStartInitForGameData();
        saveLoadGameStateFromGlobalStream();
        SetState(0xE);
        break;
    case 5:
    case 6:
    case 7:
        mapHeapSetupFromChapter();
        chapterStartInitForGameData();
        saveLoadGameStateFromGlobalStream();
        SetState(0x14);
        break;
    case 1:
    case 12:
        mapHeapSetupFromChapter();
        chapterStartInitForGameData();
        saveLoadGameStateFromGlobalStream();
        if (basesVisitFlagGet() == 0) {
            unitsResetForChapter();
            SetState(0x11);
        } else {
            mapCursorSetTilePos(lbl_803CAB38.x, lbl_803CAB38.y);
            cameraSnapFocusAndEye();
            SetState(0x18);
        }
        break;
    case 2:
    case 13:
        mapHeapSetupFromChapter();
        chapterStartInitForGameData();
        saveLoadGameStateFromGlobalStream();
        SetState(0x19);
        break;
    case 3:
        r->kind = 4;
        armiesInit();
        SetState(0xB);
        break;
    case 8:
        SetState(0x15);
        break;
    }
    optionsApplyAll(gameDataSettingsPtr(&lbl_803CAB38));
}

