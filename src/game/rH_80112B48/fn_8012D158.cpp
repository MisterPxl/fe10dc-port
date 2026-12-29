#include "game/names.h"
/* Update all unit markers with the zoom scale, 8012D158. */
#include "game/rH_80112B48/unit.h"
#include "game/rH_80112B48/map.h"
#pragma auto_inline off
extern "C" {
extern int cameraGetModeValue(void);
extern void* cameraGetActive(void);
extern f32 lerpFloat(f32, f32, f32, f32);
extern void glowBoxReset(void);
extern void glowBoxFinish(void);
extern void unitFigureGlowBoxAdd(Unit*, f32);
extern void armyRelationTableBuild(u8*, int);
extern f32 lbl_804CDD44, lbl_804CDD40, lbl_804CDD48;
void unitsUpdateOnScreenFlags(void) {
    f32 mn;
    f32 mx;
    f32 v;
    u8 tbl[0xb];
    int i;
    mx = 64.0f;
    v = mx;
    mn = 16.0f;
    if (cameraGetModeValue() == 0) {
        u8* c = (u8*)cameraGetActive();
        if (c) {
            v = lerpFloat(mx, mn, 10.0f, *(f32*)(c + 0x18) - 16.0f);
            if (v < mn) v = mn;
            if (v > mx) v = mx;
        }
    }
    glowBoxReset();
    armyRelationTableBuild(tbl, 3);
    for (i = 1; i <= 0xfe; i++) {
        Unit* u = UnitGet(i);
        if (u->person && tbl[u->team[8]]) {
            unitFigureGlowBoxAdd(u, v);
        }
    }
    glowBoxFinish();
}
}
