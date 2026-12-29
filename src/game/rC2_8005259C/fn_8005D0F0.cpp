#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void prepStatusScreenSpawn(void* p) {
    procLockInc(p);
    procJyokyoSpawn(p);
}

extern "C" void prepStatusScreenEndUnblock(void* p) {
    infoPanelsHide(procLockDec(p));
    nodeUnblock(p);
}

extern "C" void prepConfigModeSpawn(void* p) {
    procLockInc(p);
    procConfigModeSpawn(p);
}

extern "C" void prepConfigModeEndUnblock(void* p) {
    infoPanelsHide(procLockDec(p));
    nodeUnblock(p);
}

extern "C" void prepSaveMenuSpawn(void* p) {
    procLockInc(p);
    lbl_803CAB38.b9c = 2;
    fileMenuSpawnSave(p);
}

extern "C" void prepSaveMenuEndUnblock(void* p) {
    infoPanelsHide(procLockDec(p));
    nodeUnblock(p);
}

extern "C" void prepSallyMaskAndAskOpen(void* p) {
    Spr* r = (Spr*)rectNodeFindByName(lbl_80361F9C + 0x15);
    u8* q;
    const char* str;
    Spr* t;
    if (r == 0 || r->f28 >= 0) {
        rectFadeProcSpawnIn(menuObjectSpawn(lbl_80361F9C + 0x15, p), 4);
    }
    cameraLock();
#if TARGET_PC
    q = askWindowBuild(messageTextResolve(((const char*)fe10_p32(*(u32*)(lbl_804CB554)))));
#else
    q = askWindowBuild(messageTextResolve(*(const char**)lbl_804CB554));
#endif
    q[0x24] = 1;
    menuNodeCreate(q, p, 0);
    str = lbl_80361F9C + 0x128;
    t = uiTaskWindowFindById(p, -0x1000, 0);
    if (t) {
        t->f64 = str;
    }
}

typedef struct Proc50b {
    u8 pad0[0x50];
    u8 b50;
} Proc50b;
extern "C" void prepReturnStepForCommandAlt(Proc50b* p) {
    cameraUnlock();
    switch (lbl_803CA870.b0c) {
    case 0x81:
        procScriptGotoState(p, 0x27);
        break;
    case 0x80:
        procScriptGotoState(p, p->b50);
        break;
    }
}

extern "C" void confirmExitReinforceAlt(void* parent) {
    u8* p = askWindowBuild(messageTextResolve(lbl_8037F790));
    p[0x24] = 1;
    menuNodeCreate(p, parent, 0);
}

extern "C" void prepActionKindStateSelect(void* p) {
    switch (lbl_803CA870.b0c) {
    case 0x81:
        procScriptGotoState(p, 0x26);
        break;
    case 0x80:
        procScriptGotoState(p, 1);
        break;
    }
}

extern "C" void gameControllerRunMode11(void) {
    gameControllerRunStep60(gameControllerSetWord60(0x11));
}

extern "C" void prepListSpawnAfterSlide(void* proc) {
    Spr* s;
    prepListSpawnMode1((void (*)(void*))unitDeployToggle, proc);
    s = uiTaskWindowFindById(proc, -0x1000, 0);
    if (s) {
        uiTaskWindowRemove(proc, s, 0);
    }
}
