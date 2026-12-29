#include "game/names.h"
#include "game/rules.h"
/* symcheck: r21 review, flag was an artefact. levelUpGainsApply: (a) block 1: same eight sums, leftovers in r14/r17/r18
   are dead (reassigned at ins 206-212 before any use); 5 blocks: jump tables unnamed in the original asm, all 9
   tables found byte-equal in the DOL. See docs/SCHED_REVIEW.md. */
/* Round 20, functionally equal (check_regs.py: sched): levelUpGainsApply. Self-contained. fn_8006C2D0.cpp with exported bodies removed plus the draft from wip/near2.cpp. Changed: a0 is read as *(u8*)&t instead of t.v[0], which makes the compiler hold it in a saved register (r28) like the original instead of reloading it from the stack at each switch. Moved (harmless): the same GrowOf block as levelUpGainsRoll, byte loads and adds of base and growth stats interleaved differently. The six PickS jump tables are compiler generated and not reference-checked. */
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
void menuDescInitPlateTable(u8** p);

int menuNodeBSlot58CallSlot50Sub4(VThing* t);

int menuNodeBSlot5CReturn10(void);

int menuLeftPaneSlot50Return72(void);


extern char lbl_804CA3A0[8];
char* menuPaneSlot98ReturnStaticRef(void);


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
void* menuNodeCaptionFromField0C(G* g);

int menuPaneGetShort10(G2* g);

int listPaneReturn150(void);

int listPaneReturnA0(void);

void* menuNodeCaptionFromField04(G* g);

void* menuNodeCaptionFromField04Alt(G* g);

int menuPaneGetShort0E(G2* g);

int menuPaneGetShort0C(G2* g);

int listPaneReturn98(void);

int listPaneReturnA8(void);

int menuPaneMinOfShort10And12(G2* g);

int menuPaneCenterYAlt(VThing* t);

int menuPaneCenterXAlt(VThing* t);

int listPaneReturn67(void);

int listPaneSlot2E0Return8(void);

int listPaneSlot2DCReturn8(void);

int listPaneReturn62(void);

int listPaneReturn90(void);

int listPaneReturn1B0(void);

f32 listPaneReturnFloat(void);

int listPaneReturn64(void);

int listPaneReturn190(void);

int listPaneReturn1D(void);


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
void battleExpAwardForUnit(Battle* b);


void battleStaffExpAward(Battle* b);
void battleExpPushEventForDuel(Battle* b, u8 x);

u8 battleExpForFight(BU* w, BU* l);

u8 battleExpKillBonus(BU* w, BU* l);

void battleFighterWriteBackExp(BU* u);

void unitExperienceAwardWithGrowth(Battle* b, BU* u, u8 x, void* o, int f);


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
int statGrowthRollCount(s16 v, int a);

void unitStatGainsPushEvents(BU* u, u8* log);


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
void battleTransformGaugeAdvanceBoth(Battle* b);

void battleTransformGaugeWriteBack(BU* u);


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
void windowRouteFilesPreload(void);

void languageTplLoad(void);

void languageTplRelease(void);

void gfxDepthAddScoped(f32 v);

void gfxStateClearTextureScoped(void);

}

#pragma use_lmw_stmw on
/* ---- from rO_80065D64/wip/near2.cpp ---- */
extern "C" {


/* Control flow right, 264 position differences from the GrowOf block at the start (one word extra). Same
   unsolved schedule as levelUpGainsRoll: the original delays the sums of 0x123, 0x126, 0x127 and 0x128. */
void levelUpGainsApply(BU* u, u8* d) {
    levelUpGainsRoll(u, d);
#if TARGET_PC
    if (fe10_levelup_none()) return;
#endif
    Grow t = GrowOf(u);
    u8 a0 = *(u8*)&t;
    u8 a1 = t.v[1];
    u8 a2 = t.v[2];
    u8 a3 = t.v[3];
    u8 a4 = t.v[4];
    u8 a5 = t.v[5];
    u8 a6 = t.v[6];
    u8 a7 = t.v[7];
    int n = 0;
    int i;
    for (i = 0; i < 8; i++) {
        if ((s8)GetD(d, i)) {
            n++;
        }
    }
    if (n > 3) {
        for (; n > 3; n--) {
            int best = 0x7F;
            int idx = -1;
            for (int j = 0; j < 8; j++) {
                if ((s8)GetD(d, j)) {
                    int i = j;
                    if (PICK < best) {
                        best = PICK;
                        idx = j;
                    }
                }
            }
            SetD(d, idx, 0);
        }
    } else if (n < 3) {
        for (; n < 3; n++) {
            int best = -0x80;
            int idx = -1;
            for (int j = 0; j < 8; j++) {
                if (!(s8)GetD(d, j)) {
                    int i = j;
                    if (best < PICK && (s16)unitStatBonusByIndex(u, j) < (s16)unitStatRoomToCap(u, j)) {
                        best = PICK;
                        idx = j;
                    }
                }
            }
            if (idx < 0) {
                break;
            }
            SetD(d, idx, 1);
        }
    }
}
}
