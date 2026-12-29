#include "game/names.h"
/* NOT MATCHING, not compiled. unitItemModifierSkill: 18 words: 2nd and 3rd stat temps want r27. unitItemModifierSpeed has the same shape. */
/* NOT MATCHING, not compiled. unitItemModifierSkill, unitItemModifierSpeed: 18 of 376 words, the 2nd and 3rd stat temps want r27 and get r28. Other functions here already matched and live in fn_80124CF0.cpp. */
/* Equipment-and-aura stat bonuses, 80124CF0..801264E8. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern f32 unitBiorhythmWaveNow(Unit*);
extern u32 stringHash(const char*);
extern int fn_80291188(const char*, const char*);
extern char lbl_80385DD0[];
extern char lbl_80385DBC[];
extern void* lbl_804CA4EC;
extern void* lbl_804CA4F4;
extern void* lbl_804CA65C;
extern void* lbl_804CA660;
extern void* lbl_804CA664;
extern void* lbl_804CA6D8;

struct Bonus {
    s8 v[7];
    Bonus() {}
    Bonus(const Bonus& o);
};
#if TARGET_PC
extern FE10_PROTO void bioParamRowPick(u8*, void *, float);
#else
extern Bonus bioParamRowPick(u8*, f32);
#endif
extern int unitAdjacentAlliesWithSkill(Unit*, void*, void*);
extern s8 difficultyYuneBlessingStrength(void);
extern s8 difficultyYuneBlessingMagic(void);
extern s8 difficultyYuneBlessingSkill(void);
extern s8 difficultyYuneBlessingSpeed(void);
extern s8 difficultyYuneBlessingDefense(void);
extern s8 difficultyYuneBlessingLuck(void);
extern s8 difficultyYuneBlessingResistance(void);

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
    FlagTable* p;
    for (i = 0, p = t; i < 0x80; i++, p = (FlagTable*)((u8*)p + 4)) {
        if (h == p->hashes[0] && fn_80291188(p->names[0], name) == 0) {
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

static inline bool flagHasA(FlagTable* t, const char* name) {
    return flagFind(t, name) >= 0;
}
static inline int flagFind2(FlagTable* t, const char* name) {
    u32 h = stringHash(name);
    FlagTable* p = t;
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == p->hashes[0] && fn_80291188(p->names[0], name) == 0) {
            return i;
        }
        p = (FlagTable*)((u8*)p + 4);
    }
    return -1;
}
static inline bool flagHas(FlagTable* t, const char* name) {
    return flagFind2(t, name) >= 0;
}

static inline BOOL AuraOn(Unit* u) {
    if (u == 0) {
        return 0;
    }
    switch (u->team[8]) {
    case 1:
    case 4:
    default:
        return 0;
    case 0:
    case 2:
    case 3:
    case 5:
        break;
    }
    return flagHasA(&lbl_803CAB38, lbl_80385DD0) && flagGetBit(&lbl_803CAB38, flagFind(&lbl_803CAB38, lbl_80385DBC));
}

static inline BOOL AuraOn2(Unit* u) {
    if (u == 0) {
        return 0;
    }
    switch (u->team[8]) {
    case 1:
    case 4:
    default:
        return 0;
    case 0:
    case 2:
    case 3:
    case 5:
        break;
    }
    return flagHas(&lbl_803CAB38, lbl_80385DD0) && flagGetBit(&lbl_803CAB38, flagFind(&lbl_803CAB38, lbl_80385DBC));
}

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

static inline int EquipIdx2(Unit* u) {
    int i;
    for (i = 0; i < 7; i++) {
        Inv* it = &u->inv[i];
        if (it->item == 0) {
            break;
        }
        if ((*(u32*)(itemSlotAttrsPtr(it) + 4) & 0x11) && it->equipped) {
            return (s8)i;
        }
    }
    return -1;
}

#define EQUIP_SUM(off)                                                  \
    {                                                                   \
        int idx = EquipIdx(u);                                          \
        if (idx < 0) {                                                  \
            e = 0;                                                      \
        } else {                                                        \
            e = &u->inv[idx];                                           \
        }                                                               \
    }                                                                   \
    if (e) {                                                            \
        r = (s8)e->item[off];                                           \
    }                                                                   \
    for (i = 0; i < 7; i++) {                                           \
        u32 t;                                                          \
        if (base == 0 || base->item == 0) {                             \
            break;                                                      \
        }                                                               \
        t = base->item ? base->item[0x12] : 0x13;                       \
        if (t == 0xe) {                                                 \
            if (base->equipped || (*(u32*)itemSlotAttrsPtr(base) & 0x2000000)) { \
                r += (s8)base->item[off];                               \
            }                                                           \
        }                                                               \
        base++;                                                         \
    }

#define EQUIP_SUM2(off)                                                  \
    {                                                                   \
        int idx = EquipIdx2(u);                                          \
        if (idx < 0) {                                                  \
            e = 0;                                                      \
        } else {                                                        \
            e = &u->inv[idx];                                           \
        }                                                               \
    }                                                                   \
    if (e) {                                                            \
        r = (s8)e->item[off];                                           \
    }                                                                   \
    for (i = 0; i < 7; i++) {                                           \
        u32 t;                                                          \
        if (base == 0 || base->item == 0) {                             \
            break;                                                      \
        }                                                               \
        t = base->item ? base->item[0x12] : 0x13;                       \
        if (t == 0xe) {                                                 \
            if (base->equipped || (*(u32*)itemSlotAttrsPtr(base) & 0x2000000)) { \
                r += (s8)base->item[off];                               \
            }                                                           \
        }                                                               \
        base++;                                                         \
    }

#if TARGET_PC
struct UBits {
    u16 pad2 : 5;
    u16 c : 3;
    u16 d : 2;
    u16 pad : 2;
    u16 b : 2;
    u16 a : 2;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct UBits {
    u16 a : 2;
    u16 b : 2;
    u16 pad : 2;
    u16 d : 2;
    u16 c : 3;
    u16 pad2 : 5;
};
#endif
#define UB(u) ((UBits*)&(u)->skills110[2])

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

static inline s16 StatDbl(Unit* u, int i) {
    int v = StatBaseF(u, i);
    if (skillTableHasName(u->skills, lbl_804CA4EC)) {
        if (skillTableHasName(u->skills, lbl_804CA4F4) || (u->flags10C & 0x8000000)) {
            v *= 1.5f;
        } else {
            v *= 2;
        }
    }
    if (v > u->job->max[i]) {
        v = u->job->max[i];
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}


#define BODY(v) \
    v = StatBaseF(u, 3); \
    if (skillTableHasName(u->skills, lbl_804CA4EC)) { \
        if (skillTableHasName(u->skills, lbl_804CA4F4) || (u->flags10C & 0x8000000)) { \
            v *= 1.5f; \
        } else { \
            v *= 2; \
        } \
    } \
    if (v > u->job->max[3]) { \
        v = u->job->max[3]; \
    } \
    if (v < 0) { \
        v = 0; \
    }
static inline s16 SD2(Unit* u) { int v; BODY(v) return v; }
static inline s16 SD3(Unit* u) { s16 x; int v; BODY(v) x = v; return x; }
static inline int SD4(Unit* u) { int v; BODY(v) return (s16)v; }
s8 unitItemModifierSkill(Unit* u) {
    /*P*/
    Inv* base;
    int r;
    Inv* e;
    int i;
    
    /*E*/
    base = u->inv;
    r = 0;
    EQUIP_SUM2(0x25)
    if (u->flags108 & 0x80) {
        r += StatDbl(u, 3) / 2;
    }
    r += unitAdjacentAlliesWithSkill(u, lbl_804CA65C, 0) * 5;
    if (AuraOn2(u)) {
        r += difficultyYuneBlessingSkill();
    }
    if (UB(u)->a) {
        r -= StatDbl(u, 3) / 2;
    }
    if ((u->flags10C & 2) && !skillTableHasName(u->skills, lbl_804CA6D8)) {
        r -= (r + StatDbl(u, 3)) / 2;
    }
    if (r > 0x7f) {
        r = 0x7f;
    }
    if (r < -0x80) {
        r = -0x80;
    }
    return r;
}
}
