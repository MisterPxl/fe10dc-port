#include "game/names.h"
/* aiTakeHealItemFromUnit: functionally equal (regs level per tools/check_regs.py; registers differ from the original). AI: use a healing staff on the best ally. Declarations copied from fn_80163178.cpp (bodies stripped). */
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
#if TARGET_PC
struct Bf110 { u8 pad[0x110]; u16 : 13; u16 st : 3; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Bf110 { u8 pad[0x110]; u16 st : 3; };
#endif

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
#if TARGET_PC
FE10_PROTO u8* residentSymbolFind(p32arg);
#else
u8* residentSymbolFind(u32);
#endif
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
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
FE10_PROTO extern void *lbl_804CA5C0;
FE10_PROTO extern void *lbl_804CA514;
#else
int skillTableHasName(void*, u32);
extern u32 lbl_804CA5C0;
extern u32 lbl_804CA514;
#endif
void mapPlaneSelect(Map*, int);
void mapPlaneFill(Map*, int, int);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
u32 aiStealFromBestListedUnit(Unit*, Filt*);
u32 aiChooseActionForTile(Unit*, int, int);
int aiFindEventMoveTileForDefaultKey(Unit*, int, s16*, s16*);
void aiFillAndMoveToward(Unit*, int, int, int, u16, int, int, int);
#if TARGET_PC
FE10_PROTO void aiStartAction(u8, p32arg, int, int, int, int, int);
#else
void aiStartAction(u8, int, int, int, int, int, int);
#endif
int kind5NodeExists(int, int, int);
u8* aiActiveSeqRecordGet(void);
}

#if TARGET_PC
/* fn_8010F4F0.c: a campaign's healing item is a copy */
extern "C" FE10_PROTO void *(*fe10_item_original)(void *);
#endif
static inline s8 ItemVal(Unit* u, Inv* inv) {
    void* item = inv->item;
    int r = 0;
#if TARGET_PC
    if (fe10_item_original) item = fe10_item_original(item);
#endif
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
#if TARGET_PC
struct SkillAct {
    FE10_P32(char) name;
    FE10_P32(void) item;
    FE10_P32(void) func;
};
#else
struct SkillAct {
    char* name;
    void* item;
    void* func;
};
#endif
extern SkillAct lbl_80387380[];
void aiItemTableResolveHandles(void);
void aiPhaseMainStartMode1(void* parent);
void aiPhaseMainStartMode10(void* parent);
void aiPhaseMainStartMode8(void* parent);
}


struct Filt2 { void* vt; Unit* u; };
struct Filt3 { void* vt; Unit* u; Filt3(void* v, Unit* w) { vt = v; u = w; } };
/* ---- aiTakeHealItemFromUnit ---- */
u8 aiTakeHealItemFromUnit(Unit* u, int a) {
    Map* m = &lbl_803EC898;
    Unit* tu;
    Inv* best;
    int n;
    int bi;
    if (unitFirstFreeItemSlot(u) < 0) {
        return 0;
    }
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    {
        Filt f(lbl_80387328, u);
        aiFillTargetListInReach(u, &f);
    }
    tu = 0;
    best = 0;
    for (n = 0; n < lbl_803E7320->n; n++) {
        Unit* v;
        Inv* p;
        int i;
        v = armyUnitRecordFromIndex(recordListAt(lbl_803E7320, n));
        p = v->inv;
        for (i = 0; i < 7; i++, p++) {
            if (!p || !p->item) break;
            if (itemIsMenuUsable(u, p->item)) {
                if (ItemB(p->item, 0x12) == 0xE && ItemB(p->item, 0x14) == 0x81) {
                    if (!best) {
                        best = p;
                        tu = v;
                        bi = i;
                    } else {
                        Inv* r = aiBetterItemSlot(u, p, best);
                        if (r != best) {
                            best = r;
                            tu = v;
                            bi = i;
                        }
                    }
                }
            }
        }
    }
    if (tu) {
        Filt2 g;
        s16 x, y;
        int tx = tu->x;
        int ty = tu->y;
        g.vt = lbl_80387338;
        g.u = u;
        aiPickFreeNeighbourTile(u, a, tx, ty, (Filt*)&g, &x, &y);
        aiStartMove(0x35, (s8)x, (s8)y, tu, (s8)x, (s8)y, (s8)bi, 0, 0);
        u->h3BE = ItemVal(u, best);
    }
    return lbl_804183F0.done;
}
