#include "game/names.h"
#include "game/rT_80026898/types.h"

/* Battle setup. A Spec names one combatant: the unit, its tile, and either an
 * inventory index or an explicit weapon. */
struct ItemD { u32 x0; u32 flags; };
typedef struct BU {
    Unit u;
    u8 pad3f4[0x4a0 - 0x3f4];
} BU;
struct Battle {
    BU a;     /* 0x000 */
    BU b;     /* 0x4A0 */
    BU c;     /* 0x940 */
    u8 log[0x15e4 - 0xde0]; /* 0xDE0 */
    u8 f15e4;
    u8 pad15e5[3];
    int f15e8;
    u32 f15ec;
    u32 f15f0;
    u32 f15f4;
    u32 f15f8;
    s8 f15fc;
    u8 pad15fd[0x1604 - 0x15fd];
    u8 f1604;
};
#if TARGET_PC
struct Spec {
    FE10_P32(Unit) u;
    s8 x, y;
    s8 idx;
    u8 f7;
    FE10_P32(Slot) item;
    u8 fc;
    u8 fd, fe, ff;
};
#else
struct Spec {
    Unit* u;
    s8 x, y;
    s8 idx;
    u8 f7;
    Slot* item;
    u8 fc;
    u8 fd, fe, ff;
};
#endif
struct Pos { s8 x, y; u8 pad[2]; u8 f4, f5; };
extern u8 lbl_803EC898[];
extern void* lbl_804CA510;
extern "C" {
void battleFieldsReset(BU* p);
void eventClearBuffer(void* log);
void battleUnitCopy(BU* p, Unit* u);
void unitStandInInit(BU* p);
void unitSetTilePosition(BU* p, s8 x, s8 y);
void mapPlaneSelect(void* m, int n);
void mapRangeFillFrom(void* m, s8 x, s8 y, int a, int b);
#if TARGET_PC
FE10_PROTO void mapRangeFillThroughObjects(void* m, s8 x, s8 y, p32arg, p32arg);
#else
void mapRangeFillThroughObjects(void* m, s8 x, s8 y, int a, int b);
#endif
void weaponSlotSetByRange(BU* p, int dist, s8 idx);
void weaponSlotSet(BU* p, s8 idx);
void weaponSlotsSetAndCopy(BU* p, Slot* it);
ItemD* itemSlotAttrsPtr(Slot* it);
int skillTableHasName(void* list, void* key);
Slot* battleUnitUsableWeaponSlotOrDefault(BU* p);
void itemSlotClear(Slot* it);
void equipClearIfFlagged(BU* a, BU* b);
void battleWeaponSlotFixForRange(BU* a, int d);
void equipClearIfFlaggedAlt(BU* a, BU* b);
void battleTerrainBonusSet(BU* p);
void battleStatsPrepare(Battle* b, BU* a, BU* d, int k);
void unitSetHp(BU* p, int n);
u8 mapCellTerrainGroup(void* m, s8 x, s8 y);

static inline void reset(Battle* b) {
    battleFieldsReset(&b->a);
    battleFieldsReset(&b->b);
    battleFieldsReset(&b->c);
    eventClearBuffer(b->log);
    b->f15e8 = 0;
    b->f15ec = 0;
    b->f15f0 = 0;
    b->f15f4 = 0;
    b->f15f8 = 0;
    b->f15fc = -1;
    b->f1604 = 0;
}

static inline void useItem(Battle* b, Slot* it) {
    weaponSlotsSetAndCopy(&b->a, it);
    if ((itemSlotAttrsPtr(it)->flags & 0x4000) && skillTableHasName(b->a.u.x12c, lbl_804CA510)) {
        b->f15ec |= 0x200;
        itemSlotClear(battleUnitUsableWeaponSlotOrDefault(&b->b));
    }
    equipClearIfFlagged(&b->b, &b->a);
}

void battleInitFromBlocks(Battle* b, const Spec& sa, const Spec& sd) {
    reset(b);
    battleUnitCopy(&b->a, sa.u);
    battleUnitCopy(&b->b, sd.u);
    unitSetTilePosition(&b->a, sa.x, sa.y);
    unitSetTilePosition(&b->b, sd.x, sd.y);
    mapPlaneSelect(lbl_803EC898, 7);
    mapRangeFillFrom(lbl_803EC898, b->a.u.x102, b->a.u.y103, 100, 0x28);
#if TARGET_PC
    b->f15e8 = (((s16*)fe10_p32(*(u32*)(lbl_803EC898 + 0x15190))))[b->b.u.x102 + b->b.u.y103 * 64];
#else
    b->f15e8 = (*(s16**)(lbl_803EC898 + 0x15190))[b->b.u.x102 + b->b.u.y103 * 64];
#endif
    {
        Slot* it = sa.item;
        if (it == 0) {
            if (sa.f7 == 0) weaponSlotSetByRange(&b->a, b->f15e8, sa.idx);
            else weaponSlotSet(&b->a, sa.idx);
        } else {
            useItem(b, it);
        }
    }
    {
        Slot* it = sd.item;
        if (it == 0) {
            if (sd.f7 == 0) weaponSlotSetByRange(&b->b, b->f15e8, sd.idx);
            else weaponSlotSet(&b->b, sd.idx);
        } else {
            weaponSlotsSetAndCopy(&b->b, it);
        }
    }
    battleWeaponSlotFixForRange(&b->b, b->f15e8);
    equipClearIfFlagged(&b->b, &b->a);
    equipClearIfFlaggedAlt(&b->b, &b->a);
    if (sa.fc) battleTerrainBonusSet(&b->a);
    if (sd.fc) battleTerrainBonusSet(&b->b);
}

static inline void two(Battle* b, Unit* a, Unit* d) {
    Spec sd = {d, d->x102, d->y103, -1, 0, 0, 1};
    Spec sa = {a, a->x102, a->y103, -1, 0, 0, 1};
    battleInitFromBlocks(b, sa, sd);
}
void battleInitDuelFromTemplates(Battle* b, Unit* a, Unit* d) {
    two(b, a, d);
}

static inline void setupOne(Battle* b, Spec& s) {
    reset(b);
    battleUnitCopy(&b->a, s.u);
    unitSetTilePosition(&b->a, s.x, s.y);
    b->f15ec |= 1;
    {
        Slot* it = s.item;
        if (it == 0) {
            if (s.f7 == 0) weaponSlotSetByRange(&b->a, b->f15e8, s.idx);
            else weaponSlotSet(&b->a, s.idx);
        } else {
            useItem(b, it);
        }
    }
    if (s.fc) battleTerrainBonusSet(&b->a);
}

void battleInitFromTableWithUnit(Battle* b, Unit* u, s8 n) {
    Spec s = {u, u->x102, u->y103, n, 0, 0, 1};
    setupOne(b, s);
}

void battleInitFromTableSingle(Battle* b, Unit* u, s8 n) {
    Spec s = {u, u->x102, u->y103, n, 0, 0, 1};
    setupOne(b, s);
    battleStatsPrepare(b, &b->a, 0, 0);
}

void battleInitFromTable(Battle* b, Unit* u, Slot* it) {
    battleInitFromTableWithUnit(b, u, -1);
    useItem(b, it);
    battleStatsPrepare(b, &b->a, 0, 0);
}

static inline void posBody(Battle* b, Unit* u, Pos* p) {
    int y;
    reset(b);
    battleUnitCopy(&b->a, u);
    unitStandInInit(&b->b);
    b->b.u.u3f0 = 0;
    mapPlaneSelect(lbl_803EC898, 7);
    mapRangeFillThroughObjects(lbl_803EC898, b->a.u.x102, b->a.u.y103, 100, 0x28);
    {
        y = p->y;
        int x = p->x;
#if TARGET_PC
        b->f15e8 = (((s16*)fe10_p32(*(u32*)(lbl_803EC898 + 0x15190))))[x + y * 64];
#else
        b->f15e8 = (*(s16**)(lbl_803EC898 + 0x15190))[x + y * 64];
#endif
        *((u8*)&b->b + 0x119) = p->f5;
        unitSetHp(&b->b, p->f4);
        b->b.u.f8 = 0;
        unitSetTilePosition(&b->b, p->x, p->y);
        b->f15ec |= 0x101;
        weaponSlotSetByRange(&b->a, b->f15e8, -1);
        battleTerrainBonusSet(&b->a);
        switch (mapCellTerrainGroup(lbl_803EC898, x, y)) {
        case 0xb6:
            b->f15ec |= 0x80000;
            break;
        case 0xb1:
            b->f15ec |= 0x100000;
            break;
        case 0x71:
            b->f15ec |= 0x180000;
            break;
        }
    }
}
#pragma use_lmw_stmw on
void battleInitFromBlocksSingle(Battle* b, Unit* u, Pos* p) {
    posBody(b, u, p);
}
#pragma use_lmw_stmw reset
}
