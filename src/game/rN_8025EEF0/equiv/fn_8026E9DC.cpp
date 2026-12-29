#include "game/names.h"
/* r20: `regs` (check_regs.py, 77 words). The `li r3,4` reload that blocked rounds 17 to 19 was a wrong prototype:
   the easing function is easeValue(int mode, f32 from, f32 to, f32 t, f32 dur) (mode FIRST, as in rF's
   fn_801AA1CC.cpp), not (f32, f32, f32, f32, int). With `k = 4; easeValue(k, a, b, t, k)` the constant goes to r3
   and is converted from there for each call. Same register passing either way, so only the source differs.
   The unused ease/ease2/ease3 inlines are leftovers of the earlier search. */
/* Random-order list (soundroom): per-frame input, scrolling and playback */
#include "game/rN_8025EEF0/calls.h"

#if TARGET_PC
struct ListItem { FE10_P32(const char) name; s16 x; s16 y; s16 s; };
#else
struct ListItem { const char* name; s16 x; s16 y; s16 s; };
#endif
#if TARGET_PC
struct ListE2 { FE10_P32(const char) name; FE10_P32(const char) b; };
#else
struct ListE2 { const char* name; const char* b; };
#endif
#if TARGET_PC
struct ListSt {
    FE10_P32(void) tex;
    FE10_P32(void) tex2;
    FE10_P32(int) file;
    int n;
    int m10;
    FE10_P32(ListItem) items;
    FE10_P32(ListE2) e2;
    int m1C;
    int m20;
    int m24;
    int m28;
    int m2C;
    int m30;
    FE10_P32(u8) m34;
    FE10_P32(const char) m38;
    FE10_P32(const char) m3C;
    s16 m40, m42;
    FE10_P32(void) bar;
    char txt[0x100];
    f32 m148;
    s16 m14C, m14E, m150, m152;
    s16 m154, m156, m158, m15A, m15C, m15E, m160, m162, m164, m166, m168, m16A, m16C, m16E;
};
#else
struct ListSt {
    void* tex;
    void* tex2;
    int* file;
    int n;
    int m10;
    ListItem* items;
    ListE2* e2;
    int m1C;
    int m20;
    int m24;
    int m28;
    int m2C;
    int m30;
    u8* m34;
    const char* m38;
    const char* m3C;
    s16 m40, m42;
    void* bar;
    char txt[0x100];
    f32 m148;
    s16 m14C, m14E, m150, m152;
    s16 m154, m156, m158, m15A, m15C, m15E, m160, m162, m164, m166, m168, m16A, m16C, m16E;
};
#endif

#if TARGET_PC
class Bgm {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24(int t) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, t); }
};
#else
class Bgm {
public:
    virtual void v08(); virtual void v0C();
    virtual int v10();
    virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void v24(int t);
};
#endif

extern "C" {

extern ListSt* lbl_804CC044;
extern void* lbl_804CC040;
extern char lbl_8037340C[];
s16 soundCueIdFromName(const char* s);
int saveSystemTestUnlockBit(void* s, int a);
#if TARGET_PC
FE10_PROTO struct SndObj * soundBgmObjectByName(const char* s);
#else
int soundBgmObjectByName(const char* s);
#endif
Bgm* soundBgmSlotGet(int a);
void soundRoomPictureSwitch(void);
void soundRoomShuffleListBuild(void);
f32 easeValue(int mode, f32 a, f32 b, f32 c, f32 d);
f64 fn_80295CF0(f64 x);
void soundBgmStartInSlot(int a, const char* s, f32 v);
void soundSfxStart(const char* s, f32 v);

static inline f32 ease(f32 a, f32 b, int t) { int k = 4; return easeValue(k, a, b, t, k); }
static inline f32 ease2(f32 a, f32 b, int t, int k) { return easeValue(k, a, b, t, k); }
static inline f32 ease3(f32 a, f32 b, int t) { s16 k = 4; return easeValue(k, a, b, t, k); }
static inline void scrollTo(f32 to, s16 n) {
    lbl_804CC044->m14C = lbl_804CC044->m148;
    lbl_804CC044->m14E = to;
    lbl_804CC044->m152 = n;
    lbl_804CC044->m150 = n;
}

static inline void moved(void) {
    lbl_804CC044->m158 = 4;
    lbl_804CC044->m15A = lbl_804CC044->m154;
    lbl_804CC044->m15C = lbl_804CC044->m156;
    lbl_804CC044->m15E = lbl_804CC044->m162 + 0x16;
    lbl_804CC044->m160 = lbl_804CC044->m164 + (lbl_804CC044->m24 - lbl_804CC044->m14E) * 0x1C + 0xE;
}

static inline void nextModel(void) {
    lbl_804CC044->m1C++;
    if (lbl_804CC044->m1C > lbl_804CC044->n - 1) lbl_804CC044->m1C = 0;
    soundRoomPictureSwitch();
}

static inline void fadeBgm(int t) {
    Bgm* b = soundBgmSlotGet(0);
    if (b != 0 && b->v10() != 0) b->v24(t);
}

void soundTestInput(void) {
/*P*/
    u32 pr;
    u32 held;
    int old;
    void* save;
    int k;
    int t;
    int sel;
    int lim;
    int t2;
    f32 f;
/*E*/
    pr = lbl_804CB5B8->v48();
    held = lbl_804CB5B8->v3C();
    old = lbl_804CC044->m24;
    save = saveSystemBlockAddress();
    if (lbl_804CC044->m150 > 0) {
        lbl_804CC044->m150 = lbl_804CC044->m150 - 1;
        lbl_804CC044->m148 = easeValue(0, lbl_804CC044->m14C, lbl_804CC044->m14E,
                                         lbl_804CC044->m152 - lbl_804CC044->m150, lbl_804CC044->m152);
    }
    if (lbl_804CC044->m158 > 0) {
        lbl_804CC044->m158 = lbl_804CC044->m158 - 1;
        t = 4 - lbl_804CC044->m158;
        k = 4;
        lbl_804CC044->m154 = easeValue(k, lbl_804CC044->m15A, lbl_804CC044->m15E, t, k);
        lbl_804CC044->m156 = easeValue(k, lbl_804CC044->m15C, lbl_804CC044->m160, t, k);
    }
    lbl_804CC044->m16A = 0x80;
    if (lbl_804CC044->m28 != -1) {
        lbl_804CC044->m16C = lbl_804CC044->m16C - 4;
        if (lbl_804CC044->m16C < 0x72) lbl_804CC044->m16C = 0x72;
        lbl_804CC044->m16E = lbl_804CC044->m16E + 8;
        if (lbl_804CC044->m16E > 0xFF) lbl_804CC044->m16E = 0xFF;
    } else {
        lbl_804CC044->m16C = lbl_804CC044->m16C + 4;
        if (lbl_804CC044->m16C > lbl_804CC044->m164) lbl_804CC044->m16C = lbl_804CC044->m164;
        lbl_804CC044->m16E = lbl_804CC044->m16E - 0x10;
        if (lbl_804CC044->m16E < 0) lbl_804CC044->m16E = 0;
    }
    if (lbl_804CC044->m40 > lbl_804CC044->m42) {
        lbl_804CC044->m40 = lbl_804CC044->m40 - 0x18;
        if (lbl_804CC044->m40 < lbl_804CC044->m42) lbl_804CC044->m40 = lbl_804CC044->m42;
    }
    if (lbl_804CC044->m40 < lbl_804CC044->m42) {
        lbl_804CC044->m40 = lbl_804CC044->m40 + 0x18;
        if (lbl_804CC044->m40 > lbl_804CC044->m42) lbl_804CC044->m40 = lbl_804CC044->m42;
    }
    if (lbl_804CC044->m20 >= 0) {
        if (lbl_804CC044->m20 == 0) soundBgmStartInSlot(0, lbl_804CC044->e2[lbl_804CC044->m28].name, 100.0f);
        lbl_804CC044->m20 = lbl_804CC044->m20 - 1;
    }
    if (lbl_804CC044->m150 > 0) return;
    if (lbl_804CC044->m42 != 0) {
        if (pr & 0x400) {
            if (lbl_804CC044->m20 >= 0) return;
            if (saveSystemTestUnlockBit(save, soundCueIdFromName(lbl_804CC044->e2[lbl_804CC044->m24].name)) == 0) return;
            nextModel();
            if (soundBgmObjectByName(lbl_804CC044->e2[lbl_804CC044->m24].name) == 0) {
                soundRoomShuffleListBuild();
                sel = lbl_804CC044->m24;
                fadeBgm(100);
                lbl_804CC044->m20 = 10;
                lbl_804CC044->m28 = sel;
                return;
            }
        }
        if (pr & 0x10) {
            if (lbl_804CC044->m20 >= 0) return;
            if (lbl_804CC044->m30 == 0) return;
            nextModel();
            if (soundBgmObjectByName(lbl_804CC044->e2[lbl_804CC044->m34[lbl_804CC044->m2C]].name) == 0) {
                sel = lbl_804CC044->m34[lbl_804CC044->m2C];
                fadeBgm(100);
                lbl_804CC044->m20 = 10;
                lbl_804CC044->m28 = sel;
            }
            if (lbl_804CC044->m2C >= lbl_804CC044->m30 - 1) {
                soundRoomShuffleListBuild();
            } else {
                lbl_804CC044->m2C = lbl_804CC044->m2C + 1;
            }
        } else if (pr & 0x800) {
            if (lbl_804CC044->m28 != -1) {
                fadeBgm(0xFA);
                lbl_804CC044->m20 = -1;
                lbl_804CC044->m28 = -1;
                soundRoomShuffleListBuild();
            } else {
                soundSfxStart(lbl_8037340C + 0x71, 0.0f);
                nodeUnblock(lbl_804CC040);
            }
        } else if (pr & 0x1000) {
            lbl_804CC044->m42 = 0;
        } else if (held & 0x100001) {
            if (lbl_804CC044->m14E != 0) {
                t2 = lbl_804CC044->m14E - 7;
                if (t2 < 0) {
                    scrollTo(0, 4);
                } else {
                    scrollTo(t2, 4);
                }
            }
            lbl_804CC044->m24 = lbl_804CC044->m24 - 7;
            if (lbl_804CC044->m24 < 0) lbl_804CC044->m24 = 0;
            if (old != lbl_804CC044->m24) moved();
        } else if (held & 0x200002) {
            lim = lbl_804CC044->m10 - 7;
            if (lbl_804CC044->m14E != lim) {
                t2 = lbl_804CC044->m14E + 7;
                if (t2 > lim) {
                    scrollTo(lim, 4);
                } else {
                    scrollTo(t2, 4);
                }
            }
            lbl_804CC044->m24 = lbl_804CC044->m24 + 7;
            if (lbl_804CC044->m24 > lbl_804CC044->m10 - 1) lbl_804CC044->m24 = lbl_804CC044->m10 - 1;
            if (old != lbl_804CC044->m24) moved();
        } else {
            if (lbl_804CC044->m24 == 0) {
                if (pr & 0x800008) {
                    lbl_804CC044->m24 = lbl_804CC044->m10 - 1;
                    scrollTo(lbl_804CC044->m10 - 7, fn_80295CF0(lbl_804CC044->m10 * 4));
                }
            } else if (held & 0x800008) {
                lbl_804CC044->m24 = lbl_804CC044->m24 - 1;
                f = lbl_804CC044->m148;
                if ((f32)lbl_804CC044->m24 - f <= 1.0f && f > 0.0f) scrollTo(f - 1.0f, 4);
            }
            if (lbl_804CC044->m24 == lbl_804CC044->m10 - 1) {
                if (pr & 0x400004) {
                    lbl_804CC044->m24 = 0;
                    scrollTo(0, fn_80295CF0(lbl_804CC044->m10 * 4));
                }
            } else if (held & 0x400004) {
                lbl_804CC044->m24 = lbl_804CC044->m24 + 1;
                f = lbl_804CC044->m148;
                if ((f32)lbl_804CC044->m24 - f >= 5.0f && f < (f32)(lbl_804CC044->m10 - 7)) scrollTo(1.0f + f, 4);
            }
            if (old != lbl_804CC044->m24) moved();
        }
    } else {
        if ((pr & 0x400) || (pr & 0x200002)) {
            nextModel();
        } else if (pr & 0x100001) {
            lbl_804CC044->m1C = lbl_804CC044->m1C - 1;
            if (lbl_804CC044->m1C < 0) lbl_804CC044->m1C = lbl_804CC044->n - 1;
            soundRoomPictureSwitch();
        } else if ((pr & 0x800) || (pr & 0x1000) || (pr & 0x4000)) {
            lbl_804CC044->m42 = 0xFF;
        }
    }
}

}
