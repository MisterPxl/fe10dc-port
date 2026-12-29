#include "game/names.h"
/* AI: skill item actions, retreat, phase helpers. */
#include "game/rQ_80163178/common.h"
struct WW { u32 v; };
#if TARGET_PC
class Pad5B8 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void vc() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Pad5B8 {
public:
    virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual u32 v48();
};
#endif
struct B4 { int x; };
#if TARGET_PC
class Cl4 : public B4 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void vc() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void v5c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); } void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); }
    void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); } void v6c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); } void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void v7c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); }
    void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); } void v84() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); } void v88() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); } void v8c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); } void v90() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); } void v94() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94); }
    void v98() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x98); } void v9c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x9C); } void va0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA0); } void va4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA4); } void va8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA8); } void vac() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xAC); }
    void vb0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xB0); } void vb4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xB4); } void vb8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xB8); } void vbc() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xBC); } void vc0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xC0); } void vc4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xC4); }
    void vc8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xC8); } void vcc() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xCC); }
};
#else
class Cl4 : public B4 {
public:
    virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9c(); virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc(); virtual void vc0(); virtual void vc4();
    virtual void vc8(); virtual void vcc();
};
#endif
struct Tm {
    u8 pad[0x34];
    int d;    /* 0x34 */
    int c;    /* 0x38 */
    u32 a;    /* 0x3C */
    u32 b;    /* 0x40 */
    int e;    /* 0x44 */
    int f;    /* 0x48 */
};
extern "C" {
extern Pad5B8* lbl_804CB5B8;
extern u8 lbl_803CB770[];
int unitCanSmiteEnemy(Unit*, Unit*);
void mapMoveCostGridBuildForUnit(Map*, Unit*);
s16 mapTileMoveCostForUnit(Map*, int, int);
int mapTilesAdjacentOpen(Map*, int, int, int, int);
void* mapObjFindAt(u8*, int, int, int);
#if TARGET_PC
FE10_PROTO void recordListAppendInit(ListHdr*, int, int, u8, p32arg);
#else
void recordListAppendInit(ListHdr*, int, int, u8, int);
#endif
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
#if TARGET_PC
FE10_PROTO void aiDoRouteMoveClearOfBlockers(Unit*, int, int, void*, int, int, int, int, u8, int);
#else
void aiDoRouteMoveClearOfBlockers(Unit*, int, int, int, int, int, int, int, u8, int);
#endif
extern ListHdr lbl_803E7320[];
extern u8 lbl_803CAB38[];
extern u8 lbl_80387308[];
extern u8 lbl_80387338[];
extern u8 lbl_803EC898_[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA514;
#else
extern u32 lbl_804CA514;
#endif
#if TARGET_PC
struct SkA { FE10_P32(char) name; FE10_P32(u8) item; FE10_P32(int(Unit*, int)) func; };
#else
struct SkA { char* name; u8* item; int (*func)(Unit*, int); };
#endif
extern SkA lbl_80387380[];
extern SkillAct lbl_80387690[];
int itemIsMenuUsable(Unit*, u8*);
int unitCanUseStaffItem(Unit*, u8*);
u8 itemIsKey(u8*);
int unitFindItemWithFlagByte(Unit*, int);
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, u32);
#endif
int aiFindDoorKeyTile(Unit*, int, s16*, s16*);
int aiFindChestTileRoofsOpen(Unit*, int, s16*, s16*);
int aiMoveLimitHpOrDefault(Unit*);
void aiFillAndMoveToward(Unit*, int, int, int, u16, int, int, int);
s8* recordListAt(ListHdr*, int);
void aiStartMove(u8, int, int, Unit*, int, int, int, int, int);
int aiUseItemTreasureKey(Unit*, s8);
u8* aiActiveSeqRecordGet(void);
int kind5NodeExists(int, int, int);
int tileSideOpen(int, int, int, int);
#if TARGET_PC
FE10_PROTO void * fn_80079150(int);
FE10_PROTO void fn_80079210(p32arg);
FE10_PROTO void mapRoofProcStart(p32arg, int);
#else
u32 fn_80079150(int);
void fn_80079210(u32);
void mapRoofProcStart(int, int);
#endif
void procMapRoofKill(void);
u8* mapPathDownhillWalk(Map*, u32, int, int, int);
int aiPathFirstDoorTile(Unit*, u8*, s16*, s16*);
void moveSessionStartForUnit(AiAct*, Unit*);
void aiPerformStart(void*);
extern void* lbl_803878F0[][2];
int widescreenFlagGet(void);
s8 languageSlotIndex(void);
void tplLoadAndBindFlags(void*, void*, int);
void fn_8033111C(int);
void fn_8030818C(int, int);
#if TARGET_PC
FE10_PROTO void fn_80304C74(fe10_rgba, int); /* Aurora GXSetCopyClear takes the colour by value */
#else
void fn_80304C74(int*, int);
#endif
void* displayFrameBufferGet(void);
void fn_80304EE4(void*, int);
void fn_80303CB4(void);
void fn_80330F9C(void);
void fn_80330018(void);

int aiTileClosedToArmy2Unit(Unit* u, s8 x, s8 y) {
    u8* s;
    int r;
    if (!u || u->team[8] != 2) {
        return 0;
    }
    s = aiActiveSeqRecordGet();
#if TARGET_PC
    if (s && (fe10_ld32(s + 0x14) & 0x800)) {
#else
    if (s && (*(u32*)(s + 0x14) & 0x800)) {
#endif
        return 0;
    }
    if (lbl_803EC898.ter[4][x + y * 0x40] == 0) {
        return 0;
    }
    r = 0;
    if (kind5NodeExists(0xD, x, y) || kind5NodeExists(0x2A, x, y) || kind5NodeExists(0xE, x, y) || kind5NodeExists(9, x, y)) {
        r = 1;
    }
    return r;
}

u8 aiUseItemDoorKey(Unit* u, s8 a) {
    s16 x, y;
    if (!(u->w3B4 & 0x10000000)) {
        return 0;
    }
    if (!aiFindDoorKeyTile(u, 0, &x, &y)) {
        return 0;
    }
    aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), 0, 0, -1);
    if (lbl_804183F0.done && x == lbl_803CA870.x && y == lbl_803CA870.y) {
        s8 p0 = *recordListAt(lbl_803E7320, 0);
        u8* q = (u8*)recordListAt(lbl_803E7320, 0);
        aiStartMove(0xB, lbl_803CA870.x, lbl_803CA870.y, lbl_803CA870.unit2, p0, (s8)q[1], a, 0, 0);
        lbl_804183F0.res[1] = 0xE;
    }
    return lbl_804183F0.done;
}

#if TARGET_PC
/* fn_8010F4F0.c: a campaign's key is a copy */
extern "C" FE10_PROTO void *(*fe10_item_original)(void *);
#endif
static inline SkA* FindSk(Unit* u, u8* it) {
    if (itemIsMenuUsable(u, it)) {
        SkA* e;
#if TARGET_PC
        if (fe10_item_original) it = (u8*)fe10_item_original(it);
#endif
        for (e = lbl_80387380; e->item; e++) {
            if (it == e->item && e->func) {
                return e;
            }
        }
    }
    return 0;
}

static inline u8 Sk1(Unit* u) {
    if (!skillTableHasName(u->skills, lbl_804CA514)) {
        return 0;
    } else {
        u32 old = *(volatile u32*)&u->w3B4;
        u->w3B4 |= 0x30000000;
        aiUseItemTreasureKey(u, -1);
        u->w3B4 = old;
        return lbl_804183F0.done;
    }
}
static inline void Lp1(Unit* u) {
    int i;
    Inv* p = u->inv;
    u8* it;
    for (i = 0; i < 7; i++, p++) {
        if (!p || !p->item) break;
        if (itemIsMenuUsable(u, p->item) && itemIsKey(p->item) == 1 && i == unitFindItemWithFlagByte(u, 1)) {
            SkA* e;
            it = p->item;
            e = FindSk(u, it);
            if (e && e->func(u, i)) break;
        }
    }
}
u8 aiLooterSelectMove(Unit* u) {
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    }
    if (!Sk1(u)) {
        Lp1(u);
    }
    return lbl_804183F0.done;
}
static inline u8 Sk0(Unit* u) {
    s16 y, x;
    if (!skillTableHasName(u->skills, lbl_804CA514)) {
        return 0;
    } else {
        u32 old = *(volatile u32*)&u->w3B4;
        u->w3B4 |= 0x30000000;
        if (!aiUseItemTreasureKey(u, -1) && (u->w3B4 & 0x10000000) && aiFindDoorKeyTile(u, 0, &x, &y)) {
            aiFillAndMoveToward(u, x, y, 1, aiMoveLimitHpOrDefault(u), 0, 0, -1);
            if (lbl_804183F0.done && x == lbl_803CA870.x && y == lbl_803CA870.y) {
                s8 p0 = *recordListAt(lbl_803E7320, 0);
                u8* q = (u8*)recordListAt(lbl_803E7320, 0);
                aiStartMove(0xB, lbl_803CA870.x, lbl_803CA870.y, lbl_803CA870.unit2, p0, (s8)q[1], -1, 0, 0);
                lbl_804183F0.res[1] = 0xE;
            }
        }
        u->w3B4 = old;
        return lbl_804183F0.done;
    }
}
u8 aiUseTreasureOrKeyMove(Unit* u) {
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    }
    if (!Sk0(u)) {
        Inv* p = u->inv;
        int i;
        for (i = 0; i < 7; i++, p++) {
            if (!p || !p->item) break;
            u8 k;
            if (itemIsMenuUsable(u, p->item) && ((k = itemIsKey(p->item)) == 0 || i == unitFindItemWithFlagByte(u, k))) {
                SkA* e = FindSk(u, p->item);
                if (e && e->func(u, i)) break;
            }
        }
    }
    return lbl_804183F0.done;
}
void aiSmiteTargetCallback(FF* f, Unit* v);
void openingLogoFirstLogosStep(Tm* t);
void openingLogoLastLogoStep(Tm* t) {
    if (840.00006f <= (f32)++t->a || (lbl_804CB5B8->v48() & 0xFFF0)) {
        t->a = 0;
        nodeUnblock(t);
    }
}
void aiDoDetachUnitMove(
#if TARGET_PC
Unit* u, int a, int b, void* c, int d, int e, int f, int g, u8 h, int r
#else
Unit* u, int a, int b, int c, int d, int e, int f, int g, u8 h, int r
#endif
) {
    aiBuildMoveRangeOwnArmy(u, 6, r);
    aiDoRouteMoveClearOfBlockers(u, a, b, c, d, e, f, g, h, r);
}

int menuNodeRowCount(void* a, Cl4* c) {
    return ((s8*)c)[0xA4];
}
void aiPerformStartIfEnabledAlt(void* p) {
    if (lbl_804183F0.done) {
        aiPerformStart(p);
    }
}
void askWindowRowHeight(Cl4* c) {
    c->vcc();
}

void openingLogoLoadTexture(u8* p) {
    int c;
    *(int*)(p + 0x30) = 0;
    tplLoadAndBindFlags(p + 0x30, lbl_803878F0[languageSlotIndex()][widescreenFlagGet()], 0xA0);
    *(int*)(p + 0x34) = 0;
    *(int*)(p + 0x44) = 0xF;
    *(int*)(p + 0x38) = 0;
    *(int*)(p + 0x3C) = 0;
    *(int*)(p + 0x40) = 0;
    fn_8033111C(0);
    fn_8030818C(0, 0);
    c = 0;
#if TARGET_PC
    fn_80304C74(*(fe10_rgba*)&c, 0xFFFFFF);
#else
    fn_80304C74(&c, 0xFFFFFF);
#endif
    fn_80304EE4(displayFrameBufferGet(), 1);
    fn_80303CB4();
    fn_80330F9C();
    fn_80330018();
}
}
