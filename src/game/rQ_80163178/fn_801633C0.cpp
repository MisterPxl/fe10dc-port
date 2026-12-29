#include "game/names.h"
/* aiBetterItemSlot (0x1F8): exact (round m12). Picks the better of two healing items. From equiv/fn_801633C0.cpp.
   Levers:
   - the ItemVal() inline is written out twice with function-level locals (item1/r1, item2/r2); with the inline
     the item pointer and the result swap r28/r29 in the second copy;
   - the second value is first an s8 temporary t2 (r0): `t2 = r2; vb = t2; if (va != t2) { if (va > t2) {
     t = a; vb = va; a = b; va = t2; b = t; } ...` (the draft copied vb into t2 inside the swap);
   - declaration order r2, vb, miss, item1, hp, r1, va, item2, t2, t (hill climb). */
/* AI: healing and retreat decisions, 80163178.. */
#include "game/rQ_80163178/types.h"
#pragma use_lmw_stmw on

struct Filt {
    void* vt;
    Unit* u;
    Filt(void* v, Unit* w) {
        u = w;
        vt = v;
    }
};
struct Bf110 { u8 pad[0x110]; u16 st : 3; };

#define MAPW (lbl_803EC898.x1)

struct ListHdr { int n; };
static inline u8 ItemB(u8* it, int off) { return it ? it[off] : 0x13; }

extern "C" {
extern ListHdr lbl_803E7320[];
int unitFirstFreeItemSlot(Unit*);
void aiFillTargetListInReach(Unit*, Filt*);
void* recordListAt(ListHdr*, int);
Unit* armyUnitRecordFromIndex(void* e);
void aiPickFreeNeighbourTile(Unit*, int, int, int, Filt*, s16*, s16*);
s16 unitEffectiveMaxHp(Unit*);
int aiVersusModeActive(void);
int aiTeamIsAutomatic(Unit*);
u8* residentSymbolFind(u32);
void* itemRecordByName(char*);
int itemHealAmount(void*);
int fn_8028DB44(int);
int itemIsMenuUsable(Unit*, void*);
u32 aiFindItemUseTile(Unit*, int, void*, void*);
void aiStartMove(u8, int, int, Unit*, int, int, int, int, int);
extern char lbl_80387374[];
extern char lbl_80387364[];
extern char lbl_80387354[];
extern char lbl_80387348[];
extern u8 lbl_80387308[];
extern u8 lbl_80387328[];
extern u8 lbl_80387338[];
int skillTableHasName(void*, u32);
extern u32 lbl_804CA5C0;
extern u32 lbl_804CA514;
void mapPlaneSelect(Map*, int);
void mapPlaneFill(Map*, int, int);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
u32 aiStealFromBestListedUnit(Unit*, Filt*);
u32 aiChooseActionForTile(Unit*, int, int);
int aiFindEventMoveTileForDefaultKey(Unit*, int, s16*, s16*);
void aiFillAndMoveToward(Unit*, int, int, int, u16, int, int, int);
void aiStartAction(u8, int, int, int, int, int, int);
int kind5NodeExists(int, int, int);
u8* aiActiveSeqRecordGet(void);
}

static inline s8 ItemVal(Unit* u, Inv* inv) {
    void* item = inv->item;
    int r = 0;
    if (item == itemRecordByName(lbl_80387374)) {
        r = itemHealAmount(item);
    } else if (item == itemRecordByName(lbl_80387364)) {
        r = itemHealAmount(item);
    } else if (item == itemRecordByName(lbl_80387354)) {
        r = itemHealAmount(item);
    } else if (item == itemRecordByName(lbl_80387348)) {
        r = unitEffectiveMaxHp(u);
    }
    return r;
}

static inline int InvIdx(Inv* q, Inv* best) {
    int idx;
    for (idx = 0; idx < 7; idx++, q++) {
        if (best == q) break;
    }
    return idx;
}

extern "C" {

u32 aiUpdateLowHpFlag(Unit* u);

Inv* aiBetterItemSlot(Unit* u, Inv* a, Inv* b);

}

extern "C" {

u32 aiUseItemOnSelf(Unit* u, int a);

u8 aiTakeHealItemFromUnit(Unit* u, int a);

u32 aiStealOrChooseActionByCode(Unit* u, int a);
}
static inline u8 Slow(Map* m, Unit* u, int x, int y) {
    if (skillTableHasName(u->skills, lbl_804CA5C0)) {
        mapPlaneSelect(m, 6);
        mapPlaneFill(m, 0xc, -1);
        m->cur[x + y * 0x40] = 0;
        {
            Filt f(lbl_80387308, u);
            if (aiStealFromBestListedUnit(u, &f)) {
                return lbl_804183F0.done;
            }
        }
    }
    return 0;
}
extern "C" {

u32 aiStealOrChooseActionByCode(Unit* u, int a);

BOOL aiTryStealAfterMoveDefault(Unit* u);

u32 aiStealOrChooseAction(Unit* u);

u32 aiPathFirstDoorTile(Unit* u, u8* p, s16* ox, s16* oy);

u8 aiMoveToRetreatTile(Unit* u, u16 item);

u8 aiUseItemDetoxDrug(Unit* u, s8 a);

}
extern "C" {
extern u8 lbl_803873C8[];
extern u8 lbl_803873F0[];
struct SkillAct {
    char* name;
    void* item;
    void* func;
};
extern SkillAct lbl_80387380[];
void aiItemTableResolveHandles(void);
void aiPhaseMainStartMode1(void* parent);
void aiPhaseMainStartMode10(void* parent);
void aiPhaseMainStartMode8(void* parent);
}


Inv* aiBetterItemSlot(Unit* u, Inv* a, Inv* b) {
    int r2;
    s8 vb;
    s32 miss;
    void* item1;
    int hp;
    int r1;
    s8 va;
    void* item2;
    s8 t2;
    Inv* t;
    item1 = a->item;
    r1 = 0;
    if (item1 == itemRecordByName(lbl_80387374)) {
        r1 = itemHealAmount(item1);
    } else if (item1 == itemRecordByName(lbl_80387364)) {
        r1 = itemHealAmount(item1);
    } else if (item1 == itemRecordByName(lbl_80387354)) {
        r1 = itemHealAmount(item1);
    } else if (item1 == itemRecordByName(lbl_80387348)) {
        r1 = unitEffectiveMaxHp(u);
    }
    va = r1;
    item2 = b->item;
    r2 = 0;
    if (item2 == itemRecordByName(lbl_80387374)) {
        r2 = itemHealAmount(item2);
    } else if (item2 == itemRecordByName(lbl_80387364)) {
        r2 = itemHealAmount(item2);
    } else if (item2 == itemRecordByName(lbl_80387354)) {
        r2 = itemHealAmount(item2);
    } else if (item2 == itemRecordByName(lbl_80387348)) {
        r2 = unitEffectiveMaxHp(u);
    }
    t2 = r2;
    vb = t2;
    if (va != t2) {
        if (va > t2) {
            t = a;
            vb = va;
            a = b;
            va = t2;
            b = t;
        }
        hp = u->hp;
        miss = unitEffectiveMaxHp(u) - hp;
        if (fn_8028DB44(miss - va) <= fn_8028DB44(miss - vb)) {
            return a;
        }
        return b;
    } else {
        if (a->uses < b->uses) {
            return a;
        }
        if (a->uses > b->uses) {
            return b;
        }
        return a;
    }
}
