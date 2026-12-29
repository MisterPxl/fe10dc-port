#include "game/names.h"
/* NOT MATCHING, not compiled. unitHandleZeroHp (7 words: name and table walker swapped), unitLeaveField (69 words: want v r31, t r30, u r29), unitFindDropTile (about 60 words of colouring). */
/* Unit death and removal, level-based stats, class change, 8011E414..80120378. */
#include "game/rH_80112B48/unit.h"
#include "game/rH_80112B48/map.h"
#pragma auto_inline off

extern "C" {

extern Map lbl_803EC898;
#if TARGET_PC
struct FlagTable {
    u8 pad0[0x10];
    u8 b10;
    u8 pad11[0x144 - 0x11];
    FE10_P32(const char) names[0x80]; /* 0x144 */
    u32 hashes[0x80];        /* 0x344 */
    u8 bits[0x10];           /* 0x544 */
};
#else
struct FlagTable {
    u8 pad0[0x10];
    u8 b10;
    u8 pad11[0x144 - 0x11];
    const char* names[0x80]; /* 0x144 */
    u32 hashes[0x80];        /* 0x344 */
    u8 bits[0x10];           /* 0x544 */
};
#endif
extern FlagTable lbl_803CAB38;
struct Side { u8 v[0xc]; };
extern u8* lbl_804CB814;
extern char lbl_80369010[];
extern void* lbl_804CA58C;
extern void* lbl_804CA598;
extern void* lbl_804CA5BC;
extern void* lbl_804CA6F8;

extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern void unitSetHp(Unit*, int);
extern void unitTransformUpdate(Unit*, int);
extern void unitInitTransformGauge(Unit*);
extern void unitModelStop(Unit*, int);
extern s16 unitEffectiveMaxHp(Unit*);
extern u32 stringHash(const char*);
extern int fn_80291188(const char*, const char*);
extern u8* gameDataCurrentChapterRecord(FlagTable*);
extern int gameDataHasConvoy(FlagTable*);
extern void armyListRemove(u8*, Unit*);
extern void armyListAddFront(void*, Unit*);
extern void armyListAddBack(void*, Unit*);
extern void unitClearAllSupports(Unit*);
extern void* convoyListForCurrentArmy(void);
extern void itemListStoreDiscardingCheapest(void*, Inv*);
extern void itemSlotClear(Inv*);
extern void unitCompactItems(Unit*);
extern void unitIsDuplicateOfOther(Unit*);
extern void unitRecordReset(Unit*, int);
extern void unitSetTilePosition(Unit*, int, int);
extern void unitRemoveTemporaryItems(Unit*);
extern void unitClearDropMarks(Unit*);
extern void mapPlaneSelect(Map*, int);
extern void mapMoveCostGridBuildForUnit(Map*, Unit*);
extern void mapMoveCostArmyFlagsSet(Map*, void*);
extern void mapMoveRangeFloodFill(Map*, int, int, int);
extern s16 mapTileMoveCostForUnit(Map*, int, int);
extern u8* mapCellTerrainRecord(Map*, int, int);

BOOL unitLeaveField(Unit* u);

static inline BOOL IsRanged(int k) {
    switch (k) {
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
        return 1;
    case 6:
    default:
        return 0;
    }
}

static inline BOOL TeamIs0(Unit* u) {
    switch (u->team[8]) {
    case 0:
        return 1;
    default:
        return 0;
    }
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

static inline BOOL InvA(Inv* e) {
    BOOL t = 1;
    if ((*(u32*)itemSlotAttrsPtr(e) & 0x20000) == 0 && e->bit10 == 0) {
        t = 0;
    }
    return t;
}

static inline BOOL InvB(Inv* e) {
    BOOL t = 1;
    if ((*(u32*)itemSlotAttrsPtr(e) & 0x1000000) == 0 && e->bit4 == 0) {
        t = 0;
    }
    return t;
}

#pragma push
#pragma use_lmw_stmw on
BOOL unitHandleZeroHp(Unit* u) {
    if (u->hp != 0) {
        return 0;
    }
    if (skillTableHasName(u->skills, lbl_804CA58C)) {
        unitSetHp(u, 1);
        u->flags &= ~(u64)0x800;
        return 0;
    }
    unitTransformUpdate(u, 0);
    unitInitTransformGauge(u);
    u->flags10C |= 8;
    unitModelStop(u, 1);
    if (!(u->flags10C & 0x20000000)) {
        s8 k = u->b380;
        if (IsRanged(k)) {
            unitSetHp(u, unitEffectiveMaxHp(u));
            return unitLeaveField(u);
        }
        if (TeamIs0(u) || k == 6) {
            u8* p = gameDataCurrentChapterRecord(&lbl_803CAB38);
BOOL t;
const char* n = lbl_80369010 + 0xa;
            if (flagGet(&lbl_803CAB38, n)) {
                t = 0;
            } else if (IsRanged(u->b380)) {
                t = 1;
            } else if (skillTableHasName(u->skills, lbl_804CA598)) {
                t = 1;
            } else {
                t = (*((u8*)u->person + 0xe0) & (p[0x8e] & 0x1f)) != 0;
            }
            if (t) {
                if (skillTableHasName(u->skills, lbl_804CA598)) {
                    unitSetHp(u, unitEffectiveMaxHp(u));
                    return unitLeaveField(u);
                }
                u->flags10C |= 0x20;
            }
            armyListRemove(u->team, u);
            armyListAddFront(lbl_804CB814 + 0x48, u);
            u->flags |= 0x8000ULL;
            *((u8*)u + 0x38e) = lbl_803CAB38.b10;
            unitClearAllSupports(u);
            if (gameDataHasConvoy(&lbl_803CAB38)) {
                int i;
Inv* e = u->inv;BOOL t2;
                for (i = 0; i < 7; i++) {
                    if (e == 0 || e->item == 0) {
                        break;
                    }
                    t2 = 1; if ((*(u32*)itemSlotAttrsPtr(e) & 0x20000) == 0 && e->bit10 == 0) { t2 = 0; }
                    if (t2 != 0 && !(*(u32*)(itemSlotAttrsPtr(e) + 4) & 4)) {
                    t2 = 1; if ((*(u32*)itemSlotAttrsPtr(e) & 0x1000000) == 0 && e->bit4 == 0) { t2 = 0; }
                    if (t2 == 0) {
                        itemListStoreDiscardingCheapest(convoyListForCurrentArmy(), e);
                        itemSlotClear(e);
                    } }
                    e++;
                }
                unitCompactItems(u);
            }
            return 0;
        }
        unitClearAllSupports(u);
    }
    unitIsDuplicateOfOther(u);
    armyListRemove(u->team, u);
    unitRecordReset(u, -1);
    armyListAddBack(lbl_804CB814 + 0x30, u);
    return 1;
}
#pragma pop

static inline void Drop(Unit* a, Unit* b, s8 x, s8 y) {
    a->flags &= ~(u64)2;
    b->flags &= ~(u64)4;
    a->actor = 0;
    b->actor = 0;
    unitSetTilePosition(b, x, y);
    b->flags10C |= 1;
}

BOOL unitLeaveField(Unit* u) {
    /*P*/
    Unit* t = (Unit*)u->actor;
    Unit* v;
    /*E*/
    if (t) {
        if (u->flags & 2) {
            Drop(u, t, u->x, u->y);
            unitLeaveField(t);
        } else if (u->flags & 4) {
            v = (Unit*)t->actor;
            Drop(t, v, u->x, u->y);
            unitLeaveField(t);
        }
    }
    unitModelStop(u, 1);
    if (!(u->flags10C & 0x20000000)) {
        if (IsRanged(u->b380)) {
            int k;
            unitRemoveTemporaryItems(u);
            k = u->b380;
            switch (k) {
            case 0:
            case 2:
            case 3:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
                unitClearDropMarks(u);
                u->flags &= ~(u64)0x10000000;
                break;
            case 1:
            case 4:
            case 6:
                break;
            }
            armyListRemove(u->team, u);
            armyListAddFront(lbl_804CB814 + k * 0xc, u);
            u->flags10C |= 0x4000;
            return 0;
        }
        if (TeamIs0(u)) {
            unitClearDropMarks(u);
            u->flags &= ~(u64)0x10000000;
            armyListRemove(u->team, u);
            armyListAddFront(lbl_804CB814 + 0x3c, u);
            u->flags10C |= 0x4000;
            return 0;
        }
        unitClearAllSupports(u);
    }
    unitIsDuplicateOfOther(u);
    armyListRemove(u->team, u);
    unitRecordReset(u, -1);
    armyListAddBack(lbl_804CB814 + 0x30, u);
    return 1;
}

#pragma push
#pragma use_lmw_stmw on
void unitFindDropTile(Unit* u, s8* ox, s8* oy) {
    /*P*/
    Unit* t = (Unit*)u->actor;
    Map* m = &lbl_803EC898;
    u16 best;
    int y;
    int x;
    /*E*/
    m->ter[0][u->x + u->y * 0x40] = 0;
    mapPlaneSelect(m, 6);
    mapMoveCostGridBuildForUnit(m, u);
    mapMoveCostArmyFlagsSet(m, 0);
    mapMoveRangeFloodFill(m, u->x, u->y, 1000);
    mapMoveCostGridBuildForUnit(m, t);
    mapMoveCostArmyFlagsSet(m, t->team);
    *ox = -1;
    *oy = -1;
    best = 0x7fff;
    for (y = m->y0; y <= m->y1 - 1; y++) {
        for (x = m->x0; x <= m->x1 - 1; x++) {
            if (mapTileMoveCostForUnit(&lbl_803EC898, (s8)x, (s8)y) <= 30000) {
                Map* q = (Map*)((u8*)m + (s8)y * 0x40 + (s8)x);
                if (*(s8*)q->g5 == 0 && q->ter[0][0] == 0 && q->ter[3][0] == 0) {
#if TARGET_PC
                    if (!(((((u8*)fe10_p32(*(u32*)(mapCellTerrainRecord(&lbl_803EC898, (s8)x, (s8)y) + 8))))[7]) & 0x10))
#else
                    if (!(((*(u8**)(mapCellTerrainRecord(&lbl_803EC898, (s8)x, (s8)y) + 8))[7]) & 0x10))
#endif
                    {
#if TARGET_PC
                        if (!(((((u8*)fe10_p32(*(u32*)(mapCellTerrainRecord(&lbl_803EC898, (s8)x, (s8)y) + 8))))[7]) & 8))
#else
                        if (!(((*(u8**)(mapCellTerrainRecord(&lbl_803EC898, (s8)x, (s8)y) + 8))[7]) & 8))
#endif
                        {
                            u16 c = m->cur[(s8)x + (s8)y * 0x40];
                            if (best > c) {
                                *ox = x;
                                best = c;
                                *oy = y;
                            }
                        }
                    }
                }
            }
        }
    }
    m->ter[0][u->x + u->y * 0x40] = u->padFC;
}
#pragma pop

}
