#include "game/names.h"
/* exact since the round 21 regs review (was regs, 12 words, "float registers"). Helpers from ../fn_80272624.cpp, body from wip/fn_8027247C.cpp
   symcheck: (c) fixed. soundEnvStartWithArgAndLevels and soundEnvStartWithLevels take a fourth/third f32 (fade time, see rS_8023FD30/fn_8024F3FC.cpp) and the
   original passes 0.0f; the draft declared them without it, so f2 held pos->y at the call. wip/fn_8027247C.cpp still has that. */
/* Sound handle wrapper: slot id into soundEnvSlotGet's sound table. */
#include "game/rN_8025EEF0/calls.h"

#pragma use_lmw_stmw on

extern "C" {

#if TARGET_PC
class SndObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int isPlaying() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }   void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void stop(int a) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a); }  void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void setVol(f32 a, f32 b) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, a, b); } /* 0x38 */
};
#else
class SndObj {
public:
    virtual void v08(); virtual void v0C();
    virtual int isPlaying();   /* 0x10 */
    virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void stop(int a);  /* 0x24 */
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void setVol(f32 a, f32 b); /* 0x38 */
};
#endif

SndObj* soundEnvSlotGet(int id);

struct Vec3i { f32 x, y, z; };
struct VecW { u32 a, b, c; };
struct SndHandle {
    u8 m0;
    u8 id;
    u8 m2;
    f32 vol;
    Vec3i pos;
    int m14;
};

static inline SndObj* handleObj(SndHandle* h) {
    int id = (s8)h->id;
    if (id < 0) {
        return 0;
    }
    return soundEnvSlotGet(id);
}

static inline void handleInit(SndHandle* h) {
    Vec3i v;
    *(s8*)&h->m0 = -1;
    *(s8*)&h->id = -1;
    h->m2 = 0;
    *(int*)&v.x = 0;
    *(int*)&v.y = 0;
    *(int*)&v.z = 0;
    h->vol = 0.0f;
    h->pos = v;
    h->m14 = 0;
}










void fn_80312DB4(void* m, Vec3i* a, Vec3i* b);
#if TARGET_PC   /* mapShownPointWithHeight returns its struct by value on the host (arm64: registers / x8, not an out pointer) */
#ifndef FE10_SRET_fn_800622B8
#define FE10_SRET_fn_800622B8
struct fe10_ret_fn_800622B8 { f32 x, y, z; };
extern "C" fe10_ret_fn_800622B8 fe10_sret_fn_800622B8(void* p) FE10_ASM_SYM("fn_800622B8");
#define fn_800622B8(o, ...) ((void)(*(fe10_ret_fn_800622B8*)(o) = fe10_sret_fn_800622B8(__VA_ARGS__)))
#endif
#else
void mapShownPointWithHeight(void* out, void* p);
#endif
void fn_80313484(Vec3i* a, Vec3i* b, Vec3i* out);
f32 fn_80313508(Vec3i* v);
f32 lerpFloat(f32 a, f32 b, f32 c, f32 d);
extern u8 lbl_803CAB38[];

#if TARGET_PC
class Snd3D : public SndObj {
public:
    void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void v5C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); }
    void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); } void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); } void v6C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); }
    void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void v7C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); } void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); } void v84() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); } void v88() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); }
    void v8C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); } void v90() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); } void v94() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94); } void v98() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x98); } void v9C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x9C); }
    void vA0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA0); } void vA4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA4); } void vA8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA8); } void vAC() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xAC); }
    void setPos(Vec3i* p) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xB0, p); } /* 0xB0 */
};
#else
class Snd3D : public SndObj {
public:
    virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60();
    virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88();
    virtual void v8C(); virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C();
    virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC();
    virtual void setPos(Vec3i* p); /* 0xB0 */
};
#endif





#if TARGET_PC
FE10_PROTO u8 soundEnvStartWithArgAndLevels(p32arg, Vec3i* pos, f32 v, f32 ms);
FE10_PROTO u8 soundEnvStartWithLevels(p32arg, f32 v, f32 ms);
#else
u8 soundEnvStartWithArgAndLevels(int id, Vec3i* pos, f32 v, f32 ms);
u8 soundEnvStartWithLevels(int id, f32 v, f32 ms);
#endif

#pragma push
#pragma use_lmw_stmw off
void sceneryEntrySoundStart(SndHandle* h, int mode, int id, int b, Vec3i* pos, f32 vol) {
    SndObj* o = handleObj(h);
    if (o != 0 && o->isPlaying() != 0) {
        o->stop(0);
    }
    handleInit(h);
    switch (mode) {
    case 1: {
        Vec3i t;
        f32 z, y, x;
        x = pos->x;
        y = pos->y;
        z = pos->z;
        t.x = x;
        t.y = y;
        t.z = z;
        h->id = soundEnvStartWithArgAndLevels(id, &t, vol, 0.0f);
        break;
    }
    case 4: {
        Vec3i t;
        f32 z, y, x;
        x = pos->x;
        y = pos->y;
        z = pos->z;
        t.x = x;
        t.y = y;
        t.z = z;
        h->id = soundEnvStartWithArgAndLevels(id, &t, vol, 0.0f);
        break;
    }
    case 3:
        h->id = soundEnvStartWithLevels(id, vol, 0.0f);
        break;
    }
    {
        f32 z, y, x;
        x = pos->x;
        y = pos->y;
        z = pos->z;
        h->m0 = mode;
        h->pos.x = x;
        h->pos.y = y;
        h->pos.z = z;
    }
    h->m2 = b;
    h->vol = vol;
}
#pragma pop



}
