#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. aiSelectDuelAdvantage: (a) stale struct-copy temporary in r6 before
   aiBestWeaponSlot(Unit*); local tables kAtk/kDef equal lbl_8036B040/lbl_8036B050. See docs/SCHED_REVIEW.md. */
/* Round 20, functionally equal (check_regs.py: sched): aiSelectDuelAdvantage. Self-contained. fn_80161E04.cpp with exported bodies removed plus the fragment from wip/near.cpp, reworked. Port caveats: the original has the attacker record above the defender record on the stack (0x18/0x8) but fills the defender first, each from its own 16-byte template (lbl_8036B040 attacker, lbl_8036B050 defender, both {NULL,0,0,0,1,0,0}; not reference-checked). Reproduced with BA b1; BA b2; declared up front and word copies (*(W4*)&b = *(const W4*)&k) from two file-static templates kAtk/kDef; plain source is BA b = {NULL,0,0,0,1,0,0} per side (wip/near.cpp). Moved (harmless): lbz/cmpwi of the functor mode in the prologue; the load of f->u and the delayed stb of the defender's power relative to the template stores to the other stack record; one subf at the end. */
/* AI: target filter functors; side test, name lists, 80161E04..80162E1C. */
#include "game/rM_8014C9F8/ai.h"

struct F {
    void* vt;
    Unit* u;   /* 0x4 */
    char** s;  /* 0x8 */
    u8 k;      /* 0xC */
};

struct G {
    void* vt;
    Unit* u;   /* 0x4 */
    u8 k;      /* 0x8 */
};

extern "C" {

extern int armyRelation(void*, void*);
extern int fn_80291188(const char*, const char*);
extern u8 lbl_803CAB38[];

static inline BOOL Same(Unit* a, Unit* b, int w) {
    return (u8)armyRelation(a->team, b->team) == w;
}

static inline BOOL SameB(Unit* a, Unit* b) {
    return (u8)armyRelation(a->team, b->team) == 1;
}

#pragma use_lmw_stmw off

int aiTileFilterAcceptAll(void);

#pragma use_lmw_stmw off

int aiUnitFilterAcceptAll(void);


#pragma use_lmw_stmw off

BOOL aiIsSameArmy(const F* f, Unit* v);


#pragma use_lmw_stmw off

int aiIsAllyOrSameTeam(const F* f, Unit* v);


#pragma use_lmw_stmw off

BOOL aiIsHostile(const F* f, Unit* v);


static inline BOOL SideB(u8 k, Unit* me, Unit* v) {
    BOOL r = 0;
    switch (k) {
    case 0:
        r = (u8)armyRelation(me->team, v->team) == 0;
        break;
    case 1:
        r = (u8)armyRelation(me->team, v->team) == 1;
        break;
    case 2:
        r = (u8)armyRelation(me->team, v->team) == 2;
        break;
    case 3:
        r = 1;
        break;
    }
    return r;
}

static inline BOOL SideTest(Unit* me, u8 k, Unit* v) {
    BOOL r = 0;
    switch (k) {
    case 0:
        r = (u8)armyRelation(me->team, v->team) == 0;
        break;
    case 1:
        r = (u8)armyRelation(me->team, v->team) == 1;
        break;
    case 2:
        r = (u8)armyRelation(me->team, v->team) == 2;
        break;
    case 3:
        r = 1;
        break;
    }
    return r;
}

#pragma use_lmw_stmw off

int aiSelectPersonIs(const F* f, Unit* v);


#pragma use_lmw_stmw off

int aiSelectPersonIsNot(const F* f, Unit* v);


static inline u32 NameEq(const char* a, const char* b) {
    return fn_80291188(a, b) == 0;
}

static inline u32 NameIn(const char* n, char** s) {
    u32 r = 0;
    while (*s != NULL) {
        r = NameEq(*s++, n);
        if (r == 1) {
            break;
        }
    }
    return r;
}

#pragma use_lmw_stmw off

BOOL aiSelectPersonInList(const F* f, Unit* v);


#pragma use_lmw_stmw off

BOOL aiSelectPersonNotInList(const F* f, Unit* v);


#pragma use_lmw_stmw off

BOOL aiSelectClassInList(const F* f, Unit* v);


#pragma use_lmw_stmw off

BOOL aiSelectClassNotInList(const F* f, Unit* v);


#pragma use_lmw_stmw off

int aiSelectCurrentTarget(const G* f, Unit* v);


struct H {
    void* vt;
    Unit* u;   /* 0x4 */
    int r;     /* 0x8 */
    u8 k;      /* 0xC */
};

extern int unitIsBoss(Unit*);

#pragma use_lmw_stmw off

int aiSelectLinkedUnit(const G* f, Unit* v);


#pragma use_lmw_stmw off

int aiSelectBoss(const G* f, Unit* v);


#pragma use_lmw_stmw off

BOOL aiTileIsActionDestination(void* f, Unit* unused, int x, int y);


#pragma use_lmw_stmw off

void aiHookNop(void);


struct Sv {
    u8 pad[0x22D];
    u8 b;       /* 0x22D */
    u8 pad22E[2];
    u32 p[5];   /* 0x230 */
    u32 fl;     /* 0x244 */
    u16 h;      /* 0x248 */
    u8 c[4];    /* 0x24A */
};

#pragma use_lmw_stmw off

void aiStateSave(Sv* s, Unit* u);


#if TARGET_PC
extern FE10_PROTO void unitSetAiAttackSeq(Unit*, p32arg);
extern FE10_PROTO void unitSetAiMoveSeq(Unit*, p32arg);
extern FE10_PROTO void unitSetAiTwiceMoveSeq(Unit*, p32arg);
extern FE10_PROTO void unitSetAiHealSeq(Unit*, p32arg);
extern FE10_PROTO void unitSetAiMoveTypeTable(Unit*, p32arg);
#else
extern void unitSetAiAttackSeq(Unit*, u32);
extern void unitSetAiMoveSeq(Unit*, u32);
extern void unitSetAiTwiceMoveSeq(Unit*, u32);
extern void unitSetAiHealSeq(Unit*, u32);
extern void unitSetAiMoveTypeTable(Unit*, u32);
#endif

#pragma use_lmw_stmw off

void aiStateRestore(Sv* s, Unit* u);


struct J {
    void* vt;
    Unit* u;   /* 0x4 */
    char** s;  /* 0x8 */
    u32 r;     /* 0xC */
    u8 k;      /* 0x10 */
};

static inline BOOL NearT(const J* f, Unit* v) {
    Unit* me = f->u;
#if TARGET_PC
    BOOL r = v == ((Unit*)fe10_p32(*(u32*)((u8*)me + 0x3C4)));
#else
    BOOL r = v == *(Unit**)((u8*)me + 0x3C4);
#endif
    if (r == 0) {
        int dx = __abs(((s8*)me)[0x3CE] - v->x);
        int dy = __abs(((s8*)me)[0x3CF] - v->y);
        r = dx + dy <= f->r;
    }
    return r;
}

/* from fn_80161E04.cpp */
#pragma use_lmw_stmw off

/* from fn_80161E04.cpp */
#pragma use_lmw_stmw off

/* from fn_80161E04.cpp */
#pragma use_lmw_stmw off

/* from fn_80161E04.cpp */
#pragma use_lmw_stmw off

/* from fn_80161E04.cpp */
#pragma use_lmw_stmw off

/* from fn_80161E04.cpp */
#pragma use_lmw_stmw off

extern void aiBuildThreatMap(u8*);
extern void spawnTableDestinationAverage(void*, s8*, s8*);
extern u8* gameDataSettingsPtr(u8*);
extern void aiBuildDangerMap(Unit*);
extern void* lbl_803870A8[][5];
extern int unitEquippedWeaponIndex(Unit*);
extern int aiBestWeaponSlot(Unit*);
extern void battleSequenceRunWithVantageRoll(u8*, int);
extern u8 lbl_803C8E80[];
#if TARGET_PC
struct BA { FE10_P32(Unit) u; s8 x; s8 y; u8 p; u8 e; int a; int b; };
#else
struct BA { Unit* u; s8 x; s8 y; u8 p; u8 e; int a; int b; };
#endif
extern void battleInitFromBlocks(u8*, const BA&, const BA&);
#pragma use_lmw_stmw on

void* aiSummonGroupPickSafest(Unit* u);

#pragma use_lmw_stmw off

}

#pragma use_lmw_stmw off
struct W4 { u32 w[4]; };
static const BA kAtk = {NULL, 0, 0, 0, 1, 0, 0};
static const BA kDef = {NULL, 0, 0, 0, 1, 0, 0};
/* ---- from build/tmp/r20small/rM/frag_fn_80162B54.cpp ---- */
extern "C" {
/* from fn_80161E04.cpp */
BOOL aiSelectDuelAdvantage(Fn3* f, Unit* v) {
    BOOL t = SideTest(f->u, f->b, v);
    if (t == 0) {
        return 0;
    }
    if (unitPairNotInRelationList(f->u, v) == 0) {
        return 0;
    }
    BA b1;
    BA b2;
    *(W4*)&b2 = *(const W4*)&kDef;
    b2.u = v;
    b2.x = v->x;
    b2.y = v->y;
    u8 p2 = unitEquippedWeaponIndex(v);
    *(W4*)&b1 = *(const W4*)&kAtk;
    Unit* me = f->u;
    b2.p = p2;
    b1.u = me;
    b1.x = me->x;
    b1.y = me->y;
    b1.p = aiBestWeaponSlot(me);
    battleInitFromBlocks(lbl_803C8E80, b1, b2);
    battleSequenceRunWithVantageRoll(lbl_803C8E80, 0xF);
    u8* b = lbl_803C8E80;
    return (*(s16*)(b + 0x448) - *(s16*)(b + 0x8EA)) * (*(s16*)(b + 0x452) != 0) > 0;
}
}
