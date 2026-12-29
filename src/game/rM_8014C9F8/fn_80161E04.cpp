#include "game/names.h"
/* AI: target filter functors; side test, name lists, 80161E04..80162E1C. */
#include "game/rM_8014C9F8/ai.h"

#if TARGET_PC
/* Host layout must equal the builders' Fn4/F4 (fn_80158C8C.cpp, fn_8015A6B0.cpp, fn_8015CE40.cpp,
   fn_80160728.cpp: vt, u, u32 x, u8 k). s is the Wii address of the command's name (a string) or name list
   (32-bit words; script file data is big-endian). Person/Job +0 is a 32-bit name slot. */
struct F {
    void* vt;
    Unit* u;
    u32 s;
    u8 k;
};
#define F_STR(f) (char*)fe10_p32(f->s)
#define PNAME(v) (char*)fe10_p32(*(const u32*)(const void*)(Person*)v->person)
#define JNAME(v) (char*)fe10_p32(*(const u32*)(const void*)(Job*)v->job)
#define F_NAMEIN(n, f) NameInW(n, f->s)
#else
struct F {
    void* vt;
    Unit* u;   /* 0x4 */
    char** s;  /* 0x8 */
    u8 k;      /* 0xC */
};
#define F_STR(f) (char*)f->s
#define PNAME(v) *(char**)v->person
#define JNAME(v) *(char**)v->job
#define F_NAMEIN(n, f) NameIn(n, f->s)
#endif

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
int aiTileFilterAcceptAll(void) { return 1; }
#pragma use_lmw_stmw off
int aiUnitFilterAcceptAll(void) { return 1; }

#pragma use_lmw_stmw off
BOOL aiIsSameArmy(const F* f, Unit* v) {
    return (u8)armyRelation(f->u->team, v->team) == 0;
}

#pragma use_lmw_stmw off
int aiIsAllyOrSameTeam(const F* f, Unit* v) {
    int r = 1;
    if (!Same(f->u, v, 0) && !Same(f->u, v, 2)) {
        r = 0;
    }
    return r;
}

#pragma use_lmw_stmw off
BOOL aiIsHostile(const F* f, Unit* v) {
    return (u8)armyRelation(f->u->team, v->team) == 1;
}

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
int aiSelectPersonIs(const F* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
    if (t != 0 && fn_80291188(F_STR(f), PNAME(v)) == 0) {
        r = 1;
    }
    return r;
}

#pragma use_lmw_stmw off
int aiSelectPersonIsNot(const F* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
    if (t != 0 && fn_80291188(F_STR(f), PNAME(v)) != 0) {
        r = 1;
    }
    return r;
}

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
#if TARGET_PC
static inline u32 NameInW(const char* n, u32 s) {
    const u8* p = (const u8*)fe10_p32(s);
    u32 r = 0;
    u32 w;
    while ((w = fe10_ld32_fd(p)) != 0) {   /* file scripts: BE words; a DOL list: native */
        p += 4;
        r = NameEq((const char*)fe10_p32(w), n);
        if (r == 1) {
            break;
        }
    }
    return r;
}
#endif

#pragma use_lmw_stmw off
BOOL aiSelectPersonInList(const F* f, Unit* v) {
    BOOL r = SideB(f->k, f->u, v);
    if (r != 0) {
        r = F_NAMEIN(PNAME(v), f);
    }
    return r;
}

#pragma use_lmw_stmw off
BOOL aiSelectPersonNotInList(const F* f, Unit* v) {
    BOOL r = SideB(f->k, f->u, v);
    if (r != 0) {
        r = F_NAMEIN(PNAME(v), f) == 0;
    }
    return r;
}

#pragma use_lmw_stmw off
BOOL aiSelectClassInList(const F* f, Unit* v) {
    BOOL r = SideB(f->k, f->u, v);
    if (r != 0) {
        r = F_NAMEIN(JNAME(v), f);
    }
    return r;
}

#pragma use_lmw_stmw off
BOOL aiSelectClassNotInList(const F* f, Unit* v) {
    BOOL r = SideB(f->k, f->u, v);
    if (r != 0) {
        r = F_NAMEIN(JNAME(v), f) == 0;
    }
    return r;
}

#pragma use_lmw_stmw off
int aiSelectCurrentTarget(const G* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
#if TARGET_PC
    if (t != 0 && v == ((Unit*)fe10_p32(*(u32*)((u8*)f->u + 0x3C4))))
#else
    if (t != 0 && v == *(Unit**)((u8*)f->u + 0x3C4))
#endif
    {
        r = 1;
    }
    return r;
}

struct H {
    void* vt;
    Unit* u;   /* 0x4 */
    int r;     /* 0x8 */
    u8 k;      /* 0xC */
};

extern int unitIsBoss(Unit*);

#pragma use_lmw_stmw off
int aiSelectLinkedUnit(const G* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
    if (t != 0 && v == gameDataTeamRecordGetWord0(f->u->ai)) {
        r = 1;
    }
    return r;
}

#pragma use_lmw_stmw off
int aiSelectBoss(const G* f, Unit* v) {
    BOOL t = SideTest(f->u, f->k, v);
    int r = 0;
    if (t != 0 && unitIsBoss(v) != 0) {
        r = 1;
    }
    return r;
}

#pragma use_lmw_stmw off
BOOL aiTileIsActionDestination(void* f, Unit* unused, int x, int y) {
    BOOL r = 0;
    if (x == lbl_803CA870.x && y == lbl_803CA870.y) {
        r = 1;
    }
    return r;
}

#pragma use_lmw_stmw off
void aiHookNop(void) {}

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
void aiStateSave(Sv* s, Unit* u) {
    s->b = lbl_804183F0.b1;
    s->p[0] = *(u32*)((u8*)u + 0x394);
    s->p[1] = *(u32*)((u8*)u + 0x398);
    s->p[2] = *(u32*)((u8*)u + 0x39C);
    s->p[3] = *(u32*)((u8*)u + 0x3A0);
    s->p[4] = *(u32*)((u8*)u + 0x3A4);
    s->fl = u->w3B4;
    s->h = *(u16*)((u8*)u + 0x3B8);
    s->c[0] = ((u8*)u)[0x3B0];
    s->c[1] = ((u8*)u)[0x3B1];
    s->c[2] = ((u8*)u)[0x3B2];
    s->c[3] = ((u8*)u)[0x3B3];
}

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
void aiStateRestore(Sv* s, Unit* u) {
    if (u != NULL) {
        lbl_804183F0.b1 = s->b;
        unitSetAiAttackSeq(u, s->p[0]);
        unitSetAiMoveSeq(u, s->p[1]);
        unitSetAiTwiceMoveSeq(u, s->p[2]);
        unitSetAiHealSeq(u, s->p[3]);
        unitSetAiMoveTypeTable(u, s->p[4]);
        u->w3B4 = s->fl;
        *(u16*)((u8*)u + 0x3B8) = s->h;
        ((u8*)u)[0x3B0] = s->c[0];
        ((u8*)u)[0x3B1] = s->c[1];
        ((u8*)u)[0x3B2] = s->c[2];
        ((u8*)u)[0x3B3] = s->c[3];
    }
    s->b = 0;
    s->p[4] = 0;
    s->p[3] = 0;
    s->p[2] = 0;
    s->p[1] = 0;
    s->p[0] = 0;
    s->c[3] = 0;
    s->c[2] = 0;
    s->c[1] = 0;
    s->c[0] = 0;
}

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
void* aiSummonGroupPickSafest(Unit* u) {
    void* r;
    void** p;
    int best;
    s8 x;
    s8 y;
    aiBuildThreatMap(u->team);
    r = NULL;
    p = lbl_803870A8[gameDataSettingsPtr(lbl_803CAB38)[0x11]];
    best = 0xFFFF;
    for (; *p != NULL; p++) {
        spawnTableDestinationAverage(*p, &x, &y);
        if (lbl_803EC898.g3[x + y * 0x40] < best) {
            r = *p;
            best = lbl_803EC898.g3[x + y * 0x40];
        }
    }
    aiBuildDangerMap(u);
    return r;
}
#pragma use_lmw_stmw off

}
