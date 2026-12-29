#include "game/names.h"
/* AI: best attack by trap or map object, aiSearchBestShootTile. */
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
extern void unitsInReachVisit(Vis*, int);
extern u8* recordListAt(void*, int);
extern int aiScoreTile(Unit*, AiBest*, TF*);

static inline u8* Tr(s16 x, s16 y) { return mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 7); }

static inline void Scan(Unit* u, TF* f, void* vt, void* arg, int x, int y, u8* t1, AiBest& cur, AiBest& best) {
    
    int r;
    u8* t2;
    u8 tx;
    u8 ty;
    u8* it;
    int i;
    
                                Vis v;
                                t2 = Tr(x, y);
                                v.vt = vt;
                                v.arg = arg;
                                pairListInit(lbl_803E7320);
                                mapPlaneSelect(&lbl_803EC898, 7);
                                it = itemRecordById(t2[4]);
                                ty = t2[1];
                                tx = t2[0];
                                r = (u8)itemMaxRangeWithSkill(it, u);
                                aiMarkAttackDiamond((s8)tx, (s8)ty, (u8)itemMinRangeBase(it, u), r, 7);
                                mapRangeClipToSide(&lbl_803EC898, (s8)t2[0], (s8)t2[1], t2[3]);
                                unitsInReachVisit(&v, (s8)itemMinRangeBase(it, u));
                                if (*(int*)lbl_803E7320) {
                                    cur.x = x;
                                    cur.y = y;
                                    cur.item = t1[4];
                                    for (i = 0; i < *(int*)lbl_803E7320; i++) {
                                        cur.t = UnitGet(recordListAt(lbl_803E7320, i)[2]);
                                        if (aiScoreTile(u, &cur, f) && cur.score > best.score) {
                                            best = cur;
                                        }
                                    }
                                }
}
#pragma use_lmw_stmw on
u8 aiSearchBestShootTile(void* arg, TF* f, int ac) {
    
    int cost;
    int dy;
    Unit* u;
    int ux;
    int rng;
    int y;
    int x;
    u8* t1;
    Map* m;
    void* vt;
    int x1;
    s16 uy;
    int x0;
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
    vt = lbl_80386ED0;
    for (; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            if (rng >= ABS(ux - x) + ABS(uy - y)) {
                if (((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(u, (s8)x, (s8)y)) {
                    if (((Map*)&lbl_803EC898)->ter[0][(s8)x + (s8)y * 0x40] == 0) {
                        t1 = mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 7);
                        if (t1 && t1[5] && !(*itemSlotAttrsPtr(sharedItemSlotInit(t1)) & 0x200)) {
                            cost = aiThreatValueAtTile((s8)x, (s8)y);
                            if (aiMoveLimitHpOrDefault(u) >= cost && f->at(0, x, y)) {
                                Scan(u, f, vt, arg, x, y, t1, cur, best);
                            }
                        }
                    }
                }
            }
        }
    }
    if (best.t) {
        aiStartMove(lbl_803CA870.action, (s8)best.x, (s8)best.y, best.t, (s8)*(u8*)&best.t->x, best.t->y, (s8)best.item, 0, 0);
        u->b3BC |= best.fl;
        u->h3BE = best.score;
    }
    return lbl_804183F0.done;
}
}
