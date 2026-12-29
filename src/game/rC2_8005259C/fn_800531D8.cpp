#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void moveUnitToCursorSquare(void) {
    GameData* g = &lbl_803CAB38;
    s8 y;
    s8 x;
    y = g->f938;
    x = g->f934;
    moveSessionSetTile(&lbl_803CA870, x, y);
    y = g->f938;
    x = g->f934;
    mapCursorSetTilePos(g, x, y);
}

extern "C" void commandMenuOpenAfterMove(void* p) {
    u8 a = lbl_803CA870.b0c;
    if (a != 0x25 && a != 0x2e) {
        soundSfxStart(lbl_80361B8C + 0x9a, 0.0f);
        procBMapMenuSeqSpawn(p);
    }
}
