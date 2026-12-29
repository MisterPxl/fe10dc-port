#include "game/names.h"
#include "game/rC_8004BE18/helpbox.h"
#pragma use_lmw_stmw on

/* The two tile coordinates go through s8 accessors: read directly they took
 * r26/r27 with the unit in r28 instead of r27/r28 with the unit in r26. */
static inline s8 rb0(MapThing* r) { return r->b0; }
static inline s8 rb1(MapThing* r) { return r->b1; }

extern "C" int menuBallistaOverlayStart(void) {
    Unit* u;
    u8 v1;
    MapThing* r;
    s8 b1;
    s8 b0;
    ItemData* x;
    u8 v2;
    mapPlaneFill(lbl_803EC898, 6, -1);
    mapPlaneFill(lbl_803EC898, 9, 0);
    mapPlaneSelect(lbl_803EC898, 7);
    r = mapObjFindAt(lbl_803CB770, lbl_803CA870.x11, lbl_803CA870.y12, 7);
    x = itemRecordById(r->b4);
    u = lbl_803CA870.unit;
    b1 = rb1(r);
    b0 = rb0(r);
    v1 = itemMaxRangeWithSkill(x, u);
    v2 = itemMinRangeBase(x, u);
    mapRangeFillFrom(lbl_803EC898, b0, b1, v2, v1);
    mapRangeClipToSide(lbl_803EC898, r->b0, r->b1, r->b3);
    moveLimitViewStart();
    return 0;
}
