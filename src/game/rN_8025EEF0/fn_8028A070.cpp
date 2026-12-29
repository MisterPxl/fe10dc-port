#include "game/names.h"
/* Staff roll: per-frame logic */
#include "game/rN_8025EEF0/calls.h"

extern "C" {

f32 easeValue(f32 a, f32 b, f32 t, f32 d, int mode);
u32 fn_8028C1A0(f32 v);
void soundBgmStartInSlot(int a, void* b, f32 c);

#if TARGET_PC
class Snd {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24(int a) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a); }
};
#else
class Snd {
public:
    virtual void v08(); virtual void v0C();
    virtual int v10();
    virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void v24(int a);
};
#endif
Snd* soundBgmSlotGet(int a);

#if TARGET_PC
struct Roll {
    u8 pad[0x32];
    u16 m32;
    f32 m34;
    u8 m38, m39;
    u16 m3A;
    FE10_P32(void) m3C; FE10_P32(void) m40;
    u32 m44, m48;
    int m4C;
    u32 m50;
    u8 pad54[6];
    u8 m5A;
    u8 pad5B[0x70 - 0x5B];
    s64 m70;
    f32 t;
    s16 m7C, m7E, m80;
    u8 pad82[0x9C - 0x82];
    FE10_P32(be32) k;   /* StaffRollData.bin entries: big-endian words */
};
#else
struct Roll {
    u8 pad[0x32];
    u16 m32;
    f32 m34;
    u8 m38, m39;
    u16 m3A;
    void* m3C; void* m40;
    u32 m44, m48;
    int m4C;
    u32 m50;
    u8 pad54[6];
    u8 m5A;
    u8 pad5B[0x70 - 0x5B];
    s64 m70;
    f32 t;
    s16 m7C, m7E, m80;
    u8 pad82[0x9C - 0x82];
    u32* k;
};
#endif

void staffRollUpdate(Roll* r) {
    u32 in = lbl_804CB5B8->v48();
    if ((s64)r->m32 < r->m70) {
        r->m32++;
    } else {
        r->m5A = 0;
    }
    if (!((s64)r->m32 < r->m70)) {
        r->m80 = 0;
        r->t = 0.0f;
        nodeUnblock(r);
        return;
    }
    if (r->m3A == 0) {
        if (r->m34 >= (f32)r->m44) {
            r->m3A = 1;
            soundBgmStartInSlot(0, r->m3C, 0.0f);
        }
    } else if (r->m3A == 1) {
        if (r->m34 >= (f32)r->m48) {
            Snd* s;
            r->m3A = 2;
            s = soundBgmSlotGet(0);
            if (s != 0 && s->v10() != 0) {
                s->v24(r->m4C);
            }
        }
    } else if (r->m3A == 2) {
        if (r->m34 >= (f32)r->m50) {
            r->m3A = 3;
            soundBgmStartInSlot(0, r->m40, 0.0f);
        }
    }
    if (r->k[0] != 999) {
/*P*/
        f32 q;
#if TARGET_PC
        be32* k;
#else
        u32* k;
#endif
        u32 a;
        u32 b;
        u32 c;
        u32 d;
        f32 f;
        f32 t;
/*E*/
        k = r->k;
        f = r->t;
        q = 16.666666f;
        t = f + q;
        r->t = t;
        a = k[1];
        if (t < (f32)a) {
            r->m7E = 0;
        } else if (b = k[2], t < (f32)b) {
            r->m7E = (int)easeValue(0.0f, 255.0f, t - (f32)a, (f32)(b - a), 0);
        } else if (c = k[3], t < (f32)c) {
            r->m7E = 0xFF;
        } else if (d = k[4], t < (f32)d) {
            r->m7E = (int)easeValue(255.0f, 0.0f, t - (f32)c, (f32)(d - c), 0);
        } else {
            u32 w = fn_8028C1A0(t);
            r->m7E = 0;
            r->k = r->k + 5;
            r->t -= (f32)w;
        }
    }
    if ((in & 0x4000) && r->m38 != 0 && r->m34 >= 10000.0f) {
        r->m39 = 1;
        r->t = 0.0f;
        procScriptGotoState(r, 1);
    }
}

}
