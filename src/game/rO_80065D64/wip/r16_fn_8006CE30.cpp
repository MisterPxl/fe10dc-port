#include "game/names.h"
/* Round 16: 4 of 219 words. Declarations searched (sw/rr): only d2 (want r27) and d6 (want r31) stay swapped; the BattleLog loop must use lbl_803C8DA0 directly. */
/* Battle: experience, 8006C2D0..8006DE18. */
#include "game/rO_80065D64/trap.h"
#pragma auto_inline off

#if TARGET_PC
struct BU {
    Unit u;              FE10_P32(Unit) real;          /* 3F0 */
    u8 pad3F4[0x47F - 0x3F4];
    u8 gain;             /* 47F */
    u8 pad480[0x484 - 0x480];
    u8 b484;             /* 484 */
    u8 pad485[0x492 - 0x485];
    u8 b492;             /* 492 */
    u8 b493[0x4A0 - 0x493]; /* 493 */
};
#else
struct BU {
    Unit u;              /* 0 */
    Unit* real;          /* 3F0 */
    u8 pad3F4[0x47F - 0x3F4];
    u8 gain;             /* 47F */
    u8 pad480[0x484 - 0x480];
    u8 b484;             /* 484 */
    u8 pad485[0x492 - 0x485];
    u8 b492;             /* 492 */
    u8 b493[0x4A0 - 0x493]; /* 493 */
};
#endif

struct Battle {
    BU a;                /* 0 */
    BU b;                /* 4A0 */
    u8 pad940[0xDE0 - 0x940];
    u8 log[0x15EC - 0xDE0]; /* DE0 */
    u32 flags;           /* 15EC */
};

#if TARGET_PC
struct Mode2 { u32 kind : 2; u32 pad : 30; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Mode2 { u32 pad : 30; u32 kind : 2; };
#endif

struct VB0 { u32 a; };
#if TARGET_PC
class VThing : public VB0 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); }
    void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); }
    int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); }
};
#else
class VThing : public VB0 {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual int v50();
    virtual int v54();
};
#endif

extern "C" {
extern u8 lbl_803CAB38[];
extern f32 lbl_804CD008;
extern u32 lbl_803CB860[];
extern u8 lbl_8037FA70[];
extern u8 armyRelation(u8*, u8*);
extern Mode2* gameDataSettingsPtr(void*);
extern u8 unitExpUntilLevelCapClamped(BU*);
extern int skillTableHasName(void*, void*);
extern void* lbl_804CA4FC;
extern void* lbl_804CA4E8;
extern void* lbl_804CA4EC;
extern int unitGetExperience(BU*);
extern void eventPushValue(void*, int, int);
extern void unitExperienceAddWithLevelUp(BU*, int, u8*);
extern void gameDataPlayerExpTotalAdd(void*, u8);
extern void gameDataOtherArmyExpTotalAdd(void*, u8);
extern u8 unitAdjustExpGain(BU*, u8);
extern u8 battleExpForFight(BU*, BU*);
extern u8 battleExpKillBonus(BU*, BU*);
extern u16** battleUnitSecondSlotPtr(BU*);
extern s16 difficultyFightExpBase(void);
extern s16 difficultyFightExpAnimalizeBonus(void);
extern s16 difficultyFightExpPercent(void);
extern s16 difficultyKillExpBase(void);
extern s16 difficultyKillExpPercent(void);
extern u8 unitEffectiveLevel(BU*);
extern u8 unitLevelForExpCalc(BU*);
extern u8 unitExpKillBonus(BU*);
extern void unitSetExperience(Unit*, u8);
extern void unitAddStatBonuses(Unit*, u8*);
extern void battleInitFromTableWithUnit(Battle*, BU*, int);
extern void procGrowSeqSpawn(void*);

void menuDescInitPlateTable(u8** p) {
    *p = lbl_8037FA70 + 0xC0;
}

int menuNodeBSlot58CallSlot50Sub4(VThing* t) {
    return t->v50();
}

int menuNodeBSlot5CReturn10(void) { return 0x10; }
int menuLeftPaneSlot50Return72(void) { return 0x72; }

extern char lbl_804CA3A0[8];
char* menuPaneSlot98ReturnStaticRef(void) { return lbl_804CA3A0; }

#if TARGET_PC
struct G { u32 f0; FE10_P32(char) s4; u32 f8; FE10_P32(char) sC; s16 hC_; };
#else
struct G { u32 f0; char* s4; u32 f8; char* sC; s16 hC_; };
#endif
#if TARGET_PC
struct G2 { u32 f0; FE10_P32(char) s4; u32 f8; s16 hC; s16 hE; s16 h10; s16 h12; };
#else
struct G2 { u32 f0; char* s4; u32 f8; s16 hC; s16 hE; s16 h10; s16 h12; };
#endif
extern void* messageTextResolve(char*);

void* menuNodeCaptionFromField0C(G* g) { return messageTextResolve(g->sC); }
int menuPaneGetShort10(G2* g) { return g->h10; }
int listPaneReturn150(void) { return 0x150; }
int listPaneReturnA0(void) { return 0xA0; }
void* menuNodeCaptionFromField04(G* g) { return messageTextResolve(g->s4); }
void* menuNodeCaptionFromField04Alt(G* g) { return messageTextResolve(g->s4); }
int menuPaneGetShort0E(G2* g) { return g->hE; }
int menuPaneGetShort0C(G2* g) { return g->hC; }
int listPaneReturn98(void) { return 0x98; }
int listPaneReturnA8(void) { return 0xA8; }

int menuPaneMinOfShort10And12(G2* g) {
    s16* p;
    if (g->h12 < g->h10) {
        p = &g->h12;
    } else {
        p = &g->h10;
    }
    return *p;
}

int menuPaneCenterYAlt(VThing* t) {
    return (0x1C0 - (s16)t->v54()) >> 1;
}

int menuPaneCenterXAlt(VThing* t) {
    return (0x260 - (s16)t->v50()) >> 1;
}

int listPaneReturn67(void) { return 0x67; }
int listPaneSlot2E0Return8(void) { return 8; }
int listPaneSlot2DCReturn8(void) { return 8; }
int listPaneReturn62(void) { return 0x62; }
int listPaneReturn90(void) { return 0x90; }
int listPaneReturn1B0(void) { return 0x1B0; }
f32 listPaneReturnFloat(void) { return lbl_804CD008; }
int listPaneReturn64(void) { return 0x64; }
int listPaneReturn190(void) { return 0x190; }
int listPaneReturn1D(void) { return 0x1D; }

static inline u8 CapExp(BU* u, u8 exp) {
    if (exp > (u8)unitExpUntilLevelCapClamped(u)) {
        exp = unitExpUntilLevelCapClamped(u);
    }
    return exp;
}

static inline BOOL ApplyExp(Battle* b, BU* u, u8 exp) {
    if (exp != 0) {
        switch (u->u.team[8]) {
        case 0:
        case 5:
            eventPushValue(b->log, 0x2D, (u8)unitGetExperience(u));
            eventPushValue(b->log, 0x2E, exp);
            u->gain = exp;
            unitExperienceAddWithLevelUp(u, exp, b->log);
            gameDataPlayerExpTotalAdd(lbl_803CAB38, exp);
            return 1;
        default:
            eventPushValue(b->log, 0x2D, (u8)unitGetExperience(u));
            gameDataOtherArmyExpTotalAdd(lbl_803CAB38, exp);
            return 0;
        }
    }
    return 0;
}

static inline u8 CalcExp(BU* w, BU* l) {
    u8 exp;
    if (skillTableHasName(l->u.skills, lbl_804CA4FC)) {
        exp = 0;
    } else {
        u8 base;
        if (w->b492 == 0) {
            base = 1;
        } else {
            u8 v = battleExpKillBonus(w, l);
            u8 r = battleExpForFight(w, l);
            base = r + v;
        }
        exp = CapExp(w, unitAdjustExpGain(w, base));
        w->gain = exp;
    }
    return exp;
}

void battleExpAwardForUnit(Battle* b) {
    u8 e;
    BU* w;
    BU* l;
    if ((u8)armyRelation(b->a.u.team, b->b.u.team) != 1) {
        return;
    }
    if (gameDataSettingsPtr(lbl_803CAB38)->kind != 2) {
        if ((u8)unitExpUntilLevelCapClamped(&b->a)) {
            w = &b->a;
            l = &b->b;
        } else {
            if (!(u8)unitExpUntilLevelCapClamped(&b->b)) {
                return;
            }
            w = &b->b;
            l = &b->a;
        }
        e = CalcExp(w, l);
        if (ApplyExp(b, w, e)) {
            eventPushValue(b->log, 0x2B, 0);
        }
    } else {
        e = CalcExp(&b->a, &b->b);
        lbl_803CB860[b->a.u.team[8]] += e;
        e = CalcExp(&b->b, &b->a);
        lbl_803CB860[b->b.u.team[8]] += e;
    }
}

void battleStaffExpAward(Battle* b);

void battleExpPushEventForDuel(Battle* b, u8 x) {
    if ((u8)unitExpUntilLevelCapClamped(&b->a)) {
        eventPushValue(b->log, 0x2B, 0);
        u8 e = unitAdjustExpGain(&b->a, x);
        e = CapExp(&b->a, e);
        ApplyExp(b, &b->a, e);
    }
}

u8 battleExpForFight(BU* w, BU* l) {
    int e = (s16)difficultyFightExpBase();
    if (skillTableHasName(l->u.skills, lbl_804CA4E8)) {
        e += (s16)difficultyFightExpAnimalizeBonus();
    }
    int a = (u8)unitEffectiveLevel(w);
    int c = (u8)unitEffectiveLevel(l);
    if (skillTableHasName(w->u.skills, lbl_804CA4EC)) {
        a *= 2;
    }
    if (skillTableHasName(l->u.skills, lbl_804CA4EC)) {
        c *= 2;
    }
    e += (c - a + 1) >> 1;
    int v = (f32)e * ((f32)(s16)difficultyFightExpPercent() / 100.0f);
    if (v > 0xFF) {
        v = 0xFF;
    }
    if (v < 1) {
        v = 1;
    }
    return v;
}

u8 battleExpKillBonus(BU* w, BU* l) {
    if (l->u.hp != 0) {
        return 0;
    }
    int e = (s16)difficultyKillExpBase();
    int a = (u8)unitLevelForExpCalc(w);
    int c = (u8)unitLevelForExpCalc(l);
    if (skillTableHasName(w->u.skills, lbl_804CA4EC)) {
        a *= 2;
    }
    if (skillTableHasName(l->u.skills, lbl_804CA4EC)) {
        c *= 2;
    }
    e = (c - a) + (e + (u8)unitExpKillBonus(l));
    int v = (f32)e * ((f32)(s16)difficultyKillExpPercent() / 100.0f);
    if (v > 0xFF) {
        v = 0xFF;
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

void battleFighterWriteBackExp(BU* u) {
    Unit* r = u->real;
    u8 t = r->team[8];
    if (t == 0 || t == 5) {
        r->gauge = u->u.gauge;
        unitSetExperience(u->real, (u8)unitGetExperience(u));
    }
    unitAddStatBonuses(u->real, u->b493);
}

void unitExperienceAwardWithGrowth(Battle* b, BU* u, u8 x, void* o, int f) {
    if (f != 0) {
        x = unitAdjustExpGain(u, x);
    }
    x = CapExp(u, x);
    if (x != 0) {
        battleInitFromTableWithUnit(b, u, -1);
        x = CapExp(u, x);
        if (ApplyExp(b, (BU*)b, x)) {
            procGrowSeqSpawn(o);
        }
    }
}

struct BattleLog {
    u8 x[0x20];    /* 0 */
    s16 a[0x20];   /* 20 */
    s16 b[0x20];   /* 60 */
    u8 a0;
    u8 a1;
    u8 a2;
    u8 a3;
    u8 a4;
    s8 a5;
    u8 a6;
    u8 padA7[0xC8 - 0xA7];
    u32 c8;
    u32 cc;
};
extern BattleLog lbl_803C8DA0;
extern Battle lbl_803C8E80;
extern void battleInitDuelFromTemplates(Battle*, void*, void*);
extern void unitApplyClassChange(BU*);
extern void weaponSlotSetByRange(BU*, int, int);
extern int unitLaguzMaxHp(BU*);
extern int unitLaguzStrength(BU*);
extern int unitLaguzMagic(BU*);
extern int unitLaguzSkill(BU*);
extern int unitLaguzSpeed(BU*);
extern int unitLaguzLuck(BU*);
extern int unitLaguzDefense(BU*);
extern int unitLaguzResistance(BU*);
extern int unitEffectiveMovement(BU*);
extern int unitWeightBase(BU*);
extern void battleSceneRecordFill(Battle*);
extern void unitStatGainsPushEvents(BU*, u8*);
extern int randPercentCheck(int);
extern int basesProcActiveCheck(void);
extern int sallyProcIsRunning(void);
extern void levelUpGainsRoll(BU*, u8*);
extern void levelUpGainsApply(BU*, u8*);

#pragma push
#pragma use_lmw_stmw on
void battleClassChangeRecordSetup(Battle* b, void* x);
#pragma pop

void unitExperienceAddWithLevelUp(BU* u, int gain, u8* log);

int statGrowthRollCount(s16 v, int a) {
    int c = 0;
    if (v <= 0) {
        return 0;
    }
    if (v >= 100) {
        v -= 100;
        c = 1;
    }
    if (v >= 100) {
        v -= 100;
        c++;
    }
    if (a != 0) {
        if (randPercentCheck(v) || randPercentCheck(v)) {
            c++;
        }
    } else if (randPercentCheck(v)) {
        c = (s8)(c + 1);
    }
    return c;
}

void unitStatGainsPushEvents(BU* u, u8* log) {
    int d;
    if (basesProcActiveCheck() == 0 && sallyProcIsRunning() == 0) {
        levelUpGainsRoll(u, u->b493);
    } else {
        levelUpGainsApply(u, u->b493);
    }
    d = (s8)u->b493[0];
    if (d != 0) {
        eventPushValue(log, 0x32, d);
    }
    d = (s8)u->b493[1];
    if (d != 0) {
        eventPushValue(log, 0x33, d);
    }
    d = (s8)u->b493[2];
    if (d != 0) {
        eventPushValue(log, 0x34, d);
    }
    d = (s8)u->b493[3];
    if (d != 0) {
        eventPushValue(log, 0x35, d);
    }
    d = (s8)u->b493[4];
    if (d != 0) {
        eventPushValue(log, 0x36, d);
    }
    d = (s8)u->b493[5];
    if (d != 0) {
        eventPushValue(log, 0x37, d);
    }
    d = (s8)u->b493[6];
    if (d != 0) {
        eventPushValue(log, 0x38, d);
    }
    d = (s8)u->b493[7];
    if (d != 0) {
        eventPushValue(log, 0x39, d);
    }
}

struct Grow { u8 v[8]; };
extern s16 unitStatRoomToCap(BU*, int);
extern s16 unitStatBonusByIndex(BU*, int);
extern int statGrowthRollCount(s16, int);
extern void* lbl_804CA6C8;

static inline u8 GetS(const u8* s, int i) {
    switch (i) {
    case 0:
        return s[0];
    case 1:
        return s[1];
    case 2:
        return s[2];
    case 3:
        return s[3];
    case 4:
        return s[4];
    case 5:
        return s[5];
    case 6:
        return s[6];
    case 7:
        return s[7];
    default:
        return 0xFF;
    }
}

static inline u8 PickS(int i, u8 a0, u8 a1, u8 a2, u8 a3, u8 a4, u8 a5, u8 a6, u8 a7) {
    switch (i) {
    case 0:
        return a0;
    case 1:
        return a1;
    case 2:
        return a2;
    case 3:
        return a3;
    case 4:
        return a4;
    case 5:
        return a5;
    case 6:
        return a6;
    case 7:
        return a7;
    default:
        return 0xFF;
    }
}
#define PICK PickS(i, a0, a1, a2, a3, a4, a5, a6, a7)

static inline Grow MakeG(u8 a, u8 b, u8 c, u8 d, u8 e, u8 f, u8 g, u8 h) {
    Grow r;
    r.v[0] = a;
    r.v[1] = b;
    r.v[2] = c;
    r.v[3] = d;
    r.v[4] = e;
    r.v[5] = f;
    r.v[6] = g;
    r.v[7] = h;
    return r;
}

static inline void SetD(u8* d, int i, u8 v) {
    switch (i) {
    case 0:
        d[0] = v;
        break;
    case 1:
        d[1] = v;
        break;
    case 2:
        d[2] = v;
        break;
    case 3:
        d[3] = v;
        break;
    case 4:
        d[4] = v;
        break;
    case 5:
        d[5] = v;
        break;
    case 6:
        d[6] = v;
        break;
    case 7:
        d[7] = v;
        break;
    }
}

static inline int GetD(const u8* d, int i) {
    switch (i) {
    case 0:
        return d[0];
    case 1:
        return d[1];
    case 2:
        return d[2];
    case 3:
        return d[3];
    case 4:
        return d[4];
    case 5:
        return d[5];
    case 6:
        return d[6];
    case 7:
        return d[7];
    default:
        return -1;
    }
}

static inline Grow GrowOf(BU* u) {
    Person* p = u->u.person;
    Grow r;
    u8 t0 = ((u8*)p)[0x2a];
    t0 += ((u8*)u)[0x121];
    u8 t1 = ((u8*)p)[0x2b];
    t1 += ((u8*)u)[0x122];
    u8 t2 = ((u8*)p)[0x2c];
    t2 += ((u8*)u)[0x123];
    u8 t3 = ((u8*)p)[0x2d];
    t3 += ((u8*)u)[0x124];
    u8 t4 = ((u8*)p)[0x2e];
    t4 += ((u8*)u)[0x125];
    u8 t5 = ((u8*)p)[0x2f];
    t5 += ((u8*)u)[0x126];
    u8 t6 = ((u8*)p)[0x30];
    t6 += ((u8*)u)[0x127];
    u8 t7 = ((u8*)p)[0x31];
    t7 += ((u8*)u)[0x128];
    r.v[0] = t0;
    r.v[1] = t1;
    r.v[2] = t2;
    r.v[3] = t3;
    r.v[4] = t4;
    r.v[5] = t5;
    r.v[6] = t6;
    r.v[7] = t7;
    return r;
}

#pragma push
#pragma use_lmw_stmw on
void levelUpGainsRoll(BU* u, u8* d);
#pragma pop

extern void battleTransformGaugeAdvance(BU*);
extern void unitSetTransformGauge(Unit*, s8);
extern s8 unitGetTransformGauge(BU*);

void battleTransformGaugeAdvanceBoth(Battle* b) {
    if (b->a.real != 0 && b->a.u.hp > 0) {
        battleTransformGaugeAdvance(&b->a);
    }
    if (b->b.real != 0 && b->b.u.hp > 0) {
        battleTransformGaugeAdvance(&b->b);
    }
}

void battleTransformGaugeWriteBack(BU* u) {
    Unit* r = u->real;
    if (r != 0 && u->b484 != 0) {
        unitSetTransformGauge(r, unitGetTransformGauge(u));
    }
}

extern char lbl_803622BC[];
extern void filePreloadByName(const char*, int);
extern void pathBuildLanguage(const char*, const char*, char*);
extern void tplLoadAndBind(void*, const char*);
extern void tplRelease(void*);
extern void* lbl_804CB580;
extern void* lbl_804CB584;
extern void* lbl_804CB588;
extern void* lbl_804CB58C;
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void gfxDepthAdd(f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif

void windowRouteFilesPreload(void) {
    char buf[0x60];
    filePreloadByName(lbl_803622BC, 0xC00);
    filePreloadByName(lbl_803622BC + 0x11, 0xC00);
    pathBuildLanguage(lbl_803622BC + 0x20, lbl_803622BC + 0x33, buf);
    filePreloadByName(buf, 0xC00);
    pathBuildLanguage(lbl_803622BC + 0x38, lbl_803622BC + 0x33, buf);
    filePreloadByName(buf, 0xC00);
}

void languageTplLoad(void) {
    char buf[0x60];
    tplLoadAndBind(&lbl_804CB580, lbl_803622BC);
    tplLoadAndBind(&lbl_804CB584, lbl_803622BC + 0x11);
    pathBuildLanguage(lbl_803622BC + 0x20, lbl_803622BC + 0x33, buf);
    tplLoadAndBind(&lbl_804CB588, buf);
    pathBuildLanguage(lbl_803622BC + 0x38, lbl_803622BC + 0x33, buf);
    tplLoadAndBind(&lbl_804CB58C, buf);
}

void languageTplRelease(void) {
    if (lbl_804CB580 != 0) {
        tplRelease(&lbl_804CB580);
    }
    if (lbl_804CB584 != 0) {
        tplRelease(&lbl_804CB584);
    }
    if (lbl_804CB588 != 0) {
        tplRelease(&lbl_804CB588);
    }
    if (lbl_804CB58C != 0) {
        tplRelease(&lbl_804CB58C);
    }
}

void gfxDepthAddScoped(f32 v) {
    gfxStateBegin();
    gfxDepthAdd(v);
    gfxStateEnd();
}

void gfxStateClearTextureScoped(void) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
}

#pragma push
#pragma use_lmw_stmw on
void battleClassChangeRecordSetup(Battle* b, void* x) {
/*P*/
    s8 d2;
    u8* log;
    s8 d5;
    s8 d4;
    s8 d3;
    s8 d8;
    s8 d7;
    s8 d6;
    s8 d9;
    s8 d10;
    BattleLog* g;
    s8 d1;
    int i;
/*E*/
    battleInitDuelFromTemplates(b, x, x);
    if (lbl_803C8DA0.a1) {
        b->flags |= 0x4000;
        lbl_803C8DA0.a1 = 0;
    }
    unitApplyClassChange(&b->b);
    b->flags |= 0x2000;
    weaponSlotSetByRange(&b->a, 0, -1);
    weaponSlotSetByRange(&b->b, 0, -1);
    d1 = unitLaguzMaxHp(&b->b) - unitLaguzMaxHp(&b->a);
    d2 = unitLaguzStrength(&b->b) - unitLaguzStrength(&b->a);
    d3 = unitLaguzMagic(&b->b) - unitLaguzMagic(&b->a);
    d4 = unitLaguzSkill(&b->b) - unitLaguzSkill(&b->a);
    d5 = unitLaguzSpeed(&b->b) - unitLaguzSpeed(&b->a);
    d6 = unitLaguzLuck(&b->b) - unitLaguzLuck(&b->a);
    d7 = unitLaguzDefense(&b->b) - unitLaguzDefense(&b->a);
    d8 = unitLaguzResistance(&b->b) - unitLaguzResistance(&b->a);
    d9 = unitEffectiveMovement(&b->b) - unitEffectiveMovement(&b->a);
    d10 = unitWeightBase(&b->b) - unitWeightBase(&b->a);
    log = b->log;
    eventPushValue(log, 0x32, d1);
    eventPushValue(log, 0x33, d2);
    eventPushValue(log, 0x34, d3);
    eventPushValue(log, 0x35, d4);
    eventPushValue(log, 0x36, d5);
    eventPushValue(log, 0x37, d6);
    eventPushValue(log, 0x38, d7);
    eventPushValue(log, 0x39, d8);
    eventPushValue(log, 0x3A, d9);
    eventPushValue(log, 0x3B, d10);
    battleSceneRecordFill(b);
    g = &lbl_803C8DA0;
    g->a1 = 0;
    g->a2 = 0;
    g->a3 = 0;
    g->a4 = 0;
    g->a0 = 0;
    for (i = 0; i < 0x20; i++) {
        lbl_803C8DA0.x[i] = 0;
        lbl_803C8DA0.a[i] = 0;
        lbl_803C8DA0.b[i] = 12345;
    }
    lbl_803C8DA0.a5 = -1;
    lbl_803C8DA0.a6 = 0;
    lbl_803C8DA0.c8 = 0;
    lbl_803C8DA0.cc = 0;
}

#pragma pop
}
