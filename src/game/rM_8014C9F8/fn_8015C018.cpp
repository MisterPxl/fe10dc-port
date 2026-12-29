#include "game/names.h"
/* AI: best tile and item over the inventory, aiBreakMoveFindBestTarget and aiBreakMoveFindBestTargetAlt. */
#include "game/rM_8014C9F8/ai.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
extern "C" {
extern int unitCanUseWeaponItemChecked(Unit*, u8*);
extern void aiBuildMoveRangeAnyArmy(Unit*, int, int);
extern void aiMarkAttackDiamondBounds(int, int, u8, u8, int);
extern int aiTileClosedToArmy2Unit(Unit*, int, int);
extern u16 aiThreatValueAtTile(int, int);
extern int aiMoveLimitHpOrDefault(Unit*);
extern int aiTileBonusHalfThunk(Unit*, int, int, int);
extern int surroundingsScore(Unit*, int, int, int);
extern u8 itemSlotMight(Inv*);

static inline int NZ(int v) { return v != 0; }
static inline s16 CostAt(s16 x, s16 y) { return lbl_803EC898.costS[(s8)x + (s8)y * 0x40]; }

static inline void Scan(Unit*& u, Inv* const& p, int& k, Map* const& m, int& best, s16& bx, s16& by, int& bi, int& ux, int& rng, int& x1, int& y, int& x, int& v, s16& uy, int& x0, int& y1) {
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
                            if (m->g4[(s8)x + (s8)y * 0x40]) {
                                u32 t = m->ter[0][(s8)x + (s8)y * 0x40];
                                if (t == 0 || t == u->padFC[0]) {
                                    int cost = aiThreatValueAtTile((s8)x, (s8)y);
                                    if (aiMoveLimitHpOrDefault(u) >= cost) {
                                        v = aiTileBonusHalfThunk(u, (s16)x, (s16)y, 0);
                                        v += surroundingsScore(u, (s16)x, (s16)y, 0);
                                        v -= CostAt(x, y);
                                        v -= aiThreatValueAtTile((s8)(s16)x, (s8)(s16)y) >> 4;
                                        if (v < 0) {
                                            v = 0;
                                        }
                                        {
                                            int s = (u8)itemSlotMight(p) + NZ(v);
                                            if (s > best) {
                                                best = s;
                                                bx = x;
                                                by = y;
                                                bi = k;
                                            }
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
u32 aiBreakMoveFindBestTarget(Unit* u, s16 tx, s16 ty, s16* ox, s16* oy, u8* oi) {
    
    int best;
    int k;
    int ux;
    int rng;
    int x1;
    int y;
    int x;
    int r;
    Map* m;
    s16 bx;
    s16 by;
    int v;
    s16 uy;
    int x0;
    int bi;
    int y1;

    m = &lbl_803EC898;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    best = 0x80000000;
    for (k = 0; k < 7; k++) {
        Inv* p = &u->inv[k];
        if (p == NULL || p->item == NULL) {
            break;
        }
        if (unitCanUseWeaponItem(u, p->item)) {
            mapPlaneFill(m, 7, -1);
            if (p->item != NULL) {
                r = (u8)itemMaxRangeWithSkill(p->item, u);
            } else {
                r = 0;
            }
            aiMarkAttackDiamondBounds(tx, ty, p->item != NULL ? (u8)itemMinRangeBase(p->item, u) : 0, r, 7);
            Scan(u, p, k, m, best, bx, by, bi, ux, rng, x1, y, x, v, uy, x0, y1);
        }
    }
    if (best != 0x80000000) {
        *ox = bx;
        *oy = by;
        *oi = bi;
    }
    return best != 0x80000000;
}
u32 aiBreakMoveFindBestTargetAlt(Unit* u, s16 tx, s16 ty, s16* ox, s16* oy, u8* oi) {
    
    int best;
    int k;
    int ux;
    int rng;
    int x1;
    int y;
    int x;
    int r;
    Map* m;
    s16 bx;
    s16 by;
    int v;
    s16 uy;
    int x0;
    int bi;
    int y1;

    m = &lbl_803EC898;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeAnyArmy(u, 6, -1);
    }
    best = 0x80000000;
    for (k = 0; k < 7; k++) {
        Inv* p = &u->inv[k];
        if (p == NULL || p->item == NULL) {
            break;
        }
        if (unitCanUseWeaponItemChecked(u, p->item)) {
            mapPlaneFill(m, 7, -1);
            if (p->item != NULL) {
                r = (u8)itemMaxRangeWithSkill(p->item, u);
            } else {
                r = 0;
            }
            aiMarkAttackDiamondBounds(tx, ty, p->item != NULL ? (u8)itemMinRangeBase(p->item, u) : 0, r, 7);
            Scan(u, p, k, m, best, bx, by, bi, ux, rng, x1, y, x, v, uy, x0, y1);
        }
    }
    if (best != 0x80000000) {
        *ox = bx;
        *oy = by;
        *oi = bi;
    }
    return best != 0x80000000;
}
}
