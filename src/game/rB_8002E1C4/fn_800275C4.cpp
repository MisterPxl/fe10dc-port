#include "game/names.h"
#include "game/rB_8002E1C4/battle.h"
#if TARGET_PC   /* a 32-bit pointer slot read through a host pointer type (side lists lbl_804CB814) */
#define FE10_SL(T, ...) ((T*)fe10_p32(*(u32*)&(__VA_ARGS__)))
#else
#define FE10_SL(T, ...) __VA_ARGS__
#endif

/* Pre-round setup for one exchange, and the triangle-attack partner search. */
#if TARGET_PC   /* Wii-order words (fe10/endian.h fe10_wii_u64) */
struct ItemF { union { fe10_wii_u64 ll; struct { u32 hi, lo; }; }; u8 pad[0x12 - 8]; u8 x12; };
#else
struct ItemF { union { u64 ll; struct { u32 hi, lo; }; }; u8 pad[0x12 - 8]; u8 x12; };
#endif
#if TARGET_PC
struct TriB { u8 pad[0x15f0]; FE10_P32(Unit) t[3]; };
#else
struct TriB { u8 pad[0x15f0]; Unit* t[3]; };
#endif
struct MapS {
    int w;
    int h;
    u8 pad8[5];
    u8 grid[64 * 64];
    u8 pad100d[0xd18e - 0x100d];
    u16 xd18e[64 * 64];
};
extern MapS lbl_803EC898;
#define M ((MapS*)&lbl_803EC898)
extern Unit** lbl_804CB814;
extern void* lbl_804CA5B0;
extern void* lbl_804CA5B4;
extern void* lbl_804CA4E0;
extern void* lbl_804CA4E4;
extern void* lbl_804CA6A8;
extern void* lbl_804CA63C;
extern void* lbl_804CA6F4;
extern void* lbl_804CA69C;
extern void* lbl_804CA6F0;
extern void* lbl_804CA698;
extern "C" {
int skillTableHasName(void* list, void* key);
int unitStatusBlocksAttack(void* p);
u8 unitTileDistance(Unit* u, BU* d);
int mapTilesAdjacentOpen(MapS* m, s8 x, s8 y, s8 a, s8 b);
Slot* unitEquippedWeaponSlot(Unit* u);
int itemMaxRangeWithSkill(void* d, Unit* u);
int itemMinRangeBase(void* d, Unit* u);
void mapPlaneSelect(MapS* m, int n);
void mapPlaneFill(MapS* m, int a, int b);
void mapRangeFillFrom(MapS* m, s8 x, s8 y, u8 a, u8 b);
int triangleFromCandidates(Unit** v, int n, BU* u);
void eventBeginSlot(void* log, int k);
void eventFinishSlot(void* log);
void eventPushValue(void* log, int code, int v);
Slot* battleUnitUsableWeaponSlotOrDefault(BU* p);
int unitPairBattleAllowed(BU* a, BU* b);
void itemSlotClear(Slot* s);
int unitSkillsNullify(BU* p);
void unitSkillsNullifyPartial(BU* p);
ItemF* itemSlotAttrsPtr(Slot* s);
void battleTerrainBonusClear(BU* p);

static inline u8 kind(Slot* s) {
    if (s->data) return ((ItemF*)s->data)->x12;
    return 0x13;
}
static inline u8 uMin(Slot* s, Unit* u) {
    if (s->data) return itemMinRangeBase(s->data, u);
    return 0;
}
static inline u8 uMax(Slot* s, Unit* u) {
    if (s->data) return itemMaxRangeWithSkill(s->data, u);
    return 0;
}
static inline u8 itemKind(ItemF* d) {
    if (d) return d->x12;
    return 0x13;
}

#pragma use_lmw_stmw on
int battleTriangleAttackCheck(BU* a) {
    Unit* list[4];
    Unit* found[4];
    if (a->u.f4[8] != 0) return 0;
    if (skillTableHasName(a->u.x12c, lbl_804CA5B0)) {
        int n = 1;
        Unit* next;
        Unit* u;
        list[0] = a->u.u3f0;
        for (u = FE10_SL(Unit, *lbl_804CB814); u; ) {
            next = u->next;
            if (u != a->u.u3f0 && skillTableHasName(u->x12c, lbl_804CA5B0) && n < 4) {
                list[n++] = u;
            }
            u = next;
        }
        if (n < 3) return 0;
        {
        Unit** p = list;
        int c = 0;
        int i;
        for (i = 0; i < n; p++, i++) {
            if (i > 0 && c == 0) return 0;
            if (!((*p)->f10c & 0x10000dc) && !unitStatusBlocksAttack((*p)->x110)
                && (skillTableHasName((*p)->x12c, lbl_804CA4E0) || skillTableHasName((*p)->x12c, lbl_804CA4E4))
                && unitTileDistance(*p, (BU*)(a + 1)) == 1
                && mapTilesAdjacentOpen(M, (*p)->x102, (*p)->y103, (a + 1)->u.x102, (a + 1)->u.y103)) {
                Slot* w = unitEquippedWeaponSlot(*p);
                if (w && w->data && uMin(w, *p) <= 1) {
                    found[c++] = *p;
                    if (c == 3) break;
                }
            }
        }
        if (c < 3) return 0;
        }
    } else if (skillTableHasName(a->u.x12c, lbl_804CA5B4)) {
        int n = 1;
        Unit* next;
        Unit* u;
        list[0] = a->u.u3f0;
        for (u = FE10_SL(Unit, *lbl_804CB814); u; ) {
            next = u->next;
            if (u != a->u.u3f0 && skillTableHasName(u->x12c, lbl_804CA5B4) && n < 4) {
                list[n++] = u;
            }
            u = next;
        }
        if (n < 3) return 0;
        {
        int c = 0;
        Unit** p = list;
        int i;
        for (i = 0; i < n; p++, i++) {
            if (i > 0 && c == 0) return 0;
            if (!((*p)->f10c & 0x10000dc) && !unitStatusBlocksAttack((*p)->x110)) {
                Slot* w = unitEquippedWeaponSlot(*p);
                if (w && w->data) {
                    ItemF* d = (ItemF*)w->data;
                    if (itemKind(d) == 3 || itemKind(d) == 0xd) {
                        mapPlaneSelect(M, 7);
                        mapPlaneFill(M, 9, 0);
                        {
                        u8 mx = uMax(w, *p);
                        mapRangeFillFrom(M, (*p)->x102, (*p)->y103, uMin(w, *p), mx);
                        }
                        if (M->xd18e[(a + 1)->u.x102 + (a + 1)->u.y103 * 64]) {
                            found[c++] = *p;
                        }
                    }
                }
            }
        }
        if (c < 3) return 0;
        if (triangleFromCandidates(found, c, a + 1) == 0) return 0;
        }
    } else {
        return 0;
    }
    {
        int k = 0;
        for (int i = 0; i < 3; i++) {
            if (found[i] != a->u.u3f0) ((TriB*)a)->t[k++] = found[i];
        }
    }
    return 1;
}
#pragma use_lmw_stmw reset

static inline void ranged(BU* u) {
    if (battleUnitUsableWeaponSlotOrDefault(u)->data && (kind(battleUnitUsableWeaponSlotOrDefault(u)) == 0xb || kind(battleUnitUsableWeaponSlotOrDefault(u)) == 0xd)) unitSkillsNullifyPartial(u);
}
static inline void flag4000(BU* u) {
    if (itemSlotAttrsPtr(battleUnitUsableWeaponSlotOrDefault(u))->lo & 0x1000) unitSkillsNullifyPartial(u);
}
static inline void far1(BU* u) {
    if (kind(battleUnitUsableWeaponSlotOrDefault(u)) != 3 && !(itemSlotAttrsPtr(battleUnitUsableWeaponSlotOrDefault(u))->lo & 2)) unitSkillsNullifyPartial(u);
}
static inline void far2(BU* u) {
    if (itemSlotAttrsPtr(battleUnitUsableWeaponSlotOrDefault(u))->ll & 0x400000000200ULL) unitSkillsNullifyPartial(u);
}

void battleCommandSequencer(Battle* b, u32 code, int n) {
    eventBeginSlot(b->log, 0x74);
    if (battleUnitUsableWeaponSlotOrDefault(&b->b)->data && unitPairBattleAllowed(&b->b, &b->a) == 0) {
        itemSlotClear(battleUnitUsableWeaponSlotOrDefault(&b->b));
    }
    if (b->b.x481) {
        eventPushValue(b->log, 0x6c, 0);
        itemSlotClear(battleUnitUsableWeaponSlotOrDefault(&b->b));
    }
    if (b->f15ec & 0x8200) {
        unitSkillsNullify(&b->a);
        unitSkillsNullify(&b->b);
    }
    ranged(&b->a);
    ranged(&b->b);
    if (skillTableHasName(b->a.u.x12c, lbl_804CA6A8) && unitSkillsNullify(&b->b)) eventPushValue(b->log, 0xa, 0);
    if (skillTableHasName(b->b.u.x12c, lbl_804CA6A8) && unitSkillsNullify(&b->a)) eventPushValue(b->log, 0x15, 0);
    if (skillTableHasName(b->a.u.x12c, lbl_804CA63C) && unitSkillsNullify(&b->b)) eventPushValue(b->log, 0x1b, 0);
    if (skillTableHasName(b->b.u.x12c, lbl_804CA63C) && unitSkillsNullify(&b->a)) eventPushValue(b->log, 0x1c, 0);
    if (code == 0xf) {
        b->a.x480 = n ? 0 : battleTriangleAttackCheck(&b->a);
    } else if (code == 0x15 && skillTableHasName(b->a.u.x12c, lbl_804CA6F4)) {
        b->a.u.f108 |= 0x200;
        eventPushValue(b->log, 0x40, 0);
    } else if (code == 0x41 && skillTableHasName(b->a.u.x12c, lbl_804CA69C)) {
        b->a.u.f108 |= 0x400;
        eventPushValue(b->log, 0x41, 0);
    } else if (code == 0x16 && skillTableHasName(b->a.u.x12c, lbl_804CA6F0)) {
        FLAGS(&b->a.u) |= 0x80000000000ULL;
        FLAGS(&b->b.u) |= 0x80000000000ULL;
        unitSkillsNullify(&b->a);
        unitSkillsNullify(&b->b);
        battleTerrainBonusClear(&b->a);
        battleTerrainBonusClear(&b->b);
        FLAGS(&b->a.u) |= 0x10000000000ULL;
        FLAGS(&b->b.u) |= 0x10000000000ULL;
        eventPushValue(b->log, 0x3d, 0);
    }
    if (skillTableHasName(b->b.u.x12c, lbl_804CA698) && battleUnitUsableWeaponSlotOrDefault(&b->b)->data) eventPushValue(b->log, 0x3e, 0);
    flag4000(&b->a);
    flag4000(&b->b);
    if (b->f15e8 >= 2) {
        far1(&b->a);
        far1(&b->b);
    }
    if (b->f15e8 >= 2) {
        far2(&b->a);
        far2(&b->b);
    }
    if (b->a.x480) eventPushValue(b->log, 0x3c, 0);
    eventFinishSlot(b->log);
}
}
