#include "game/names.h"
/* near miss: illustRoomUpdate, about 45 lines of volatile-register differences (ScrollTo o/t; c block; last block). Saved registers and shape right. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* 3-column grid menu input */
typedef struct GD {
    u8 pad[0x10];
    s16 sel; s16 x12; s16 x14; s16 x16; s16 x18; s16 x1A; s16 x1C; s16 x1E;
    u8 n; u8 pad21[3];
    f32 scroll;
    s16 x28; s16 x2A; s16 x2C; s16 x2E;
} GD;
#if TARGET_PC
class Pad { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    u32 trig() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 held() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Pad { public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38();
    virtual u32 trig();
    virtual void v40(); virtual void v44();
    virtual u32 held();
};
#endif
extern GD* lbl_804CB94C;
extern void* lbl_804CB948;
extern Pad* lbl_804CB5B8;
extern char lbl_8036D10C[];
#if TARGET_PC   /* pairs of 32-bit pointer slots */
extern u32 lbl_80388AA0[][2];
#define FE10_GLOSS(i) ((const char*)fe10_p32(lbl_80388AA0[i][0]))
#else
extern const char* lbl_80388AA0[][2];
#define FE10_GLOSS(i) lbl_80388AA0[i][0]
#endif
extern int fadeOverlayIsRunning(void);
extern int dictionaryFlagTest(const char*);
extern void soundSfxStart(const char*, f32);
extern void procScriptGotoState(void*, int);
extern void fadeOverlayStartMapped(int, int);
extern double fn_80295CF0(double);

static inline void ScrollTo(f32 to, s16 t) {
    GD* o = lbl_804CB94C;
    o->x28 = o->scroll;
    o->x2A = to;
    o->x2E = t;
    o->x2C = t;
    if (t == 0) {
        s16 v = to;
        o->x28 = v;
        o->scroll = v;
    }
}
void illustRoomUpdate(void) {

    u32 held;
    GD* d;
    s16 old;
    u32 trig;
    s16 rows;

    d = lbl_804CB94C;
    held = lbl_804CB5B8->held();
    trig = lbl_804CB5B8->trig();
    old = lbl_804CB94C->sel;
    if ((held & 0x400) && fadeOverlayIsRunning() == 0) {
        if (dictionaryFlagTest(FE10_GLOSS(lbl_804CB94C->sel)) != 0) {
            soundSfxStart(lbl_8036D10C + 0x6C, 0.0f);
            procScriptGotoState(lbl_804CB948, 1);
            fadeOverlayStartMapped(3, 0xB4);
        }
        return;
    }
    if ((held & 0x800) && fadeOverlayIsRunning() == 0) {
        soundSfxStart(lbl_8036D10C + 0x7C, 0.0f);
        procScriptGotoState(lbl_804CB948, 3);
        return;
    }
    {
    int q = d->n / 3;
    if (d->n % 3 > 0) q++;
    rows = q;
    if (lbl_804CB94C->sel < 3) {
        if (held & 0x800008) {
            int m = (rows - 1) * 3;
            lbl_804CB94C->sel = m + lbl_804CB94C->sel;
            if (lbl_804CB94C->sel > d->n - 1) lbl_804CB94C->sel -= 3;
            { s16 tt = fn_80295CF0(rows * 4); ScrollTo(rows - 7, tt); }
        }
    } else if (trig & 0x800008) {
        lbl_804CB94C->sel -= 3;
        {
            f32 s = d->scroll;
            if (lbl_804CB94C->sel / 3 - s <= 1.0f && s > 0.0f) {
                s = s - 1.0f; ScrollTo(s, 4);
            }
        }
    }
    if (lbl_804CB94C->sel >= d->n - 3) {
        if (held & 0x400004) {
            int m = (1 - rows) * 3;
            lbl_804CB94C->sel = m + lbl_804CB94C->sel;
            if (lbl_804CB94C->sel < 0) lbl_804CB94C->sel += 3;
            { s16 tt = fn_80295CF0(rows * 4); ScrollTo(0, tt); }
        }
    } else if (trig & 0x400004) {
        lbl_804CB94C->sel += 3;
        {
            f32 s = d->scroll;
            if (lbl_804CB94C->sel / 3 - s >= 5.0f && s < rows - 7) {
                s = 1.0f + s; ScrollTo(s, 4);
            }
        }
    }
    }
    if (lbl_804CB94C->sel % 3 == 0) {
        if (held & 0x100001) lbl_804CB94C->sel += 2;
        if (lbl_804CB94C->sel >= d->n) lbl_804CB94C->sel = d->n - 1;
    } else if (trig & 0x100001) {
        lbl_804CB94C->sel--;
    }
    int c = lbl_804CB94C->sel % 3;
    if (c == 2 || lbl_804CB94C->sel == d->n - 1) {
        if (held & 0x200002) lbl_804CB94C->sel -= c;
    } else if (trig & 0x200002) {
        lbl_804CB94C->sel++;
        if (lbl_804CB94C->sel >= d->n) lbl_804CB94C->sel = d->n - 1;
    }
    if (old != lbl_804CB94C->sel) {
        int k = lbl_804CB94C->sel - lbl_804CB94C->x2A * 3;
        lbl_804CB94C->x16 = 4;
        lbl_804CB94C->x18 = lbl_804CB94C->x12;
        lbl_804CB94C->x1A = lbl_804CB94C->x14;
        lbl_804CB94C->x1C = (k % 3) * 0x92 + 0x4D;
        lbl_804CB94C->x1E = (k / 3) * 0x1C + 0x98;
        soundSfxStart(lbl_8036D10C + 0x8C, 0.0f);
    }
}
}
