#include "game/names.h"
#include "game/rules.h"
#if TARGET_PC
extern "C" int unitIsBoss(struct Unit*);
#endif
/* r20: `regs` (check_regs.py; 5 words, volatile registers of one load). unitInitFromSpawnRecord: unit constructor.
   The `addi r3,r3,0x32; lhax` puzzle of rounds 14 to 19 is a pointer to data member: the person's weapon-rank row is
   read as `(p->*m)[i]` with `s16 (PF::*m)[12] = &PF::w` (inline Q10 below). Every plain spelling folds +0x32 into the
   `lha` displacement. With a `u32` index (Q14) the registers are the original's but the `lwz` of the person and the
   `clrlslwi` swap (`sched`, 1 word); with `int` the order is right and r3/r4/r0 rotate. `__ptmf_scall` is fn_8028C178
   (not in symbols.txt, not reference-checked). Earlier experiment inlines above the function are unused. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
struct Sl { FE10_P32(u8) item; u8 uses; u8 flags; void clear(); };
#else
struct Sl { u8* item; u8 uses; u8 flags; void clear(); };
#endif
typedef void (Sl::*SlMF)();
struct SlFn { SlMF f; SlFn() {} SlFn(SlMF x) : f(x) {} };
extern SlMF lbl_80385CE0;
static inline SlFn SlEach(Sl* a, Sl* e, SlFn f) {
    while (a != e) {
        (a->*f.f)();
        a++;
    }
    return f;
}
#if TARGET_PC
struct UDef {
    u8 pad0[2];
    u16 fl;       FE10_P32(void) pid;    FE10_P32(void) jid;    /* 8 */
    u8 padC;
    u8 gauge;     /* d */
    s8 x;         /* e */
    s8 y;         /* f */
    u8 pad10[0x58 - 0x10];
    u8 st[8];     /* 58 */
    s8 s60;       /* 60 */
    u8 pad61[3];
    u8 s64;       /* 64 */
    u8 s65;       /* 65 */
};
#else
struct UDef {
    u8 pad0[2];
    u16 fl;       /* 2 */
    void* pid;    /* 4 */
    void* jid;    /* 8 */
    u8 padC;
    u8 gauge;     /* d */
    s8 x;         /* e */
    s8 y;         /* f */
    u8 pad10[0x58 - 0x10];
    u8 st[8];     /* 58 */
    s8 s60;       /* 60 */
    u8 pad61[3];
    u8 s64;       /* 64 */
    u8 s65;       /* 65 */
};
#endif
struct St8 { u8 v[8]; St8() { v[7] = 0; v[6] = 0; v[5] = 0; v[4] = 0; v[3] = 0; v[2] = 0; v[1] = 0; v[0] = 0; } };
struct Gr { u8 pad0[2]; s8 lv; u8 mask; u8 st[8]; u8 kind[8]; };
extern void* saveGameBlockAddress(void);
extern void* fn_80079150(int);
extern void* fe8DataReaderInit(void*, void*);
extern void fn_80079210(void*);
extern void* personRecordByName(void*);
extern void* jobRecordByName(void*);
extern void unitStatusTimersClearAll(void*);
extern int scriptGetRnd(int);
extern int randomPercentRoll(void);
extern f32 unitBiorhythmPhaseRoll(Unit*, int);
extern void unitSetTilePosition(Unit*, int, int);
extern void skillTableMerge(void*, void*);
extern void* spawnRecordSkillName(UDef*, int);
extern u32 spawnRecordSkillFlags(UDef*, int);
extern void skillTableAddByName(void*, void*, int, u8);
extern int skillTableHasName(void*, void*);
extern void unitInitTransformGauge(Unit*);
extern void unitSetTransformGauge(Unit*, int);
extern void unitAutoLevelRandomStats(Unit*);
extern void unitAutoLevelFromTable(Unit*);
extern void unitAddStatBonuses(Unit*, void*);
extern Gr* fe8DataFindUnitByPid(void*, char*);
extern char lbl_80369010[];
extern u8 unitBaseMaxHp(Unit*);
extern u8 unitBaseStrength(Unit*);
extern u8 unitBaseMagic(Unit*);
extern u8 unitBaseSkill(Unit*);
extern u8 unitBaseSpeed(Unit*);
extern u8 unitBaseLuck(Unit*);
extern u8 unitBaseDefense(Unit*);
extern u8 unitBaseResistance(Unit*);
extern void unitGrantBaseWeaponRanks(Unit*);
extern s16 unitWeaponRankFor(Unit*, u8);
extern s16 unitWeaponRankAdjust(Unit*, u8, int);
extern void unitGrantClassWeapon(Unit*);
extern void itemSlotClearReturnSelf(Inv*);
extern void itemSlotDtor(Inv*, int);
extern void* spawnRecordItemName(UDef*, int);
extern u32 spawnRecordItemFlags(UDef*, int);
extern u8 lbl_803CAB38[];
extern void itemSlotInitByName(Inv*, void*);
extern void unitClearDropMarks(Unit*);
extern int unitHasDropMarkedItem(Unit*);
extern void unitAddItemAndEquip(Unit*, Inv*);
extern void unitRaiseWeaponRanksFromItems(Unit*);
extern void unitClearSupportBytes(Unit*);
extern void unitEquipWeapon(Unit*, int);
extern s16 unitEffectiveMaxHp(Unit*);
extern void unitSetHp(Unit*, int);
extern int unitHoldsTransformItem(Unit*);
extern void unitSwapToAlternateClass(Unit*);
extern void unitAnimFieldsInit(Unit*);
extern void unitSetAiFromSpawnRecord(Unit*, UDef*);
extern u8 randomRangeBelow(int, int);
extern void* saveSystemBlockAddress(void);
extern void saveSystemMarkPersonSeen(void*, void*);
extern void unitModelSetHeadingFromDir(Unit*, u8);
extern void unitApplySpawnFlags(Unit*, UDef*);
extern void skillTableCompact(void*);
extern u8 unitGetExperience(Unit*);
extern void unitSetExperience(Unit*, int);
extern void* lbl_804CA4E8;
extern f32 lbl_804CDCD8;
extern void* lbl_804CA4EC;
extern void* lbl_804CA4F8;
extern void* lbl_804CA594;
#define HASK(u, k) skillTableHasName((u)->skills, k)
static inline BOOL CanPromote(Unit* u) {
    if (HASK(u, lbl_804CA4E8)) return 0;
    if (HASK(u, lbl_804CA594)) return 0;
    return u->job->p14 != 0;
}

#if TARGET_PC   /* u->job is a 32-bit slot */
#define RKF(n) *(volatile s16*)&u->s2D4[n] = *(s16*)((u8*)(Job*)u->job + 0xb8 + (n) * 2);
#else
#define RKF(n) *(volatile s16*)&u->s2D4[n] = *(s16*)((u8*)*(Job* volatile*)&u->job + 0xb8 + (n) * 2);
#endif
#define KIND(r, off) { s16* w = (s16*)(u->s2D4); u32 q = kq; int ix = (u8)q * 2; *(s16*)((u8*)w + ix) = unitWeaponRankAdjust(u, (u8)q, (s16)(*(s16*)((u8*)w + ix) + off)); }
static inline void RkS(Unit* u, int n) { u->s2D4[n] = ((s16*)((u8*)u->job + 0xb8))[n]; }
static inline void RkT(Unit* u, Job* j, int n) { u->s2D4[n] = ((s16*)((u8*)j + 0xb8))[n]; }
static inline s16 Rk2(Unit* u, int i) { return ((s16*)((u8*)u->person + 0x32))[i]; }
static inline s16 Rk3(s16* q, int i) { return q[i]; }
static inline s16 Rk4(s16* const& q, int i) { return q[i]; }
struct PR { u8 pad[0x32]; s16 w32[12]; };
static inline s16 PRG(PR* p, u8 i) { return p->w32[i]; }
static inline s16 PRH(s16* q, u8 i) { return q[i]; }
static inline s16 PRI(s16* const& q, u8 i) { return q[i]; }
static inline s16 PRI2(Person* p, u8 i) { s16* q = (s16*)((u8*)p + 0x32); return *(q + i); }
static inline s16* A0(Person* p) { return (s16*)((u8*)p + 0x32); }
static inline s16 A1(Person* p, int i) { s16* q = A0(p); return q[i]; }
static inline s16 A2(s16* q, int o) { return *(s16*)((u8*)q + o); }
static inline s16 A3(u8* const& q, int o) { return *(s16*)(q + o); }
struct RK { s16 a[12]; s16 get(u8 i) const { return a[i]; } s16 get2(int i) const { return a[(u8)i]; } s16 get3(int o) const { return *(s16*)((u8*)a + o); } };
struct PR2 { u8 pad[0x32]; RK rk; };
static inline s16 Gk(const RK& r, u8 i) { return r.a[i]; }
static inline s16 Gl(const s16* a, u8 i) { return a[i]; }
struct KS { s16 v; };
struct PR3 { u8 pad[0x32]; KS k[12]; };
static inline s16 AA2(const KS* k, int i) { return k[i].v; }
static inline s16 AA3(const KS (&k)[12], u8 i) { return k[i].v; }
static inline s16 AA4(const KS (*k)[12], u8 i) { return (*k)[i].v; }
struct GP { void* p; GP() : p(0) {} ~GP() { fn_80079210(p); }
  void reset(void* q) { if (p != q) { fn_80079210(p); p = q; } }
};
struct PF { u8 pad[0x32]; s16 w[12]; };
typedef s16 Row12[12];
static inline s16 Q6(PF* p, u8 i) { s16 PF::* m = (s16 PF::*)&PF::w; return (&(p->*m))[i]; }
static inline s16 Q8(u8 i, PF* p) { s16 PF::* m = (s16 PF::*)&PF::w; return (&(p->*m))[i]; }
static inline s16 Q9(PF* p, u8 i) { Row12 PF::* m = &PF::w; return (p->*m)[i]; }
static inline s16 Q10(PF* p, int i) { Row12 PF::* m = &PF::w; return (p->*m)[i]; }
void unitInitFromSpawnRecord(Unit* u, UDef* d) {
    /*P*/
    int i1;
    int* tp;
    u32 b2;
    u32 f3;
    s16* rk;
    int n;
    void* p;
    void* it1;
    int i3;
    Gr* g;
    int i2;
    void* it3;
    Sl* se;
    Sl* sp;
/*E*/
    Inv inv;
    u8* o = (u8*)saveGameBlockAddress();
    GP gg;
    {
        if (*(u32*)(o + 0x40) & 1) {
#if TARGET_PC
            p = fn_80079150(16);   /* PairTbl {h, items}: two host pointers (rN fe8DataReaderInit) */
#else
            p = fn_80079150(8);
#endif
#if TARGET_PC   /* rN fe8DataReaderInit is void: the table is p itself */
            if (p) fe8DataReaderInit(p, o + 0x70);
#else
            if (p) p = fe8DataReaderInit(p, o + 0x70);
#endif
            gg.reset(p);
        }
    }
    u->person = (Person*)personRecordByName(d->pid);
    u->ff = 0;
    u->exp115 = 0;
    u->u116 = 0;
    u->flags = 0;
    unitStatusTimersClearAll(u->skills110);
    u->actor = 0;
    {
        SlFn sg(lbl_80385CE0);
        sp = (Sl*)u->skills;
        se = sp + 18;
        SlEach(sp, se, sg);
    }
    *(u16*)((u8*)u + 0x382) = 0;
    *(u16*)((u8*)u + 0x384) = 0;
    *(u16*)((u8*)u + 0x386) = 0;
    *(u16*)((u8*)u + 0x388) = 0;
    *(u16*)((u8*)u + 0x38a) = 0;
    *(u16*)((u8*)u + 0x38c) = 0;
    *((u8*)u + 0x38e) = 0;
    *((u8*)u + 0x38f) = 0;
    {
        int a = (s8)((u8*)u->person)[0xe4];
        if (a < 0) a = scriptGetRnd(8);
        *((u8*)u + 0x378) = a;
    }
    {
        s8 a = ((u8*)u->person)[0xe3];
        f32 v;
        if (a < 0) v = (f32)randomPercentRoll() / 6.0f; else v = a;
        *((u8*)u + 0x379) = (int)v;
    }
    *(u16*)((u8*)u + 0x37a) = (u8)(int)unitBiorhythmPhaseRoll(u, (s8)((u8*)u->person)[0xe5]);
    *(u16*)((u8*)u + 0x37c) = 0;
    if (d->jid == 0) {
#if TARGET_PC
        u->job = (Job*)jobRecordByName(((void*)fe10_p32(*(u32*)((u8*)u->person + 0x14))));
#else
        u->job = (Job*)jobRecordByName(*(void**)((u8*)u->person + 0x14));
#endif
    } else {
        u->job = (Job*)jobRecordByName(d->jid);
    }
    unitSetTilePosition(u, d->x, (s8)*(u8*)&d->y);
    skillTableMerge(u->skills, (u8*)u->person + 0x4c);
    skillTableMerge(u->skills, (u8*)u->job + 0x24);
    for (i1 = 0; i1 < 5; i1++) {
        u32 f;
        it1 = spawnRecordSkillName(d, i1);
        f = spawnRecordSkillFlags(d, i1);
        if (it1) {
            u8 c = 0;
            if (f & 1) c |= 1;
            if (f & 2) c |= 2;
            skillTableAddByName(u->skills, it1, 2, c);
        }
    }
#if TARGET_PC
    if (u->job != jobRecordByName(((void*)fe10_p32(*(u32*)((u8*)u->person + 0x14)))) || d->gauge > ((s8*)u->person)[0x1e])
#else
    if (u->job != jobRecordByName(*(void**)((u8*)u->person + 0x14)) || d->gauge > ((s8*)u->person)[0x1e])
#endif
    {
        int gv = d->gauge;
        if (gv > 20 && !HASK(u, lbl_804CA4E8)) gv = 20;
        u->gauge = gv;
    } else {
        u->gauge = ((s8*)u->person)[0x1e];
    }
    unitInitTransformGauge(u);
    unitSetTransformGauge(u, (s8)*(u8*)&d->s60);
    if (d->fl & 1) unitAutoLevelRandomStats(u);
    if (d->fl & 0x400) unitAutoLevelFromTable(u);
    {
        St8 s;
        s.v[0] = d->st[0];
        s.v[1] = d->st[1];
        s.v[2] = d->st[2];
        s.v[3] = d->st[3];
        s.v[4] = d->st[4];
        s.v[5] = d->st[5];
        s.v[6] = d->st[6];
        s.v[7] = d->st[7];
        unitAddStatBonuses(u, &s);
#if TARGET_PC
        if (u->team && u->team[8] == 1 && unitIsBoss(u) && fe10_rule_boss_stats((signed char*)s.v)) unitAddStatBonuses(u, &s);
#endif
    }
    if (gg.p && fe8DataFindUnitByPid(gg.p, u->person->name)) {
        St8 s;
        g = fe8DataFindUnitByPid(gg.p, u->person->name);
        if (u->person != personRecordByName(lbl_80369010)) {
            if (g->lv >= 40) {
                if (g->mask & 1) s.v[0] = 5;
                if (g->mask & 2) s.v[1] = 2;
                if (g->mask & 4) s.v[2] = 2;
                if (g->mask & 8) s.v[3] = 2;
                if (g->mask & 0x10) s.v[4] = 2;
                if (g->mask & 0x20) s.v[5] = 2;
                if (g->mask & 0x40) s.v[6] = 2;
                if (g->mask & 0x80) s.v[7] = 2;
            }
        } else if (g->lv >= 20) {
            s.v[0] = g->st[0] - unitBaseMaxHp(u);
            s.v[1] = g->st[1] - unitBaseStrength(u);
            s.v[2] = g->st[2] - unitBaseMagic(u);
            s.v[3] = g->st[3] - unitBaseSkill(u);
            s.v[4] = g->st[4] - unitBaseSpeed(u);
            s.v[5] = g->st[5] - unitBaseLuck(u);
            s.v[6] = g->st[6] - unitBaseDefense(u);
            s.v[7] = g->st[7] - unitBaseResistance(u);
        }
        unitAddStatBonuses(u, &s);
    }
    RKF(0) RKF(1) RKF(2) RKF(3) RKF(4) RKF(5) RKF(6) RKF(7) RKF(8) RKF(9) RKF(10) RKF(11)
    unitGrantBaseWeaponRanks(u);
    for (i2 = 0; (u32)i2 < 12; i2++) {
        if (unitWeaponRankFor(u, i2)) {
            s16 v = Q10((PF*)u->person, (u8)i2);
            if (v) u->s2D4[(u8)i2] = v;
        }
    }
    if ((d->fl & 0x401) && HASK(u, lbl_804CA4E8)) {
        if (u->gauge >= 30) {
            u->s2D4[5] = 0x14b;
        } else {
            BOOL m = 0;
            if (u->gauge >= 15 && u->gauge < 30) m = 1;
            if (m && u->s2D4[5] < 0xfb) u->s2D4[5] = 0xfb;
        }
    }
    if (gg.p && fe8DataFindUnitByPid(gg.p, u->person->name)) {
        g = fe8DataFindUnitByPid(gg.p, u->person->name);
        int tb[8] = {0, 1, 2, 3, 6, 7, 8, 0xb};
        rk = u->s2D4;
        tp = tb;
        for (n = 0; n < 8; n++, tp++) {
            int kq = *tp;
            switch (g->kind[n]) {
            case 'C':
                rk[(u8)kq] = unitWeaponRankAdjust(u, kq, (s16)(rk[(u8)kq] + 0x28));
                break;
            case 'B':
                rk[(u8)kq] = unitWeaponRankAdjust(u, kq, (s16)(rk[(u8)kq] + 0x50));
                break;
            case 'A':
                rk[(u8)kq] = unitWeaponRankAdjust(u, kq, (s16)(rk[(u8)kq] + 0x78));
                break;
            case 'S':
                rk[(u8)kq] = unitWeaponRankAdjust(u, kq, (s16)(rk[(u8)kq] + 0xa0));
                break;
            }
        }
    }
    unitGrantClassWeapon(u);
    itemSlotClearReturnSelf(&inv);
    for (i3 = 0; i3 < 7; i3++) {
        it3 = spawnRecordItemName(d, i3);
        f3 = spawnRecordItemFlags(d, i3);
        if (it3 && (!(b2 = f3 & 2) || lbl_803CAB38[0x9f] != 1)) {
            itemSlotInitByName(&inv, it3);
            if (f3 & 1) {
                if (b2) {
                    unitClearDropMarks(u);
                    inv.bit40 = 1;
                } else if (!unitHasDropMarkedItem(u)) {
                    inv.bit40 = 1;
                }
            }
            if (f3 & 4) inv.bit4 = 1;
            if (HASK(u, lbl_804CA4F8) && (*(u32*)(inv.item + 0x3c) & 1)) inv.bit4 = 1;
            unitAddItemAndEquip(u, &inv);
        }
    }
    unitRaiseWeaponRanksFromItems(u);
    unitClearSupportBytes(u);
    unitEquipWeapon(u, -1);
    unitSetHp(u, unitEffectiveMaxHp(u));
    if (unitHoldsTransformItem(u) && !HASK(u, lbl_804CA4EC)) unitSwapToAlternateClass(u);
    unitAnimFieldsInit(u);
    unitSetAiFromSpawnRecord(u, d);
    {
        u8 a = d->s64;
        if ((s8)a != -1) {
            u->u118 = a;
        } else {
            a = ((u8*)u->person)[0xe1];
            if ((s8)a != -1) u->u118 = a;
            else u->u118 = randomRangeBelow(1, 5);
        }
    }
    saveSystemMarkPersonSeen(saveSystemBlockAddress(), u->person);
    u->flags10C |= 0x80000;
    unitModelSetHeadingFromDir(u, d->s65);
    unitApplySpawnFlags(u, d);
    skillTableCompact(u->skills);
    {
        int m = (((u8*)u->job)[0xfb] - 1) * 100;
        s8 c;
        if (CanPromote(u)) m += 100;
        c = u->gauge;
        {int e = unitGetExperience(u); if (m - (e + (c - 1) * 100) <= 0) {
            unitSetExperience(u, 0xff);
        }}
    }
    itemSlotDtor(&inv, -1);
}
}
