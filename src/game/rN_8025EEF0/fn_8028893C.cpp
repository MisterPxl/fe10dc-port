#include "game/names.h"
/* Result report: teardown; staff-roll style timed procs */
#include "game/rN_8025EEF0/calls.h"

struct Pad28Base { u8 pad[0x28]; };
#if TARGET_PC
class RepWin : public Pad28Base {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    /* slot 0x14: destructor */
};
#else
class RepWin : public Pad28Base {
public:
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual ~RepWin();
};
#endif

extern "C" {

#if TARGET_PC
struct Rep { FE10_P32(void) tex; FE10_P32(RepWin) win; };
#else
struct Rep { void* tex; RepWin* win; };
#endif
extern Rep* lbl_804CC0D4;
extern u8* lbl_804CC0D0;

void procResultReportDtor(void) {
    RepWin* w = lbl_804CC0D4->win;
    if (w != 0) {
#if TARGET_PC   /* RepWin: vptr at +0x28, deleting destructor at slot 0x14 */
        fe10_vdelete(w, 0x28, 0x14);
#else
        delete w;
#endif
    }
    if (lbl_804CC0D4->tex != 0) {
        tplRelease(lbl_804CC0D4);
    }
#if TARGET_PC
    gameHeapFree(((void*)fe10_p32(*(u32*)(lbl_804CC0D0 + 0x30))));
#else
    gameHeapFree(*(void**)(lbl_804CC0D0 + 0x30));
#endif
#if TARGET_PC
    *(u32*)(lbl_804CC0D0 + 0x30) = fe10_c32((const void*)(0));
#else
    *(void**)(lbl_804CC0D0 + 0x30) = 0;
#endif
}

#if TARGET_PC
struct Roll {
    u8 pad[0x34];
    f32 m34;
    u8 m38;
    u8 m39;
    u8 pad3A[0x5A - 0x3A];
    u8 m5A;
    u8 pad5B[0x78 - 0x5B];
    f32 t;
    s16 m7C, m7E, m80, m82;
    u8 pad84[0x9C - 0x84];
    FE10_P32(be32) k;   /* StaffRollData.bin entries: big-endian words */
};
#else
struct Roll {
    u8 pad[0x34];
    f32 m34;
    u8 m38;
    u8 m39;
    u8 pad3A[0x5A - 0x3A];
    u8 m5A;
    u8 pad5B[0x78 - 0x5B];
    f32 t;
    s16 m7C, m7E, m80, m82;
    u8 pad84[0x9C - 0x84];
    u32* k;
};
#endif
f32 easeValue(f32 a, f32 b, f32 t, f32 d, int mode);

void staffRollScrollUpdate(Roll* r) {
/*P*/
    f32 t;
    u32 a;
    u32 b;
#if TARGET_PC
    be32* k;
#else
    u32* k;
#endif
    u32 c;
    u32 d;
    f32 q;
    f32 f;
/*E*/
    q = 16.666666f;
    f = r->t;
    t = f + q;
    k = r->k;
    r->t = t;
    a = k[1];
    if (t < (f32)a) {
        r->m7C = 0;
    } else if (b = k[2], t < (f32)b) {
        r->m7C = (int)easeValue(0.0f, 255.0f, t - (f32)a, (f32)(b - a), 0);
    } else if (c = k[3], t < (f32)c) {
        r->m7C = 0xFF;
    } else if (d = k[4], t < (f32)d) {
        r->m7C = (int)easeValue(255.0f, 0.0f, t - (f32)c, (f32)(d - c), 0);
    } else {
        r->m5A = 1;
        r->t = 0.0f;
        r->m7C = 0;
        r->k = k + 5;
        nodeUnblock(r);
        return;
    }
    if ((lbl_804CB5B8->v48() & 0x4000) && r->m38 != 0 && r->m34 >= 10000.0f) {
        r->m39 = 1;
        r->t = 0.0f;
        procScriptGotoState(r, 1);
    }
}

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

void staffRollFadeOutUpdate(Roll* r) {
    if (r->m7C != 0 || r->m7E != 0 || r->m80 != 0) {
        int a = r->m7C - 3;
        int b = r->m7E - 3;
        int c = r->m80 - 3;
        r->m7C = a & ~(a >> 31);
        r->m7E = b & ~(b >> 31);
        r->m80 = c & ~(c >> 31);
        if (r->m7C != 0 || r->m7E != 0 || r->m80 != 0) {
            return;
        }
    }
    if (0.0f == r->t) {
        Snd* s = soundBgmSlotGet(0);
        if (s != 0 && s->v10() != 0) {
            s->v24(4000);
        }
    }
    r->t += 16.666666f;
    if ((lbl_804CB5B8->v48() & 0x4000) && r->m38 != 0) {
        r->m39 = 1;
    }
    if (r->t > 7000.0f || (r->t > 4000.0f && r->m39 != 0)) {
        nodeUnblock(r);
    } else if (r->t < 2000.0f) {
        r->m82 = (int)easeValue(0.0f, 255.0f, r->t, 2000.0f, 0);
    } else if (r->t < 5000.0f) {
        r->m82 = 0xFF;
    }
}

}
