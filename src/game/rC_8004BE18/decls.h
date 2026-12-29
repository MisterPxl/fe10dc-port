#include "game/names.h"
#ifndef RC_8004BE18_DECLS_H
#define RC_8004BE18_DECLS_H

#include "game/rC_8004BE18/types.h"
#include "game/rC_8004BE18/labels.h"



extern Unit* lbl_804CB3D8;
extern void* lbl_804CB3E0;
extern ItemRef lbl_804CB3E8;
extern ItemSlot lbl_803CAAE0;
extern u8 lbl_803CAB20[];
extern u8 lbl_803CAB08[];
extern struct FlagTable lbl_803CAB38;

extern "C" void itemRowDrawInfoPanel(ItemSlot* slot, int arg, s16 x, s16 y);
extern "C" int gameDataHasConvoy(struct FlagTable* p);
extern "C" void moveLimitViewStop(void);
extern "C" void moveLimitViewStart(void);


static inline ItemSlot* getSlot(int idx) {
    if (idx == 7) {
        return &lbl_803CAAE0;
    }
    return &lbl_804CB3D8->items[idx];
}

extern "C" int itemSlotRepairable(ItemSlot* s);
extern "C" u8 unitStealBlockReason(Unit* u, ItemSlot* s);
extern "C" int unitCanStealItem(Unit* u, ItemSlot* s);
extern "C" MenuProc* spriteCreateActive(void* p, MenuProc* proc);
extern "C" MenuProc* menuNodeChainLastSameKind(void* p);
extern "C" void menuNodeRebuildRows(MenuProc* p);
extern "C" void nodeUnblock(MenuProc* p);
extern "C" void unitRemoveItemSlot(Unit* u, s8 idx);
extern "C" int unitInventoryIsEmpty(Unit* u);
extern "C" void unitRefreshTransformItemFlag(Unit* u);
extern "C" int unitCanActOnItem(Unit* u, ItemData* d);
extern f32 lbl_804CCEA4;
extern u8 lbl_8037B348[];
extern u8 lbl_804CB3B0[8];
extern u8 lbl_803CAA68[];
extern u8 lbl_8037D8A0[];


typedef struct ProcXY {
    u8 pad0[0x30];
    s16 x;
    s16 y;
} ProcXY;

typedef struct Word { int i0; u8 pad[0x1204]; } Word;
extern Word lbl_803E7320;
typedef struct MapThing {
    s8 b0;
    s8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
} MapThing;
extern u8 lbl_803CB770[];
extern u8 lbl_803EC898[];
extern u8 lbl_8037D950[];
extern "C" void adjacentScanTradePartners(Unit* u, s8 idx);
extern "C" void unitEquipItem(Unit* u, int idx);
extern "C" u8 unitEquippedWeaponIndex(Unit* u);
extern "C" int unitCanUseWeaponOrStaff(Unit* u, ItemData* d);
extern "C" int itemUseEffectUsableNow(Unit* u, ItemData* d);
extern "C" int itemIsMenuUsable(Unit* u, ItemData* d);
extern "C" int unitStaffItemUsableCheck(Unit* u, ItemData* d);
#if TARGET_PC
extern "C" void menuRowItemBattlePrepare(void* a, void* b, void* c);
#else
extern "C" void menuRowItemBattlePrepare(void);
#endif
extern "C" MapThing* mapObjFindAt(void* p, s8 x, s8 y, int n);
extern "C" ItemSlot* sharedItemSlotInit(MapThing* m);
extern "C" ItemData* itemRecordById(u8 id);
extern "C" u8 itemMaxRangeWithSkill(ItemData* x, Unit* u);
extern "C" u8 itemMinRangeBase(ItemData* x, Unit* u);
extern "C" void mapRangeFillFrom(void* p, s8 x, s8 y, u8 a, u8 b);
extern "C" void mapRangeClipToSide(void* p, s8 x, s8 y, u8 a);

static inline u32 dataFlag4(ItemSlot* s) { return itemSlotAttrsPtr(s)->flags4 & 4; }

static inline u8 getItemType(ItemData* d) {
    return d ? d->type : 0x13;
}

static inline void refreshProc(MenuProc* p) {
    u8 t = p->a6;
    menuNodeRebuildRows(p);
    p->a6 = t;
}

extern "C" void mapPlaneFill(void* p, int a, int b);
extern "C" void mapPlaneSelect(void* p, int a);
extern "C" int unitCanUseWeaponItem(Unit* u, ItemData* d);
extern "C" void weaponRangeTilesVisit(Unit* u, ItemData* d);
extern "C" void weaponRangeUnitsVisit(Unit* u, ItemData* d);
extern "C" void ordersMenuOpen(void* b);
typedef struct Bytes4 { u8 b[4]; } Bytes4;
typedef struct Bytes8 { u8 b[8]; } Bytes8;
extern "C" Bytes4* textColourGet(int id);
#if TARGET_PC
extern "C" FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
extern "C" void gfxSetColourPacked(Bytes4* p);
#endif
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct FlagTable {
    u8 pad0[0x10];
    u8 b10;             /* 0x10 */
    u8 pad11[0x144 - 0x11];
    FE10_P32(char) names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;
#else
typedef struct FlagTable {
    u8 pad0[0x10];
    u8 b10;             /* 0x10 */
    u8 pad11[0x144 - 0x11];
    char* names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;
#endif
typedef struct Word0 { u32 w0; } Word0;
extern "C" Word0* gameDataSettingsPtr(FlagTable* t);
extern "C" int gameDataChapterNotMainStory(FlagTable* t);
extern "C" int skillTableHasName(void* p, void* q);
extern "C" int unitLinkChainLength(void* p);
extern "C" u32 stringHash(const char* s);
extern "C" int fn_80291188(const char* a, const char* b);
extern "C" int unitHasShoveSkill(Unit* u);
extern "C" void flutterOverlayPrepareNop(Unit* u);
extern "C" void unitAttackRangeMarkFromTile(Unit* u);
extern void* lbl_804CA4D8;
extern void* lbl_804CB814;

static inline u8 itemStatA(ItemData* d, Unit* u) {
    return d ? itemMinRangeBase(d, u) : 0;
}
static inline u8 itemStatB(ItemData* d, Unit* u) {
    return d ? itemMaxRangeWithSkill(d, u) : 0;
}

static inline int flagFind(FlagTable* t, const char* name) {
    u32 h = stringHash(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
static inline bool flagTestBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return t->bits[i >> 3] & (1 << (i & 7));
}
static inline bool flagGetBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return flagTestBit(t, i);
}
static inline bool flagGet(FlagTable* t, const char* name) {
    if (name[0] == 0) {
        return false;
    }
    return flagGetBit(t, flagFind(t, name));
}
static inline bool flagExists(FlagTable* t, const char* name) {
    if (flagFind(t, name) >= 0 && flagGet(t, name)) {
        return true;
    }
    return false;
}

extern void* lbl_804CA4EC;
extern void* lbl_804CA4F0;
extern void* lbl_804CA4F4;
extern void* lbl_804CA510;
extern void* lbl_804CA5BC;
extern void* lbl_804CA5C0;
extern void* lbl_804CA5E0;
extern void* lbl_804CA62C;
extern void* lbl_804CA630;
extern void* lbl_804CA650;
extern void* lbl_804CA654;
extern void* lbl_804CA658;
extern void* lbl_804CA678;
extern void* lbl_804CA69C;
extern void* lbl_804CA6D8;
extern void* lbl_804CA6F0;
extern void* lbl_804CA6F4;
extern void* lbl_804CA6F8;
extern void* lbl_804CB5B8;
extern "C" s8 unitGetTransformGauge(Unit* u);
extern "C" void healingHandTargetsScan(Unit* u);
static inline int unitHas(void* key) { return skillTableHasName(lbl_803CA870.unit->x12c, key); }

extern "C" ItemData* itemRecordByName(const char* name);
extern "C" void reachScanForWounded(Unit* u, ItemData* d);
extern "C" void reachScanForAfflicted(Unit* u, ItemData* d);
extern "C" void stealTargetsScan(Unit* u);
extern "C" int menuGaldrAnyActive(void);
extern "C" void takeTargetsScan(Unit* u);
extern "C" void giveTargetsScan(Unit* u);
extern "C" void dropOffTilesScan(Unit* u);
extern "C" void rescueTargetsScan(Unit* u);
extern "C" void catchTargetsScan(Unit* u);
extern "C" void smiteShoveTargetsScan(Unit* u, int n);

extern u8 lbl_803CAA98[];
extern u8 lbl_803CAA8C[];
extern u8 lbl_803CAA80[];
extern u8 lbl_803CAA74[];
#if TARGET_PC   /* Wii objects with the MWCC vptr at +0 (fe10/vcall.h) */
class ProcBase {
public:
    uint32_t fe10_vt;
    void* v0c() { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x0C); }
};
#else
class ProcBase {
public:
    VPAD(0)
    virtual void* v0c();                     /* 0x0C */
};
#endif
extern "C" void noticePopupAdd(void* p, int a, int b, int c);
#if TARGET_PC
extern "C" FE10_PROTO void menuGaldrListWindowOpen(ptr32<const void>);
#else
extern "C" void menuGaldrListWindowOpen(void* p);
#endif
extern "C" int unitCanUseStaffItem(Unit* u, ItemData* d);
extern "C" int itemUseEffectCanUse(Unit* u, ItemData* d);

extern "C" void ballistaTargetScan(Unit* u, MapThing* m);

extern "C" void evilEyeTargetsScan(Unit* u);
extern "C" u8 pairListFirstTerrainGroup(Word* w);

static inline ItemSlot* cmdItem(int i) { return &lbl_803CA870.unit->items[i]; }

static inline bool tryUseItems(void) {
    int i;
    for (i = 0; i < 7; i++) {
        ItemSlot* s = cmdItem(i);
        if (s == 0 || s->data == 0) {
            break;
        }
        if ((itemSlotAttrsPtr(s)->flags4 & 1) && (itemSlotAttrsPtr(s)->flags4 & 0x10) == 0 &&
            unitCanUseWeaponItem(lbl_803CA870.unit, s->data)) {
            weaponRangeUnitsVisit(lbl_803CA870.unit, s->data);
            if (lbl_803E7320.i0) {
                return true;
            }
        }
    }
    return false;
}

extern "C" void adjacentScanSupportPartner(Unit* u);
extern "C" void talkTargetsScan(Unit* u);
#if TARGET_PC
extern "C" FE10_PROTO int unitPairBothFreeToAct(Unit* u, p32arg);
#else
extern "C" int unitPairBothFreeToAct(Unit* u, int n);
#endif
extern "C" void extinctionTargetsScan(Unit* u);
extern "C" void torchTargetsScan(Unit* u);
extern "C" Pos8* recordListAt(Word* w, int n);

struct Mask {
    u8 v;
    Mask() {}
    Mask(const Mask& o) { v = o.v; }
    bool test(const Mask& o) const { return v & o.v; }
};
#if TARGET_PC
class MaskObj {
public:
    uint32_t fe10_vt;
    Mask v60() { return fe10_vcall_vt<Mask>(this, this->fe10_vt, 0x60); }
};
#else
class MaskObj {
public:
    VPAD(0) VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
    VPAD(8) VPAD(9) VPAD(10) VPAD(11) VPAD(12) VPAD(13) VPAD(14) VPAD(15)
    VPAD(16) VPAD(17) VPAD(18) VPAD(19) VPAD(20) VPAD(21)
    virtual Mask v60();                      /* 0x60 */
};
#endif
#if TARGET_PC   /* the definition (rH fn_8012BA20.cpp) takes the result as `u8* d`, MWCC's struct-return
   pointer; a `Mask` result would come back through x8 on arm64 and `u` would land in `d` */
extern "C" void fe10_raw_8012C5D8(u8* d, Unit* u) FE10_ASM_SYM("fn_8012C5D8");
static inline Mask fe10_mask_8012C5D8(Unit* u) { Mask m; fe10_raw_8012C5D8(&m.v, u); return m; }
#define fn_8012C5D8(u) fe10_mask_8012C5D8(u)
#else
extern "C" Mask unitUnlockFlags(Unit* u);
#endif
extern "C" void doorOrChestTargetsScan(Unit* u, const Mask& m);
extern f32 lbl_804CCEA0;

extern "C" int kind5NodeExists(int n, s8 x, s8 y);
extern "C" int kind5NodeCriteriaRunFirst(int n, s8 x, s8 y);
#if TARGET_PC
extern "C" FE10_PROTO struct Slot * skillTableFindByName(void* p, void* q);
#else
extern "C" int skillTableFindByName(void* p, void* q);
#endif

extern "C" void mapMoveCostGridBuildForUnit(void* p, Unit* u);
#if TARGET_PC
extern "C" FE10_PROTO void mapMoveCostArmyFlagsSet(void* p, p32arg);
#else
extern "C" void mapMoveCostArmyFlagsSet(void* p, int n);
#endif
extern "C" void mapMoveRangeFloodFill(void* p, s8 x, s8 y, int n);
extern "C" void mapCursorSetTilePos(FlagTable* t, f32 x, f32 y);
extern "C" CursorRef* gameDataArmyOrders(FlagTable* t, int n);

#endif
