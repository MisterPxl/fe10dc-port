#include "game/names.h"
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
extern FE10_PROTO p32ret residentDataFindByName(p32arg);
#else
extern u8* residentSymbolFind(u32);
extern u32 residentDataFindByName(u32);
#endif
extern int aiSearchAttackWithRange(void*, void*, char*, u8);
extern char lbl_8036AED8[];
extern u8 lbl_803872B8[];
extern u8 lbl_803872C8[];

int aiSpecialAstarteWhlAtk(Unit* u, AiCmd* c) {
    aiStartMove(0x50, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    u8* p = residentSymbolFind(c->y);
    AiActX* a = (AiActX*)&lbl_803CA870;
    a->arg[0] = p[0];
    a->arg[1] = p[1];
    a->arg[2] = p[2];
    a->arg[3] = p[3];
    return 0;
}

int aiSpecialAstarteWhlAtkLt(Unit* u, AiCmd* c) {
    aiStartMove(0x51, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    u8* p = residentSymbolFind(c->y);
    AiActX* a = (AiActX*)&lbl_803CA870;
    a->arg[0] = p[0];
    a->arg[1] = p[1];
    a->arg[2] = p[2];
    a->arg[3] = p[3];
    return 0;
}

int aiSpecialAstarteWhlAtkDk(Unit* u, AiCmd* c) {
    aiStartMove(0x52, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    u8* p = residentSymbolFind(c->y);
    AiActX* a = (AiActX*)&lbl_803CA870;
    a->arg[0] = p[0];
    a->arg[1] = p[1];
    a->arg[2] = p[2];
    a->arg[3] = p[3];
    return 0;
}

int aiSpecialDheginhanseaWhlAtk(Unit* u, AiCmd* c) {
    aiStartMove(0x5E, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    u8* p = residentSymbolFind(c->y);
    AiActX* a = (AiActX*)&lbl_803CA870;
    a->arg[0] = p[0];
    a->arg[1] = p[1];
    a->arg[2] = p[2];
    a->arg[3] = p[3];
    return 0;
}

int aiSpecialCepheranWhlAtkLt(Unit* u, AiCmd* c) {
    aiStartMove(0x5F, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    u8* p = residentSymbolFind(c->y);
    AiActX* a = (AiActX*)&lbl_803CA870;
    a->arg[0] = p[0];
    a->arg[1] = p[1];
    a->arg[2] = p[2];
    a->arg[3] = p[3];
    return 0;
}

int aiSpecialAstarteSnglAtk(Unit* u, AiCmd* c) {
    u32 x;
    if (c->y != 0) {
        x = residentDataFindByName(c->y);
    } else {
        x = 0;
    }
    Fn4 f3;
    Fn4 f2;
    Fn2 f1;
    Fn2 g;
    void* s;
    f1.u = u;
    f1.vt = lbl_80387308;
    f3.u = u;
    f3.vt = lbl_803872C8;
    f3.x = x;
    f3.k = 3;
    f2.u = u;
    f2.vt = lbl_803872B8;
    f2.x = x;
    f2.k = 1;
    if (x == 0) {
        s = &f1;
    } else {
        s = &f3;
        if (c->fl & 1) {
            s = &f2;
        }
    }
    g.vt = lbl_80387338;
    lbl_804183F0.flags |= 2;
    g.u = u;
    aiSearchAttackWithRange(s, &g, lbl_8036AED8 + 0x0, 0x53);
    lbl_804183F0.flags &= ~2;
    return 0;
}

int aiSpecialAstarteSnglAtkLt(Unit* u, AiCmd* c) {
    u32 x;
    if (c->y != 0) {
        x = residentDataFindByName(c->y);
    } else {
        x = 0;
    }
    Fn4 f3;
    Fn4 f2;
    Fn2 f1;
    Fn2 g;
    void* s;
    f1.u = u;
    f1.vt = lbl_80387308;
    f3.u = u;
    f3.vt = lbl_803872C8;
    f3.x = x;
    f3.k = 3;
    f2.u = u;
    f2.vt = lbl_803872B8;
    f2.x = x;
    f2.k = 1;
    if (x == 0) {
        s = &f1;
    } else {
        s = &f3;
        if (c->fl & 1) {
            s = &f2;
        }
    }
    g.vt = lbl_80387338;
    lbl_804183F0.flags |= 2;
    g.u = u;
    aiSearchAttackWithRange(s, &g, lbl_8036AED8 + 0xB, 0x54);
    lbl_804183F0.flags &= ~2;
    return 0;
}

int aiSpecialAstarteSnglAtkDk(Unit* u, AiCmd* c) {
    u32 x;
    if (c->y != 0) {
        x = residentDataFindByName(c->y);
    } else {
        x = 0;
    }
    Fn4 f3;
    Fn4 f2;
    Fn2 f1;
    Fn2 g;
    void* s;
    f1.u = u;
    f1.vt = lbl_80387308;
    f3.u = u;
    f3.vt = lbl_803872C8;
    f3.x = x;
    f3.k = 3;
    f2.u = u;
    f2.vt = lbl_803872B8;
    f2.x = x;
    f2.k = 1;
    if (x == 0) {
        s = &f1;
    } else {
        s = &f3;
        if (c->fl & 1) {
            s = &f2;
        }
    }
    g.vt = lbl_80387338;
    lbl_804183F0.flags |= 2;
    g.u = u;
    aiSearchAttackWithRange(s, &g, lbl_8036AED8 + 0x16, 0x55);
    lbl_804183F0.flags &= ~2;
    return 0;
}

int aiSpecialCepheranSnglAtkLt(Unit* u, AiCmd* c) {
    u32 x;
    if (c->y != 0) {
        x = residentDataFindByName(c->y);
    } else {
        x = 0;
    }
    Fn4 f3;
    Fn4 f2;
    Fn2 f1;
    Fn2 g;
    void* s;
    f1.u = u;
    f1.vt = lbl_80387308;
    f3.u = u;
    f3.vt = lbl_803872C8;
    f3.x = x;
    f3.k = 3;
    f2.u = u;
    f2.vt = lbl_803872B8;
    f2.x = x;
    f2.k = 1;
    if (x == 0) {
        s = &f1;
    } else {
        s = &f3;
        if (c->fl & 1) {
            s = &f2;
        }
    }
    g.vt = lbl_80387338;
    lbl_804183F0.flags |= 2;
    g.u = u;
    aiSearchAttackWithRange(s, &g, lbl_8036AED8 + 0x21, 0x60);
    lbl_804183F0.flags &= ~2;
    return 0;
}

int aiSpecialAstarteSlncWave(Unit* u, AiCmd* c) {
    s8* p = (s8*)residentSymbolFind(c->y);
    aiStartMove(0x5B, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    ((AiActX*)&lbl_803CA870)->arg[0] = p[0];
    return 0;
}

int aiSpecialLekainSlncWave(Unit* u, AiCmd* c) {
    s8* p = (s8*)residentSymbolFind(c->y);
    aiStartMove(0x5D, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    ((AiActX*)&lbl_803CA870)->arg[0] = p[0];
    return 0;
}

int aiSpecialAstartePrlyzWave(Unit* u, AiCmd* c) {
    s8* p = (s8*)residentSymbolFind(c->y);
    aiStartMove(0x5C, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    ((AiActX*)&lbl_803CA870)->arg[0] = p[1];
    return 0;
}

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

int aiSpecialAstarteSmnSprt(Unit* u) {
    int n = 0;
    FOR_SIDE0(n);
    if (n > 0x32) {
        return 0;
    }
    aiStartMove(0x56, u->x, (s8)*(u8*)&u->y, NULL, 0, 0, -1, 0, 0);
    return 0;
}




extern void residentSymbolAdd(char*, void*);
extern int aiSpecialIzcaSmnDudLaguz(Unit*, AiCmd*);
extern int aiSpecialAstartePrtHeal(Unit*, AiCmd*);
extern int aiSpecialAstartePrtHealSp(Unit*, AiCmd*);

void aiSpecialCommandsRegister(void) {
    residentSymbolAdd(lbl_8036AED8 + 0x31, (void*)aiSpecialAstarteWhlAtk);
    residentSymbolAdd(lbl_8036AED8 + 0x42, (void*)aiSpecialAstarteWhlAtkLt);
    residentSymbolAdd(lbl_8036AED8 + 0x55, (void*)aiSpecialAstarteWhlAtkDk);
    residentSymbolAdd(lbl_8036AED8 + 0x68, (void*)aiSpecialDheginhanseaWhlAtk);
    residentSymbolAdd(lbl_8036AED8 + 0x7E, (void*)aiSpecialCepheranWhlAtkLt);
    residentSymbolAdd(lbl_8036AED8 + 0x92, (void*)aiSpecialAstarteSnglAtk);
    residentSymbolAdd(lbl_8036AED8 + 0xA4, (void*)aiSpecialAstarteSnglAtkLt);
    residentSymbolAdd(lbl_8036AED8 + 0xB8, (void*)aiSpecialAstarteSnglAtkDk);
    residentSymbolAdd(lbl_8036AED8 + 0xCC, (void*)aiSpecialCepheranSnglAtkLt);
    residentSymbolAdd(lbl_8036AED8 + 0xE1, (void*)aiSpecialAstarteSlncWave);
    residentSymbolAdd(lbl_8036AED8 + 0xF4, (void*)aiSpecialLekainSlncWave);
    residentSymbolAdd(lbl_8036AED8 + 0x106, (void*)aiSpecialAstartePrlyzWave);
    residentSymbolAdd(lbl_8036AED8 + 0x11A, (void*)aiSpecialAstarteSmnSprt);
    residentSymbolAdd(lbl_8036AED8 + 0x12C, (void*)aiSpecialIzcaSmnDudLaguz);
    residentSymbolAdd(lbl_8036AED8 + 0x13F, (void*)aiSpecialAstartePrtHeal);
    residentSymbolAdd(lbl_8036AED8 + 0x152, (void*)aiSpecialAstartePrtHealSp);
}

extern void aiBuildThreatMap(u8*);
extern void spawnTableDestinationAverage(void*, s8*, s8*);
extern void aiBuildDangerMap(Unit*);
extern u8* gameDataSettingsPtr(void*);
extern u8 lbl_803CAB38[];
extern void* lbl_803870A8[];
extern void* lbl_803870F8[][0x10];

void* aiSummonGroupByIndex(void) {
    int i = ((AiActX*)&lbl_803CA870)->arg[0];
    void* r = NULL;
    if (i >= 0 && (u32)i < 0x10) {
        r = lbl_803870F8[gameDataSettingsPtr(lbl_803CAB38)[0x11]][i];
    }
    return r;
}

}
