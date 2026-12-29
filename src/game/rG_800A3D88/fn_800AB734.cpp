#include "game/names.h"
#include "game/rG_800A3D88/chr.h"
extern "C" {
struct Sc { u8 p[1]; };
#if TARGET_PC
struct UP { FE10_P32(void) u; u8 p4[2]; s16 m6; u8 p8[4]; s16 mC; u8 pe[2]; s16 m10, m12, m14, m16; };
#else
struct UP { void* u; u8 p4[2]; s16 m6; u8 p8[4]; s16 mC; u8 pe[2]; s16 m10, m12, m14, m16; };
#endif
#if TARGET_PC
struct G5 { u8 p[0x38]; u8 m38; u8 m39; u8 p3a[0x12]; u8 m4c; u8 p4d[3]; s16 m50, m52; int m54, m58; s16 m5c; u8 p5e[2]; int m60; FE10_P32(void) m48; };
#else
struct G5 { u8 p[0x38]; u8 m38; u8 m39; u8 p3a[0x12]; u8 m4c; u8 p4d[3]; s16 m50, m52; int m54, m58; s16 m5c; u8 p5e[2]; int m60; void* m48; };
#endif
#if TARGET_PC
struct G5a { u8 p[0x48]; FE10_P32(void) m48; u8 m4c; u8 p4d[3]; };
#else
struct G5a { u8 p[0x48]; void* m48; u8 m4c; u8 p4d[3]; };
#endif
struct G3 { u8 p[0x38]; u8 m38; u8 p39[3]; int m3c; };
#if TARGET_PC
struct Gg { u8 p[0x33]; u8 m33; FE10_P32(void) m34[2]; u8 m3c[2]; s16 m3e[2]; s16 m42[2]; s16 m46[2]; s16 m4a[2]; };
#else
struct Gg { u8 p[0x33]; u8 m33; void* m34[2]; u8 m3c[2]; s16 m3e[2]; s16 m42[2]; s16 m46[2]; s16 m4a[2]; };
#endif
#if TARGET_PC   /* Unit +0xF4: 32-bit slot */
struct UnF4 { u8 p[8]; u8 m8; };
struct Un { u8 p[0xEC]; int ec; u8 pf0[4]; FE10_P32(UnF4) f4; };
#else
struct Un { u8 p[0xEC]; int ec; u8 pf0[4]; struct { u8 p[8]; u8 m8; }* f4; };
#endif
#if TARGET_PC
struct G5x { u8 p[0x38]; u8 m38, m39; u8 p3a[0xE]; FE10_P32(Un) m48; u8 m4c; u8 p4d[3]; s16 m50, m52; int m54, m58; s16 m5c; u8 p5e[2]; int m60; };
#else
struct G5x { u8 p[0x38]; u8 m38, m39; u8 p3a[0xE]; Un* m48; u8 m4c; u8 p4d[3]; s16 m50, m52; int m54, m58; s16 m5c; u8 p5e[2]; int m60; };
#endif
#if TARGET_PC
struct Bat {
    u8 p[0x54];
    FE10_P32(G3) m54[2];
    FE10_P32(G5x) m5c[2];
    FE10_P32(Gg) m64;
    u8 p68[0x83-0x68];
    u8 m83;
    u8 p84[4];
    FE10_P32(Sc) m88;
};
#else
struct Bat {
    u8 p[0x54];
    G3* m54[2];
    G5x* m5c[2];
    Gg* m64;
    u8 p68[0x83-0x68];
    u8 m83;
    u8 p84[4];
    Sc* m88;
};
#endif
#define SceneGlobal SceneGlobalX
struct SceneGlobal { u8 p[0x15EC]; u32 flags; };
extern SceneGlobal lbl_803C8E80;
int battleSlotIndexForSide(Sc*, int);
UP* battleFighterSlotAddress(Sc*, int);
Gg* statCardPanelsSpawn(void*);
G5x* gaugePanelSpawn(u8, Bat*);
G3* nameWindowProcStart(u8, Bat*);
u8 battleBlowCountOfSide(SceneGlobal*, int);
#if TARGET_PC
FE10_PROTO p32ret battleUnitSecondSlotPtr(Un*);
#else
int battleUnitSecondSlotPtr(Un*);
#endif
#if TARGET_PC
FE10_PROTO p32ret personDisplayName(p32arg);
#else
int personDisplayName(int);
#endif
int* battleUnitWeaponSlotPtr(Un*);
#pragma use_lmw_stmw on
static inline void Setup(Bat* b, int i, int k, Un* u) {
        if (u == NULL) {
            b->m54[i] = NULL;
            b->m5c[i] = NULL;
            return;
        }
        G5x* g = gaugePanelSpawn(i, b);
        b->m5c[i] = g;
        g->m48 = u;
        b->m5c[i]->m4c = battleBlowCountOfSide(&lbl_803C8E80, k);
        b->m5c[i]->m38 = u->f4->m8;
        UP* q = battleFighterSlotAddress(b->m88, k);
        g = b->m5c[i];
        s16 hp = q->m6;
        g->m52 = hp;
        g->m50 = hp;
        g->m58 = 0;
        g->m54 = 0;
        b->m5c[i]->m5c = battleFighterSlotAddress(b->m88, k)->mC;
        b->m5c[i]->m60 = battleUnitSecondSlotPtr(u);
        if (lbl_803C8E80.flags & 0xC00000) {
            if (i == 1) b->m5c[i]->m39 = 1;
        } else {
            G3* h = nameWindowProcStart(i, b);
            b->m54[i] = h;
            h->m38 = u->f4->m8;
            b->m54[i]->m3c = personDisplayName(u->ec);
        }
        b->m64->m34[i] = u;
        b->m64->m3c[i] = battleBlowCountOfSide(&lbl_803C8E80, k);
        if (*battleUnitWeaponSlotPtr(u) != 0) {
            b->m64->m3e[i] = battleFighterSlotAddress(b->m88, k)->m10;
            b->m64->m46[i] = battleFighterSlotAddress(b->m88, k)->m14;
            b->m64->m4a[i] = battleFighterSlotAddress(b->m88, k)->m16;
        }
        b->m64->m42[i] = battleFighterSlotAddress(b->m88, k)->m12;
}
void battleSceneNameWindowsStart(Bat* b) {
    b->m64 = NULL;
    b->m54[0] = NULL;
    b->m5c[0] = NULL;
    b->m54[1] = NULL;
    b->m5c[1] = NULL;
    if (b->m83 == 0) return;
    b->m64 = statCardPanelsSpawn(b);
    if (lbl_803C8E80.flags & 0xC00000) b->m64->m33 = 1;
    int i;
    int k;
    for (i = 0; i < 2; i++) {
        k = battleSlotIndexForSide(b->m88, i);
        Setup(b, i, k, (Un*)battleFighterSlotAddress(b->m88, k)->u);
    }
}
}
