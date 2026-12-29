#include "game/names.h"
/* Round 20, functionally equal (check_regs.py: sched): aiSelectNearTarget. Self-contained. Parent file with its exported fn_ bodies removed plus the fragment from wip/near.cpp, use_lmw_stmw set from the original. Moved (harmless): lwz r0,8(r30) (range field) loaded one slot earlier, between extsb/srawi of the distance computation. */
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
/* ---- from build/tmp/r20small/rM/frag_fn_801626D4.cpp ---- */
extern "C" {
/* from fn_80161E04.cpp */
int aiSelectNearTarget(const H* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
    if (t != 0) {
        Unit* me = f->u;
        BOOL n = 1;
#if TARGET_PC
        if (v != ((Unit*)fe10_p32(*(u32*)((u8*)me + 0x3C4))))
#else
        if (v != *(Unit**)((u8*)me + 0x3C4))
#endif
        {
            int dy = __abs(((s8*)me)[0x3CF] - v->y);
            int dx = __abs(((s8*)me)[0x3CE] - v->x);
            if (dx + dy > f->r) {
                n = 0;
            }
        }
        if (n != 0) {
            r = 1;
        }
    }
    return r;
}
}
