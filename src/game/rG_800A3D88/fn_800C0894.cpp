#include "game/names.h"
/* Attached effect: detach (names guessed). */
#include "game/rG_800A3D88/types.h"

extern "C" {
struct EData { u8 p[0x21]; u8 m21; };
struct Mdl { u32 flags; };
#if TARGET_PC
struct EOwn { u8 p[0x30]; FE10_P32(Mdl) mdl; };
#else
struct EOwn { u8 p[0x30]; Mdl* mdl; };
#endif
#if TARGET_PC
struct Eff {
    u8 p[0x34];
    FE10_P32(void) m34;
    FE10_P32(EData) m38;
    FE10_P32(EOwn) m3c;
    FE10_P32(void) m40;
    u8 p44[2];
    u16 m46;
};
#else
struct Eff {
    u8 p[0x34];
    void* m34;
    EData* m38;
    EOwn* m3c;
    void* m40;
    u8 p44[2];
    u16 m46;
};
#endif
extern u8 lbl_803825A8[];
void nodeDestroyChildrenWithScript(void*, void*);
void fxWeaponFadeOut(Eff*, int);
void trailProcStop(void*);

static inline int EffHas(const Eff* e, int m) { return e->m46 & m; }
void fxWeaponFlightEnd(Eff* e) {
    Mdl* m;
    if (e->m34 != NULL) {
        if (EffHas(e, 2) && e->m38 != NULL) {
            if (EffHas(e, 8)) {
                e->m46 &= ~0xC;
            } else {
                e->m46 |= 4;
            }
            e->m46 &= ~2;
            if (e->m38->m21 & 4) {
                e->m46 &= ~0x10;
                fxWeaponFadeOut(e, 0);
                nodeDestroyChildrenWithScript(e, lbl_803825A8);
            }
            if (e->m40 != NULL) {
                trailProcStop(e->m40);
                e->m40 = NULL;
            }
            e->m46 &= ~0x40;
            m = e->m3c->mdl;
            if (m != NULL) {
                m->flags &= ~8;
            }
        }
    }
}
}
