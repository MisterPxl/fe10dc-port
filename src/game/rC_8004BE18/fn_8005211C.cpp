#include "game/names.h"
#include "game/rC_8004BE18/helpbox.h"
#pragma use_lmw_stmw on

/* The body is an inline taking the unit from a caller local: written in place,
 * the unit ranked below the lbl_803EC898 address temporary (r30/r31 swapped). */
#define m lbl_803EC898
static inline void body(MenuProc* p, Unit* u) {
    CursorRef* c;
    s8 x;
    s8 y;
    mapPlaneFill(m, 9, 0);
    mapPlaneSelect(m, 6);
    mapMoveCostGridBuildForUnit(m, u);
    mapMoveCostArmyFlagsSet(m, 0);
    mapMoveRangeFloodFill(m, u->x102, u->y103, 200);
    moveLimitViewStart();
    c = p->cursor;
    p->saved = *c;
    if ((x = c->x) < 0 || (y = c->y) < 0 || ((s16*)(m + 0x710e))[x + (y << 6)] < 0) {
        x = u->x102;
        y = u->y103;
    }
    mapCursorSetTilePos(&lbl_803CAB38, x, y);
}

extern "C" void cursorTargetsScanMark(MenuProc* p) {
    Unit* u = lbl_803CA870.unit;
    body(p, u);
}

