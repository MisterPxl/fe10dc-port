#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" int mapObjTurnTickStep(void* p) {
    mapObjTurnTick(lbl_803CB770, p);
    return 1;
}
