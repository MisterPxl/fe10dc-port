#include "game/names.h"
/* AI: walk to a trap target from a list or the move range, aiPickRockToPush. */
#include "game/rM_8014C9F8/ai.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
#if TARGET_PC
class TF {   /* Wii-layout object (AI target filters): MWCC vptr at +0 */
public:
    uint32_t fe10_vt;
    int check(Unit* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
    int at(Unit* a0, s16 a1, s16 a2) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1, a2); }
};
#else
class TF {
public:
    virtual int check(Unit*);
    virtual int at(Unit*, s16, s16);
};
#endif
struct Vis { void* vt; void* arg; };
extern "C" {
extern u8 lbl_803CB770[];
extern u8 lbl_803E7320[];
extern u8 lbl_80386ED0[];
extern void* lbl_804CA510;
extern int skillTableHasName(void*, void*);
extern int aiTileClosedToArmy2Unit(Unit*, int, int);
extern u16 aiThreatValueAtTile(int, int);
extern int aiMoveLimitHpOrDefault(Unit*);
extern u8* mapObjFindAt(void*, int, int, int);
extern void* sharedItemSlotInit(u8*);
extern u32* itemSlotAttrsPtr(void*);
extern void pairListInit(void*);
extern u8* itemRecordById(int);
extern void mapRangeClipToSide(Map*, int, int, int);

extern u8 lbl_80386EA0[];
extern int unitHasShoveSkill(Unit*);
extern void* mapObjRecordAddressFromBytes(void*);
extern void overlayStampAlongPath(int, int, void*, int, int);
extern Unit* armyUnitRecordFromIndex(u8*);
extern u8 armyRelation(void*, void*);
extern u8* recordListAt(void*, int);
extern int aiScoreTile(Unit*, AiBest*, TF*);


static inline int DirX(u8 d) {
    switch (d) {
    case 1:
        return -1;
    case 2:
        return 1;
    default:
        return 0;
    }
}
static inline int DirY(u8 d) {
    switch (d) {
    case 4:
        return 1;
    case 8:
        return -1;
    default:
        return 0;
    }
}


static inline void Ls(s16* list, Unit* u, Map* m, int& best, int& bx, int& by, int& py, int& cost) {
    
    s16 px;

    for (; (px = list[0]) >= 0; list += 2) {
        py = list[1];
        if (mapObjFindAt(lbl_803CB770, (s8)px, (s8)py, 10)) {
            if (((Map*)&lbl_803EC898)->costS[(s8)px + (s8)py * 0x40] >= 0) {
                if (aiMoveLimitHpOrDefault(u) >= (int)aiThreatValueAtTile((s8)px, (s8)py)) {
                    bx = (s8)px;
                    by = (s8)py;
                    best = (s16)m->cur[(s8)px + (s8)py * 0x40];
                    break;
                }
            }
        }
    }
}
static inline void Sq(Unit* u, Map* m, int& best, int& bx, int& by, int& ux, int& rng, int& x1, int& y, int& x) {
    
    int y1;
    int x0;
    s16 uy;

    uy = u->y;
    ux = u->x;
    rng = unitEffectiveMovement(u);
    x0 = ux - rng;
    if (x0 < lbl_803EC898.x0) {
        x0 = lbl_803EC898.x0;
    }
    y = uy - rng;
    if (y < lbl_803EC898.y0) {
        y = lbl_803EC898.y0;
    }
    x1 = ux + rng;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = uy + rng;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            if (rng >= ABS(ux - x) + ABS(uy - y)) {
                if (((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(u, (s8)x, (s8)y)) {
                    if (((Map*)&lbl_803EC898)->ter[0][(s8)x + (s8)y * 0x40] == 0) {
                        if (mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 10)) {
                            int cost = aiThreatValueAtTile((s8)x, (s8)y);
                            if (aiMoveLimitHpOrDefault(u) >= cost) {
                                if (((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40] < best) {
                                    bx = (s8)x;
                                    by = (s8)y;
                                    best = (s16)m->cur[(s8)x + (s8)y * 0x40];
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
#pragma use_lmw_stmw on
u8 aiPickRockToPush(s16* list, int act) {
    
    Map* m;
    int cost;
    int bx;
    int best;
    int by;
    int ux;
    int rng;
    int x1;
    int y;
    int x;
    Unit* u;
    int py;

    m = &lbl_803EC898;
    u = lbl_803CA870.unit;
    if (unitHasShoveSkill(u) == 0) {
        return lbl_804183F0.done;
    }
    actionStateSet(&lbl_803CA870, act);
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    best = 0x7FFF;
    if (list) {
        Ls(list, u, m, best, bx, by, py, cost);
    } else {
        Sq(u, m, best, bx, by, ux, rng, x1, y, x);
    }
    if (best != 0x7FFF) {
        u8 d = mapObjFindAt(lbl_803CB770, (s8)bx, (s8)by, 10)[3];
        int ax = DirX(d);
        int ay = DirY(d);
        aiStartMove(lbl_803CA870.action, (s8)bx, (s8)by, 0, (s8)(bx + ax), (s8)(by + ay), -1, 0, 0);
    }
    return lbl_804183F0.done;
}
}
