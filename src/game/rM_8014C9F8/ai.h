#include "game/names.h"
#ifndef RM_AI_H
#define RM_AI_H
#include "game/rM_8014C9F8/types.h"

/* Layout copied from rH_80112B48/unit.h, fields added as needed. */
struct Person;
struct Job;
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
struct Inv {
    FE10_P32(u8) item;     /* 0x00 */
    u8 uses;      /* 0x04 */
    u8 pad5[0x28 - 5];
};
#else
struct Inv {
    u8* item;     /* 0x00 */
    u8 uses;      /* 0x04 */
    u8 pad5[0x28 - 5];
};
#endif

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
struct Unit {
    u8 pad0[0xE4];
    FE10_P32(Unit) prev;     FE10_P32(Unit) next;     FE10_P32(Person) person; FE10_P32(Job) job;       FE10_P32(u8) team;       FE10_P32(u8) actor;      /* 0xF8 */
    u8 padFC[6];
    s8 x;           /* 0x102 */
    s8 y;           /* 0x103 */
    u8 pad104[4];
    u32 flags108;   /* 0x108 */
    u32 flags10C;   /* 0x10C */
    u8 pad110[4];
    s8 hp;          /* 0x114 */
    u8 pad115[0x12C - 0x115];
    u8 skills[0x90]; /* 0x12C */
    Inv inv[7];     /* 0x1BC */
    u8 pad2D4[0x390 - 0x2D4];
    u8 ai[0x24];    /* 0x390 */
    u32 w3B4;       /* 0x3B4 */
    u8 pad3B8[4];
    u8 b3BC;        /* 0x3BC */
    u8 pad3BD;
    s16 h3BE;       /* 0x3BE */
    u8 pad3C0[0x3F0 - 0x3C0];
};
#else
struct Unit {
    u8 pad0[0xE4];
    Unit* prev;     /* 0xE4 */
    Unit* next;     /* 0xE8 */
    Person* person; /* 0xEC */
    Job* job;       /* 0xF0 */
    u8* team;       /* 0xF4 */
    u8* actor;      /* 0xF8 */
    u8 padFC[6];
    s8 x;           /* 0x102 */
    s8 y;           /* 0x103 */
    u8 pad104[4];
    u32 flags108;   /* 0x108 */
    u32 flags10C;   /* 0x10C */
    u8 pad110[4];
    s8 hp;          /* 0x114 */
    u8 pad115[0x12C - 0x115];
    u8 skills[0x90]; /* 0x12C */
    Inv inv[7];     /* 0x1BC */
    u8 pad2D4[0x390 - 0x2D4];
    u8 ai[0x24];    /* 0x390 */
    u32 w3B4;       /* 0x3B4 */
    u8 pad3B8[4];
    u8 b3BC;        /* 0x3BC */
    u8 pad3BD;
    s16 h3BE;       /* 0x3BE */
    u8 pad3C0[0x3F0 - 0x3C0];
};
#endif

static inline Unit* UnitGet(int id);

/* lbl_803CA870: the action the AI will take. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
struct AiAct {
    FE10_P32(Unit) unit;  /* 0x00 */
    u8 pad4[8];
    u8 action;   /* 0x0C */
    u8 padD[4];
    s8 x;        /* 0x11 */
    s8 y;        /* 0x12 */
    u8 pad13[0x130 - 0x13];
};
#else
struct AiAct {
    Unit* unit;  /* 0x00 */
    u8 pad4[8];
    u8 action;   /* 0x0C */
    u8 padD[4];
    s8 x;        /* 0x11 */
    s8 y;        /* 0x12 */
    u8 pad13[0x130 - 0x13];
};
#endif

/* lbl_804183F0: AI state. */
struct AiCfg {
    u8 b0;       /* 0x00 */
    u8 b1;       /* 0x01 */
    u8 flags;    /* 0x02 */
    u8 pad3[5];
    int op;      /* 0x08 */
    int padC;
    int res[0x87]; /* 0x10 */

    u8 done;     /* 0x22C */
    u8 pad22D[0x250 - 0x22D];
};

/* The battle map, lbl_803EC898; layout from rH_80112B48/map.h. */
struct Map {
    s32 w;
    s32 h;
    s8 x0, y0, x1, y1;     /* 0x00008 */
    u8 padC;
    u8 ter[5][0x1000];     /* 0x0000D */
    u8 pad500D;
    u16 border[0x40];      /* 0x0500E */
    u16 flags[0x1000];     /* 0x0508E */
    u16 border2[0x40];     /* 0x0708E */
    union { u16 cost[0x1000]; s16 costS[0x1000]; }; /* 0x0710E */
    u16 border3[0x40];     /* 0x0910E */
    u16 cost2[0x1000];     /* 0x0918E */
    u16 g3[0x1000];        /* 0x0B18E */
    u16 g4[0x1000];        /* 0x0D18E */
    union { u16 g5[0x1000]; s8 b5S[0x2000]; }; /* 0x0F18E */
    u16 g6[0x1000];        /* 0x1118E */
    u16 g7[0x1000];        /* 0x1318E */
    u8 pad1518E[2];
#if TARGET_PC
    FE10_P32(u16) cur;     /* 0x15190: 32-bit slot */
#else
    u16* cur;              /* 0x15190 */
#endif
};

/* One candidate action. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
struct AiBest {
    u8 x;       /* 0x0 */
    u8 y;       /* 0x1 */
    u16 item;   FE10_P32(Unit) t;    /* 0x4 */
    int score;  /* 0x8 */
    u8 fl;      /* 0xC */
    u8 padD[3];
    AiBest& operator=(const AiBest& o) {
        x = o.x;
        y = o.y;
        item = o.item;
        t = o.t;
        score = o.score;
        fl = o.fl;
        return *this;
    }
};
#else
struct AiBest {
    u8 x;       /* 0x0 */
    u8 y;       /* 0x1 */
    u16 item;   /* 0x2 */
    Unit* t;    /* 0x4 */
    int score;  /* 0x8 */
    u8 fl;      /* 0xC */
    u8 padD[3];
    AiBest& operator=(const AiBest& o) {
        x = o.x;
        y = o.y;
        item = o.item;
        t = o.t;
        score = o.score;
        fl = o.fl;
        return *this;
    }
};
#endif

#if TARGET_PC
class Filter {   /* Wii-layout object (AI target filters): MWCC vptr at +0 */
public:
    uint32_t fe10_vt;
    int check(Unit* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
};
#else
class Filter {
public:
    virtual int check(Unit*);
};
#endif

struct Fn2 {
    void* vt;
    Unit* u;
};
struct Fn3 {
    void* vt;
    Unit* u;
    u8 b;
};

extern "C" {
extern Unit* lbl_804CB810;
extern Map lbl_803EC898;
void* memset(void*, int, u32);
int unitCanUseWeaponItem(Unit*, u8*);
void armyRelationTableBuild(u8*, int);
int fn_8028DB44(int);
int itemMaxRangeWithSkill(u8*, Unit*);
int itemMinRangeBase(u8*, Unit*);
s8 unitEffectiveMovement(Unit*);
int unitPairNotInRelationList(Unit*, Unit*);
void aiMarkAttackDiamond(int, int, u8, u8, int);
void unitEquipItem(Unit*, u16);
int aiModeFlag1Set(void);
int aiVersusModeActive(void);
u8* aiActiveSeqRecordGet(void);
void mapPlaneFill(Map*, int, int);
void mapPlaneSelect(Map*, int);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
extern AiAct lbl_803CA870;
extern AiCfg lbl_804183F0;
#if TARGET_PC
/* the AI unit order (res[5..0x84], 32-bit unit slots) and its cursor (res[0x85], a 32-bit
   pointer into it; rQ types.h AiCfg.order / .cursor) */
static inline Unit* fe10_cfg_next(void) {
    u32* c = (u32*)&lbl_804183F0.res[0x85];
    u32 e = *(u32*)fe10_p32(*c);
    *c += 4;
    return (Unit*)fe10_p32(e);
}
#endif
extern u8 lbl_80387228[];
extern u8 lbl_80387238[];
extern u8 lbl_80387248[];
extern u8 lbl_80387308[];
extern u8 lbl_80387338[];
#if TARGET_PC
FE10_PROTO ptr32<void> gameDataTeamRecordGetWord0(void*);
#else
void* gameDataTeamRecordGetWord0(void*);
#endif
s8 gameDataTeamRecordGetTileCol(void*);
s8 gameDataTeamRecordGetTileRow(void*);
#if TARGET_PC
FE10_PROTO int aiRunStaffHandlerOtherKinds(Unit*, ptr32<const void>, ptr32<const void>);
#else
int aiRunStaffHandlerOtherKinds(Unit*, void*, void*);
#endif
int aiSearchStealTarget(Unit*, void*);
u32 aiFindNearestUnitTile(void*, Unit*, s16*, s16*);
void aiFillAndMoveToward(Unit*, int, int, int, u16, int, int, int);
#if TARGET_PC
FE10_PROTO void aiFillAndMoveTowardFlood(ptr32<const void>, int, int, int, u16, int, int, int);
FE10_PROTO s8 aiPickMetamorphoseKind(ptr32<const void>);
#else
void aiFillAndMoveTowardFlood(Unit*, int, int, int, u16, int, int, int);
s8 aiPickMetamorphoseKind(Unit*);
#endif
void aiStartMove(u8, int, int, Unit*, int, int, int, int, int);
void actionStateSet(AiAct*, u8);
int kind5NodeExists(int, int, int);
u32 aiFindNearestSafeTile(Unit*, u16, s16*, s16*);
}

static inline Unit* UnitGet(int id) {
    id = (u8)id;
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}

static inline BOOL MapOut(Map* m, s8 y, s8 x) {
    BOOL r = 0;
    if (x < m->x0 || m->x1 - 1 < x || y < m->y0 || m->y1 - 1 < y) {
        r = 1;
    }
    return r;
}

static inline BOOL MapOutU(Map* m, Unit* v) {
    s8 x = v->x;
    s8 y = v->y;
    BOOL r = 0;
    if (x < m->x0 || m->x1 - 1 < x || y < m->y0 || m->y1 - 1 < y) {
        r = 1;
    }
    return r;
}

#endif
