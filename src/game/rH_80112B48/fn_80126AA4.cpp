#include "game/names.h"
/* Unit helpers: equipped item, skills, position, 80126AA4..80127B28. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern u8* gameDataSettingsPtr(void*);
extern int gameDataChapterMovementModifier(void*, Unit*);
extern u8 lbl_803CAB38[];
extern void* lbl_804CA6B4;
extern void* lbl_804CA668;
extern void* lbl_804CA6D4;
extern void* lbl_804CA4E0;
extern void* lbl_804CA4E4;
extern void* lbl_804CA4E8;
extern void* lbl_804CA4F8;
extern void* lbl_804CA5C0;
extern s16 difficultyExpLevelBonusUpper(void);
extern s16 difficultyExpLevelBonusLower(void);
extern int difficultyBossKillExp(void);
extern u8 difficultyStealKillExp(void);
extern s8 unitItemModifierMaxHp(Unit*);
extern void mapPositionSet(u8*, f32, f32);
extern void unitBiorhythmWaveParams(Unit*, f32*, f32*, f32*, f32*);
extern f32 unitBiorhythmWaveNow(Unit*);
extern void* groupRecordAt(int);
extern char* armyRecordNameText(void*);
extern char lbl_80369088[];

static inline int EquipIdx(Unit* u) {
    Inv* it = u->inv;
    int i;
    for (i = 0; i < 7; i++) {
        if (it->item == 0) {
            break;
        }
        if ((*(u32*)(itemSlotAttrsPtr(it) + 4) & 0x11) && it->equipped) {
            return (s8)i;
        }
        it++;
    }
    return -1;
}

#pragma push
#pragma use_lmw_stmw on
s8 unitItemModifierWeight(Unit* u) {
    Inv* base = u->inv;
    int r = 0;
    Inv* e;
    int i;
    {
        int idx = EquipIdx(u);
        if (idx < 0) {
            e = 0;
        } else {
            e = &u->inv[idx];
        }
    }
    if (e) {
        r = (s8)e->item[0x2b];
    }
    for (i = 0; i < 7; i++) {
        u32 t;
        if (base == 0 || base->item == 0) {
            break;
        }
        t = base->item ? base->item[0x12] : 0x13;
        if (t == 0xe) {
            if (base->equipped || (*(u32*)itemSlotAttrsPtr(base) & 0x2000000)) {
                r += (s8)base->item[0x2b];
            }
        }
        base++;
    }
    if (r > 0x7f) {
        r = 0x7f;
    }
    if (r < -0x80) {
        r = -0x80;
    }
    return r;
}
#pragma pop

int unitAggroModifier(Unit* u) {
    int r = 0;
    if (skillTableHasName(u->skills, lbl_804CA6B4)) {
        r = 0x32;
    }
    if (skillTableHasName(u->skills, lbl_804CA668)) {
        r = -0x32;
    }
    return r;
}

static inline BOOL TeamIs(Unit* u, int t) {
    return u->team[8] == t;
}

void unitSetExperience(Unit* u, int v) {
    if (v != 0xff && (v < 0 || v > 100)) {
        return;
    }
    u->ff = v;
}

u8 unitEffectiveLevel(Unit* u) {
    int r = u->gauge;
    if (!skillTableHasName(u->skills, lbl_804CA4E8)) {
        if (skillTableHasName(u->skills, lbl_804CA4E4)) {
            r += 0x28;
        } else if (skillTableHasName(u->skills, lbl_804CA4E0)) {
            r += 0x14;
        }
    }
    return r;
}

u8 unitExpKillBonus(Unit* u) {
    u8 r = 0;
    if (skillTableHasName(u->skills, lbl_804CA4F8)) {
        r = (u8)difficultyBossKillExp();
    }
    if (skillTableHasName(u->skills, lbl_804CA5C0)) {
        r += difficultyStealKillExp();
    }
    return r;
}

static inline int StatJ(Unit* u, int i) {
    return u->stat[i] + u->job->base[i];
}

static inline s16 StatBaseF(Unit* u, int i) {
    int a = StatJ(u, i);
    int v = u->person->base[i] + a;
    if (v > u->job->max[i]) {
        v = u->job->max[i];
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

static inline s16 MaxHp(Unit* u) {
    s16 v = StatBaseF(u, 0);
    return v + unitItemModifierMaxHp(u);
}

void unitSetHp(Unit* u, int hp) {
    if (hp > MaxHp(u)) {
        hp = MaxHp(u);
    }
    if (hp < 0) {
        hp = 0;
    }
    u->hp = hp;
}

void unitSetTilePosition(Unit* u, s8 x, s8 y) {
    u8* m = u->actor;
    u->x = x;
    u->y = y;
    if (m) {
        f32 fx = 0.5f + (f32)x;
        f32 fy = 0.5f + (f32)y;
        m[0x102] = x;
        m[0x103] = y;
        mapPositionSet(m, fx, fy);
    }
}

s8 unitEquippedWeaponIndex(Unit* u) {
    Inv* it = u->inv;
    int i;
    for (i = 0; i < 7; i++) {
        if (it->item == 0) {
            break;
        }
        if ((*(u32*)(itemSlotAttrsPtr(it) + 4) & 0x11) && it->equipped) {
            return i;
        }
        it++;
    }
    return -1;
}

Inv* unitEquippedWeaponSlot(Unit* u) {
    int idx = EquipIdx(u);
    if (idx < 0) {
        return 0;
    }
    return &u->inv[idx];
}

int unitAccessorySlotIndexNone(void) {
    return -1;
}

int
#if TARGET_PC
*
#endif
unitAccessoryItemNone(void) {
    return 0;
}

extern int idPrefixKindFromString(void*);
extern void* personRecordByName(void*);
extern void* jobRecordByName(void*);
extern void* itemRecordByName(void*);
extern void* convoyListForCurrentArmy(void);
extern int itemListFindItemByName(void*, void*);
extern void armyRelationTableBuild(void*, int);
extern int unitIndexOfItem(Unit*, void*);
extern int classTagsHaveByName(void*, void*);

f32 unitBiorhythmRatio(Unit* u) {
    f32 a, b, c, d;
    unitBiorhythmWaveParams(u, &a, &b, &c, &d);
    return unitBiorhythmWaveNow(u) / a;
}

struct Weap {
    u32 a;
    u16 b;
    s8 c;
    Weap() {}
    Weap(const Weap& o) : a(o.a), b(o.b), c(o.c) {}
};

extern void bioParamRowPick(Weap*, u8*, f32);
extern s8 unitItemModifierSkill(Unit*);
extern void* lbl_804CA4EC;
extern void* lbl_804CA4F4;
extern void* lbl_804CA51C;

static inline Weap WeapGet(Unit* u) {
    Weap t;
    bioParamRowPick(&t, u->skills, unitBiorhythmWaveNow(u));
    return t;
}

u32 unitSkillCapacityMax(Unit* u) {
    u32 r;
    if (u->job == 0) {
        return 0;
    }
    r = u->job->f7;
    if (skillTableHasName(u->skills, lbl_804CA4E8)) {
        s8 v = u->gauge;
        if (v >= 30) {
            r += 0x32;
        } else {
            BOOL m = 0;
            if (v >= 15 && v < 30) {
                m = 1;
            }
            if (m) {
                r += 0xf;
            }
        }
    }
    return r;
}

char* unitAffiliationName(Unit* u) {
    void* x = groupRecordAt(u->fd);
    if (x == 0) {
        return lbl_80369088 + 0xd0;
    }
    return armyRecordNameText(x);
}

}
