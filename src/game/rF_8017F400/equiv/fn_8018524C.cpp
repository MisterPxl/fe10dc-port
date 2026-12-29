#include "game/names.h"
/* r19: copied from wip/fn_8018524C.cpp; `sched` level (same instructions per basic block, order differs). */
/* near miss: 2 of 154 words. Case 0 wants li r0,0 before li r3,1. */
#include "game/rF_8017F400/types.h"
#pragma pool_strings on
extern "C" {
typedef struct BD { u8 pad[0x100]; int x100[9]; int n; } BD;
typedef struct BP { u8 pad[0x30]; int st; int t; int cur[5]; int x4c; int x50; s16 inc[1]; } BP;
#if TARGET_PC
class Pad { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
class Pad { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
#endif
extern Pad* lbl_804CB5B8;
extern int lbl_804CB910;
extern BD* achieveStateAddr(void);
extern int achievementWorthTotal(BD*);
extern int achievementWorthTotalWithExtra(BD*);
extern void nodeUnblock(void*);
extern void soundSfxStart(const char*, f32);
extern const char lbl_8036BC00[];
void achieveScreenUpdate(BP* p) {
    BD* d = achieveStateAddr();
    u32 held = lbl_804CB5B8->v48();
    switch (p->st) {
    case 0:
        p->st = 1;
        p->t = 0;
        lbl_804CB910 = 0;
        break;
    case 1: case 2: case 3: case 4: case 5:
        if (d->n == 0) { p->st = 6; p->t = 0; break; }
        if ((held & 0x400) || (held & 0x800)) {
            int i;
            for (i = 0; i < d->n; i++) p->cur[i] = d->x100[i];
            p->x4c = achievementWorthTotal(d);
            p->x50 = achievementWorthTotalWithExtra(d);
            p->st = 6;
            break;
        }
        {
        int k = p->st - 1;
        if (p->cur[k] >= d->x100[k]) {
            p->cur[k] = d->x100[k];
            p->t++;
            if (p->t >= 10) {
                if (k < d->n - 1) { p->st++; p->t = 0; lbl_804CB910 = 0; }
                else { p->st = 6; p->t = 0; }
            }
            break;
        }
        p->cur[k] += p->inc[k];
        if (p->cur[k] > d->x100[k]) p->cur[k] = d->x100[k];
        p->x4c += p->inc[k];
        if (p->x4c > achievementWorthTotal(d)) p->x4c = achievementWorthTotal(d);
        p->x50 += p->inc[k];
        if (p->x50 > achievementWorthTotalWithExtra(d)) p->x50 = achievementWorthTotalWithExtra(d);
        if (lbl_804CB910 == 0) soundSfxStart(lbl_8036BC00 + 0x30, 0.0f);
        lbl_804CB910 = (lbl_804CB910 + 1) % 4;
        }
        break;
    case 6:
        if ((held & 0x400) || (held & 0x800)) nodeUnblock(p);
        break;
    }
}
}
