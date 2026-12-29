#include "game/names.h"
/* AI: small predicates and map helpers. */
#include "game/rQ_80163178/types.h"
#pragma use_lmw_stmw on
#define ABS(a) ((a) < 0 ? -(a) : (a))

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

struct ListHdr { int n; };
#if TARGET_PC
struct Side { FE10_P32(Unit) head; FE10_P32(Unit) tail; int n; };
#else
struct Side { Unit* head; Unit* tail; int n; };
#endif
struct B0 { int x; };
#if TARGET_PC
class Cls : public B0 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void vc() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } s16 v48() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x48); } void v4c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } s16 v50() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x50); }
};
#else
class Cls : public B0 {
public:
    virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual s16 v48(); virtual void v4c(); virtual s16 v50();
};
#endif
struct FF {
    void* vt;
    Unit* u;
    Filter* f;
    u8 x;
    u8 y;
};
struct F3 {
    void* vt;
    void* a;
    void* b;
#if TARGET_PC
    /* port: the walks of aiFillTargetListInReach (vtable lbl_80387790) and aiSmiteTargetsInReachCollect (lbl_803877C0) call
       aiTileCallbackVisitNeighboursIfFree / aiTileCallbackAddIfFreeAlt, which take this object as an FF and store the tile they reach
       in FF::x/y, the 2 bytes after these 3 pointers. On the Wii they land in the caller's stack
       padding; on Win64 (3 x 8-byte pointers) they landed on aiFillTargetListInReach's return address, which
       then returned into the middle of an instruction (EXCEPTION_ILLEGAL_INSTRUCTION in the
       Prologue's first enemy phase, docs/port/WINDOWS.md). Keep room for them. */
    s8 x;
    s8 y;
#endif
    F3(void* v, void* x, void* y) {
        b = y;
        a = x;
        vt = v;
    }
};

extern "C" Unit* lbl_804CB810;
static inline Unit* UnitGet(int id) {
    id = (u8)id;
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}
extern "C" int armyRelation(void*, void*);
static inline BOOL Same0(Unit* a, Unit* b) {
    return (u8)armyRelation(a->team, b->team) == 0;
}
extern "C" {
extern ListHdr lbl_803E7320[];
extern Side* lbl_804CB814;
extern s16 lbl_8036B278[];
extern u8 lbl_80387790[];
extern u8 lbl_803CB770[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA500;
FE10_PROTO extern void *lbl_804CA520;
#else
extern u32 lbl_804CA500;
extern u32 lbl_804CA520;
#endif
u8* mapObjFindAt(u8*, int, int, int);
u8** residentDataFindByName(u8*);
int unitCanStealItem(Unit*, Inv*);
int fn_80291188(const char*, u8*);
void mapPathDownhillWalkFrom(Map*, int, int);
int mapPathFindBest(Map*, s8*, s8*, int, u8*);
extern Unit* lbl_804CB810;
extern u8 lbl_803CAB38[];
extern u8 lbl_8036B268[];
extern u8 lbl_80387800[];
extern u8 lbl_803877C0[];
extern u8 lbl_803877B0[];
extern u8 lbl_803877A0[];
extern u8 lbl_80387878[];
extern u8 lbl_80387928[];
extern u8 lbl_803879D4[];
extern void* lbl_803878F0[][2];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C0;
#else
extern u32 lbl_804CA5C0;
#endif
int kind5NodeExists(int, int, int);
void pairListInit(ListHdr*);
void neighboursTilesVisitAll(void*, int, int);
void tilesInReachVisit(void*, int);
void neighbourUnitsOpenVisit(void*, int, int);
void neighboursTilesOpenVisit(void*, int, int);
#if TARGET_PC
FE10_PROTO void recordListAppendInit(ListHdr*, int, int, u8, p32arg);
#else
void recordListAppendInit(ListHdr*, int, int, u8, int);
#endif
#if TARGET_PC
FE10_PROTO struct TileEntry * recordListFindByPair(ListHdr*, int, int);
#else
int recordListFindByPair(ListHdr*, int, int);
#endif
int unitCanUseWeaponItem(Unit*, void*);
u8 itemSlotMight(Inv*);
int armyRelation(void*, void*);
int fn_8028DB44(int);
u8 itemMaxRangeWithSkill(u8*, Unit*);
u8 itemMinRangeBase(u8*, Unit*);
u8 itemMinRangeByte(u8*, Unit*);
u8 itemMaxRange(u8*, Unit*);
s8 unitEffectiveMovement(Unit*);
void aiMarkThreatRangeWithSkills(Unit*, u8, u8);
void aiMarkThreatRangeNoSkills(Unit*, u8, u8);
int unitCanUseStaffItem(Unit*, void*);
void mapMoveCostGridBuildForUnit(Map*, Unit*);
int widescreenFlagGet(void);
s8 languageSlotIndex(void);
void filePreloadByName(void*, int);
int fileTableIsReady(void*);
#if TARGET_PC
FE10_PROTO void aiPerformStart(void* p);
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int aiPerformStart(void* p);
int skillTableHasName(void*, u32);
#endif
void mapPlaneSelect(Map*, int);
void mapPlaneFill(Map*, int, int);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
u32 aiStealFromBestListedUnit(Unit*, void*);

u32 aiModeFlag1Set(void) {
    return (u16)(lbl_804183F0.flags & 1) != 0;
}
u32 aiVersusModeActive(void) {
    return (u16)(lbl_804183F0.flags & 0x10) != 0;
}
#if TARGET_PC
extern int fe10_enraged(void*); /* fn_8010889C.cpp */
#endif
u32 aiTeamIsAutomatic(Unit* u) {
    int side;
#if TARGET_PC
    if (u && fe10_enraged((u8*)u + 0x110)) return 0; /* no order holds it */
#endif
    if ((lbl_804183F0.flags & 8) == 0) {
        return 0;
    }
    side = u ? u->team[8] : lbl_803CAB38[0x11];
    switch (side) {
    case 1:
    case 2:
    case 4:
        return 0;
    }
    return 1;
}
int aiMoveLimitHpOrDefault(Unit* u) {
    int v = lbl_804183F0.op;
    int r;
    switch (v) {
    case -1:
        r = u->hp;
        break;
    default:
        r = v;
        break;
    }
    return r;
}

int aiBestWeaponSlot(Unit* u) {
    Inv* p = u->inv;
    int r = -1;
    u8 m = 0;
    int i;
    for (i = 0; i < 7; i++, p++) {
        if (!p || !p->item) break;
        if (unitCanUseWeaponItem(u, p->item) && m < itemSlotMight(p)) {
            m = itemSlotMight(p);
            r = (s8)i;
        }
    }
    return r;
}

u32 aiEventNodeAtOrAround(s8 x, s8 y, int k, int a) {
    if (!a) {
        return kind5NodeExists((u8)k, x, y);
    } else {
        struct { void* vt; u32 k; } f;
        f.vt = lbl_80387800;
        pairListInit(lbl_803E7320);
        f.k = k;
        neighboursTilesVisitAll(&f, x, y);
        return lbl_803E7320->n != 0;
    }
}

int mapDistanceWithin(int x, int y, int x2, int y2, int r) {
    return r >= ABS(x - x2) + ABS(y - y2);
}

void aiMarkItemThreatRangeWithSkills(Unit* u, Inv* p) {
    s8 a = p->item ? itemMinRangeBase(p->item, u) : 0;
    s8 b = p->item ? itemMaxRangeWithSkill(p->item, u) : 0;
    aiMarkThreatRangeWithSkills(u, a, b);
}
void aiMarkItemThreatRangeNoSkills(Unit* u, Inv* p) {
    s8 a = p->item ? itemMinRangeByte(p->item, u) : 0;
    s8 b = p->item ? itemMaxRange(p->item, u) : 0;
    aiMarkThreatRangeNoSkills(u, a, b);
}

int aiUpdateStaffFlags(Unit* u) {
    Inv* p = u->inv;
    int r = 0;
    int i;
    for (i = 0; i < 7; i++, p++) {
        u8 k;
        if (!p || !p->item) break;
        if (unitCanUseStaffItem(u, p->item)) {
            r = 1;
            u->w3B4 |= 0x80;
            k = p->item ? p->item[0x14] : 0x13;
            switch (k) {
            case 0x81: u->w3B4 |= 0x100; break;
            case 0x84: u->w3B4 |= 0x200; break;
            case 0x83: u->w3B4 |= 0x400; break;
            }
        }
    }
    return r;
}

int aiUpdateWeaponRangeFlags(Unit* u) {
    Inv* p = u->inv;
    int r = 0;
    int i;
    for (i = 0; i < 7; i++, p++) {
        if (!p || !p->item) break;
        if (unitCanUseWeaponItem(u, p->item)) {
            if ((u8)(p->item ? itemMinRangeBase(p->item, u) : 0) == 1) {
                u->w3B4 |= 0x800;
            }
            if ((u8)(p->item ? itemMaxRangeWithSkill(p->item, u) : 0) > 1) {
                u->w3B4 |= 0x1000;
            }
            r = 1;
        }
    }
    return r;
}

void aiSmiteTargetsInReachCollect(void* a, void* b) {
    F3 f(lbl_803877C0, a, b);
    ListHdr* l = lbl_803E7320;
    pairListInit(l);
    tilesInReachVisit(&f, 0);
}

void fn_8016CD04_(void);

void activeUnitMarkActedFlagAlt(void) {
    lbl_803CA870.unit->flags |= 1;
}

void procCpVersusSpawn(void* parent) {
    spriteCreateActive(lbl_80387878, parent);
}

void openingLogoPreloadFile(void) {
    filePreloadByName(lbl_803878F0[languageSlotIndex()][widescreenFlagGet()], 0x2a0);
}
void openingLogoUnblockWhenReady(void* p) {
    if (fileTableIsReady(lbl_803878F0[languageSlotIndex()][widescreenFlagGet()])) {
        nodeUnblock(p);
    }
}
void procOpeningLogoWaitUpdate(void* p) {
    if (!procFindByScript(lbl_80387928)) {
        nodeUnblock(p);
    }
}
#if TARGET_PC
int fe10_strap_screen(void);   /* gx_aurora.cpp */
#endif
void openingLogoStart(void* p) {
#if TARGET_PC
    /* port: the Wii Remote notice pages (wrist strap, hold sideways) are skipped;
       FE10_STRAP_SCREEN=1 shows them as on the Wii */
    if (!fe10_strap_screen()) return;
#endif
    spriteCreateActive(lbl_803879D4, p);
    procCreate(lbl_80387928, (void*)6);
}
u32 aiSearchStealTarget(Unit* u, void* f) {
    Map* m = &lbl_803EC898;
    if (!skillTableHasName(u->skills, lbl_804CA5C0)) {
        return 0;
    }
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    return aiStealFromBestListedUnit(u, f);
}

u32 fn_80172494_(void);
void aiFillTargetListInReach(void* a, void* b) {
    F3 f(lbl_80387790, a, b);
    ListHdr* l = lbl_803E7320;
    pairListInit(l);
    tilesInReachVisit(&f, 0);
}
static inline void fn_8017244C_(void* p, void* vt, Unit* u) {
    struct G { void* vt; Unit* u; };
    ((G*)p)->vt = vt;
    ((G*)p)->u = u;
}
void aiTalkNeighboursCollect(Unit* u, int x, int y);
void aiTrapNeighboursCollect(Unit* u, u8 k, s8 x, s8 y) {
    struct { void* vt; Unit* u; u8 k; } f;
    f.u = u;
    f.vt = lbl_803877A0;
    f.k = k;
    pairListInit(lbl_803E7320);
    mapMoveCostGridBuildForUnit(&lbl_803EC898, f.u);
    neighboursTilesOpenVisit(&f, x, y);
}
#pragma use_lmw_stmw off
int aiUnitCanReachTarget(Unit* u, Unit* v, Inv* p);
#pragma use_lmw_stmw on
u16 tileSideOpen(int x, int y, int x2, int y2) {
    if (ABS(x - x2) + ABS(y - y2) > 1) {
        return 0;
    }
    if (y2 == y - 1) {
        return (lbl_803EC898.flags[(s8)x + (s8)y * 0x40] >> 3) & 1;
    }
    if (y2 == y + 1) {
        return (lbl_803EC898.flags[(s8)x + (s8)y * 0x40] >> 2) & 1;
    }
    if (x2 == x - 1) {
        return lbl_803EC898.flags[(s8)x + (s8)y * 0x40] & 1;
    }
    if (x2 == x + 1) {
        return (lbl_803EC898.flags[(s8)x + (s8)y * 0x40] >> 1) & 1;
    }
    return 0;
}
int aiCountFilteredNeighbourUnits(s16 x, s16 y, Filter* f) {
    int n = 0;
    s16* d;
    for (d = lbl_8036B278; *d != 0x7FFF; d += 2) {
        BOOL out;
        int px, py;
        px = x + d[0];
        out = 0;
        py = y + d[1];
        if (px < lbl_803EC898.x0 || lbl_803EC898.x1 - 1 < px || py < lbl_803EC898.y0 || lbl_803EC898.y1 - 1 < py) {
            out = 1;
        }
        if (!out) {
            if (lbl_803EC898.ter[0][(s8)px + (s8)py * 0x40] && f->check(UnitGet(lbl_803EC898.ter[0][(s8)px + (s8)py * 0x40]))) {
                n++;
            }
        }
    }
    return n;
}
int aiTeamMinMovement(Unit* u) {
    if (!*(int*)((u8*)u + 0x3C0)) {
        return (u8)unitEffectiveMovement(u);
    } else {
        Unit* nx;
        u8 r = 0xFF;
        Unit* v;
        for (v = lbl_804CB814[u->team[8]].head; v; v = nx) {
            nx = v->next;
            if (!(v->flags & 8) && ((u8*)v)[0x117] == ((u8*)u)[0x117] && r >= unitEffectiveMovement(v)) {
                r = unitEffectiveMovement(v);
            }
        }
        return r;
    }
}
s32 aiResolveMoveEndTile(Unit* u, s8* ox, s8* oy) {
    AiAct* act = &lbl_803CA870;
    int s = skillTableHasName(u->skills, lbl_804CA500);
    *ox = u->x;
    *oy = u->y;
    if (u->m3D0[0] == 0x40) {
        if (skillTableHasName(u->skills, lbl_804CA520)) {
            return 0;
        }
        aiBuildMoveRangeOwnArmy(u, 6, -1);
        mapPathDownhillWalkFrom(&lbl_803EC898, act->x, (s8)*(u8*)&act->y);
        return mapPathFindBest(&lbl_803EC898, ox, oy, s, 0);
    }
    return mapPathFindBest(&lbl_803EC898, ox, oy, s, u->m3D0);
}
void aiTileCallbackAddMapObjKind4(void* a, s8 x, s8 y) {
    u8* p = mapObjFindAt(lbl_803CB770, x, y, 4);
    if (p && p[4]) {
        recordListAppendInit(lbl_803E7320, x, y, 0, p[4]);
    }
}
void aiUnitCallbackAddIfAccepted(FF* f, Unit* v) {
    if (f->f->check(v)) {
        recordListAppendInit(lbl_803E7320, (s8)f->x, (s8)f->y, ((u8*)v)[0xFC], 0);
    }
}
void aiVersusCallbackAddSameArmyUnit(FF* f, Unit* v) {
    if (Same0(f->u, v) && (v->flags & 1) && !recordListFindByPair(lbl_803E7320, v->x, (s8)*(u8*)&v->y)) {
        recordListAppendInit(lbl_803E7320, v->x, (s8)*(u8*)&v->y, ((u8*)v)[0xFC], 0);
    }
}
#if TARGET_PC
extern "C" FE10_PROTO void *(*fe10_item_original)(void *);
#endif
static inline int TblFind(Unit* u, Inv* p) {
    u8** t = residentDataFindByName(lbl_8036B268);
    int i;
    if (!unitCanStealItem(u, p)) {
        return -1;
    }
#if TARGET_PC
    void* item = p->item;
    if (item && fe10_item_original) item = fe10_item_original(item);   /* fn_8010F4F0.c: a campaign's item is a copy */
    /* TBL_STEALITEMS: list of 32-bit name words (file data: big-endian; a DOL table: native);
       item record +0 is a 32-bit name slot (FE10Data, native after loading) */
    for (i = 0; fe10_ld32_fd(t); t = (u8**)((u8*)t + 4), i++) {
        char* s = item ? (char*)fe10_p32(*(const u32*)item) : 0;
        if (!fn_80291188(s, (u8*)fe10_p32(fe10_ld32_fd(t)))) {
            return i;
        }
    }
#else
    for (i = 0; *t; t++, i++) {
        char* s = p->item ? *(char**)p->item : 0;
        if (!fn_80291188(s, *t)) {
            return i;
        }
    }
#endif
    return -1;
}
BOOL aiStealItemTableLookup(Unit* u, Inv* p) {
    return TblFind(u, p) >= 0;
}
int aiStealItemTableLookupAlt(Unit* u, Unit* v, int* out) {
    Inv* p = v->inv;
    int res = -1;
    int i;
    *out = res;
    for (i = 0; i < 7; i++, p++) {
        if (p && p->item) {
            int r = TblFind(u, p);
            if (r >= 0) {
                *out = r;
                res = i;
                break;
            }
        }
    }
    return res;
}
s16 askWindowColumnWidth(Cls* c) {
    s16 a = c->v50();
    s16 t = a - c->v48() * 2;
    return t / 3;
}
}
