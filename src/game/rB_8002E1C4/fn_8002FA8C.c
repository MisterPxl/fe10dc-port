#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

typedef struct JobData {
    u8 pad[0xe1];
    u8 xe1;
} JobData;

/* stat bonus block filled by unitSupportBonusCollect / unitAffinityBonusFill */
typedef struct StatBonus {
    u8 pad[4];
    s8 atk;
    s8 hit;
    s8 avo;
    s8 crit;
    s8 x8;
    s8 x9;
} StatBonus;

void battleFinalHitCritCompute(BUnit* p, BUnit* q)
{
    p->x448[5] = p->x448[3] - q->x448[4];
    p->x448[8] = p->x448[6] - q->x448[7];
}

void unitSupportBonusCollect(BUnit* p, StatBonus* b, int c);
#if TARGET_PC   /* script mods (port/mods): fe10.battle on_affinity, kind 0 support, 1 chapter */
FE10_PROTO void fe10_scripts_affinity(void* bu, s8* bonus, s32 kind);
#endif

void unitSupportBonusApply(BUnit* p)
{
    StatBonus b;
    b.x9 = 0;
    b.x8 = 0;
    b.crit = 0;
    b.avo = 0;
    b.hit = 0;
    b.atk = 0;
    unitSupportBonusCollect(p, &b, 0);
#if TARGET_PC
    fe10_scripts_affinity(p, &b.atk, 0);
#endif
    p->x448[0] += b.atk;
    p->x448[1] += b.hit;
    p->x448[3] += b.avo;
    p->x448[4] += b.crit;
    p->x448[6] += b.x8;
    p->x448[7] += b.x9;
}


typedef struct GameState {
    u8 pad[0x92];
    u8 x92;
} GameState;
extern GameState lbl_803CAB38;
void unitAffinityBonusFill(StatBonus* b, u8 a, u8 c);

void battleStatsAffinityBonusFill(BUnit* p)
{
    StatBonus b;
    u8 m = lbl_803CAB38.x92;
    u8 c;
    b.x9 = 0;
    b.x8 = 0;
    b.crit = 0;
    b.avo = 0;
    b.hit = 0;
    b.atk = 0;
    c = p->x118;
    unitAffinityBonusFill(&b, (s8)c == -1 ? p->xec->xe1 : c, m);
#if TARGET_PC
    fe10_scripts_affinity(p, &b.atk, 1);
#endif

    p->x448[0] += b.atk;
    p->x448[1] += b.hit;
    p->x448[3] += b.avo;
    p->x448[4] += b.crit;
    p->x448[6] += b.x8;
    p->x448[7] += b.x9;
}

extern u32 lbl_804CB700;
BUnit* unitFindSupportTargetUnit(BUnit* p);
u8 unitTileDistance(BUnit* a, BUnit* b);
int unitSupportIndexOfPerson(BUnit* a, JobData* j);
u8 unitSupportRankAt(BUnit* a, int b);
void unitAddAffinityBonus(BUnit* a, u8 b, StatBonus* s);
void supportBonusHalve(StatBonus* s);

/* support bonus calculation */
void unitSupportBonusCollect(BUnit* p, StatBonus* b, int force)
{
    BUnit* q;
    s8 c;
    u8 r;
    b->x9 = 0;
    b->x8 = 0;
    b->crit = 0;
    b->avo = 0;
    b->hit = 0;
    b->atk = 0;
    if (lbl_804CB700 & 0x10000) return;
    q = unitFindSupportTargetUnit(p);
    if (q != 0) {
        if (force != 0 ||
            (p->xf4 == q->xf4 && !(p->x10c & 0x18) && !(q->x10c & 0x18) && unitTileDistance(p, q) <= 3)) {
            c = unitSupportIndexOfPerson(p, q->xec);
            unitSupportIndexOfPerson(q, p->xec);
            r = unitSupportRankAt(p, c);
            unitAddAffinityBonus(p, r, b);
            unitAddAffinityBonus(q, r, b);
            p->x49c = (u32)q;
        }
    }
    supportBonusHalve(b);
}

extern void* lbl_804CA6AC;
extern void* lbl_804CA63C;
Item* unitAccessoryItemNone(BUnit* p);
ItemData* itemSlotAttrsPtr(Item* it);
int skillTableHasName(void* a, void* b);

void battleFinalHitCritAdjust(BUnit* p, BUnit* q)
{
    Item* it;
    if (p->x108 & 0x200) {
        p->x448[5] /= 2;
        p->x448[8] *= 2;
    }
    if (p->x108 & 0x400) {
        p->x448[0] /= 2;
    }
    if ((q->x110 >> 1) & 7) p->x448[5] = 100;
    if (q->x110 & 1) p->x448[5] = 100;
    if (skillTableHasName(q->x12c, lbl_804CA6AC)) p->x448[8] = 0;
    if (q->item2.data != 0 && (itemSlotAttrsPtr(&q->item2)->flags & 0x10000)) p->x448[8] = 0;
    it = unitAccessoryItemNone(p);
    if (it != 0 && it->data != 0 && (itemSlotAttrsPtr(it)->flags & 0x10000)) p->x448[8] = 0;
    if (skillTableHasName(q->x12c, lbl_804CA63C)) p->x448[8] = 0;
}

/* clamp hit/crit to 0..100 */
void hitAndCritClamp(BUnit* p)
{
    if (p->x448[5] > 100) p->x448[5] = 100;
    if (p->x448[5] < 0) p->x448[5] = 0;
    if (p->x448[8] > 100) p->x448[8] = 100;
    if (p->x448[8] < 0) p->x448[8] = 0;
}

typedef struct DebugFlags {
    u8 flags[0xa0];
    u8 idx;
} DebugFlags;
extern DebugFlags lbl_803C8DA0;
extern BattleState lbl_803C8E80;
int randTwoRollCheck(int hit);
int randPercentCheck(int crit);

/* roll attack result: 0x6e normal hit, 0x6f crit, 0x70 miss */
int combatOutcomeCode(BUnit* p)
{
    u8 f = lbl_803C8DA0.flags[lbl_803C8DA0.idx];
    if (f & 4) return 0x70;
    if (f & 2) return 0x6f;
    if (f & 1) return 0x6e;
    if (p->x480 != 0) {
        p->x480 = 0;
        lbl_803C8E80.flags |= 0x1000;
        return 0x6f;
    }
    if (randTwoRollCheck(p->x448[5]) == 0) return 0x70;
    return randPercentCheck(p->x448[8]) ? 0x6f : 0x6e;
}

