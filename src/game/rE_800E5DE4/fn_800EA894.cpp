#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
#if TARGET_PC
typedef struct Ctl { u8 pad[0x18]; u32 flags; u8 pad1C[0x48]; GXColor col; u8 pad68[0x3C]; FE10_P32(struct Sh) a4; int a8; } Ctl;
#else
typedef struct Ctl { u8 pad[0x18]; u32 flags; u8 pad1C[0x48]; GXColor col; u8 pad68[0x3C]; struct Sh* a4; int a8; } Ctl;
#endif
#if TARGET_PC
typedef struct Cmd { u8 pad[0x18]; FE10_P32(struct Sh) proc; u8 pad1C[0x14]; FE10_P32(Ctl) ctl; } Cmd;
#else
typedef struct Cmd { u8 pad[0x18]; struct Sh* proc; u8 pad1C[0x14]; Ctl* ctl; } Cmd;
#endif
typedef struct Sh { u8 pad[0x7C]; s8 x0; s8 y0; s8 x1; s8 y1; s16 h80; s16 h82; f32 f84; s16 h88; s16 h8A; f32 f8C; } Sh;
typedef struct Sh2 { u8 pad[0x7C]; s8 x0; s8 y0; s8 x1; s8 y1; f32 f80; f32 f84; s16 h88; s16 h8A; f32 f8C; } Sh2;
#if TARGET_PC
class Snd { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void vC() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void v5C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); } void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); } void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); } void v6C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); } void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void v7C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); } void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); } void v84() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); } void v88() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); } void v8C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); } void v90() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); } void v94() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94); } void v98() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x98); } void v9C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x9C); } void vA0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA0); } void vA4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA4); } void shake(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA8, a0); }
};
#else
class Snd { public:
    virtual void v8(); virtual void vC(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C(); virtual void vA0(); virtual void vA4(); virtual void shake(int);
};
#endif
struct W : Vec { W(f32 a, f32 b, f32 c) { x = a; y = b; z = c; } };
struct V : Vec { V(const Vec& o) { x = o.x; y = o.y; z = o.z; } };
extern "C" {
extern Snd* lbl_804CB5B8;
extern u8 lbl_803EC898[];
extern f32 mapSurfaceHeightAt(void*, f32, f32);
extern f32 lerpFloat(f32, f32, f32, f32);
extern f32 easeOutCurve(int, f32, f32, f32, f32);
extern f32 easeInCurve(int, f32, f32, f32, f32);
extern void fn_80312654(f32 (*)[4], int, f32);
extern void fn_80312DB4(f32 (*)[4], const Vec*, Vec*);
extern void effectSetPosition(Cmd*, f32, f32, f32);
extern void effectSetAngleXOrRandom(Cmd*, f32);
extern void procMapQuakeSpawn(int, int, void*, f32);
extern void soundSfxStartAt(const char*, const Vec&, f32);
#pragma pool_strings on
void pool_707c() {
    const char* volatile s;
    s = "\x8f""\xf1"""; /* 0x0 */
    s = "SFX_BMP_MISS1"; /* 0x3 */
    s = "\x83""_\x83""\x81""\x81""[\x83""W"; /* 0x11 */
    s = "EID_HEALINGHAND"; /* 0x1a */
    s = "r_hand"; /* 0x2a */
    s = "EID_HEALINGHAND_HEAL"; /* 0x31 */
    s = "\x89""\x9c""\x8b""`\x82""T"; /* 0x46 */
    s = "EID_CHANT"; /* 0x4d */
    s = "EID_BLISS"; /* 0x57 */
    s = "EID_SORROW"; /* 0x61 */
    s = "EID_BRAVE"; /* 0x6c */
    s = "EID_HEAL"; /* 0x76 */
    s = "EID_BOON"; /* 0x7f */
    s = "EID_BLESSING"; /* 0x88 */
    s = "EID_CHANT_H"; /* 0x95 */
    s = "EID_BLISS_H"; /* 0xa1 */
    s = "EID_SORROW_H"; /* 0xad */
    s = "EID_BRAVE_H"; /* 0xba */
    s = "EID_HEAL_H"; /* 0xc6 */
    s = "EID_BLESSING_HEAL"; /* 0xd1 */
    s = "EID_BOON_CURE"; /* 0xe3 */
    s = "EID_EVILEYE_STONE"; /* 0xf1 */
    s = "EID_EVILEYE"; /* 0x103 */
    s = "SFX_BMP_NO_DAMAGE1"; /* 0x10f */
    s = "SFX_BMP_DAMAGE_FINISH1"; /* 0x122 */
    s = "SFX_BMP_DAMAGE_DOWN1"; /* 0x139 */
    s = "EID_CURE"; /* 0x14e */
    s = "EID_POISON_H"; /* 0x157 */
    s = "EID_ATTK1"; /* 0x164 */
    s = "EID_LAVA01"; /* 0x16e */
    s = "EID_LAVA02"; /* 0x179 */
    s = "EID_STATE_RECOVER"; /* 0x184 */
    s = "EID_SHOOTER"; /* 0x196 */
    s = "\x8d""\\\x82""\xa6"""; /* 0x1a2 */
    s = "\x89""\xf1""\x94""\xf0"""; /* 0x1a7 */
    s = "SFX_BMP_DAMAGE_THRUST1"; /* 0x1ac */
    s = "SFX_BMP_DAMAGE_SPECIAL1"; /* 0x1c3 */
    s = "SFX_BMP_ROCK_BREAK2"; /* 0x1db */
    s = "EID_ONAGER"; /* 0x1ef */
    s = "EID_ONAGERSTONES"; /* 0x1fa */
    s = ""; /* 0x20b */
}

static inline void SetCol(Cmd* c, int a) { GXColor col = {0x80, 0x80, 0x80, a}; GXColor t = col; c->ctl->col = t; }
void stoneFly(Cmd* c) {
    Sh2* p = (Sh2*)c->ctl->a4;
    int st = c->ctl->a8;
    if (c->ctl->flags & 0x800) {
/*P*/
        f32 bx;
        f32 by;
        f32 bz;
        f32 h;
        f32 ax;
        f32 ay;
        f32 az;
        f32 x;
        f32 y;
        f32 z;
        f32 s;
        f32 d;
/*E*/
        ax = (f32)p->x0 + 0.5f;
        ay = (f32)p->y0 + 0.5f;
        bx = (f32)p->x1 + 0.5f;
        by = (f32)p->y1 + 0.5f;
        az = p->f80;
        bz = p->f84;
        switch (st) {
        case 0: p->h88++; break;
        case 1: bx -= 1.0f; break;
        case 2: bx += 1.0f; break;
        case 3: by -= 1.0f; break;
        case 4: by += 1.0f; break;
        }
        x = lerpFloat(ax, bx, p->h8A, p->h88);
        y = lerpFloat(ay, by, p->h8A, p->h88);
        z = lerpFloat(az, bz, p->h8A, p->h88);
        int a = 0xFF;
        f32 m[3][4];
        Vec v = {0.0f, 0.0f, 0.0f};
        v.y = p->f8C;
        fn_80312654(m, 0x58, 0.6981317f);
        fn_80312DB4(m, &v, &v);
        d = 0.75f * v.z;
        h = p->h8A / 2.0f;
        s = 0.0f;
        if (p->h88 < h) {
            z += easeOutCurve(2, -0.25f, -d, h, p->h88);
            a = easeOutCurve(2, 0.0f, 255.0f, h, p->h88);
        } else {
            z += easeInCurve(2, -d, s, h, p->h88 - h);
        }
        s += 4.0f;
        if (p->h88 >= p->h8A) {
            lbl_804CB5B8->shake(0x10);
            procMapQuakeSpawn(6, 2, p, 30.0f);
            soundSfxStartAt("SFX_BMP_ROCK_BREAK2", V(W(bx, by, bz)), 0.0f);
            c->ctl->flags &= ~0x800;
            s = 0.0f;
        }
        effectSetPosition(c, x, y, z);
        SetCol(c, a);
        effectSetAngleXOrRandom(c, s);
    }
}
}
