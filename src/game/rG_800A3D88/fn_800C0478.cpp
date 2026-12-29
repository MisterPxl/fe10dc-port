#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Attached effect: launch toward a target, children first.
extern "C" {
typedef f32 Mt[3][4];
struct Vec { f32 x, y, z; };
struct S3 { s16 x, y, z; };
struct EMdl { u8 p[0x10]; Mt m10; };
struct OMdl { u32 flags; };
#if TARGET_PC
struct Owner { u8 p[0x30]; FE10_P32(OMdl) m30; };
#else
struct Owner { u8 p[0x30]; OMdl* m30; };
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Eff {
    FE10_P32(void) vt;
    u8 p4[0x18];
    FE10_P32(Eff) m1c;
    u8 p20[4];
    FE10_P32(Eff) m24;
    u8 p28[0x34 - 0x28];
    FE10_P32(EMdl) m34;
    FE10_P32(void) m38;
    FE10_P32(Owner) m3c;
    u8 p40[6];
    u16 m46;
    u8 p48[0x58 - 0x48];
    f32 m58;
    s16 m5c, m5e, m60, m62, m64, m66;
    f32 m68, m6c;
    S3 m70;
    S3 m76;
    S3 m7c;
    u8 m82[6];
};
#else
struct Eff {
    void* vt;
    u8 p4[0x18];
    Eff* m1c;
    u8 p20[4];
    Eff* m24;
    u8 p28[0x34 - 0x28];
    EMdl* m34;
    void* m38;
    Owner* m3c;
    u8 p40[6];
    u16 m46;
    u8 p48[0x58 - 0x48];
    f32 m58;
    s16 m5c, m5e, m60, m62, m64, m66;
    f32 m68, m6c;
    S3 m70;
    S3 m76;
    S3 m7c;
    u8 m82[6];
};
#endif
extern u8 lbl_803825A8[];
extern char lbl_80365B64[];
u8 fxKindForMode(void*, int);
f32 battleSetupValue(const char*);
void matrixGetTranslation(Mt, Vec*);
void fn_80313484(Vec*, Vec*, Vec*);
f32 fn_80313508(Vec*);
void fn_803134C4(Vec*, Vec*);
S3 floatTripleToFixedS16(Vec*);
s16 floatToFixedS16(f32);
void matrixCopyWithoutTranslation(Mt, Mt);
void floatBlockToFixedS16(Mt, void*);
void fxWeaponTrailCreate(Eff*, int);
void fxWeaponFlightStart(Eff* e, Vec v, int n) {
    Mt m;
    Vec p, d, t;
    Eff* c;
    const char* s;
    f32 a, f, h, dist, r, g;
    if (e->m34 == NULL) return;
    c = e->m1c;
    if (c != NULL) {
        for (; c != NULL; c = c->m24) {
            if (c->vt == lbl_803825A8) fxWeaponFlightStart(c, v, n);
        }
    }
    f = 0.0f;
    a = 1.0f;
    h = f;
    g = 10.0f;
    switch (fxKindForMode(e->m38, -1)) {
    case 2: case 5:
        s = lbl_80365B64;
        a = battleSetupValue(s + 0x48);
        g = battleSetupValue(s + 0x51);
        f = battleSetupValue(s + 0x5A);
        h = battleSetupValue(s + 0x63);
        break;
    case 3: case 6:
        if (n < 0) return;
        s = lbl_80365B64;
        g = battleSetupValue(s + 0x6C);
        f = battleSetupValue(s + 0x75);
        h = battleSetupValue(s + 0x7E);
        break;
    case 15:
        s = lbl_80365B64;
        a = battleSetupValue(s + 0x87);
        g = battleSetupValue(s + 0x8E);
        f = battleSetupValue(s + 0x95);
        break;
    case 4: case 7:
        s = lbl_80365B64;
        a = battleSetupValue(s + 0x9C);
        g = battleSetupValue(s + 0xA5);
        f = battleSetupValue(s + 0xAE);
        break;
    case 0: case 1: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
        break;
    }
    matrixGetTranslation(e->m34->m10, &p);
    fn_80313484(&v, &p, &d);
    dist = fn_80313508(&d);
    if (0.0f == dist) {
        e->m46 |= 4;
        return;
    }
    fn_803134C4(&d, &d);
    v.x += d.x * g;
    v.y += d.y * g;
    v.z += d.z * g;
    fn_80313484(&v, &p, &t);
    r = fn_80313508(&t) / dist;
    switch (fxKindForMode(e->m38, -1)) {
    case 4: case 5: case 7: case 15:
        n = (int)((dist + g) / a);
        break;
    }
    e->m5c = n;
    e->m58 = 0.0f;
    e->m70 = floatTripleToFixedS16(&p);
    e->m76 = floatTripleToFixedS16(&v);
    e->m7c = floatTripleToFixedS16(&d);
    e->m60 = floatToFixedS16(a);
    e->m62 = floatToFixedS16(f);
    e->m64 = floatToFixedS16(h);
    e->m5e = floatToFixedS16(dist);
    e->m66 = floatToFixedS16(r);
    e->m68 = 0.0f;
    matrixCopyWithoutTranslation(e->m34->m10, m);
    floatBlockToFixedS16(m, e->m82);
    e->m46 |= 2;
    e->m46 &= ~8;
    e->m46 &= ~0x40;
    fxWeaponTrailCreate(e, 1);
    OMdl* o = e->m3c->m30;
    if (o != NULL) o->flags |= 8;
}
}
