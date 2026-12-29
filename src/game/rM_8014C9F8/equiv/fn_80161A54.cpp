#include "game/names.h"
/* Round 20, functionally equal (check_regs.py: sched): aiSpecialIzcaSmnDudLaguz. Self-contained. Parent file with its exported fn_ bodies removed plus the fragment from wip/near.cpp, use_lmw_stmw set from the original. Moved (harmless): prologue only, the parameter copies (mr), li 0 and addi r3,r1,0x10 are interleaved differently with the register saves. */
/* AI: boss script commands (CP_*), 80160728..80161CD0. */
#include "game/rM_8014C9F8/ai.h"
#pragma auto_inline off

#if TARGET_PC   /* AI script commands: big-endian data (file scripts and the DOL defaults) */
struct AiCmd {
    FE10_BES32 op;
    FE10_BES32 a;
    FE10_BES32 b;
    FE10_BES32 c;
    FE10_BES32 d;
    FE10_BE32 fl;
    FE10_BE32 x;
    FE10_BE32 y;
    FE10_BE32 z;
    FE10_BE32 w;
};
#else
struct AiCmd {
    int op;
    int a;
    int b;
    int c;
    int d;
    u32 fl;
    u32 x;
    u32 y;
    u32 z;
    u32 w;
};
#endif

struct Fn4 {
    void* vt;
    Unit* u;
    u32 x;
    u8 k;
};

struct AiActX {
    u8 pad[0x18];
    int arg[4];  /* 0x18 */
};

extern "C" {

#if TARGET_PC
extern FE10_PROTO u8* residentSymbolFind(p32arg);
extern FE10_PROTO void * residentDataFindByName(p32arg);
#else
extern u8* residentSymbolFind(u32);
extern u32 residentDataFindByName(u32);
#endif
extern int aiSearchAttackWithRange(void*, void*, char*, u8);
extern char lbl_8036AED8[];
extern u8 lbl_803872B8[];
extern u8 lbl_803872C8[];
int aiSpecialAstarteWhlAtk(Unit* u, AiCmd* c);

int aiSpecialAstarteWhlAtkLt(Unit* u, AiCmd* c);

int aiSpecialAstarteWhlAtkDk(Unit* u, AiCmd* c);

int aiSpecialDheginhanseaWhlAtk(Unit* u, AiCmd* c);

int aiSpecialCepheranWhlAtkLt(Unit* u, AiCmd* c);

int aiSpecialAstarteSnglAtk(Unit* u, AiCmd* c);

int aiSpecialAstarteSnglAtkLt(Unit* u, AiCmd* c);

int aiSpecialAstarteSnglAtkDk(Unit* u, AiCmd* c);

int aiSpecialCepheranSnglAtkLt(Unit* u, AiCmd* c);

int aiSpecialAstarteSlncWave(Unit* u, AiCmd* c);

int aiSpecialLekainSlncWave(Unit* u, AiCmd* c);

int aiSpecialAstartePrlyzWave(Unit* u, AiCmd* c);


#define FOR_SIDE0(n)                               \
    {                                              \
        u8 tbl[0xC];                               \
        int i;                                     \
        armyRelationTableBuild(tbl, 0);                       \
        for (i = 1; i <= 0xFE; i++) {              \
            Unit* v = UnitGet(i);                  \
            if (v->person && tbl[v->team[8]]) {    \
                n++;                               \
            }                                      \
        }                                          \
    }

int aiSpecialAstarteSmnSprt(Unit* u);





extern void residentSymbolAdd(char*, void*);
extern int aiSpecialIzcaSmnDudLaguz(Unit*, AiCmd*);
extern int aiSpecialAstartePrtHeal(Unit*, AiCmd*);
extern int aiSpecialAstartePrtHealSp(Unit*, AiCmd*);
void aiSpecialCommandsRegister(void);


extern void aiBuildThreatMap(u8*);
extern void spawnTableDestinationAverage(void*, s8*, s8*);
extern void aiBuildDangerMap(Unit*);
extern u8* gameDataSettingsPtr(void*);
extern u8 lbl_803CAB38[];
extern void* lbl_803870A8[];
extern void* lbl_803870F8[][0x10];
void* aiSummonGroupByIndex(void);


}

#pragma use_lmw_stmw off
/* ---- from build/tmp/r20small/rM/frag_fn_80161A54.cpp ---- */
extern "C" {
/* from fn_80160728.cpp */
int aiSpecialIzcaSmnDudLaguz(Unit* u, AiCmd* c) {
    u8* p;
    int n = 0;
    FOR_SIDE0(n);
    if (n > 0x46) {
        return 0;
    }
    p = residentSymbolFind(c->y);
    aiStartMove(0x5A, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    ((AiActX*)&lbl_803CA870)->arg[0] = p[0];
    return 0;
}
}
