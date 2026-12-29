#include "game/names.h"
/* Unit: weapon rules, inventory queries and the unit table, 8012BA20..8012CECC. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int skillTableHasName(void*, void*);
extern int unitCanUseItem(Unit*, u8*);
extern u8* itemSlotAttrsPtr(Inv*);
extern void itemSlotAssign(Inv*, Inv*);
extern Inv* unitAccessoryItemNone(Unit*);
extern void* lbl_804CA4EC;
extern void* lbl_804CA4F8;
extern void* lbl_804CA4FC;
extern void* lbl_804CA514;
extern void* lbl_804CA518;
extern void* lbl_804CA6B0;
extern int gameDataMoneyGet(void*);
extern u8 lbl_803CAB38[];
extern void keyItemOpenFlags(u8*, u8*);
extern int itemUseEffectCanUse(Unit*, u8*);
#if TARGET_PC
extern FE10_PROTO p32ret itemUseEffectHandlerFind(u8*);
#else
extern int itemUseEffectHandlerFind(u8*);
#endif
extern int gameControllerWord60(Unit*, u8*);
int unitWeaponRankAdjust(Unit*, u32, int);
extern int weaponExpToRankFloor(int);
extern int weaponExpNextRankThreshold(int);
extern void* residentSymbolFind(void*);
extern void* heapAllocMain(u32);
extern void* fn_8028BE18(void*, void*, void*, u32, u32);
extern void unitConstruct(void* u);
extern void unitRecordDtor(void* p, int flag);
extern void armyListInit(void*, int);
extern void unitRecordReset(Unit*, int);
extern void armyListAddBack(void*, Unit*);

#define HAS(u, s) skillTableHasName((u)->skills, s)

#if TARGET_PC
struct Team {
    FE10_P32(Unit) head;
    FE10_P32(Unit) tail;
    int n;
};
#else
struct Team {
    Unit* head;
    Unit* tail;
    int n;
};
#endif

extern Team* lbl_804CB814;

extern void* lbl_804CA52C;
extern void* lbl_804CA530;
extern void* lbl_804CA534;
extern void* lbl_804CA538;
extern void* lbl_804CA53C;
extern void* lbl_804CA540;
extern void* lbl_804CA544;
extern void* lbl_804CA548;
extern void* lbl_804CA54C;
extern void* lbl_804CA550;

static inline BOOL WeapRank(Unit* u, u8* w) {
    u32 f = *(u32*)(w + 0x3c);
    if (f & 4) {
        if (HAS(u, lbl_804CA4FC)) {
            return 1;
        }
        if (HAS(u, lbl_804CA4EC)) {
            return 1;
        }
        return 0;
    }
    if (u->wt == 0) {
        return 1;
    }
    if (f & 2) {
        return 0;
    }
    return !(f & 0x10);
}

BOOL unitCanUseWeaponItem(Unit* u, u8* w) {
    if ((*(u32*)(w + 0x3c) & 1) == 0) {
        return 0;
    }
    {
        BOOL t = WeapRank(u, w);
        if (t == 0) {
            return 0;
        }
    }
    return unitCanUseItem(u, w) != 0;
}

BOOL unitCanUseWeaponItemChecked(Unit* u, u8* w) {
    if ((*(u32*)(w + 0x3c) & 1) == 0) {
        return 0;
    }
    return unitCanUseItem(u, w) != 0;
}

static inline BOOL WeapRank2(Unit* u, u8* w, u32 f, u32 g) {
    if (f & 4) {
        if (HAS(u, lbl_804CA4FC)) {
            return 1;
        }
        if (HAS(u, lbl_804CA4EC)) {
            return 1;
        }
        return 0;
    }
    if (u->wt == 0) {
        return 1;
    }
    if (f & 2) {
        return 0;
    }
    return !g;
}

BOOL unitCanUseStaffItem(Unit* u, u8* w) {
    u32 f = *(u32*)(w + 0x3c);
    u32 g = f & 0x10;
    if (g == 0) {
        return 0;
    }
    {
        BOOL t = WeapRank2(u, w, f, g);
        if (t == 0) {
            return 0;
        }
    }
    return unitCanUseItem(u, w) != 0;
}

BOOL itemIsMenuUsable(Unit* u, u8* w) {
    u32 f = *(u32*)(w + 0x3c);
    u32 g = *(u32*)(w + 0x38);
    if ((f & 0x20) == 0) {
        return 0;
    }
    return !(g & 0x10000);
}

void unitSetItemSlot(Unit* u, int i, Inv* o) {
    itemSlotAttrsPtr(o);
    itemSlotAssign(&u->inv[i], o);
}

BOOL unitInventoryIsEmpty(Unit* u) {
    int i;
    for (i = 0; i < 7; i++) {
        if (u->inv[i].item == 0) {
            break;
        }
    }
    return !i;
}

int unitFindItemSlotById(Unit* u, u8* item) {
    int i;
    for (i = 0; i < 7; i++) {
        if (u->inv[i].item == 0) {
            break;
        }
        if (u->inv[i].item == item) {
            return i;
        }
    }
    return -1;
}

int unitCountItems(Unit* u) {
    int i;
    for (i = 0; i < 7; i++) {
        if (u->inv[i].item == 0) {
            break;
        }
    }
    return i;
}

u8 unitWeaponCount(Unit* u) {
    Inv* it = u->inv;
    u8 n = 0;
    int i;
    for (i = 0; i < 7; i++) {
        if (it->item == 0) {
            break;
        }
        if (*(u32*)(itemSlotAttrsPtr(it) + 4) & 0x11) {
            n++;
        }
        it++;
    }
    return n;
}

u8 unitUsableItemCount(Unit* u) {
    Inv* it = u->inv;
    u8 n = 0;
    int i;
    for (i = 0; i < 7; i++) {
        if (it->item == 0) {
            break;
        }
        if (*(u32*)(itemSlotAttrsPtr(it) + 4) & 0x60) {
            n++;
        }
        it++;
    }
    return n;
}

BOOL unitClassAbilityMaskMatches(Unit* u, u16* d) {
    if ((*d & 0x800) && HAS(u, lbl_804CA4F8)) {
        return 1;
    }
    if ((*d & 0x200) && HAS(u, lbl_804CA4FC)) {
        return 1;
    }
    {
        u32 m = *d;
        Inv* it;
        if (HAS(u, lbl_804CA6B0)) {
            return 0;
        }
        it = unitAccessoryItemNone(u);
        if (it && (*(u32*)(itemSlotAttrsPtr(it) + 4) & 0x100000)) {
            return 0;
        }
        if (it && (*(u32*)(itemSlotAttrsPtr(it) + 4) & 0x20000)) {
            m = (u16)(m & ~2);
        }
        if (it && (*(u32*)(itemSlotAttrsPtr(it) + 4) & 0x40000)) {
            m = (u16)(m & ~0x10);
        }
        return (*(u16*)((u8*)u->job + 0xee) & m) != 0;
    }
}

int unitWeaponRankAdjust(Unit* u, u32 k, int v) {
    u8 i = k;
    if (*(s16*)((u8*)u->job + i * 2 + 0xb8) == 0) {
        switch (k) {
        case 6:
        case 7:
        case 8:
        case 12:
            break;
        case 0:
            if (!HAS(u, lbl_804CA52C)) {
                return 0;
            }
            break;
        case 1:
            if (!HAS(u, lbl_804CA530)) {
                return 0;
            }
            break;
        case 2:
            if (!HAS(u, lbl_804CA534)) {
                return 0;
            }
            break;
        case 3:
            if (!HAS(u, lbl_804CA538)) {
                return 0;
            }
            break;
        case 9:
            if (!HAS(u, lbl_804CA548)) {
                return 0;
            }
            break;
        case 10:
            if (!HAS(u, lbl_804CA54C)) {
                return 0;
            }
            break;
        case 5:
            if (!HAS(u, lbl_804CA544)) {
                return 0;
            }
            break;
        case 4:
            if (!HAS(u, lbl_804CA540)) {
                return 0;
            }
            break;
        case 11:
            if (!HAS(u, lbl_804CA550)) {
                return 0;
            }
            break;
        case 13:
            if (!HAS(u, lbl_804CA53C)) {
                return 0;
            }
            break;
        }
    }
    {
        int m = *(s16*)((u8*)u->job + i * 2 + 0xd0);
        if (v > m) {
            v = m;
        }
    }
    return v;
}

#if TARGET_PC
int unitWeaponRankFor(Unit* u, int i) {
    return unitWeaponRankAdjust(u, i, u->s2D4[i]);
}
#else
void unitWeaponRankFor(Unit* u, int i) {
    unitWeaponRankAdjust(u, i, u->s2D4[i]);
}
#endif

void unitUnlockFlags(u8* d, Unit* u) {
    *d = 0;
    if (HAS(u, lbl_804CA514)) {
        *d |= 8;
        return;
    }
    if (HAS(u, lbl_804CA518)) {
        if (gameDataMoneyGet(lbl_803CAB38) < 0x32) {
            *d |= 0x20;
        } else {
            *d |= 0x10;
            return;
        }
    }
    {
        Inv* it = u->inv;
        int i;
        for (i = 0; i < 7; i++) {
            u8 t;
            if (it->item == 0) {
                break;
            }
            keyItemOpenFlags(&t, it->item);
            *d |= t;
            it++;
        }
    }
}

int unitFindItemWithFlag(Unit* u, u8* k) {
    if (HAS(u, lbl_804CA514)) {
        return -2;
    }
    if (HAS(u, lbl_804CA518) && gameDataMoneyGet(lbl_803CAB38) >= 0x32) {
        return -2;
    }
    {
        Inv* it = u->inv;
        int i;
        for (i = 0; i < 7; i++) {
            u8 t;
            if (it->item == 0) {
                break;
            }
            keyItemOpenFlags(&t, it->item);
            if (t & *k) {
                return i;
            }
            it++;
        }
    }
    return -1;
}

int unitFindItemWithFlagByte(Unit* u, u8 k) {
    return unitFindItemWithFlag(u, &k);
}

static inline BOOL WeapB(Unit* u, u8* w) {
    u32 f = *(u32*)(w + 0x3c);
    u32 g = f & 0x10;
    if (g == 0) {
        return 0;
    }
    {
        BOOL t = WeapRank2(u, w, f, g);
        if (t == 0) {
            return 0;
        }
    }
    return unitCanUseItem(u, w) != 0;
}

int unitStaffItemUsableCheck(Unit* u, u8* w) {
    {
        BOOL t = WeapB(u, w);
        if (t == 0) {
            return 0;
        }
    }
    return itemUseEffectCanUse(u, w);
}

static inline u8 ItemB4(int p) {
#if TARGET_PC
    Inv* i = (Inv*)fe10_p32(p);
#else
    Inv* i = (Inv*)p;
#endif
    if (i == 0) {
        return 0;
    }
    if (i->item == 0) {
        return 0;
    }
    return i->uses;
}

static inline u8 ItemB5(int p) {
#if TARGET_PC
    Inv* i = (Inv*)fe10_p32(p);
#else
    Inv* i = (Inv*)p;
#endif
    if (i == 0) {
        return 0;
    }
    if (i->item == 0) {
        return 0;
    }
    return ((u8*)i)[5];
}

int itemUseEffectUsableNow(Unit* u, u8* w) {
    if (gameControllerWord60(u, w) == 0x13) {
        if (ItemB4(itemUseEffectHandlerFind(w)) == 0) {
            return 0;
        }
        return itemUseEffectCanUse(u, w);
    }
    if (ItemB5(itemUseEffectHandlerFind(w)) == 0) {
        return 0;
    }
    return itemUseEffectCanUse(u, w);
}

int unitCanUseWeaponOrStaff(Unit* u, u8* w) {
    u32 f = *(u32*)(w + 0x3c);
    if (f & 0x11) {
        return unitCanUseItem(u, w);
    }
    if (f & 0x60) {
        return unitCanUseItem(u, w);
    }
    return 0;
}
#if TARGET_PC   /* item/unit flags: two native words in Wii order (fe10/endian.h fe10_wii_u64) */
#define FE10_WU64 fe10_wii_u64
#else
#define FE10_WU64 u64
#endif

static inline BOOL CanUseA(Inv* p) {
    if (p == 0 || p->item == 0) {
        return 0;
    }
    return (*(FE10_WU64*)itemSlotAttrsPtr(p) & ((u64)0x100 << 32)) != 0;
}

BOOL unitHoldsTransformItem(Unit* u) {
    return CanUseA(unitAccessoryItemNone(u));
}

void unitRefreshTransformItemFlag(Unit* u) {
    if (CanUseA(unitAccessoryItemNone(u))) {
        u->flags |= 0x800000;
    } else {
        u->flags &= ~(u64)0x800000;
    }
}

void unitsInit(void) {
    if (lbl_804CB810 == 0) {
#if TARGET_PC
        /* heapAllocMain does not clear the block and the constructor leaves some bytes of a unit alone: whatever
           file was loaded there before stayed in them (docs/port/ORACLE.md) */
        u8* t = (u8*)heapAllocMain(0x3E830);
        for (int i = 0; t && i < 0x3E830; i++) t[i] = 0;
        lbl_804CB810 = (Unit*)fn_8028BE18(t, unitConstruct, unitRecordDtor, 0x3f0, 0xfe);
#else
        lbl_804CB810 = (Unit*)fn_8028BE18(heapAllocMain(0x3E830), unitConstruct, unitRecordDtor, 0x3f0, 0xfe);
#endif
    }
    if (lbl_804CB814 == 0) {
        lbl_804CB814 = (Team*)fn_8028BE18(heapAllocMain(0x94), 0, 0, 0xc, 0xb);
    }
}

void armiesInit(void) {
    int i;
    int off;
    off = 0;
    for (i = 0; i < 0xb; i++) {
        armyListInit((u8*)lbl_804CB814 + off, (u8)i);
        off += 0xc;
    }
    i = 0;
    off = 0;
    for (; i < 0xfe; i++) {
        unitRecordReset((Unit*)((u8*)lbl_804CB810 + off), i + 1);
        armyListAddBack((u8*)lbl_804CB814 + 0x30, (Unit*)((u8*)lbl_804CB810 + off));
        off += 0x3f0;
    }
}

static inline Unit* FindUnit(Person* p) {
    if (p == 0) {
        return 0;
    }
    {
        Team* t = lbl_804CB814;
        int i;
        for (i = 0; i < 0xb; i++) {
            Unit* u;
            for (u = t->head; u; u = u->next) {
                if (u->person && u->person == p) {
                    return u;
                }
            }
            t++;
        }
    }
    return 0;
}

Unit* unitFindByPersonName(void* id) {
    return FindUnit((Person*)residentSymbolFind(id));
}

Unit* unitFindByPersonId(Person* p) {
    if (p == 0) {
        return 0;
    }
    {
        Team* t = lbl_804CB814;
        int i;
        for (i = 0; i < 0xb; i++) {
            Unit* u;
            for (u = t->head; u; u = u->next) {
                if (u->person && u->person == p) {
                    return u;
                }
            }
            t++;
        }
    }
    return 0;
}


}
