#include "game/names.h"
/* AI: move range setup, turn order. */
#include "game/rQ_80163178/types.h"
#if TARGET_PC   /* a, b: 32-bit addresses of filter objects; the actions take host pointers */
#define FE10_HP(x) fe10_p32((u32)(x))
#else
#define FE10_HP(x) x
#endif
#pragma use_lmw_stmw on
#pragma auto_inline off
#define ABS(a) ((a) < 0 ? -(a) : (a))

#if TARGET_PC
class Filter {   /* Wii-layout object (AI target filters): MWCC vptr at +0 */
public:
    uint32_t fe10_vt;
    int check(Unit* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
    int at(int a0, int a1, int a2) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1, a2); }
};
#else
class Filter {
public:
    virtual int check(Unit*);
    virtual int at(int, int, int);
};
#endif
struct ListHdr { int n; };
#if TARGET_PC
struct Side { FE10_P32(Unit) head; FE10_P32(Unit) tail; int n; };
#else
struct Side { Unit* head; Unit* tail; int n; };
#endif
#if TARGET_PC
struct SkillAct { FE10_P32(char) name; FE10_P32(void) item; FE10_P32(int(Unit*, int, void*, void*)) func; };   /* the actions take the filters as pointers */
#else
struct SkillAct { char* name; void* item; int (*func)(Unit*, int, int, int); };
#endif

extern "C" Unit* lbl_804CB810;
static inline Unit* UnitGet(int id) {
    id = (u8)id;
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}
extern "C" int armyRelation(void*, void*);
static inline BOOL SameT(Unit* a, Unit* b, int w) {
    return (u8)armyRelation(a->team, b->team) == w;
}

#if TARGET_PC
struct Bf110 { u8 pad[0x110]; u16 : 4; u16 s : 3; u16 a : 9; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Bf110 { u8 pad[0x110]; u16 a : 9; u16 s : 3; };
#endif
#if TARGET_PC
class Pad5B8 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void vc() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } u32 v34() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); }
};
#else
class Pad5B8 {
public:
    virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual u32 v34();
};
#endif
struct Filt {
    void* vt;
    Unit* u;
};
#if TARGET_PC
struct Tb { FE10_P32(void) n; FE10_P32(void(Unit*, int)) f; };
#else
struct Tb { void* n; void (*f)(Unit*, int); };
#endif
#if TARGET_PC
struct Cmp { FE10_P32(int(u32, u32)) f; };
#else
struct Cmp { int (*f)(u32, u32); };
#endif
extern "C" {
extern Side* lbl_804CB814;
extern Pad5B8* lbl_804CB5B8;
extern Tb lbl_80387768[];
extern u8 lbl_80387338[];
void mapCursorAnimateAndPlace(void);
void actionExecuteMain(AiAct*, void*);
int skillTableHasKey(void*, u8* skill);
void* skillRecordByName(void*);
void aiSearchAttack(Unit*, void*, int);
int unitStatusBlocksAttack(void*);
int aiTeamIsAutomatic(Unit*);
u8 unitControlMode(void*);
void aiBuildThreatMap(Side*);
int turnOrderLess(Unit*, Unit*);
void sortWordRangeByFunction(Unit**, Unit**, int (*)(Unit*, Unit*));
extern u8 lbl_803CAB38[];
extern u8 lbl_804CB830;
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C0;
FE10_PROTO extern void *lbl_804CA5C4;
#else
extern u32 lbl_804CA5C0;
extern u32 lbl_804CA5C4;
#endif
extern int lbl_804CA7B0;
extern SkillAct lbl_80387690[];
extern u8 lbl_80387468[];
extern s16 lbl_8036B218[];
void* itemRecordByName(char*);
u8* terrainRecordById(u8);
void mapPlaneSelect(Map*, int);
void mapMoveCostGridBuildForUnit(Map*, Unit*);
void mapMoveCostArmyFlagsSet(Map*, void*);
void mapMoveCostSetEntry(Map*, int, int);
void mapMoveRangeFloodFill(Map*, int, int, u16);
void mapPlaneFill(Map*, int, int);
void mapRangeFillFrom(Map*, int, int, u8, u8);
#if TARGET_PC
FE10_PROTO void mapRangeFillThroughObjects(Map*, int, int, p32arg, p32arg);
#else
void mapRangeFillThroughObjects(Map*, int, int, u8, u8);
#endif
s8 unitEffectiveMovement(Unit*);
int unitCanUseWeaponFlagItem(Unit*, u8*);
u8 itemMaxRangeWithSkill(u8*, Unit*);
u16 aiThreatValueAtTile(int, int);
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, u32);
#endif
Unit* unitFindTeamCommander(Unit*);
int unitCanUseStaffItem(Unit*, void*);
void fn_80081194_(void);
void bgmMuteFlagClearThunk(void);
int aiTileScoreWithSurroundings(Unit*, int, int);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
void procScriptGotoState(void*, int);
void mapCursorSetTilePos(u8*, f32, f32);
#if TARGET_PC
FE10_PROTO void unitTurnTowardTile(Unit*, int, int, int, int, p32arg);
#else
void unitTurnTowardTile(Unit*, int, int, int, int, void*);
#endif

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
extern "C" int turnOrderLess(Unit*, Unit*);
extern "C" void sortWordRangeByFunction(Unit**, Unit**, int (*)(Unit*, Unit*));
static inline void Sort(Unit** const& b, int n) {
    sortWordRangeByFunction(b, b + n, turnOrderLess);
}
static inline Tb* FindTb(Unit* u, u8* s, int k) {
    if (skillTableHasKey(u->skills, s)) {
        Tb* t;
        for (t = lbl_80387768; t->f; t++) {
            if (k == ((u8*)skillRecordByName(t->n))[0x1C] && t->f) {
                return t;
            }
        }
    }
    return 0;
}
#if TARGET_PC
/* fn_8010F4F0.c: a campaign's staff is a copy */
extern "C" FE10_PROTO void *(*fe10_item_original)(void *);
#endif
static inline SkillAct* FindAct(Unit* u, u8* it) {
    if (unitCanUseStaffItem(u, it)) {
        SkillAct* e;
#if TARGET_PC
        if (fe10_item_original) it = (u8*)fe10_item_original(it);
#endif
        for (e = lbl_80387690; e->name; e++) {
            if (it == e->item && e->func) {
                return e;
            }
        }
    }
    return 0;
}
extern "C" {

void aiBuildMoveRangeFromTileAnyArmy(s8 x, s8 y, Unit* u, int k, int range) {
    Map* m = &lbl_803EC898;
    int i;
    if (u->w3B4 & 0x7000000) {
        range = 0;
    }
    mapPlaneSelect(m, k);
    mapMoveCostGridBuildForUnit(m, u);
    mapMoveCostArmyFlagsSet(m, 0);
    if (u->w3B4 & 0x20000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 0x10)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 0x10)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x40000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 8)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 8)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x80000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 1)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 1)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    switch (range) {
    case -1:
        range = unitEffectiveMovement(u);
    }
    mapMoveRangeFloodFill(m, x, y, range);
}

void aiBuildMoveRangeFromTileOwnArmy(s8 x, s8 y, Unit* u, int k, int range) {
    Map* m = &lbl_803EC898;
    int i;
    if (u->w3B4 & 0x7000000) {
        range = 0;
    }
    mapPlaneSelect(m, k);
    mapMoveCostGridBuildForUnit(m, u);
    mapMoveCostArmyFlagsSet(m, u->team);
    if (u->w3B4 & 0x20000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 0x10)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 0x10)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x40000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 8)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 8)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x80000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 1)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 1)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    switch (range) {
    case -1:
        range = unitEffectiveMovement(u);
    }
    mapMoveRangeFloodFill(m, x, y, range);
}

void aiBuildMoveRangeAnyArmy(Unit* u, int k, int range) {
    Map* m = &lbl_803EC898;
    int i;
    if (u->w3B4 & 0x7000000) {
        range = 0;
    }
    mapPlaneSelect(m, k);
    mapMoveCostGridBuildForUnit(m, u);
    mapMoveCostArmyFlagsSet(m, 0);
    if (u->w3B4 & 0x20000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 0x10)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 0x10)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x40000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 8)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 8)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x80000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 1)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 1)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    switch (range) {
    case -1:
        range = unitEffectiveMovement(u);
    }
    mapMoveRangeFloodFill(m, u->x, (s8)*(u8*)&u->y, range);
}

void aiBuildMoveRangeOwnArmy(Unit* u, int k, int range) {
    Map* m = &lbl_803EC898;
    int i;
    if (u->w3B4 & 0x7000000) {
        range = 0;
    }
    mapPlaneSelect(m, k);
    mapMoveCostGridBuildForUnit(m, u);
    mapMoveCostArmyFlagsSet(m, u->team);
    if (u->w3B4 & 0x20000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 0x10)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 0x10)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x40000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 8)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 8)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x80000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 1)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 1)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    switch (range) {
    case -1:
        range = unitEffectiveMovement(u);
    }
    mapMoveRangeFloodFill(m, u->x, (s8)*(u8*)&u->y, range);
}

void aiBuildMoveRangeBlockedTerrain(Unit* u, int k, int range) {
    Map* m = &lbl_803EC898;
    int i;
    if (u->w3B4 & 0x7000000) {
        range = 0;
    }
    mapPlaneSelect(m, k);
    mapMoveCostGridBuildForUnit(m, u);
    mapMoveCostSetEntry(m, 0xb6, 1);
    mapMoveCostSetEntry(m, 0xb0, 1);
    mapMoveCostArmyFlagsSet(m, 0);
    if (u->w3B4 & 0x20000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 0x10)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 0x10)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x40000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 8)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 8)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    if (u->w3B4 & 0x80000) {
        for (i = 0; i < 199; i++) {
#if TARGET_PC
            if ((((u8*)fe10_p32(fe10_ld32(terrainRecordById(i) + 8))))[7] & 1)
#else
            if ((*(u8**)(terrainRecordById(i) + 8))[7] & 1)
#endif
            {
                mapMoveCostSetEntry(m, i, -1);
            }
        }
    }
    switch (range) {
    case -1:
        range = unitEffectiveMovement(u);
    }
    mapMoveRangeFloodFill(m, u->x, (s8)*(u8*)&u->y, range);
}

void overlayStampAlongPath(int x, int y, u8* s, int k, u16 v);

void aiMarkAttackDiamond(int x, int y, int a, int r, int k) {
    Map* m = &lbl_803EC898;
    int x0, y0, x1, y1;
    int yy;
    mapPlaneFill(m, 9, 0);
    mapPlaneSelect(m, k);
    mapRangeFillFrom(m, (s8)x, (s8)y, (u8)a, (u8)r);
    x0 = x - r;
    if (x0 < m->x0) {
        x0 = m->x0;
    }
    y0 = y - r;
    if (y0 < lbl_803EC898.y0) {
        y0 = lbl_803EC898.y0;
    }
    x1 = x + r;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = y + r;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (yy = y0; yy <= y1; yy++) {
        int xx;
        for (xx = x0; xx <= x1; xx++) {
            if (r >= ABS(x - xx) + ABS(y - yy)) {
                if (m->curS[(s8)xx + (s8)yy * 0x40] >= 0 && m->g4[(s8)xx + (s8)yy * 0x40] == 0) {
                    m->curS[(s8)xx + (s8)yy * 0x40] = -1;
                }
            }
        }
    }
}

void aiMarkAttackDiamondBounds(int x, int y, int a, int r, int k) {
    Map* m = &lbl_803EC898;
    int x0, y0, x1, y1;
    int yy;
    mapPlaneFill(m, 9, 0);
    mapPlaneSelect(m, k);
    mapRangeFillThroughObjects(m, (s8)x, (s8)y, (u8)a, (u8)r);
    x0 = x - r;
    if (x0 < m->x0) {
        x0 = m->x0;
    }
    y0 = y - r;
    if (y0 < lbl_803EC898.y0) {
        y0 = lbl_803EC898.y0;
    }
    x1 = x + r;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = y + r;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (yy = y0; yy <= y1; yy++) {
        int xx;
        for (xx = x0; xx <= x1; xx++) {
            if (r >= ABS(x - xx) + ABS(y - yy)) {
                if (m->curS[(s8)xx + (s8)yy * 0x40] >= 0 && m->g4[(s8)xx + (s8)yy * 0x40] == 0) {
                    m->curS[(s8)xx + (s8)yy * 0x40] = -1;
                }
            }
        }
    }
}

u32 aiUnitOrderBase(Unit* u) {
    Inv* p = u->inv;
    u8* it;
    u32 r = 0x3C;
    int i;
    for (i = 0; i < 7; i++, p++) {
        if (!p || !(it = p->item)) break;
        if (unitCanUseWeaponFlagItem(u, it)) {
            u32 w = *(u32*)(it + 0x3C);
            if (w & 0x10) {
                if (r > 0x14) r = 0x14;
            } else if (w & 3) {
                if (itemMaxRangeWithSkill(it, u) > 1) {
                    if (r > 0x28) r = 0x28;
                } else {
                    if (r > 0x32) r = 0x32;
                }
            }
        }
    }
    return r;
}

int aiUnitOrderKey(Unit* u);

void aiItemIdTableResolveNames(void) {
    SkillAct* p = lbl_80387690;
    while (p->name) {
        p->item = itemRecordByName(p->name);
        p++;
    }
}

void aiPerformStart(void* parent) {
    spriteCreateActive(lbl_80387468, parent);
    bgmMuteFlagClearThunk();
}

void fn_80168A90_unused(void);
void procCpPutCursorStart(f32* p);

void procCpPutCursorStep(f32* p);

int aiCountHurtAlliesOnMap(Unit* u) {
    int n = 0;
    int y;
    for (y = lbl_803EC898.y0; y <= lbl_803EC898.y1 - 1; y++) {
        int x;
        for (x = lbl_803EC898.x0; x <= lbl_803EC898.x1 - 1; x++) {
            if (lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40]) {
                Unit* v = UnitGet(lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40]);
                if (!SameT(u, v, 1) && (v->w3B4 & 1)) {
                    n++;
                }
            }
        }
    }
    return n;
}

BOOL aiPickFreeNeighbourTile(Unit* u, u16 lim, s16 x, s16 y, Filter* f, s16* ox, s16* oy);

void moveTableClearRejectedTiles(Unit* u, Filter* f) {
    int ux = u->x;
    int uy = u->y;
    int r = unitEffectiveMovement(u);
    int x0, y0, x1, y1, yy;
    x0 = ux - r;
    if (x0 < lbl_803EC898.x0) {
        x0 = lbl_803EC898.x0;
    }
    y0 = uy - r;
    if (y0 < lbl_803EC898.y0) {
        y0 = lbl_803EC898.y0;
    }
    x1 = ux + r;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = uy + r;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (yy = y0; yy <= y1; yy++) {
        int xx;
        for (xx = x0; xx <= x1; xx++) {
            if (r >= ABS(ux - xx) + ABS(uy - yy)) {
                if (lbl_803EC898.curS[(s8)xx + (s8)yy * 0x40] >= 0 && lbl_803EC898.b5S[(s8)xx + (s8)yy * 0x40] == 0 &&
                    !aiTileClosedToArmy2Unit(u, (s8)xx, (s8)yy) && !f->at(0, (s16)xx, (s16)yy)) {
                    lbl_803EC898.curS[(s8)xx + (s8)yy * 0x40] = -1;
                }
            }
        }
    }
}

void procCpPutCorsorUpdate(u8* p) {
    if ((lbl_804CB5B8->v34() & 0x4400) != 0 || *(int*)(p + 100) > 0x2d) {
        nodeUnblock(p);
    } else {
        mapCursorAnimateAndPlace();
        *(int*)(p + 100) += 1;
    }
}
void procCpPerformEnd(u8* p) {
    AiAct* a = &lbl_803CA870;
    *(u32*)(p + 0x30) = 0;
    switch (a->action) {
    case 0:
    case 1:
    case 0x24:
        break;
    default:
        actionExecuteMain(a, p);
    }
}
u8 aiRunStaffHandlerKind81(Unit* u, int a, int b) {
    if (((Bf110*)u)->s == 0) {
        Inv* p = u->inv;
        u8* it;
        s16 m = 0;
        int i;
        for (i = 0; i < 7; i++, p++) {
            if (!p || !p->item) break;
            if (unitCanUseStaffItem(u, p->item)) {
                it = p->item;
                if ((u8)(it ? it[0x14] : 0x13) == 0x81 && (it ? *(s16*)(it + 0x18) : 0) >= m) {
                    SkillAct* e = FindAct(u, it);
                    if (e && e->func(u, i, FE10_HP(a), FE10_HP(b))) {
                        m = p->item ? *(s16*)(p->item + 0x18) : 0;
                    }
                }
            }
        }
    }
    return lbl_804183F0.done;
}
u8 aiRunStaffHandlerKind84(Unit* u, int a, int b) {
    if (((Bf110*)u)->s == 0) {
        Inv* p = u->inv;
        u8* it;
        s16 m = 0;
        int i;
        for (i = 0; i < 7; i++, p++) {
            if (!p || !p->item) break;
            if (unitCanUseStaffItem(u, p->item)) {
                it = p->item;
                if ((u8)(it ? it[0x14] : 0x13) == 0x84 && (it ? *(s16*)(it + 0x18) : 0) >= m) {
                    SkillAct* e = FindAct(u, it);
                    if (e && e->func(u, i, FE10_HP(a), FE10_HP(b))) {
                        m = p->item ? *(s16*)(p->item + 0x18) : 0;
                    }
                }
            }
        }
    }
    return lbl_804183F0.done;
}
u8 aiRunStaffHandlerOtherKinds(Unit* u, int a, int b) {
    if (((Bf110*)u)->s == 0) {
        Inv* p = u->inv;
        u8* it;
        s16 m = 0;
        int i;
        for (i = 0; i < 7; i++, p++) {
            if (!p || !p->item) break;
            if (unitCanUseStaffItem(u, p->item)) {
                it = p->item;
                if ((u8)(it ? it[0x14] : 0x13) != 0x81 && (it ? *(s16*)(it + 0x18) : 0) >= m) {
                    SkillAct* e = FindAct(u, it);
                    if (e && e->func(u, i, FE10_HP(a), FE10_HP(b))) {
                        m = p->item ? *(s16*)(p->item + 0x18) : 0;
                    }
                }
            }
        }
    }
    return lbl_804183F0.done;
}
#pragma use_lmw_stmw off
int aiRunSkillHandler(Unit* u, u8* s, int a) {
    Tb* e;
    int k = s[0x1C];
    e = FindTb(u, s, k);
    if (!e) {
        return 0;
    }
    e->f(u, a);
    return lbl_804183F0.done;
}
#pragma use_lmw_stmw on
#pragma auto_inline off
void aiSkillGambleSearch(Unit* a, Unit* u) {
    Filt f;
    f.vt = lbl_80387338;
    f.u = a;
    aiSearchAttack(u, &f, 0x15);
}
void sortWordMedianOfThree(u32* a, u32* b, u32* c, Cmp* f) {
    BOOL x = !f->f(*c, *a);
    BOOL y = !f->f(*b, *c);
    if (x && y) {
        return;
    }
    if (!x && !y) {
        u32 t = *a;
        *a = *b;
        *b = t;
        return;
    }
    if (f->f(*b, *a)) {
        u32 t = *a;
        *a = *b;
        *b = t;
    }
    if (x) {
        u32 t = *b;
        *b = *c;
        *c = t;
    } else {
        u32 t = *a;
        *a = *c;
        *c = t;
    }
}
int aiBuildUnitOrder(void);
void procCpSetupOrderStep(void);
}
