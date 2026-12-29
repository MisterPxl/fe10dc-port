#include "game/names.h"
#include "game/rules.h"
/* EQUIVALENT (sched, round 19b): unitAutoLevelRandomStats. Moved instructions (checked with dd.py): an independent lbz 0xfb load and a subf swap places. From wip/r7_fn_8011F70C.cpp. */
/* NOT MATCHING, not compiled. unitAutoLevelRandomStats (10 words: gauge/base load registers), unitAutoLevelFromTable (about 125 words: needs fewer saved registers), unitApplyClassChange (not refined). */
/* Level-up by table or by growths, class change, 8011F70C, 8011F9C4, 8011FFD0. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern u8 lbl_803CAB38[];
extern char lbl_80369010[];
extern void* lbl_804CA5BC;
extern void* lbl_804CA6F8;
extern void* gameDataCurrentChapterRecord(void*);
extern int settingsAutoLevelGet(void*);
extern int scriptGetRnd(int);
extern u8* residentDataFindByName(void*);
extern u16 bufReadBE16(void*);
extern int fn_80291188(const char*, const char*);
extern u8 unitEffectiveLevel(Unit*);
extern int skillTableHasName(void*, void*);
extern void skillTableRemoveKey(void*, void*);
extern void skillTableMerge(void*, void*);
extern void skillTableCompact(void*);
extern void skillTableRemoveByName(void*, void*);
extern void unitSetExperience(Unit*, int);
extern s16 unitEffectiveMaxHp(Unit*);
extern void unitSetHp(Unit*, int);

#define B(p, o) (*((u8*)(p) + (o)))
static inline int Cl(int a, int b) { return a > b ? b : a; }
static inline int Share(int a) {
    int r = 10 - scriptGetRnd(20);
    return a * (100 - r) / 10000;
}
#define SHARE(a) Share(a)

#pragma push
#pragma use_lmw_stmw on
BOOL unitAutoLevelRandomStats(Unit* u) {
    int n = settingsAutoLevelGet(gameDataCurrentChapterRecord(lbl_803CAB38));
    if (u->team[8] != 1) {
        n = 0;
    }
#if TARGET_PC
    else n += fe10_rule_enemy_level();
#endif
    {
s8 base = *(s8*)((u8*)u->person + 0x1e); int d = u->gauge - base; n += d; { int cap = u->job->fb - base; if (n > cap) n = cap; }
        u->gauge = n + base;
    }
    {
        u8* g;
        s16 a7, a6, a5, a4, a3, a2, a1, a0;
        if (u->team[8] == 1) {
            g = (u8*)u->job + 0x10c;
        } else {
            g = (u8*)u->person + 0x2a;
        }
#if TARGET_PC   /* mod menu "Enemies" */
        u8 changed[8];
        if (u->team[8] == 1) {
            for (int i = 0; i < 8; i++) changed[i] = (u8)fe10_rule_enemy_growth(i, g[i]);
            g = changed;
        }
#endif
        a0 = n * g[0];
        a1 = n * g[1];
        a2 = n * g[2];
        a3 = n * g[3];
        a4 = n * g[4];
        a5 = n * g[5];
        a6 = n * g[6];
        a7 = n * g[7];
        u->stat[0] += SHARE(a0);
        u->stat[1] += SHARE(a1);
        u->stat[2] += SHARE(a2);
        u->stat[3] += SHARE(a3);
        u->stat[4] += SHARE(a4);
        u->stat[5] += SHARE(a5);
        u->stat[6] += SHARE(a6);
        u->stat[7] += SHARE(a7);
    }
    return 1;
}

#if TARGET_PC   /* FE10PersonGrowth file records: big-endian 32-bit pointers */
struct LvEnt {
    FE10_BP32(const char) name;
    u8 lo;
    u8 hi;
    u8 pad[2];
    FE10_BP32(u8[8]) tbl;
};
#else
struct LvEnt {
    const char* name;
    u8 lo;
    u8 hi;
    u8 (*tbl)[8];
};
#endif

static inline LvEnt* LvFind(const char* name) {
    u8* p = residentDataFindByName(lbl_80369010 + 0x1d);
    if (p) {
        u16 n;
        LvEnt* e;
        int i;
        n = bufReadBE16(&p);
        bufReadBE16(&p);
        e = (LvEnt*)p;
        for (i = 0; i < n; i++) {
            if (fn_80291188(name, e->name) == 0) {
                return e;
            }
            e++;
        }
    }
    return 0;
}

#define LV_MIN(a, b) ((a) > (b) ? (b) : (a))

BOOL unitAutoLevelFromTable(Unit* u);


struct S8S {
    s8 v[8];
};
void unitApplyClassChange(Unit* u);

#pragma pop

}