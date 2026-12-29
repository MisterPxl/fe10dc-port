#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

void streamWriteBytes(void* a, int n, void* b);
void streamReadBytes(void* a, int n, void* b);
void fn_8028C0D0(void* arr, void* dtor, int size, int n); /* __destroy_arr */
void itemSlotDtor(void* p, int f);                          /* Item::~Item */
void fn_80079210(void* p);                                 /* operator delete */
void unitRecordReset(void* p, int a);
void itemSlotClear(Item* p);                                 /* Item::clear */
void itemSlotAssign(Item* dst, Item* src);                    /* Item::operator= */
void unitCopy(void* dst, void* src);
void battleFieldsReset(BUnit* p);

typedef struct BTrio { BUnit u[3]; } BTrio;

void unitFlagGroupWrite(void* a, void* b) {
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(b, 0xc, (u8*)a + 4, "4");
#else
    streamWriteBytes(b, 0xc, (u8*)a + 4);
#endif
}
void unitFlagGroupRead(void* a, void* b) {
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_load_raw(b, 0xc, (u8*)a + 4, "4");
#else
    streamReadBytes(b, 0xc, (u8*)a + 4);
#endif
}

/* The chain of null checks comes from inlined C++ base-class destructors. */
static inline void d6(BUnit* p) { if (p) { fn_8028C0D0(p->arr1bc, itemSlotDtor, 0x28, 7); } }
static inline void d5(BUnit* p) { if (p) { d6(p); } }
static inline void d4(BUnit* p) { if (p) { d5(p); } }
static inline void d3(BUnit* p) { if (p) { d4(p); } }
static inline void d2(BUnit* p) { if (p) { d3(p); } }
static inline void d1(BUnit* p) { if (p) { d2(p); } }
static inline void d0(BUnit* p) { if (p) { d1(p); } }

/* deleting destructor of the unit base class */
BUnit* unitRecordDtor(BUnit* p, int f)
{
    if (p != 0) {
        d1(p);
        if (f > 0) fn_80079210(p);
    }
    return p;
}

static inline void bunit_dtor(BUnit* p)
{
    if (p) {
        battleFieldsReset(p);
        itemSlotDtor(&p->item2, -1);
        itemSlotDtor(&p->item, -1);
        d0(p);
    }
}

/* destructor of BUnit[3] holder (battle state) */
BTrio* battleUnitsDtor(BTrio* p, int f)
{
    if (p != 0) {
        bunit_dtor(&p->u[2]);
        bunit_dtor(&p->u[1]);
        bunit_dtor(&p->u[0]);
        if (f > 0) fn_80079210(p);
    }
    return p;
}

/* BUnit::reset */
void battleFieldsReset(BUnit* p)
{
    unitRecordReset(p, 0);
    p->unit = 0;
    itemSlotClear(&p->item);
    itemSlotClear(&p->item2);
    p->x445 = 0;
    p->x444 = -1;
    p->x446 = 0;
    p->x448[0] = 0;
    p->x448[1] = 0;
    p->x448[2] = 0;
    p->x448[3] = 0;
    p->x448[4] = 0;
    p->x448[5] = 0;
    p->x448[6] = 0;
    p->x448[7] = 0;
    p->x448[8] = 0;
    p->x448[9] = 0;
    p->x448[10] = 0;
    p->x45e = 0;
    p->x460 = 0;
    p->x464 = 0;
    p->x465 = 0;
    p->x466 = 0;
    p->x468[6] = 0;
    p->x468[7] = 0;
    p->x468[8] = 0;
    p->x47a = 0;
    p->x47b = 0;
    p->x47c = 0;
    p->x47d = 0;
    p->x47e = 0;
    p->x47f = 0;
    p->x480 = 0;
    p->x481 = 0;
    p->x482 = 0;
    p->x483 = 0;
    p->x484 = 0;
    p->x486 = 0;
    p->x488 = 0;
    p->x48a = 0;
    p->x48b = 0;
    p->x48c = 0;
    p->x490[0] = 0;
    p->x490[1] = 0;
    p->x490[2] = 0;
    p->x490[10] = 0;
    p->x490[9] = 0;
    p->x490[8] = 0;
    p->x490[7] = 0;
    p->x490[6] = 0;
    p->x490[5] = 0;
    p->x490[4] = 0;
    p->x490[3] = 0;
    p->x468[0] = -1;
    p->x468[1] = -1;
    p->x468[2] = -1;
    p->x468[3] = -1;
    p->x468[4] = -1;
    p->x468[5] = -1;
    p->x49c = 0;
}

/* BUnit::operator= */
BUnit* battleUnitDeepCopy(BUnit* p, BUnit* src)
{
    if (src != p) {
        unitCopy(p, src);
        p->unit = src->unit;
        itemSlotAssign(&p->item, &src->item);
        itemSlotAssign(&p->item2, &src->item2);
        p->x444 = src->x444;
        p->x445 = src->x445;
        p->x446 = src->x446;
        p->x448[0] = src->x448[0];
        p->x448[1] = src->x448[1];
        p->x448[2] = src->x448[2];
        p->x448[3] = src->x448[3];
        p->x448[4] = src->x448[4];
        p->x448[5] = src->x448[5];
        p->x448[6] = src->x448[6];
        p->x448[7] = src->x448[7];
        p->x448[8] = src->x448[8];
        p->x448[9] = src->x448[9];
        p->x448[10] = src->x448[10];
        p->x45e = src->x45e;
        p->x460 = src->x460;
        p->x464 = src->x464;
        p->x465 = src->x465;
        p->x466 = src->x466;
        p->x468[0] = src->x468[0];
        p->x468[1] = src->x468[1];
        p->x468[2] = src->x468[2];
        p->x468[3] = src->x468[3];
        p->x468[4] = src->x468[4];
        p->x468[5] = src->x468[5];
        p->x468[6] = src->x468[6];
        p->x468[7] = src->x468[7];
        p->x468[8] = src->x468[8];
        p->x47a = src->x47a;
        p->x47b = src->x47b;
        p->x47c = src->x47c;
        p->x47d = src->x47d;
        p->x47e = src->x47e;
        p->x47f = src->x47f;
        p->x480 = src->x480;
        p->x482 = src->x482;
        p->x483 = src->x483;
        p->x486 = src->x486;
        p->x488 = src->x488;
        p->x48a = src->x48a;
        p->x490[2] = src->x490[2];
        p->x490[3] = src->x490[3];
        p->x490[4] = src->x490[4];
        p->x490[5] = src->x490[5];
        p->x490[6] = src->x490[6];
        p->x490[7] = src->x490[7];
        p->x490[8] = src->x490[8];
        p->x490[9] = src->x490[9];
        p->x490[10] = src->x490[10];
        p->x49c = src->x49c;
    }
    return p;
}

void battleUnitCopy(BUnit* p, BUnit* unit)
{
    unitCopy(p, unit);
    p->unit = unit;
}

typedef struct Obj4C8 { u8 pad[0xfc]; } Obj4C8;
typedef struct Obj5C4 {
    u8 pad0[0xee];
    u16 xee;
    u8 padf0[0x104 - 0xf0];
    u8 x104;
    u8 pad105[0x11c - 0x105];
} Obj5C4;
typedef struct Holder {
    u8 pad[0xec];
#if TARGET_PC   /* Unit person / job / team slots */
    FE10_P32(Obj4C8) xec;
    FE10_P32(Obj5C4) xf0;
    FE10_P32(void) xf4;
#else
    Obj4C8* xec;
    Obj5C4* xf0;
    u32 xf4;
#endif
} Holder;

extern s8 lbl_804CB178;
extern s8 lbl_804CB179;
extern Obj4C8 lbl_803CA4C8;
extern Obj5C4 lbl_803CA5C4;
#if TARGET_PC
FE10_PROTO extern void *lbl_804CB814;
#else
extern u32 lbl_804CB814;
#endif
void personRecordInit(Obj4C8* p);
void jobRecordInit(Obj5C4* p);
void unitAnimPoolReset(void);

void unitStandInInit(Holder* h)
{
    if (!lbl_804CB178) {
        personRecordInit(&lbl_803CA4C8);
        lbl_804CB178 = 1;
    }
    if (!lbl_804CB179) {
        jobRecordInit(&lbl_803CA5C4);
        lbl_804CB179 = 1;
    }
    lbl_803CA5C4.xee |= 0x1000;
    lbl_803CA5C4.x104 = 100;
    unitAnimPoolReset();
    h->xf0 = &lbl_803CA5C4;
    h->xec = &lbl_803CA4C8;
    h->xf4 = lbl_804CB814;
}

extern BattleState lbl_803C8E80;

void unitSetHp(BUnit* u, int a);
void itemSlotSetUses(Item* it, u8 a);
void unitSetItemSlot(BUnit* u, u8 a, Item* it);
void unitCompactItems(BUnit* u);
void unitEquipWeapon(BUnit* u, int a);

/* BUnit::writeBack - copy battle results back to the real unit */
void battleFighterWriteBack(BUnit* p)
{
    BUnit* u;
    unitSetHp(p->unit, p->x114);
    u = p->unit;
    u->x110 = p->x110;
    u->x112 = p->x112;
    if (p->x444 >= 0) {
        itemSlotAssign(&p->item, &p->item2);
        itemSlotSetUses(&p->item, p->x47c);
        if (p->x47d != 0) {
            p->item.b5_7 = 0;
        }
        unitSetItemSlot(p->unit, p->x444, &p->item);
        unitCompactItems(p->unit);
        u = p->unit;
        u->x2d4[0] = p->x2d4[0];
        u->x2d4[1] = p->x2d4[1];
        u->x2d4[2] = p->x2d4[2];
        u->x2d4[3] = p->x2d4[3];
        u->x2d4[4] = p->x2d4[4];
        u->x2d4[5] = p->x2d4[5];
        u->x2d4[6] = p->x2d4[6];
        u->x2d4[7] = p->x2d4[7];
        u->x2d4[8] = p->x2d4[8];
        u->x2d4[9] = p->x2d4[9];
        u->x2d4[10] = p->x2d4[10];
        u->x2d4[11] = p->x2d4[11];
        if (!(lbl_803C8E80.flags & 0x8000) && p->x47c <= 0) {
            unitEquipWeapon(p->unit, -1);
        }
    }
}

extern Item lbl_803EC368; /* empty item */
ItemData* itemSlotAttrsPtr(Item* it);

/* returns the unit's usable weapon, or the empty item when broken/none */
static inline Item* bunit_weapon(BUnit* u)
{
    if (u->x47c <= 0) return &lbl_803EC368;
    if (u->x47d != 0) return &lbl_803EC368;
    return &u->item;
}

void equipClearIfFlagged(BUnit* p, BUnit* q)
{
    if (itemSlotAttrsPtr(bunit_weapon(q))->flags & 0x1000) {
        itemSlotClear(&p->item);
    }
    if (itemSlotAttrsPtr(bunit_weapon(p))->flags & 0x1000) {
        if (!(itemSlotAttrsPtr(bunit_weapon(q))->flags & 0x1000)) {
            itemSlotClear(&p->item);
        }
    }
}

void equipClearIfFlaggedAlt(BUnit* p, BUnit* q)
{
    if (itemSlotAttrsPtr(bunit_weapon(q))->flags & 0x80) {
        itemSlotClear(&p->item);
    }
    if (itemSlotAttrsPtr(bunit_weapon(p))->flags & 0x80) {
        if (!(itemSlotAttrsPtr(bunit_weapon(q))->flags & 0x80)) {
            itemSlotClear(&p->item);
        }
    }
}


extern void* lbl_804CA6E4;
extern void* lbl_804CA6E8;
extern void* lbl_804CA6EC;
Item* unitAccessoryItemNone(BUnit* p);
int skillTableHasName(void* a, void* b);

/* BUnit::updateWeaponEffects */
void battleUnitWeaponStateReset(BUnit* p)
{
    Item* it;
    p->x446 = 0;
    p->x45e = 0;
    if (bunit_weapon(p)->data != 0) {
        if (itemSlotAttrsPtr(bunit_weapon(p))->x0 & 0x200) return;
    }
    if (p->item2.data != 0) {
        p->x45e |= p->item2.data->xc;
    }
    it = unitAccessoryItemNone(p);
    if (it != 0 && it->data != 0) {
        p->x45e |= it->data->xc;
    }
    if (skillTableHasName(p->x12c, lbl_804CA6E4)) p->x45e |= 0x40;
    if (skillTableHasName(p->x12c, lbl_804CA6E8)) p->x45e |= 0x100;
    if (skillTableHasName(p->x12c, lbl_804CA6EC)) p->x45e |= 0x80;
}

u8 itemMinRangeBase(ItemData* d, BUnit* u);
u8 itemMaxRangeWithSkill(ItemData* d, BUnit* u);
s8 unitEquippedWeaponIndex(BUnit* p);
int unitWeaponUsableByFlags(BUnit* p, ItemData* d);

static inline int item_min_range(Item* it, BUnit* u)
{
    return it->data ? itemMinRangeBase(it->data, u) : 0;
}
static inline int item_max_range(Item* it, BUnit* u)
{
    return it->data ? itemMaxRangeWithSkill(it->data, u) : 0;
}

/* BUnit::equip(range, slot) */
void weaponSlotSetByRange(BUnit* p, int range, s8 slot)
{
    if (slot < 0) {
        p->x444 = unitEquippedWeaponIndex(p);
    } else {
        p->x444 = slot;
    }
    if (p->x444 < 0) {
        itemSlotClear(&p->item);
        itemSlotClear(&p->item2);
        return;
    }
    itemSlotAssign(&p->item, &p->arr1bc[p->x444]);
    itemSlotAssign(&p->item2, &p->arr1bc[p->x444]);
    p->x47c = p->item.uses;
    if (range != 0) {
        if (item_min_range(bunit_weapon(p), p) > range || item_max_range(bunit_weapon(p), p) < range) {
            itemSlotClear(&p->item);
        }
    }
    if (bunit_weapon(p)->data != 0) {
        if (!unitWeaponUsableByFlags(p, bunit_weapon(p)->data)) {
            itemSlotClear(&p->item);
        }
    }
    battleUnitWeaponStateReset(p);
}

/* BUnit::equipSlot */
void weaponSlotSet(BUnit* p, int slot)
{
    p->x444 = slot;
    if (p->x444 < 0) {
        itemSlotClear(&p->item);
        itemSlotClear(&p->item2);
        return;
    }
    itemSlotAssign(&p->item, &p->arr1bc[p->x444]);
    itemSlotAssign(&p->item2, &p->arr1bc[p->x444]);
    p->x47c = p->item.uses;
    if (bunit_weapon(p)->data != 0) {
        if (!unitWeaponUsableByFlags(p, bunit_weapon(p)->data)) {
            itemSlotClear(&p->item);
        }
    }
    battleUnitWeaponStateReset(p);
}

/* BUnit::equipItem */
void weaponSlotsSetAndCopy(BUnit* p, Item* it)
{
    p->x444 = -1;
    itemSlotAssign(&p->item, it);
    itemSlotAssign(&p->item2, it);
    p->x47c = it->uses;
    p->x45e = 0;
    if (bunit_weapon(p)->data != 0) {
        if (!unitWeaponUsableByFlags(p, bunit_weapon(p)->data)) {
            itemSlotClear(&p->item);
        }
    }
    battleUnitWeaponStateReset(p);
}

typedef struct X460 {
    u8 pad[8];
#if TARGET_PC   /* TerrainData record: big-endian file data */
    FE10_BP32(u8) x8;
#else
    u8* x8;
#endif
} X460;
extern u8 lbl_803EC898[];
extern void* lbl_804CA500;
X460* mapUnitTerrainRecord(void* tbl, BUnit* p);

void battleTerrainBonusSet(BUnit* p)
{
    p->x460 = mapUnitTerrainRecord(lbl_803EC898, p);
    if (p->x460 == 0) {
        p->x464 = 0;
        p->x465 = 0;
        p->x466 = 0;
    } else if (skillTableHasName(p->x12c, lbl_804CA500)) {
        p->x464 = p->x460->x8[4];
        p->x465 = p->x460->x8[5];
        p->x466 = p->x460->x8[3];
    } else {
        p->x464 = p->x460->x8[1];
        p->x465 = p->x460->x8[2];
        p->x466 = p->x460->x8[0];
    }
}

void battleTerrainBonusClear(BUnit* p)
{
    p->x464 = 0;
    p->x465 = 0;
    p->x466 = 0;
}
