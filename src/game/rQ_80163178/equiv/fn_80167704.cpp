#include "game/names.h"
/* aiBuildThreatMap: functionally equal (regs level per tools/check_regs.py; registers differ from the original).  */
/* AI: build the threat grid (g3) of the army hostile to `team`: for every such unit on the map, its
 * strongest melee and strongest ranged weapon are spread over the tiles they can reach this turn,
 * keeping the larger value per tile, then added into g3 (capped at 255). Names guessed. */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
struct ItemInfo { u32 w0; u32 flags; };
extern "C" {
extern char lbl_8036B100[];
void mapPlaneFill(Map*, int, int);
void* heapAllocActive(int, const char*, int);
void DCZeroRange(void*, u32);
void gameHeapFree(void*);
int unitCanUseWeaponItem(Unit*, u8*);
u8 itemMaxRangeWithSkill(u8*, Unit*);
u8 itemSlotMight(Inv*);
ItemInfo* itemSlotAttrsPtr(Inv*);
int unitEffectiveMagic(Unit*);
int unitEffectiveStrength(Unit*);
void aiMarkItemThreatRangeWithSkills(Unit*, Inv*);
s8 unitEffectiveMovement(Unit*);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
}
static inline u8 Rng(Inv* p, Unit* v) { return p->item ? itemMaxRangeWithSkill(p->item, v) : 0; }
static inline BOOL SameP(u8* a, u8* b, int w) { return (u8)armyRelation(a, b) == w; }
template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }

#define SPREAD(W) \
    { \
        int pow; \
        int p8; \
        int t; \
        int vx; \
        int vy; \
        int rng; \
        int x0; \
        int yy; \
        int x1; \
        int y1; \
        int xx; \
        aiBuildMoveRangeOwnArmy(v, 6, -1); \
        p8 = itemSlotMight(W); \
        if (itemSlotAttrsPtr(W)->flags & 0x202) { \
            t = unitEffectiveMagic(v); \
        } else { \
            t = unitEffectiveStrength(v); \
        } \
        pow = (u16)(p8 + t); \
        if (pow != 0) { \
            aiMarkItemThreatRangeWithSkills(v, W); \
            vx = v->x; \
            vy = v->y; \
            rng = Rng(W, v); \
            rng = unitEffectiveMovement(v) + rng; \
            x0 = vx - rng; \
            if (x0 < m->x0) x0 = m->x0; \
            yy = vy - rng; \
            if (yy < m->y0) yy = m->y0; \
            x1 = vx + rng; \
            if (x1 > m->x1 - 1) x1 = m->x1 - 1; \
            y1 = vy + rng; \
            if (y1 > m->y1 - 1) y1 = m->y1 - 1; \
            for (; yy <= y1; yy++) { \
                for (xx = x0; xx <= x1; xx++) { \
                    if (rng >= ABS(vx - xx) + ABS(vy - yy) && m->g4[(s8)xx + (s8)yy * 0x40] != 0) { \
                        u8* q; \
                        int idx = xx + yy * lbl_803EC898.w; \
                        if ((u32)pow > 0xFF) pow = 0xFF; \
                        q = buf + idx; \
                        *q = Max(*q, (u8)pow); \
                        dirty = 1; \
                    } \
                } \
            } \
        } \
    }

extern "C" void aiBuildThreatMap(u8* team) {
/*P*/
    int i;
    int size;
    BOOL dirty;
    int y;
    int x;
    Unit* v;
    Inv* p;
    Inv* a;
    Map* m = &lbl_803EC898;
    u8* buf;
    Inv* b;
/*E*/
    mapPlaneFill(m, 8, 0);
    size = ((s16)(lbl_803EC898.w * m->h) + 0x1F) & ~0x1F;
    buf = (u8*)heapAllocActive(size, lbl_8036B100, 0);
    DCZeroRange(buf, size);
    dirty = 0;
    for (y = m->y0; y <= m->y1 - 1; y++) {
        for (x = m->x0; x <= m->x1 - 1; x++) {
            if (m->ter[0][(s8)x + (s8)y * 0x40]) {
                v = UnitGet(m->ter[0][(s8)x + (s8)y * 0x40]);
                if (SameP(v->team, team, 1) && !(v->flags10C & 0x9D)) {
                    p = v->inv;
                    a = 0;
                    b = 0;
                    for (i = 0; i < 7; i++, p++) {
                        if (!p || !p->item) break;
                        if (unitCanUseWeaponItem(v, p->item)) {
                            if (Rng(p, v) > 1) {
                                if (!b || Rng(p, v) > Rng(b, v) || (Rng(p, v) == Rng(b, v) && itemSlotMight(p) > itemSlotMight(b))) {
                                    b = p;
                                }
                            } else {
                                if (!a || itemSlotMight(p) > itemSlotMight(a)) {
                                    a = p;
                                }
                            }
                        }
                    }
                    if (a || b) {
                        if (a) SPREAD(a)
                        if (b) SPREAD(b)
                        if (dirty) {
                            int yy;
                            int xx;
                            for (yy = m->y0; yy <= m->y1 - 1; yy++) {
                                for (xx = m->x0; xx <= m->x1 - 1; xx++) {
                                    u8* q = &buf[xx + yy * lbl_803EC898.w];
                                    u8 c = *q;
                                    if (c) {
                                        u32 t = c + m->g3[(s8)xx + (s8)yy * 0x40];
                                        if (t > 0xFF) t = 0xFF;
                                        m->g3[(s8)xx + (s8)yy * 0x40] = (u8)t;
                                        *q = 0;
                                    }
                                }
                            }
                            dirty = 0;
                        }
                    }
                }
            }
        }
    }
    gameHeapFree(buf);
}
