#include "game/names.h"
/* Unit: map state queries, level-up and accuracy formulas, 8011F428..80120928. */
#include "game/rH_80112B48/map.h"
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int skillTableHasName(void*, void*);
extern u8* gameDataCurrentChapterRecord(void*);
extern u8* gameDataSettingsPtr(void*);
extern u32 stringHash(const char*);
extern int fn_80291188(const char*, const char*);
extern void* lbl_804CA598;
extern void* lbl_804CA4E8;
extern void* lbl_804CA594;
extern void* lbl_804CA4F8;
extern void* lbl_804CA4FC;
extern void* lbl_804CA6BC;
extern void* lbl_804CA6C8;
extern char lbl_80369010[];
extern u8 lbl_804CB830;
extern Map lbl_803EC898;
extern void unitClearDropMarks(Unit*, u32);
extern void armyListRemove(u8*, Unit*);
extern void armyListAddFront(u8*, Unit*);
extern void armyListAddBack(u8*, Unit*);
extern u8* lbl_804CB814;
extern u8 unitGetExperience(Unit*);
extern s8 unitWeightEffective(Unit*);
extern s16 unitEffectiveSpeed(Unit*);
extern s16 unitEffectiveMagic(Unit*);
extern s16 unitEffectiveResistance(Unit*);
extern s16 unitEffectiveSkill(Unit*);
extern u8 unitTileDistance(Unit*, Unit*);

#if TARGET_PC
struct FlagTable {
    u8 pad0[0x144];
    FE10_P32(const char) names[0x80]; /* 0x144 */
    u32 hashes[0x80];        /* 0x344 */
    u8 bits[0x10];           /* 0x544 */
};
#else
struct FlagTable {
    u8 pad0[0x144];
    const char* names[0x80]; /* 0x144 */
    u32 hashes[0x80];        /* 0x344 */
    u8 bits[0x10];           /* 0x544 */
};
#endif

extern FlagTable lbl_803CAB38;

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

#pragma push
#pragma use_lmw_stmw on
#pragma pop

BOOL unitIsScriptMovable(Unit* u) {
    if (u->person) {
        if (u->flags10C & 0x18) {
            return 0;
        }
        switch (u->team[8]) {
        case 0:
        case 1:
        case 2:
        case 3:
            return 1;
        }
    }
    return 0;
}

static inline BOOL PhaseOk(void) {
    return lbl_804CB830 == 1 || lbl_804CB830 == 2;
}

static inline BOOL OnSpecial(Unit* u) {
    if (!PhaseOk()) {
        return 0;
    }
    if (u->team[8] != 1) {
        return 0;
    }
    return !lbl_803EC898.ter[2][u->x + (u->y << 6)];
}

BOOL unitIsNotHiddenInFog(Unit* u) {
    return !OnSpecial(u);
}

BOOL unitIsHiddenInFog(Unit* u) {
    return OnSpecial(u);
}

BOOL unitIsUnderScenery(Unit* u) {
    return (u->flags & 0x80) != 0;
}

#if TARGET_PC
void fe10_scripts_unit_side(void* unit, int from, int to, int dead); /* port/mods */
#endif
void unitChangeArmy(Unit* u, u32 k) {
#if TARGET_PC
    fe10_scripts_unit_side(u, u->team ? u->team[8] : -1, k, 0); /* fe10.units on_side */
#endif
    switch (k) {
    case 0:
    case 2:
    case 3:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
        unitClearDropMarks(u, k);
        u->flags &= ~(u64)0x10000000;
        break;
    case 1:
    case 4:
    case 6:
        break;
    }
    armyListRemove(u->team, u);
    armyListAddFront(lbl_804CB814 + k * 0xc, u);
}

void unitMoveToStateList(Unit* u, u32 k) {
#if TARGET_PC
    fe10_scripts_unit_side(u, u->team ? u->team[8] : -1, k, 0); /* fe10.units on_side */
#endif
    switch (k) {
    case 0:
    case 2:
    case 3:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
        unitClearDropMarks(u, k);
        u->flags &= ~(u64)0x10000000;
        break;
    case 1:
    case 4:
    case 6:
        break;
    }
    armyListRemove(u->team, u);
    armyListAddBack(lbl_804CB814 + k * 0xc, u);
}

void unitSetBelong(Unit* u, int v) {
    if (v) {
        u->fd = v;
    }
}

void unitSetTeamByte(Unit* u, u8 v) {
    u->u117 = v;
}

BOOL unitCanChangeClass(Unit* u, int k) {
    if (skillTableHasName(u->skills, lbl_804CA4E8)) {
        return 0;
    }
    if (skillTableHasName(u->skills, lbl_804CA594)) {
        return 0;
    }
    if (u->job->p14 == 0) {
        return 0;
    }
    if (k && u->gauge < 10) {
        return 0;
    }
    return 1;
}

static inline BOOL CanPromote(Unit* u) {
    if (skillTableHasName(u->skills, lbl_804CA4E8)) {
        return 0;
    }
    if (skillTableHasName(u->skills, lbl_804CA594)) {
        return 0;
    }
    return u->job->p14 != 0;
}

extern int unitExpUntilLevelCap(Unit*);

u8 unitExpUntilLevelCapClamped(Unit* u) {
    int v = unitExpUntilLevelCap(u);
    if (v > 100) {
        v = 100;
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

u8 unitAdjustExpGain(Unit* u, int v) {
    if (v == 0) {
        return 0;
    }
    if (skillTableHasName(u->skills, lbl_804CA6BC)) {
        v *= 2;
    }
    if (skillTableHasName(u->skills, lbl_804CA6C8)) {
        v /= 2;
    }
    if (v > 100) {
        v = 100;
    }
    if (v < 1) {
        v = 1;
    }
    return v;
}

static inline BOOL Immune(Unit* u) {
    if (skillTableHasName(u->skills, lbl_804CA4F8)) {
        return 1;
    }
    return skillTableHasName(u->skills, lbl_804CA4FC);
}

u8 unitWeightSpeedRate(Unit* a, Unit* b) {
    if (Immune(b)) {
        return 0;
    }
    {
        int s;
        int x = unitWeightEffective(a);
        int d = (x - unitWeightEffective(b)) * 3;
        int r;
        s = unitEffectiveSpeed(a);
        r = (s - unitEffectiveSpeed(b)) * 2; r = r + d + 0x14;
        if (r > 100) {
            r = 100;
        }
        if (r < 0) {
            r = 0;
        }
        return r;
    }
}

u8 unitStaffHitRate(Unit* a, Unit* b) {
    int s = unitEffectiveMagic(a);
    int d = (s - unitEffectiveResistance(b)) * 5;
    int k = unitEffectiveSkill(a);
    int r = k + d + 0x1e - unitTileDistance(a, b) * 2;
    if (r > 100) {
        r = 100;
    }
    if (r < 0) {
        r = 0;
    }
    return r;
}

}
