#include "game/names.h"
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
#else
int skillTableHasName(void*, u32);
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C0;
FE10_PROTO extern void *lbl_804CA514;
#else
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

u32 aiUpdateLowHpFlag(Unit* u) {
    u32 r = 0;
    if (aiTeamIsAutomatic(u)) {
        int hp = u->hp;
        if ((f32)hp / (f32)unitEffectiveMaxHp(u) <= 0.8f) {
            r = 1;
            u->w3B4 |= 1;
        } else {
            r = 0;
            u->w3B4 &= ~1;
        }
    } else if (aiVersusModeActive()) {
        int hp = u->hp;
        if ((f32)hp / (f32)unitEffectiveMaxHp(u) <= 0.5f) {
            r = 1;
            u->w3B4 |= 1;
        } else {
            r = 0;
            u->w3B4 &= ~1;
        }
    } else {
        s16 max = unitEffectiveMaxHp(u);
        u32 pct = 100.0f * (f32)u->hp / (f32)max;
        u8* d = residentSymbolFind(u->w3A0);
        if (u->w3B4 & 1) {
            if (d[6] <= pct) {
                u->w3B4 &= ~1;
            } else {
                r = 1;
            }
        } else if (d[5] > pct) {
            r = 1;
            u->w3B4 |= 1;
        }
    }
    return r;
}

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

u32 aiStealOrChooseActionByCode(Unit* u, int a) {
    Map* m;
    int x, y;
    if (aiVersusModeActive() || aiTeamIsAutomatic(u)) {
        return 0;
    }
    if (a == lbl_803CA870.action) {
        return 0;
    }
    x = lbl_803CA870.x;
    m = &lbl_803EC898;
    y = lbl_803CA870.y;
    if (Slow(m, u, x, y)) {
        return 1;
    }
    return aiChooseActionForTile(u, x, y);
}

BOOL aiTryStealAfterMoveDefault(Unit* u) {
    Map* m;
    int x, y;
    if (aiVersusModeActive() || aiTeamIsAutomatic(u)) {
        return 0;
    }
    if (lbl_803CA870.action == 0x2D) {
        return 0;
    }
    x = lbl_803CA870.x;
    m = &lbl_803EC898;
    y = lbl_803CA870.y;
    if (Slow(m, u, x, y)) {
        return 1;
    }
    return 0;
}

u32 aiStealOrChooseAction(Unit* u) {
    Map* m;
    int x, y;
    if (aiVersusModeActive() || aiTeamIsAutomatic(u)) {
        return 0;
    }
    x = lbl_803CA870.x;
    m = &lbl_803EC898;
    y = lbl_803CA870.y;
    if (Slow(m, u, x, y)) {
        return 1;
    }
    return aiChooseActionForTile(u, x, y);
}

u32 aiPathFirstDoorTile(Unit* u, u8* p, s16* ox, s16* oy) {
    s16 x = u->x;
    s16 y = u->y;
    while (*p != 0x40) {
        switch (*p) {
        case 1: x--; break;
        case 2: x++; break;
        case 8: y--; break;
        case 4: y++; break;
        }
        {
            BOOL r = 0;
            if (x < lbl_803EC898.x0 || lbl_803EC898.x1 - 1 < x || y < lbl_803EC898.y0 || lbl_803EC898.y1 - 1 < y) {
                r = 1;
            }
            if (!r && kind5NodeExists(0xb, (s8)x, (s8)y)) {
                *ox = x;
                *oy = y;
                return 1;
            }
        }
        p++;
    }
    return 0;
}

u8 aiMoveToRetreatTile(Unit* u, u16 item) {
    s16 x, y;
    if (aiFindEventMoveTileForDefaultKey(u, 1, &x, &y)) {
        aiFillAndMoveToward(u, x, y, 1, item, 1, 0, -1);
        if (lbl_804183F0.done && x == lbl_803CA870.x && y == lbl_803CA870.y) {
            aiStartAction(0x2d, 0, (s8)x, (s8)y, -1, 0, 0);
        }
        return lbl_804183F0.done;
    }
    if (aiFindEventMoveTileForDefaultKey(u, 0, &x, &y)) {
        aiFillAndMoveToward(u, x, y, 1, item, 1, 0, -1);
        if (lbl_804183F0.done && x == lbl_803CA870.x && y == lbl_803CA870.y) {
            aiStartAction(0x2d, 0, (s8)x, (s8)y, -1, 0, 0);
        }
        return lbl_804183F0.done;
    }
    return 0;
}

u8 aiUseItemDetoxDrug(Unit* u, s8 a) {
    s16 x, y;
    if (((Bf110*)u)->st == 0) {
        return 0;
    }
    if (aiFindItemUseTile(u, 0, &x, &y)) {
        aiStartMove(4, (s8)x, (s8)y, u, (s8)x, (s8)y, a, 0, 0);
    }
    return lbl_804183F0.done;
}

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
void aiItemTableResolveHandles(void) {
    SkillAct* p = lbl_80387380;
    while (p->name) {
        p->item = itemRecordByName(p->name);
        p++;
    }
}
void aiPhaseMainStartMode1(void* parent) {
    spriteCreateActive(lbl_803873C8, parent);
    lbl_804183F0.flags = 1;
}
void aiPhaseMainStartMode10(void* parent) {
    spriteCreateActive(lbl_803873F0, parent);
    lbl_804183F0.flags = 0x10;
}
void aiPhaseMainStartMode8(void* parent) {
    spriteCreateActive(lbl_803873C8, parent);
    lbl_804183F0.flags = 8;
}
}
