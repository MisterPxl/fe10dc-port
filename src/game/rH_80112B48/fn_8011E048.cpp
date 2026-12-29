#include "game/names.h"
/* Unit: rescue pairing, damage comparisons, 8011E048..8011F0E0. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int skillTableHasName(void*, void*);
extern Unit* unitFindGroupLeader(Unit*);
extern void unitSetTilePosition(Unit*, int, int);
extern s16 unitEffectiveMaxHp(Unit*);
extern void unitSetHp(Unit*, int);
extern s8 unitWeightEffective(Unit*);
extern s8 unitWeightBase(Unit*);
extern int jobRecordPairKindMatch(void*);
extern int unitStatusAnyActiveNoFirst(void*);
extern s16 unitEffectiveSpeed(Unit*);
extern s16 unitEffectiveStrength(Unit*);
extern int itemSlotWeight(Inv*);
extern u8* itemSlotAttrsPtr(Inv*);
extern int unitFirstFreeItemSlot(Unit*);
extern void* lbl_804CA5B8;
extern void* lbl_804CA588;
extern void* lbl_804CA63C;
extern void* lbl_804CA5BC;
extern void* lbl_804CA6F8;

struct UnitInit {
    u16 v0;
    u16 flags;
    u8 pad4[8];
    u8 vC;
    u8 padD[0x67 - 0xD];
    u8 v67;
};

void unitApplySpawnFlags(Unit* u, UnitInit* d) {
    if (d->flags & 4) {
        Unit* o = unitFindGroupLeader(u);
        if (o == 0 || o == u) {
            u->flags10C |= 0x100;
        }
    }
    if (d->vC == 1 && (d->flags & 0x2000)) {
        u->flags10C |= 0x10000000;
    }
    if (d->vC == 0) {
        if (d->flags & 0x800) {
            u->flags10C |= 0x10000;
        }
        if (d->flags & 0x1000) {
            u->flags10C |= 0x20000;
        }
    }
    if (d->v67) {
        u->fd = d->v67;
    }
    u->h37E = d->v0;
}

void unitLinkCarryPair(Unit* a, Unit* b) {
    unitSetTilePosition(b, a->x, (s8)*(u8*)&a->y);
    a->flags10C |= 2;
    b->flags10C |= 4;
    a->actor = (u8*)b;
    b->actor = (u8*)a;
}

void unitDropCarriedPartner(Unit* u, s8 x, s8 y, int k) {
    Unit* b;
    u->flags &= ~(u64)2;
    b = (Unit*)u->actor;
    b->flags &= ~(u64)4;
    u->actor = 0;
    b->actor = 0;
    unitSetTilePosition(b, x, y);
    if (k) {
        b->flags10C |= 1;
    }
}

BOOL unitHealHpIfNotFull(Unit* u, int d) {
    int hp = u->hp;
    if (hp == unitEffectiveMaxHp(u)) {
        return 0;
    }
    unitSetHp(u, d + u->hp);
    return 1;
}

BOOL unitCanTackleAlly(Unit* a, Unit* b) {
    if (skillTableHasName(b->skills, lbl_804CA5B8)) {
        return 0;
    }
    {
        int x = unitWeightEffective(b);
        int y = unitWeightEffective(a);
        return x <= y;
    }
}

BOOL unitOutweighsByTwo(Unit* a, Unit* b) {
    if (jobRecordPairKindMatch(b->job)) {
        return 0;
    }
    {
        int x = unitWeightEffective(b);
        int y = unitWeightEffective(a);
        return x <= y - 2;
    }
}

BOOL unitCanSmiteEnemy(Unit* a, Unit* b) {
    if (skillTableHasName(b->skills, lbl_804CA588)) {
        return 0;
    }
    if (skillTableHasName(b->skills, lbl_804CA63C)) {
        return 0;
    }
    {
        int x = unitWeightEffective(b);
        int y = unitWeightBase(a);
        return x <= y + 2;
    }
}

void unitTilePastTarget(Unit* a, Unit* b, int k, u8* ox, u8* oy) {
    s8 dx = (u8)b->x - (u8)a->x;
    s8 dy = (u8)b->y - (u8)a->y;
    int t = k * dx;
    *ox = t + b->x;
    t = dy * k;
    *oy = t + b->y;
}

BOOL unitPairBothFreeToAct(Unit* a, Unit* b) {
    if (unitStatusAnyActiveNoFirst(a->skills110)) {
        return 0;
    }
    if (b && unitStatusAnyActiveNoFirst(b->skills110)) {
        return 0;
    }
    return 1;
}

BOOL unitHasShoveSkill(Unit* u) {
    if (skillTableHasName(u->skills, lbl_804CA5BC)) {
        return 1;
    }
    return skillTableHasName(u->skills, lbl_804CA6F8);
}

static inline u32 ItemA(Inv* it) {
    return *(u32*)itemSlotAttrsPtr(it) & 0x1000000;
}

static inline u32 ItemB(Inv* it) {
    return it->bit4;
}

static inline int CanUse(Unit* u, Inv* it) {
    if (it->equipped) {
        return 2;
    }
    {
        int s = unitEffectiveStrength(u);
        if ((u8)itemSlotWeight(it) >= s) {
            return 1;
        }
    }
    {
        BOOL t = ItemA(it) || ItemB(it);
        if (t) {
            return 3;
        }
    }
    return (unitFirstFreeItemSlot(u) >> 31) & 4;
}

int unitStealBlockReason(Unit* u, Inv* it) {
    return CanUse(u, it);
}

BOOL unitCanStealItem(Unit* u, Inv* it) {
    return (u8)CanUse(u, it) == 0;
}

}
