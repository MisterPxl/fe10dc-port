#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
extern "C" {
int skillTableCapacityUsed(void*);
extern char lbl_80371B80[];
int soundSfxFindByName(const char*);
void soundSfxStopByName(const char*, f32);
void soundSfxStart(const char*, f32);
#if TARGET_PC
FE10_PROTO ptr32<void> unitSkillCapacityMax(void*);
#else
void* unitSkillCapacityMax(void*);
#endif
#if TARGET_PC
FE10_PROTO void capacityRingGaugeDrawThunk(i32arg, f32, f32, f32);
#else
void capacityRingGaugeDrawThunk(void*, f32, f32, f32);
#endif
#if TARGET_PC
class V { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } };
#else
class V { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); };
#endif
#if TARGET_PC
struct S48 { u8 p[0x40]; f32 a40; FE10_P32(u8) a44; };
#else
struct S48 { u8 p[0x40]; f32 a40; u8* a44; };
#endif
static inline void sfxLoop(const char* s) {
    if ((s8)soundSfxFindByName(s) < 0) soundSfxStart(s, 0.0f);
}
void capacityGaugeStep(V* o0, void* a) {
    S48* o = (S48*)o0;
    f32 c; f32 t;
    o0->v18(a);
    int n=skillTableCapacityUsed(o->a44 + 0x12c); c=*(const f32*)&o->a40; t=n;
    if (*(const f32*)&o->a40 < t) {
        o->a40 += 0.2f;
        if (o->a40 > t) o->a40 = t;
        sfxLoop(lbl_80371B80 + 0xb1);
    } else if (c > t) {
        o->a40 -= 0.2f;
        if (o->a40 < t) o->a40 = t;
        sfxLoop(lbl_80371B80 + 0xb1);
    } else {
        soundSfxStopByName(lbl_80371B80 + 0xb1, 0.0f);
    }
    {
        f32 z = o->a40;
        int x = 0x41; int y = 0x2c;
        capacityRingGaugeDrawThunk(unitSkillCapacityMax(o->a44), x, y, z);
    }
}
}
