#include "game/names.h"
/* AI: lowest-HP target search by name, aiSpecialAstartePrtHeal and aiSpecialAstartePrtHealSp. */
#include "game/rM_8014C9F8/ai.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
#if TARGET_PC
/* AI script command: big-endian data like AiCmd (equiv/fn_80158CA0.cpp): y = PID name, z = IID name */
struct Cmd { FE10_BES32 op, a, b, c, d; FE10_BE32 fl; FE10_BE32 x; FE10_BP32(const char) y; FE10_BE32 z; };
#else
struct Cmd { int op, a, b, c, d; u32 fl; u32 x; const char* y; u32 z; };
#endif
#if TARGET_PC   /* person record +0: 32-bit PID pointer */
#define PIDNAME(v) ((const char*)fe10_p32(*(u32*)(void*)(v)->person))
#else
#define PIDNAME(v) (*(const char**)(v)->person)
#endif
extern "C" {
#if TARGET_PC
extern FE10_PROTO u8* itemRecordByName(p32arg);
#else
extern u8* itemRecordByName(u32);
#endif
extern u8 itemMinRangeByte(u8*, Unit*);
extern u8 itemMaxRange(u8*, Unit*);
extern u8 armyRelation(void*, void*);
extern int fn_80291188(const char*, const char*);
extern int aiMoveLimitHpOrDefault(Unit*);
extern s16 unitEffectiveMaxHp(Unit*);
extern BOOL aiBestAttackTileSearch(Unit*, Unit*, u32, u8, u8, s16*, s16*);


static inline u32 IsFoeT(Unit* a, Unit* b) { return (u8)armyRelation(a->team, b->team) == 1; }
int aiSpecialAstartePrtHeal(Unit* u, Cmd* c) {
    
    u8 mx;
    u8 mn;
    Unit* v;
    int bp;
    Unit* bv;
    int ux;
    int rng;
    int x1;
    int y;
    int x;
    u8* it;
    s16 bx;
    int uy;
    int x0;
    int y1;

    s16 ox, oy;
    s16 by;
    Map* m = &lbl_803EC898;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    bp = 100;
    bv = 0;
    it = itemRecordByName(c->z);
    mn = itemMinRangeByte(it, u);
    mx = itemMaxRange(it, u);
    uy = u->y;
    ux = u->x;
    rng = mx + unitEffectiveMovement(u);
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
                int t = ((Map*)&lbl_803EC898)->ter[0][(s8)x + (s8)y * 0x40];
                if (t) {
                    v = UnitGet(t);
                    if (v != u) {
                        if ((lbl_804183F0.flags & 4) || !IsFoeT(u, v)) {
                            if (fn_80291188(PIDNAME(v), c->y) == 0) {
                                if (aiBestAttackTileSearch(u, v, (u16)aiMoveLimitHpOrDefault(u), mn, mx, &ox, &oy)) {
                                    s16 mh = unitEffectiveMaxHp(v);
                                    int pct = 100.0f * (f32)(s8)v->hp / (f32)mh;
                                    if ((u8)pct < 100 && (u8)pct <= (u8)bp) {
                                        bp = pct;
                                        bx = ox;
                                        by = oy;
                                        bv = v;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (bv) {
        aiStartMove(0x57, (s8)bx, (s8)by, bv, bv->x, (s8)*(u8*)&bv->y, -1, 0, 0);
    }
    return 0;
}
int aiSpecialAstartePrtHealSp(Unit* u, Cmd* c) {
    
    u8 mx;
    u8 mn;
    Unit* v;
    int bp;
    Unit* bv;
    int ux;
    int rng;
    int x1;
    int y;
    int x;
    u8* it;
    s16 bx;
    int uy;
    int x0;
    int y1;

    s16 ox, oy;
    s16 by;
    Map* m = &lbl_803EC898;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    bp = 100;
    bv = 0;
    it = itemRecordByName(c->z);
    mn = itemMinRangeByte(it, u);
    mx = itemMaxRange(it, u);
    uy = u->y;
    ux = u->x;
    rng = mx + unitEffectiveMovement(u);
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
                int t = ((Map*)&lbl_803EC898)->ter[0][(s8)x + (s8)y * 0x40];
                if (t) {
                    v = UnitGet(t);
                    if (v != u) {
                        if ((lbl_804183F0.flags & 4) || !IsFoeT(u, v)) {
                            if (fn_80291188(PIDNAME(v), c->y) == 0) {
                                if (aiBestAttackTileSearch(u, v, (u16)aiMoveLimitHpOrDefault(u), mn, mx, &ox, &oy)) {
                                    s16 mh = unitEffectiveMaxHp(v);
                                    int pct = 100.0f * (f32)(s8)v->hp / (f32)mh;
                                    if ((u8)pct <= 50 && (u8)pct <= (u8)bp) {
                                        bp = pct;
                                        bx = ox;
                                        by = oy;
                                        bv = v;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (bv) {
        aiStartMove(0x58, (s8)bx, (s8)by, bv, bv->x, (s8)*(u8*)&bv->y, -1, 0, 0);
    }
    return 0;
}
}
