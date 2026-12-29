#include "game/names.h"
/* Unit: exp, transform timers and growth bonuses, 801282F0..80129A8C. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int skillTableHasName(void*, void*);
extern void unitClampStatBonuses(Unit*);
extern void unitRefreshTransformItemFlag(Unit*);
extern int unitHoldsTransformItem(Unit*);
extern void unitSwapToAlternateClass(Unit*);
extern s8 unitEquippedWeaponIndex(Unit*);
extern void* residentSymbolFind(void*);
extern void* lbl_804CA4E8;
extern void* lbl_804CA4EC;
extern void* lbl_804CA4F0;
extern void* lbl_804CA4F4;
extern void* lbl_804CA5E0;

#define HAS(u, s) skillTableHasName((u)->skills, s)

void unitAddStatBonuses(Unit* u, s8* b) {
    u->stat[0] += b[0];
    u->stat[1] += b[1];
    u->stat[2] += b[2];
    u->stat[3] += b[3];
    u->stat[4] += b[4];
    u->stat[5] += b[5];
    u->stat[6] += b[6];
    u->stat[7] += b[7];
    unitClampStatBonuses(u);
}

void unitAddWeightAndMovementBonus(Unit* u, int a, int b) {
    u->exp115 += a;
    u->u116 += b;
    if ((s8)u->exp115 > 0x63) {
        u->exp115 = 0x63;
    }
    if (u->u116 > 0x14) {
        u->u116 = 0x14;
    }
}

char* unitGetPersonId(Unit* u) {
    if (u->person == 0) {
        return 0;
    }
    return u->person->name;
}

char* unitGetClassId(Unit* u) {
    if (u->job == 0) {
        return 0;
    }
    return u->job->name;
}

void unitInitTransformGauge(Unit* u) {
    if (HAS(u, lbl_804CA4E8)) {
        if (HAS(u, lbl_804CA4EC)) {
            u->u100 = 0x1e;
        } else {
            u->u100 = u->person->e2;
        }
    }
}

void unitResetTransformGauge(Unit* u) {
    if (HAS(u, lbl_804CA4EC)) {
        u->u100 = 0x1e;
    } else if (u->flags10C & 0x8000000) {
        u->u100 = 0;
    }
    unitRefreshTransformItemFlag(u);
}

u8 unitGetTransformGauge(Unit* u) {
    if (HAS(u, lbl_804CA4F0)) {
        return 0x1e;
    }
    if (HAS(u, lbl_804CA4F4)) {
        return 0x1e;
    }
    if (HAS(u, lbl_804CA5E0)) {
        return 0x1e;
    }
    if (u->flags108 & 1) {
        return 0x1e;
    }
    return u->u100;
}

void unitSetTransformGauge(Unit* u, int v) {
    if ((s8)v > 0x1e) {
        v = 0x1e;
    }
    if ((s8)v < 0) {
        v = 0;
    }
    u->u100 = v;
}

extern void unitEquipWeapon(Unit*, int);
extern void unitEquipStaff(Unit*, int);
extern u8* itemSlotAttrsPtr(Inv*);

static inline BOOL Ready(Unit* u) {
    if (!HAS(u, lbl_804CA4E8)) {
        return 0;
    }
    if ((s8)u->u100 == 0 && HAS(u, lbl_804CA4EC)) {
        return 1;
    }
    if ((int)u->u100 == 0x1e && !HAS(u, lbl_804CA4EC)) {
        return 1;
    }
    return 0;
}

BOOL unitTransformGaugeAdvance(Unit* u, int k) {
    int d = 0;
    if (HAS(u, lbl_804CA4EC)) {
        if (!HAS(u, lbl_804CA5E0)) {
            d = u->person->eb;
        }
    } else if (u->flags10C & 0x2000000) {
        d = u->person->e9;
    } else if (k) {
        d = 0;
    } else {
        d = u->person->e9;
    }
    if (!HAS(u, lbl_804CA4E8)) {
        return 0;
    }
    if (HAS(u, lbl_804CA4F0)) {
        return 0;
    }
    if (HAS(u, lbl_804CA4F4)) {
        return 0;
    }
    if (u->flags108 & 1) {
        return 0;
    }
    if (unitHoldsTransformItem(u)) {
        return 0;
    }
    {
        int v = (s8)(u->u100 + d);
        if (v > 0x1e) {
            v = 0x1e;
        }
        if (v < 0) {
            v = 0;
        }
        u->u100 = v;
    }
    return Ready(u);
}

BOOL unitTransformGaugeTurnAdvance(Unit* u) {
    int d = 0;
    if (HAS(u, lbl_804CA4EC)) {
        if (!HAS(u, lbl_804CA5E0)) {
            d = u->person->ea;
        }
    } else {
        d = u->person->e8;
    }
    if (!HAS(u, lbl_804CA4E8)) {
        return 0;
    }
    if (HAS(u, lbl_804CA4F0)) {
        return 0;
    }
    if (HAS(u, lbl_804CA4F4)) {
        return 0;
    }
    if (u->flags108 & 1) {
        return 0;
    }
    if (unitHoldsTransformItem(u)) {
        return 0;
    }
    {
        int v = (s8)(u->u100 + d);
        if (v > 0x1e) {
            v = 0x1e;
        }
        if (v < 0) {
            v = 0;
        }
        u->u100 = v;
    }
    return Ready(u);
}

extern void itemSlotClearReturnSelf(Inv*);
extern void itemSlotDtor(Inv*, int);
extern void itemSlotInit(Inv*, void*);
extern void* unitRankedClassWeaponId(Unit*);
extern void unitSetItemSlot(Unit*, int, Inv*);

void unitGrantClassWeapon(Unit* u) {
    if (unitRankedClassWeaponId(u)) {
        Inv o;
        itemSlotClearReturnSelf(&o);
        itemSlotInit(&o, unitRankedClassWeaponId(u));
        if (&u->inv[0] && u->inv[0].item && u->inv[0].bit10) {
            ((u8*)&o)[5] |= 0x10;
        }
        unitSetItemSlot(u, 0, &o);
        ((u8*)&u->inv[0])[5] |= 0x80;
        itemSlotDtor(&o, -1);
    }
}

void unitTransformUpdate(Unit* u, int k) {
    if (HAS(u, lbl_804CA4E8) && !HAS(u, lbl_804CA4F0) && !HAS(u, lbl_804CA4F4) && !(u->flags108 & 1) && !unitHoldsTransformItem(u)) {
        if (k) {
            if (HAS(u, lbl_804CA4EC)) {
                return;
            }
        } else {
            if (!HAS(u, lbl_804CA4EC)) {
                return;
            }
        }
        unitSwapToAlternateClass(u);
    }
}

BOOL unitCanTransform(Unit* u) {
    if (!HAS(u, lbl_804CA4E8)) {
        return 0;
    }
    if (HAS(u, lbl_804CA4EC)) {
        return 0;
    }
    if (unitEquippedWeaponIndex(u) < 0) {
        return 0;
    }
    return !(u->flags10C & 0x2000000);
}

BOOL unitTransformGaugeAtLimit(Unit* u) {
    return Ready(u);
}

#if TARGET_PC
struct Stat2 {
    FE10_P32(void) a;
    u8 b;
};
#else
struct Stat2 {
    void* a;
    u8 b;
};
#endif

void unitEffectHandleClear(Stat2* p) {
    p->a = 0;
    p->b = 0;
}

void aiTargetPairClear(Stat2* p) {
    p->a = 0;
    p->b = 0;
}

#if TARGET_PC
struct Stat3 {
    u8 pad0[4];
    FE10_P32(void) v4;
    u8 pad8[4];
    u8 vC;
    u8 padD;
    u8 vE;
    u8 vF;
    u8 pad10;
    u8 v11;
    u8 v12;
    u8 v13;
    u8 v14;
};
#else
struct Stat3 {
    u8 pad0[4];
    void* v4;
    u8 pad8[4];
    u8 vC;
    u8 padD;
    u8 vE;
    u8 vF;
    u8 pad10;
    u8 v11;
    u8 v12;
    u8 v13;
    u8 v14;
};
#endif

#if TARGET_PC
struct Stat4 {
    FE10_P32(void) v0;
    u8 v4, v5, v6, v7, v8, v9, vA, vB;
};
#else
struct Stat4 {
    void* v0;
    u8 v4, v5, v6, v7, v8, v9, vA, vB;
};
#endif

void aiTargetPairFromScript(Stat4* d, Stat3* s) {
    d->v0 = s->v4;
    d->v4 = s->vC;
    d->v5 = s->vE;
    d->v6 = s->vF;
    d->v7 = s->vF;
    d->v8 = s->v11;
    d->v9 = s->v12;
    d->vA = s->v13;
    d->vB = s->v14;
}

void unitClearAiScripts(Unit* u) {
    u->ptr[0] = 0;
    u->ptr[1] = 0;
    u->ptr[2] = 0;
    u->ptr[3] = 0;
    u->p3A4 = 0;
    u->b3A8 = 0;
    u->p3AC = 0;
    u->cnt[0] = 0;
    u->cnt[1] = 0;
    u->cnt[2] = 0;
    u->cnt[3] = 0;
    u->b3BA = 0;
    u->b3BB = 0;
    u->w3B4 = 0;
    u->h3B8 = 0;
    u->b3BC = 0;
    u->b3D0 = 0x40;
    u->w3C4 = 0;
    u->b3C8 = 0;
}

void unitSetAiAttackSeq(Unit* u, void* id) {
    u8* d = (u8*)residentSymbolFind(id);
    if (d) {
#if TARGET_PC
        u->ptr[0] = ((void*)fe10_p32(fe10_ld32(d + 0x18)));
#else
        u->ptr[0] = *(void**)(d + 0x18);
#endif
        u->cnt[0] = 0;
    }
}

void unitSetAiMoveSeq(Unit* u, void* id) {
    u8* d = (u8*)residentSymbolFind(id);
    if (d) {
#if TARGET_PC
        u->ptr[1] = ((void*)fe10_p32(fe10_ld32(d + 0x18)));
#else
        u->ptr[1] = *(void**)(d + 0x18);
#endif
        u->cnt[1] = 0;
    }
}

void unitSetAiTwiceMoveSeq(Unit* u, void* id) {
    u8* d = (u8*)residentSymbolFind(id);
    if (d) {
#if TARGET_PC
        u->ptr[2] = ((void*)fe10_p32(fe10_ld32(d + 0x18)));
#else
        u->ptr[2] = *(void**)(d + 0x18);
#endif
        u->cnt[2] = 0;
    }
}

void unitSetAiHealSeq(Unit* u, void* id) {
    u8* d = (u8*)residentSymbolFind(id);
    if (d) {
#if TARGET_PC
        u->ptr[3] = ((void*)fe10_p32(fe10_ld32(d)));
#else
        u->ptr[3] = *(void**)d;
#endif
        u->cnt[3] = 0;
    }
}

void unitSetAiMoveTypeTable(Unit* u, void* id) {
    u8* d = (u8*)residentSymbolFind(id);
    if (d) {
#if TARGET_PC
        u->p3A4 = ((void*)fe10_p32(fe10_ld32(d)));
#else
        u->p3A4 = *(void**)d;
#endif
    }
}

void unitAiSeqAdvance(Unit* u, int i) {
    switch (i) {
    case 0:
        u->cnt[0]++;
        break;
    case 1:
        u->cnt[1]++;
        break;
    case 2:
        u->cnt[2]++;
        break;
    case 3:
        u->cnt[3]++;
        break;
    }
}

void unitAiSeqSetPos(Unit* u, int i, u8 v) {
    switch (i) {
    case 0:
        u->cnt[0] = v;
        break;
    case 1:
        u->cnt[1] = v;
        break;
    case 2:
        u->cnt[2] = v;
        break;
    case 3:
        u->cnt[3] = v;
        break;
    }
}

u8 unitAiSeqGetPos(Unit* u, int i) {
    u8 r = 0;
    switch (i) {
    case 0:
        r = u->cnt[0];
        break;
    case 1:
        r = u->cnt[1];
        break;
    case 2:
        r = u->cnt[2];
        break;
    case 3:
        r = u->cnt[3];
        break;
    }
    return r;
}

int unitFirstFreeItemSlot(Unit* u) {
    int i;
    for (i = 0; i < 7; i++) {
        if (u->inv[i].item == 0) {
            return i;
        }
    }
    return -1;
}

void unitEquipItem(Unit* u, int i) {
    if (*(u32*)(itemSlotAttrsPtr(&u->inv[i]) + 4) & 0x11) {
        unitEquipWeapon(u, i);
    } else {
        unitEquipStaff(u, i);
    }
}

}
