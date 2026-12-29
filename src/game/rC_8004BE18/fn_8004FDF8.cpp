#include "game/names.h"
#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuIsActiveBallista(void) {
    Unit* u;
    MapThing* m;
    if (lbl_803CA870.b16) {
        return 3;
    }
    u = lbl_803CA870.unit;
    if (skillTableHasName(u->x12c, lbl_804CA510) == 0) {
        return 3;
    }
    m = mapObjFindAt(lbl_803CB770, u->x102, u->y103, 7);
    if (m == 0) {
        return 3;
    }
    ballistaTargetScan(lbl_803CA870.unit, m);
    if (lbl_803E7320.i0 == 0) {
        return 3;
    }
    return m->b5 == 0 ? 2 : 0;
}

extern "C" const char* menuHelpBallista(void) {
    return messageTextResolve(lbl_804CA278);
}

extern "C" const char* menuCaptionBallista(void) {
    return messageTextResolve(lbl_804CA270);
}

extern "C" int menuAttackRangeOverlayStop(void) {
    moveLimitViewStop();
    return 0x0;
}

extern "C" int menuAttackRangeOverlayStart(void) {
    unitAttackRangeMarkFromTile(lbl_803CA870.unit);
    moveLimitViewStart();
    return 0;
}

extern "C" int menuIsActiveEvilEye(void) {
    if (lbl_803CA870.b16) {
        return 3;
    }
    if (unitHas(lbl_804CA630) == 0) {
        return 3;
    }
    evilEyeTargetsScan(lbl_803CA870.unit);
    return lbl_803E7320.i0 == 0 ? 3 : 0;
}

extern "C" int menuSelectEvilEye(void) {
    actionStateSet(&lbl_803CA870, 0x20);
    return 0x5;
}

extern "C" const char* menuHelpEvilEye(void) {
    return messageTextResolve(lbl_8037D650);
}

extern "C" const char* menuCaptionEvilEye(void) {
    return messageTextResolve(lbl_8037D644);
}
