#include "game/names.h"
/* New game: clears the save data and applies the per-difficulty table in TUT_DATA. */
#include "game/rC2_8005259C/base.h"
struct Ver { u8 pad[0x44]; u32 a44; u8 p48[0xd]; u8 b55; };
struct Ent { s8 id; u8 p[4]; u8 fl[3]; u8 rest[0x10]; };
#if TARGET_PC
struct Tbl { FE10_BE32 n; Ent e[1]; };   /* FE10Data table: big-endian */
#else
struct Tbl { u32 n; Ent e[1]; };
#endif
struct GD {
    u16 h0[8];
    u8 b10;
    u8 p11[7];
    u8 a18[0xc];
    u8 a24[0xc];
    u8 p30[0x61];
    u8 b91, b92;
    u8 p93;
    u16 h94, h96, h98;
    u8 p9a[2];
    u8 b9c, b9d;
    u8 p9e;
    u8 b9f;
    u64 ta0;
    u8 pa8[0x18];
    u16 hc0;
    u8 pc2[2];
    u16 hc4, hc6;
    u32 wc8, wcc;
    u8 pd0[0xc];
    u32 bits1[4];
    u32 pec;
    u32 bits2[4];
    u32 w100;
    u32 w104[12];
    u8 a134[0x10];
    u8 names[0x400];
    u8 bits[0x10];
    u8 a554[0x3c0];
};
extern "C" {
extern char lbl_803620E4[116];
extern u8 lbl_803C8E80[];
extern u8 lbl_803E9288[];
extern u8 lbl_803CB770[];
extern int lbl_804CB80C;
extern int lbl_804CB800;
void wordFill(void*, int, int);
u16 randStir(void);
Ver* saveGameBlockAddress(void);
void optionsResetDefaults(void*);
void optionsApplyAll(void*);
void* tutorialFilenameForPhase(void);
void* residentFileLoadLinked(void*);
Tbl* residentDataFindByName(const char*);
void fileTableSetFlags(void*, int);
void residentFileReleaseRef(void*);
void gameDataFlagArraysClear(void*);
void battleFieldsResetAll(void*);
void armiesInit(void);
void mapObjTableClear(void*);
void convoyClear(void);
void* memset(void*, int, u32);
}
static inline void setBit(u32* p, u32 q) {
    while (q >= 32) {
        q -= 32;
        p++;
    }
    *p |= 1 << q;
}

extern "C" void newGameStateInit(GD* g, u8 k0, u8 k, u32 lv) {
    int z = 0;
    g->b10 = k0;
    g->h0[0] = z;
    g->h0[1] = z;
    g->h0[2] = z;
    g->h0[3] = z;
    g->h0[4] = z;
    g->h0[5] = z;
    g->h0[6] = z;
    g->h0[7] = z;
    g->b9c = 3;
    wordFill(g->a18, 0, 0xc);
    wordFill(g->a24, 0, 0xc);
    g->b91 = z;
    g->b9d = z;
    g->b92 = z;
    g->h94 = randStir();
    g->h96 = randStir();
    g->h98 = randStir();
    g->b9f = lv;
    if (lv > 0x63) {
        g->b9f = 0x63;
    }
    z = 0;
    *(u32*)((u8*)&g->ta0 + 4) = z;
    *(u32*)&g->ta0 = z;
    g->hc0 = z;
    g->wcc = z;
    g->hc4 = z;
    g->hc6 = z;
    optionsResetDefaults(&saveGameBlockAddress()->a44);
    saveGameBlockAddress()->b55 = k;
    saveGameBlockAddress()->a44 |= 0x80;
    optionsApplyAll(&saveGameBlockAddress()->a44);
    g->bits1[0] = z;
    g->bits1[1] = z;
    g->bits1[2] = z;
    g->bits1[3] = z;
    g->bits2[0] = z;
    g->bits2[1] = z;
    g->bits2[2] = z;
    g->bits2[3] = z;
    {
        void* a = residentFileLoadLinked(tutorialFilenameForPhase());
        Tbl* t = residentDataFindByName(lbl_803620E4 + 0x17);
        Ent* e = t->e;
        u32 n = t->n;
        u32 i;
        for (i = 0; i < n; i++) {
            if (e[i].fl[k] & 2) {
                setBit(g->bits1, e[i].id);
            }
            if (e[i].fl[k] & 1) {
                setBit(g->bits2, e[i].id);
            }
        }
        fileTableSetFlags(tutorialFilenameForPhase(), 0x20);
        residentFileReleaseRef(a);
    }
    {
        int j;
        z = 0;
        for (j = 0; j < 0x10; j++) {
            g->bits[j] = z;
        }
        gameDataFlagArraysClear(g->names);
        battleFieldsResetAll(lbl_803C8E80);
        armiesInit();
        mapObjTableClear(lbl_803CB770);
        convoyClear();
        memset(lbl_803E9288, 0, 0xc);
        wordFill(g->a554, 0, 0x3c0);
        g->w104[0] = z;
        g->w104[1] = z;
        g->w104[2] = z;
        g->w104[3] = z;
        g->w104[4] = z;
        g->w104[5] = z;
        g->w104[6] = z;
        g->w104[7] = z;
        g->w104[8] = z;
        g->w104[9] = z;
        g->w104[10] = z;
        g->w104[11] = z;
        lbl_804CB80C = z;
        lbl_804CB800 = z;
    }
}
