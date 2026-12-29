#include "game/names.h"
/* Round 23 (r23b), exact: battleWeaponSlotFixForRange. From equiv/fn_8002EB30.c with the two byte stores in the other source order
 * (x47c = uses, then x483 = 1); the scheduler puts them back in the original order with the original registers. */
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
void unitFlagGroupWrite(void* a, void* b);

void unitFlagGroupRead(void* a, void* b);


/* The chain of null checks comes from inlined C++ base-class destructors. */
static inline void d6(BUnit* p) { if (p) { fn_8028C0D0(p->arr1bc, itemSlotDtor, 0x28, 7); } }
static inline void d5(BUnit* p) { if (p) { d6(p); } }
static inline void d4(BUnit* p) { if (p) { d5(p); } }
static inline void d3(BUnit* p) { if (p) { d4(p); } }
static inline void d2(BUnit* p) { if (p) { d3(p); } }
static inline void d1(BUnit* p) { if (p) { d2(p); } }
static inline void d0(BUnit* p) { if (p) { d1(p); } }
BUnit* unitRecordDtor(BUnit* p, int f);


static inline void bunit_dtor(BUnit* p)
{
    if (p) {
        battleFieldsReset(p);
        itemSlotDtor(&p->item2, -1);
        itemSlotDtor(&p->item, -1);
        d0(p);
    }
}
BTrio* battleUnitsDtor(BTrio* p, int f);

void battleFieldsReset(BUnit* p);

BUnit* battleUnitDeepCopy(BUnit* p, BUnit* src);

void battleUnitCopy(BUnit* p, BUnit* unit);


typedef struct Obj4C8 { u8 pad[0xfc]; } Obj4C8;
typedef struct Obj5C4 {
    u8 pad0[0xee];
    u16 xee;
    u8 padf0[0x104 - 0xf0];
    u8 x104;
    u8 pad105[0x11c - 0x105];
} Obj5C4;
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct Holder {
    u8 pad[0xec];
    FE10_P32(Obj4C8) xec;
    FE10_P32(Obj5C4) xf0;
    u32 xf4;
} Holder;
#else
typedef struct Holder {
    u8 pad[0xec];
    Obj4C8* xec;
    Obj5C4* xf0;
    u32 xf4;
} Holder;
#endif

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
void unitStandInInit(Holder* h);


extern BattleState lbl_803C8E80;

void unitSetHp(BUnit* u, int a);
void itemSlotSetUses(Item* it, u8 a);
void unitSetItemSlot(BUnit* u, u8 a, Item* it);
void unitCompactItems(BUnit* u);
void unitEquipWeapon(BUnit* u, int a);
void battleFighterWriteBack(BUnit* p);


extern Item lbl_803EC368; /* empty item */
ItemData* itemSlotAttrsPtr(Item* it);

/* returns the unit's usable weapon, or the empty item when broken/none */
static inline Item* bunit_weapon(BUnit* u)
{
    if (u->x47c <= 0) return &lbl_803EC368;
    if (u->x47d != 0) return &lbl_803EC368;
    return &u->item;
}
void equipClearIfFlagged(BUnit* p, BUnit* q);

void equipClearIfFlaggedAlt(BUnit* p, BUnit* q);



extern void* lbl_804CA6E4;
extern void* lbl_804CA6E8;
extern void* lbl_804CA6EC;
Item* unitAccessoryItemNone(BUnit* p);
int skillTableHasName(void* a, void* b);
void battleUnitWeaponStateReset(BUnit* p);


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
void weaponSlotSetByRange(BUnit* p, int range, s8 slot);

void weaponSlotSet(BUnit* p, int slot);

void weaponSlotsSetAndCopy(BUnit* p, Item* it);


#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct X460 {
    u8 pad[8];
    FE10_P32(u8) x8;
} X460;
#else
typedef struct X460 {
    u8 pad[8];
    u8* x8;
} X460;
#endif
extern u8 lbl_803EC898[];
extern void* lbl_804CA500;
X460* mapUnitTerrainRecord(void* tbl, BUnit* p);
void battleTerrainBonusSet(BUnit* p);

void battleTerrainBonusClear(BUnit* p);


/* ---- from build/tmp/r19hpbs/frag_eb30.c ---- */
int unitCanTransform(BUnit* p, int x);
/* BUnit: counter-equip at range 1 from the second item copy. */
void battleWeaponSlotFixForRange(BUnit* p, int x)
{
    if (unitCanTransform(p, x) != 0) {
        if (item_min_range(&p->item2, p) > x || item_max_range(&p->item2, p) < x) return;
        if (x == 1) {
            itemSlotAssign(&p->item, &p->item2);
            p->x47c = p->item.uses;
            p->x483 = 1;
            battleUnitWeaponStateReset(p);
        }
    }
}