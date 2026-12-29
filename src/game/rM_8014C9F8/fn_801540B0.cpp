#include "game/names.h"
/* AI: best attack by trap, aiSearchBestShootTileByReach. */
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
struct Vis { void* vt; void* arg; int pad[2]; };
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
extern void tilesInReachVisit(Vis*, int);
extern void neighbourUnitsOpenVisit(void*, int, int);
extern u8 lbl_80386EC0[];
extern u8 lbl_80386EB0[];
extern u8* recordListAt(void*, int);
extern int aiScoreTile(Unit*, AiBest*, TF*);

static inline u8* Tr(s16 x, s16 y) { return mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 7); }


struct Sc { void* vt; u8* t1; Unit* u; AiBest* cur; };
static inline void Scan(Unit* u, TF* f, void* vt, void* arg, int x, int y, u8* t1, AiBest& cur, AiBest& best, s16& bx, s16& by) {
    
    int r;
    u8* t2;
    u8 tx;
    u8 ty;
    u8* it;
    int i;
    
    Sc s;
    Vis v;
    t2 = Tr(x, y);
    v.vt = lbl_80386EC0;
    v.arg = arg;
    pairListInit(lbl_803E7320);
    mapPlaneSelect(&lbl_803EC898, 7);
    it = itemRecordById(t2[4]);
    ty = t2[1];
    tx = t2[0];
    r = (u8)itemMaxRangeWithSkill(it, u);
    aiMarkAttackDiamond((s8)tx, (s8)ty, (u8)itemMinRangeBase(it, u), r, 7);
    mapRangeClipToSide(&lbl_803EC898, (s8)t2[0], (s8)t2[1], t2[3]);
    tilesInReachVisit(&v, (s8)itemMinRangeBase(it, u));
    if (*(int*)lbl_803E7320) {
        cur.item = t1[4];
        for (i = 0; i < *(int*)lbl_803E7320; i++) {
            u8* q = recordListAt(lbl_803E7320, i);
            int qy;
            int qx;
            cur.x = q[0];
            qx = (s8)cur.x;
            cur.y = q[1];
            qy = (s8)cur.y;
            s.vt = lbl_80386EB0;
            s.t1 = t1;
            s.u = u;
            s.cur = &cur;
            cur.score = 0;
            {
                int w = ((Map*)&lbl_803EC898)->ter[0][qx + qy * 0x40];
                if (w) {
                    ((Filter*)&s)->check(UnitGet(w));
                }
            }
            neighbourUnitsOpenVisit(&s, qx, qy);
            if (cur.score > best.score) {
                bx = x;
                by = y;
                best = cur;
            }
        }
    }
}

#pragma use_lmw_stmw on
u8 aiSearchBestShootTileByReach(void* arg, TF* f, int ac) {
    
    int dy;
    Unit* u;
    s16 bx;
    s16 by;
    int y;
    int x;
    u8* t1;
    int rng;
    Map* m;
    int ndy;
    s16 ux;
    s16 uy;
    int x0;
    int x1;
    int y1;
    
    AiBest cur;
    AiBest best;
    m = &lbl_803EC898;
    u = lbl_803CA870.unit;
    actionStateSet(&lbl_803CA870, ac);
    if (skillTableHasName((u8*)u + 0x12C, lbl_804CA510) == 0) {
        return 0;
    }
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    memset(&cur, 0, 0x10);
    memset(&best, 0, 0x10);
    best.score = 0x80000000;
    best.t = NULL;
    ux = u->x;
    uy = u->y;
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
                        t1 = mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 7);
                        if (t1 && t1[5] && (*itemSlotAttrsPtr(sharedItemSlotInit(t1)) & 0x200)) {
                            int cost = aiThreatValueAtTile((s8)x, (s8)y);
                            if (aiMoveLimitHpOrDefault(u) >= cost && f->at(0, x, y)) {
                                Scan(u, f, 0, arg, x, y, t1, cur, best, bx, by);
                            }
                        }
                    }
                }
            }
        }
    }
    if (best.score != 0x80000000) {
        aiStartMove(lbl_803CA870.action, (s8)bx, (s8)by, 0, (s8)best.x, (s8)best.y, (s8)best.item, 0, 0);
        u->b3BC |= best.fl;
        u->h3BE = best.score;
    }
    return lbl_804183F0.done;
}
}
