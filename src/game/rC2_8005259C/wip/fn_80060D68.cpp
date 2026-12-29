#include "game/names.h"
/* NEAR MISS: 18 words and 5 instructions short. The flag lookups and all stores match. Left: the original adds 0.5 to 0.0 twice (fadds f31,f30,f0; fadds f30,f30,f0) with no CSE, keeping f30 live and growing the frame to 0x40; the second loop counter wants r26; the string base wants r30. */
/* New-game and new-chapter setup of the global game data. Bits at +0x544 are looked up by name through a
 * hashed string table (names at +0x144, hashes at +0x344). */
#include "game/rC2_8005259C/base.h"
struct Ver { u8 pad[0x40]; u32 w40; };
struct Big { u8 pad[0x1d428]; f32 lim; };
#if TARGET_PC
struct GD {
    u8 p0[0x10];
    u8 b10, b11;
    u16 h12;
    u8 c14[4];
    u8 p18[0x18];
    u8 a30[0x24];
    u8 a54[0x3c];
    u8 b90, b91, b92;
    u8 p93[0xb];
    u8 b9e;
    u8 p9f[0x1b];
    u16 hba;
    u8 pbc[4];
    u16 hc0, hc2, hc4, hc6;
    u8 pc8[0x6c];
    u8 a134[8];
    u8 a13c[8];
    FE10_P32(const char) names[0x80];
    u32 hash[0x80];
    u8 bits[0x10];
    u8 p554[0x3e0];
    f32 x934, y938, x93c, y940, x944, y948, z94c;
};
#else
struct GD {
    u8 p0[0x10];
    u8 b10, b11;
    u16 h12;
    u8 c14[4];
    u8 p18[0x18];
    u8 a30[0x24];
    u8 a54[0x3c];
    u8 b90, b91, b92;
    u8 p93[0xb];
    u8 b9e;
    u8 p9f[0x1b];
    u16 hba;
    u8 pbc[4];
    u16 hc0, hc2, hc4, hc6;
    u8 pc8[0x6c];
    u8 a134[8];
    u8 a13c[8];
    const char* names[0x80];
    u32 hash[0x80];
    u8 bits[0x10];
    u8 p554[0x3e0];
    f32 x934, y938, x93c, y940, x944, y948, z94c;
};
#endif
extern "C" {
extern char lbl_803620E4[0x60];
extern f32 lbl_804CCF20;
extern u8 lbl_803C8E80[];
extern u8 lbl_803E9288[];
extern u8 lbl_803CB770[];
extern Big lbl_803EC898;
void* chapterDataFind(int);
u8 chapterAffinityIndex(void*);
const char* chapterVictoryConditionGet(void*, int);
const char* chapterDefeatConditionGet(void*, int);
void fn_802910CC(void*, const char*, int);
void armyTeamBytesSet(void*, int);
void gameDataMoneySet(GD*, int);
void gameDataBonusExpSet(GD*, f32);
void gameDataFlagArraysClear(void*);
u32 stringHash(const char*);
int fn_80291188(const char*, const char*);
void battleFieldsResetAll(void*);
void armiesInit(void);
void* convoyListForCurrentArmy(void);
void itemListClear(void*);
void* memset(void*, int, u32);
void mapObjTableClear(void*);
Ver* saveGameBlockAddress(void);
void* scriptVmGetCurrent(void);
void scriptVmLoadByName(void*, const char*);
int scriptVmFunctionExists(void*, const char*);
f32 mapSurfaceHeightAt(Big*, f32, f32);
}
static inline int flagFind(GD* t, const char* const& name) {
    u32 h = stringHash(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hash[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
static inline void clearBit(GD* g, int i) {
    if (i >= 0 && i < 0x80) {
        if (i >= 0) {
            if (i >= 0 && i < 0x80) {
                g->bits[i >> 3] &= ~(1 << (i & 7));
            }
        }
    }
}

static inline void c1(GD* g, const char* s) { clearBit(g, flagFind(g, s)); }
static inline f32 half(f32 v) { return v + 0.5f; }

extern "C" void chapterStartInit(GD* g) {
    int z = 0;
    int o = 1;
    u8* d1;
    u8* d2;
    int i;
    g->h12 = o;
    g->b11 = z;
    g->b90 = z;
    g->b9e = z;
    g->hba = z;
    g->hc0 = z;
    g->hc2 = z;
    g->hc4 = z;
    g->hc6 = z;
    g->b92 = chapterAffinityIndex(chapterDataFind(g->b10));
    {
        Ver* v = saveGameBlockAddress();
        v->w40 &= ~0x38;
    }
    d1 = g->a30;
    d2 = g->a54;
    g->c14[0] = o;
    g->c14[1] = 2;
    g->c14[2] = 2;
    g->c14[3] = 2;
    g->a30[0] = z;
    g->a30[0xc] = z;
    g->a30[0x18] = z;
    g->a54[0] = z;
    g->a54[0xc] = z;
    g->a54[0x18] = z;
    g->a54[0x24] = z;
    g->a54[0x30] = z;
    {
        for (i = 0; i < 3; i++) {
            const char* s = chapterVictoryConditionGet(chapterDataFind(g->b10), i);
            if (s) {
                fn_802910CC(d1, s, 0xc);
            }
            d1 += 0xc;
        }
    }
    {
        for (i = 0; i < 5; i++) {
            const char* s = chapterDefeatConditionGet(chapterDataFind(g->b10), i);
            if (s) {
                fn_802910CC(d2, s, 0xc);
            }
            d2 += 0xc;
        }
    }
    armyTeamBytesSet(g->a134, 0);
    armyTeamBytesSet(g->a13c, 3);
    gameDataFlagArraysClear(g->names);
    clearBit(g, flagFind(g, lbl_803620E4 + 0x20));
    c1(g, lbl_803620E4 + 0x2c);
    mapObjTableClear(lbl_803CB770);
    {
        const char* s = lbl_803620E4;
        scriptVmLoadByName(scriptVmGetCurrent(), s + 0x38);
        if (scriptVmFunctionExists(scriptVmGetCurrent(), s + 0x40)) {
            scriptVmLoadByName(scriptVmGetCurrent(), s + 0x40);
        }
    }
    {
        f32 b = lbl_804CCF20;
        f32 y = b;
        f32 x = b + 0.5f;
        y += 0.5f;
        f32 z;
        g->x934 = x;
        g->y938 = y;
        z = mapSurfaceHeightAt(&lbl_803EC898, x, y);
        if (z > lbl_803EC898.lim) {
            z = lbl_803EC898.lim;
        }
        g->x93c = x;
        g->y940 = y;
        g->z94c = z;
        g->x944 = x;
        g->y948 = y;
    }
}
