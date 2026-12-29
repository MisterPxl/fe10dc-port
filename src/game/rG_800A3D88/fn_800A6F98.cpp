#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Anim-set lookup for a unit: by three derived names, then by weapon class.
extern "C" {
#if TARGET_PC
struct AnimE { FE10_P32(const char) name; FE10_P32(void) a; };
#else
struct AnimE { const char* name; void* a; };
#endif
#if TARGET_PC
struct E154 { u8 p[0x14D]; u8 n; u8 p14e[2]; FE10_P32(AnimE) anims; };
#else
struct E154 { u8 p[0x14D]; u8 n; u8 p14e[2]; AnimE* anims; };
#endif
#if TARGET_PC   /* Unit +0xF4: 32-bit slot */
struct UnitAF4 { u8 p[8]; u8 m8; };
struct UnitA { u8 p[0xF4]; FE10_P32(UnitAF4) f4; };
#else
struct UnitA { u8 p[0xF4]; struct { u8 p[8]; u8 m8; }* f4; };
#endif
extern char lbl_803651B0[];
#define S(a) (lbl_803651B0 + ((a) - 0x803651B0))
int fn_80291188(const char*, const char*);
const char* unitAnimSetName(UnitA*);
const char* unitGetPersonId(UnitA*);
const char* unitGetClassId(UnitA*);
#if TARGET_PC
extern const char* (*fe10_unit_look)(void* unit, int use);   /* rE fn_800F3360.c; 1: the battle scene */
extern void* (*fe10_person_original)(void* person);
#endif
static inline int FindN(E154* e, const char* name) {
int n;
int k;
const char* nm;
    nm = name;
    if (nm == NULL) return 0;
    n = e->n;
    for (k = 0; k < n; k++) {
        if (fn_80291188(e->anims[k].name, nm) == 0) return k;
    }
    return -1;
}
#pragma use_lmw_stmw on
int fxEntryIndexForUnit(E154* e, UnitA* u) {
    int k;
    if (u != NULL) {
        k = FindN(e, unitAnimSetName(u));
        if (k >= 0) return k;
#if TARGET_PC
        void* who = fe10_person_original ? fe10_person_original(fe10_p32(*(u32*)((u8*)u + 0xEC))) : NULL;
        k = FindN(e, who ? (const char*)fe10_p32(*(u32*)who) : unitGetPersonId(u));
#else
        k = FindN(e, unitGetPersonId(u));
#endif
        if (k >= 0) return k;
#if TARGET_PC
        const char* look = fe10_unit_look ? fe10_unit_look(u, 1) : NULL;
        k = FindN(e, look ? look : unitGetClassId(u));
#else
        k = FindN(e, unitGetClassId(u));
#endif
        if (k >= 0) return k;
        switch (u->f4->m8) {
        case 0: return FindN(e, S(0x803651E1));
        case 1: return FindN(e, S(0x803651E6));
        case 2: return FindN(e, S(0x803651EB));
        case 3: return FindN(e, S(0x803651F0));
        default: return FindN(e, S(0x803651E1));
        }
    }
    return -1;
}
}
