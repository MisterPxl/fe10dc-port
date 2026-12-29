#include "game/names.h"
/* aiSimulateDuelOutcome: battle forecast for the AI (damage each way, with follow-up
   attacks; result bits 1/2 = attacker/defender dies, 4/8 = no damage).
   Level: renamed. Body from wip/fn_801586C8_r20.cpp with the two final tests
   written `<= 0` (the draft had `< 1`, which compiles to cmpwi 1; bge). */
/* AI: pick the best attack over items and targets; 80152C20, 80153070, 801534C0. */
#include "game/rM_8014C9F8/ai.h"

extern "C" {

extern int armyRelation(void*, void*);
extern int aiPickActionTile(Unit*, AiBest*, void*);

#pragma use_lmw_stmw on

u8 aiSearchAttack(Filter* f, void* arg, int act);

extern int aiPickActionTileNear(Unit*, AiBest*, void*);

#pragma use_lmw_stmw on

u8 aiSearchAttackNear(Filter* f, void* arg, int act);

extern int aiPickActionTileFar(Unit*, AiBest*, void*);

#pragma use_lmw_stmw on

u8 aiSearchAttackFar(Filter* f, void* arg, int act);


static inline void Fn2Init(Fn2* f, Unit* u) {
    f->vt = lbl_80387338;
    f->u = u;
}

static inline BOOL SameSide(Unit* a, Unit* b) {
    return (u8)armyRelation(a->team, b->team) == 1;
}

#if TARGET_PC
struct Reach {
    u8 pad0[4];
    FE10_P32(AiBest) a;   FE10_P32(Unit) u;     FE10_P32(AiBest) b;   /* 0xC */
};
#else
struct Reach {
    u8 pad0[4];
    AiBest* a;   /* 0x4 */
    Unit* u;     /* 0x8 */
    AiBest* b;   /* 0xC */
};
#endif

#pragma use_lmw_stmw off

BOOL aiTargetInReach(Unit* u, Unit* v, u8** item);


#pragma use_lmw_stmw off

void aiMarkAttackRange(Unit* u, Unit* v, u8** item);


extern int aiScoreTile(Unit*, AiBest*, void*);
extern u8 lbl_803E7320[];
#if TARGET_PC
extern FE10_PROTO void recordListAppendInit(void*, int, int, u8, p32arg);
#else
extern void recordListAppendInit(void*, int, int, u8, int);
#endif
extern u8* recordListFindByPair(void*, int, int);
extern void neighbourUnitsOpenVisit(void*, int, int);

#pragma use_lmw_stmw off

void aiTileScoreAccumulate(Reach* r, Unit* v);


#if TARGET_PC
struct Vis {
    void* vt;
    Filter* f;  /* 0x4 */
    s8 x;       /* 0x8 */
    s8 y;       uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int visit(Unit* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
};
#else
struct Vis {
    void* vt;
    Filter* f;  /* 0x4 */
    s8 x;       /* 0x8 */
    s8 y;       /* 0x9 */
    virtual int visit(Unit*);
};
#endif

#pragma use_lmw_stmw off

void aiTackleTileVisit(Vis* p, Unit* v);


#pragma use_lmw_stmw off

void aiTargetCallbackConsiderUnit(Vis* p, Unit* v);


#pragma use_lmw_stmw off

void aiTargetCallbackConsiderUnitAlt(Vis* p, Unit* v);


extern u8* mapCellTerrainRecord(Map*, int, int);
extern int skillTableHasName(void*, void*);
extern char* lbl_804CA500;
extern int aiThreatValueAtTile(int, int);
extern int surroundingsScore(Unit*, int, int, int);
extern s8 lbl_8036A090[];
static inline u32 IsFoeT(Unit* a, Unit* b) { return (u8)armyRelation(a->team, b->team) == 1; }

static inline int Terrain(Unit* u, u8* t) {
    int a;
    if (skillTableHasName((u8*)u + 0x12C, lbl_804CA500)) {
#if TARGET_PC
        s8* s = ((s8*)fe10_p32(fe10_ld32(t + 8)));   /* TerrainData: big-endian */
#else
        s8* s = *(s8**)(t + 8);
#endif
        a = s[3] + s[4];
        a += s[5];
        a += (u8)s[6];
    } else {
#if TARGET_PC
        s8* s = ((s8*)fe10_p32(fe10_ld32(t + 8)));   /* TerrainData: big-endian */
#else
        s8* s = *(s8**)(t + 8);
#endif
        a = s[0] + s[1];
        a += s[2];
        a += (u8)s[6];
    }
    return a;
}

#pragma use_lmw_stmw off

int aiTileBonusHalfThunk(Unit* u, s8 x, s8 y);


/* from fn_80152C20.cpp */
extern s8 lbl_8036A090[];
extern s8 lbl_8036A0DC[];
extern void neighbourUnitsOpenVisit(void*, int, int);
#if TARGET_PC
extern FE10_PROTO int aiExpectedDamage(Unit*, Unit*, ptr32<const void>, int);
#else
extern int aiExpectedDamage(Unit*, Unit*, void*, int);
#endif
static inline int TerrainH(Unit* u, u8* t) { return Terrain(u, t) >> 1; }
#pragma use_lmw_stmw on

int surroundingsScore(Unit* u, int x, int y, int k);

extern u8 lbl_803C8E80[];
extern s8 lbl_8036A0DC[];
extern char* lbl_804CA4D8;
extern void neighbourUnitsOpenVisit(void*, int, int);
#if TARGET_PC
extern FE10_PROTO int aiExpectedDamage(Unit*, Unit*, ptr32<const void>, int);
#else
extern int aiExpectedDamage(Unit*, Unit*, void*, int);
#endif
#pragma use_lmw_stmw off

void aiTargetCallbackSetTile(Vis* p, s8 x, s8 y);


#pragma use_lmw_stmw off

int aiTargetTypeScore(u8* w);


#pragma use_lmw_stmw on

}

#pragma use_lmw_stmw on
/* ---- from build/tmp/r20small/rM/frag_fn_801586C8.cpp ---- */
extern "C" {
/* from fn_80152C20.cpp */
int aiSimulateDuelOutcome(Unit* a, Unit* d, int* pa, int* pd, void* w) {
    /*P*/
    int da;
    int dd;
    u32 r;
    int sa;
    int sd;
    BOOL ka;
    BOOL kd;
    /*E*/
    dd = 0;
    r = 0;
    sa = *(s16*)((u8*)a + 0x44C);
    sd = *(s16*)((u8*)d + 0x44C);
    ka = sa >= sd + 4;
    kd = sd >= sa + 4;
    da = aiExpectedDamage(a, d, w, 1);
    if (d->hp <= da) {
        r |= 2;
    } else {
        dd = aiExpectedDamage(d, a, w, 0);
        if (a->hp <= dd) {
            r |= 1;
        } else {
            if (ka) {
                da += aiExpectedDamage(a, d, w, 1);
                if (d->hp <= da) {
                    r |= 2;
                    goto end;
                }
            }
            if (kd) {
                dd += aiExpectedDamage(d, a, w, 0);
                if (a->hp <= dd) {
                    r |= 1;
                }
            }
        }
    }
end:
    if (da <= 0) {
        r |= 8;
    }
    if (dd <= 0) {
        r |= 4;
    }
    *pa = da;
    *pd = dd;
    return r;
}
}
