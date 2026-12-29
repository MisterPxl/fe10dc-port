#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void procBMapSallyDestroy(void) {
    void* p = procFindByScript(lbl_8037E248);
    if (p) {
        nodeDestroy(p);
    }
}

extern "C" void sallyBackdropShow(void) {
    void* p = procFindByScript(lbl_8037E248);
    if (p) {
        uiWindowsDrawLockInc(outfitModelStash(p));
    }
    p = rectNodeFindByName(lbl_80361F9C + 0x15);
    if (p) {
        procChildCountInc(p);
    }
}

extern "C" void sallyBackdropHide(void) {
    void* p = procFindByScript(lbl_8037E248);
    int t;
    if (p) {
        uiWindowsDrawLockDec(outfitModelRestore(p));
    }
    p = rectNodeFindByName(lbl_80361F9C + 0x15);
    if (p) {
        procChildCountDec(p);
    }
    t = soundMapBgmPrepFind(gameDataCurrentChapterRecord(&lbl_803CAB38));
    if (soundBgmFindByName(t)) {
        soundBgmStartInSlot(0, t, 500.0f);
    }
}

extern "C" int sallyProcIsRunning(void) {
    return procFindByScript(lbl_8037E248) != 0;
}

extern "C" void prepBeginBattleAskOpen(void* parent) {
#if TARGET_PC
    u8* p = askWindowBuild(messageTextResolve(((const char*)fe10_p32(*(u32*)(lbl_804CB554)))));
#else
    u8* p = askWindowBuild(messageTextResolve(*(const char**)lbl_804CB554));
#endif
    p[0x24] = 1;
    menuNodeCreate(p, parent, 0);
}

#if TARGET_PC
extern "C" void fe10_scripts_screen(int screen, int open, const char* label); /* port/mods (lot E3) */
#endif
extern "C" void basesShopTablesLoad(void) {
    char buf[0x48];
#if TARGET_PC
    fe10_scripts_screen(1, 1, 0); /* the preparations process starts (its first file preload) */
#endif
    filePreloadByName(basesRectFileNameByLanguage(baseCardSheetsPreload()), 0x80);
    switch (((u8*)gameDataSettingsPtr(&lbl_803CAB38))[0x11]) {
    case 0:
    case 3:
        strcpy(buf, lbl_80361F9C + 0x26);
        break;
    case 1:
        strcpy(buf, lbl_80361F9C + 0x3a);
        break;
    case 2:
        strcpy(buf, lbl_80361F9C + 0x4e);
        break;
    }
    filePreloadByName(buf, 0x80);
}
