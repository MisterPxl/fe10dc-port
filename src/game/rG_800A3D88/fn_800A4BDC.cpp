#include "game/names.h"
#include "game/rG_800A3D88/types.h"

extern "C" {
struct Vec { f32 x, y, z; };
#if TARGET_PC   /* FE10Battle.cms record: big-endian flags */
struct Anm { u8 p[8]; FE10_BE16 m8; };
#else
struct Anm { u8 p[8]; u16 m8; };
#endif
#if TARGET_PC
struct Tgt { u8 p[0x78]; FE10_P32(void) m78; u8 p7c[4]; FE10_P32(Tgt) m80; };
#else
struct Tgt { u8 p[0x78]; void* m78; u8 p7c[4]; Tgt* m80; };
#endif
#if TARGET_PC
struct Body {
    u8 p[0x72];
    u16 m72;
    u8 p74[8];
    FE10_P32(Anm) m7c;
    u8 p80[8];
    s16 m88, m8a, m8c, m8e;
    f32 m90;
    FE10_P32(Tgt) m94;
    FE10_P32(Tgt) m98;
    u8 p9c[4];
    FE10_P32(Tgt) mA0[2];
};
#else
struct Body {
    u8 p[0x72];
    u16 m72;
    u8 p74[8];
    Anm* m7c;
    u8 p80[8];
    s16 m88, m8a, m8c, m8e;
    f32 m90;
    Tgt* m94;
    Tgt* m98;
    u8 p9c[4];
    Tgt* mA0[2];
};
#endif
extern char lbl_80365064[];
f32 battleSetupValue(const char*);
int fxEntityHasModel(Tgt*);
Vec fxEntityCameraPoint(Tgt*, int, int);
void fn_80313484(Vec*, Vec*, Vec*);
f32 battleParamValue(void*, const char*);
u32 randStir();
#if TARGET_PC
class Snd {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    void v1(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C, a0); }
    void v2(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10, a0); }
    void v3(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14, a0); }
    void v4(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); }
    void v5(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C, a0); }
    void v6(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20, a0); }
    void v7(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }
    void v8(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28, a0); }
    void v9(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, a0); }
    void v10(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30, a0); }
    void v11(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34, a0); }
    void v12(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, a0); }
    void v13(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C, a0); }
    void v14(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40, a0); }
    void v15(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44, a0); }
    void v16(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48, a0); }
    void v17(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C, a0); }
    void v18(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50, a0); }
    void v19(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54, a0); }
    void v20(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58, a0); }
    void v21(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C, a0); }
    void v22(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60, a0); }
    void v23(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64, a0); }
    void v24(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68, a0); }
    void v25(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C, a0); }
    void v26(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70, a0); }
    void v27(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74, a0); }
    void v28(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78, a0); }
    void v29(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C, a0); }
    void v30(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80, a0); }
    void v31(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84, a0); }
    void v32(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88, a0); }
    void v33(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C, a0); }
    void v34(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90, a0); }
    void v35(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94, a0); }
    void v36(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x98, a0); }
    void v37(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x9C, a0); }
    void v38(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA0, a0); }
    void v39(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA4, a0); }
    void v40(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA8, a0); }
};
#else
class Snd {
public:
    virtual void v0(int);
    virtual void v1(int);
    virtual void v2(int);
    virtual void v3(int);
    virtual void v4(int);
    virtual void v5(int);
    virtual void v6(int);
    virtual void v7(int);
    virtual void v8(int);
    virtual void v9(int);
    virtual void v10(int);
    virtual void v11(int);
    virtual void v12(int);
    virtual void v13(int);
    virtual void v14(int);
    virtual void v15(int);
    virtual void v16(int);
    virtual void v17(int);
    virtual void v18(int);
    virtual void v19(int);
    virtual void v20(int);
    virtual void v21(int);
    virtual void v22(int);
    virtual void v23(int);
    virtual void v24(int);
    virtual void v25(int);
    virtual void v26(int);
    virtual void v27(int);
    virtual void v28(int);
    virtual void v29(int);
    virtual void v30(int);
    virtual void v31(int);
    virtual void v32(int);
    virtual void v33(int);
    virtual void v34(int);
    virtual void v35(int);
    virtual void v36(int);
    virtual void v37(int);
    virtual void v38(int);
    virtual void v39(int);
    virtual void v40(int);
};
#endif
extern Snd* lbl_804CB5B8;
#define ADV(q) (q = (Body*)((u8*)q + 4))
// Battle body: start a screen shake and a rumble for hit types 0x6D..0x6F.
void bcamHitShake(Body* b, int k) {
    const char* s;
    int r = 0;
    int a = 0;
    f32 v = 0.0f;
    switch (k) {
    case 0x6E:
        s = lbl_80365064;
        a = (int)battleSetupValue(s + 0x1A);
        v = battleSetupValue(s + 0x27);
        r = (int)battleSetupValue(s + 0x36);
        break;
    case 0x6F:
        s = lbl_80365064;
        a = (int)battleSetupValue(s + 0x45);
        v = battleSetupValue(s + 0x52);
        r = (int)battleSetupValue(s + 0x61);
        break;
    case 0x6D:
        s = lbl_80365064;
        a = (int)battleSetupValue(s + 0x70);
        v = battleSetupValue(s + 0x7D);
        r = (int)battleSetupValue(s + 0x8C);
        break;
    }
    if (a != 0 && b->m88 >= 0) {
        b->m88 = 2;
        b->m8a = a;
        b->m8c = 0;
        b->m90 = v;
        b->m8e = randStir() % 360;
    }
    if (r != 0) lbl_804CB5B8->v40(r);
}
}
