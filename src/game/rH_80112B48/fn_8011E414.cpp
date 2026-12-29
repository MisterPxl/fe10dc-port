#include "game/names.h"
#include "game/rules.h"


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

static inline void Purge(Unit* u) { Inv* e = u->inv; int i; BOOL t2;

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
                 }
static inline void Purge2(Unit* u) { int i; BOOL t2; Inv* e = u->inv;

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
                 }
static inline void Purge3(Unit* u) { BOOL t2; Inv* e = u->inv; int i;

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
                 }
static inline void Purge4(Unit* u) { BOOL t2; int i; Inv* e = u->inv;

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
                 }
#pragma pool_strings on
const char* dumS() { return "PID_SOTHE"; }
#pragma push
#pragma use_lmw_stmw on
#if TARGET_PC
void fe10_scripts_unit_side(void* unit, int from, int to, int dead); /* port/mods */
#define SIDE(k) fe10_scripts_unit_side(u, u->team ? u->team[8] : -1, k, 1); /* fe10.units on_side: defeated */
#else
#define SIDE(k)
#endif
BOOL unitHandleZeroHp(Unit* u) {
/*P*/
int i;
u8* p;
BOOL t;
BOOL t2;
BOOL t3;
Inv* e;
s8 k;
/*E*/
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
    SIDE(u->team ? u->team[8] : -1)
    unitModelStop(u, 1);
    if (!(u->flags10C & 0x20000000)) {
        k = u->b380;
        if (IsRanged(k)) {
            unitSetHp(u, unitEffectiveMaxHp(u));
            return unitLeaveField(u);
        }
        if (TeamIs0(u) || k == 6) {
            p = gameDataCurrentChapterRecord(&lbl_803CAB38);
            if (flagGet(&lbl_803CAB38, "gf_gameover")) {
                t = 0;
            } else if (IsRanged(u->b380)) {
                t = 1;
            } else if (skillTableHasName(u->skills, lbl_804CA598)) {
                t = 1;
            } else {
                t = (*((u8*)u->person + 0xe0) & (p[0x8e] & 0x1f)) != 0;
            }
#if TARGET_PC   /* Casual: as with SID_LIVE_PARTY, back for the next chapter. Not once the game is lost */
            if (fe10_rule_casual() && !flagGet(&lbl_803CAB38, "gf_gameover")) {
                unitSetHp(u, unitEffectiveMaxHp(u));
                return unitLeaveField(u);
            }
#endif
            if (t) {
                if (skillTableHasName(u->skills, lbl_804CA598)) {
                    unitSetHp(u, unitEffectiveMaxHp(u));
                    return unitLeaveField(u);
                }
                u->flags10C |= 0x20;
            }
#if TARGET_PC
            if (!t && !flagGet(&lbl_803CAB38, "gf_gameover")) fe10_ironman_fell(u);
#endif
            SIDE(6)
            armyListRemove(u->team, u);
            armyListAddFront(lbl_804CB814 + 0x48, u);
            u->flags |= 0x8000ULL;
            *((u8*)u + 0x38e) = lbl_803CAB38.b10;
            unitClearAllSupports(u);
            if (gameDataHasConvoy(&lbl_803CAB38)) {
                e = u->inv;
                for (i = 0; i < 7; i++) {
                    if (e == 0 || e->item == 0) {
                        break;
                    }
                    t2 = 1; if ((*(u32*)itemSlotAttrsPtr(e) & 0x20000) == 0 && e->bit10 == 0) { t2 = 0; }
                    if (t2 != 0 && !(*(u32*)(itemSlotAttrsPtr(e) + 4) & 4)) {
                    t3 = 1; if ((*(u32*)itemSlotAttrsPtr(e) & 0x1000000) == 0 && e->bit4 == 0) { t3 = 0; }
                    if (t3 == 0) {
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
    SIDE(4)
    armyListRemove(u->team, u);
    unitRecordReset(u, -1);
    armyListAddBack(lbl_804CB814 + 0x30, u);
    return 1;
}
#if TARGET_PC
const char* fe10_unit_pid(const void* unit) {
    const Unit* u = (const Unit*)unit;
    return u && u->person ? (const char*)u->person->name : 0;
}
/* Ironman, right after a save was read: as above for a death that is final, without a map or a model */
void fe10_unit_mark_fallen(void* unit) {
    Unit* u = (Unit*)unit;
    if (Unit* other = (Unit*)(u8*)u->actor) {   /* one carries the other */
        u->actor = 0;
        other->actor = 0;
        u->flags &= ~(u64)6;
        other->flags &= ~(u64)6;
    }
    u->hp = 0;
    u->flags10C |= 8;
    armyListRemove(u->team, u);
    armyListAddFront(lbl_804CB814 + 0x48, u);
    u->flags |= 0x8000ULL;
    *((u8*)u + 0x38e) = lbl_803CAB38.b10;
    unitClearAllSupports(u);
    if (gameDataHasConvoy(&lbl_803CAB38)) {
        Purge3(u);
        unitCompactItems(u);
    }
}
#endif
#pragma pop

}
