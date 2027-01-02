#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rE_800E5DE4/mapunit.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration at normal tempo in turbo */
#endif
#pragma auto_inline off
#if TARGET_PC
typedef struct UBits {
    u16 f : 1;
    u16 e : 3;
    u16 c : 3;
    u16 b : 3;
    u16 d : 3;
    u16 a : 3;
} UBits;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct UBits {
    u16 a : 3;
    u16 d : 3;
    u16 b : 3;
    u16 c : 3;
    u16 e : 3;
    u16 f : 1;
} UBits;
#endif
#if TARGET_PC
/* host: Wii bit-field order (b is bit 27 of the second options word: `lwz 4; extrwi 1,4`);
   the 5-bit run does not fill its u32, so tools/port/bitfix.py left it (same as unitHpBarDraw) */
typedef struct GF { u32 a; u32 lo : 27; u32 b : 1; u32 pad : 4; } GF;
#else
typedef struct GF { u32 a; u32 pad : 4; u32 b : 1; } GF;
#endif
#if TARGET_PC
/* alignas: clang puts members of a derived struct into the base's tail padding (0x115), MWCC after it (0x118) */
struct MU2 : MapUnit { alignas(4) u8 pad118[0x14]; u8 skill[4]; };   /* skill 0x12C, as Unit (rH unit.h) */
#else
struct MU2 : MapUnit { u8 pad118[0x14]; u8 skill[4]; };
#endif
struct KBase { u8 pad[0x44]; };
#if TARGET_PC
class KVt : public KBase {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void vC() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void draw(int a0, int a1, int a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); }
};
#else
class KVt : public KBase {
public:
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void draw(int, int, int);
};
#endif
extern "C" {
extern u8 lbl_804CB73D;
extern u8 lbl_804CB741;
extern u8 lbl_803CAB38[];
extern u8 lbl_803E7290[];
extern void* lbl_804CA4F8;
extern void* lbl_804CA4FC;
extern void* lbl_804CA4D8;
extern void* lbl_804CA4E8;
extern void* lbl_804CA4EC;
extern void* lbl_804CA650;
extern GF* gameDataSettingsPtr(void*);
extern int skillTableHasName(void*, void*);
extern s8 unitGetTransformGauge(MapUnit*);
extern u32 gameTimeCounterGet(void);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(u8);
extern void gfxResetState(void);

void unitStatusIconCycleDraw(MU2* m) {
#if TARGET_PC
    fe10_menu_begin(m, m->tbl, FE10_UNIT_STATUS);
#endif
    if (lbl_804CB73D && gameDataSettingsPtr(lbl_803CAB38)->b != 1 && (m->flags & 0x40)) {
        s16 list[0x20];
        s16 n = 0;
        Vec p = *(Vec*)&m->f1C;
        if ((u32)m->flags2 & 2) list[n++] = 0x5A;
        if (m->unkF4->unk8 == 1) {
            if (skillTableHasName(m->skill, lbl_804CA4F8)) list[n++] = 0x5E;
            if (skillTableHasName(m->skill, lbl_804CA4FC)) list[n++] = 0x5E;
            if (skillTableHasName(m->skill, lbl_804CA4D8)) list[n++] = 0x5E;
        }
        if (skillTableHasName(m->skill, lbl_804CA4E8) && !skillTableHasName(m->skill, lbl_804CA4EC)) {
            if (unitGetTransformGauge((MapUnit*)m) >= 0x1E) {
                list[n++] = 0x5F;
            } else if (skillTableHasName(m->skill, lbl_804CA650)) {
                list[n++] = 0x60;
            }
        }
        if (((UBits*)m->unk110)->a) list[n++] = 0x1A;
        if (((UBits*)m->unk110)->b) list[n++] = 0x1B;
        if (((UBits*)m->unk110)->c) list[n++] = 0x1C;
        if (((UBits*)m->unk110)->d) list[n++] = 0x1D;
        if (((UBits*)m->unk110)->e) list[n++] = 0x1E;
        if (((UBits*)m->unk110)->f) list[n++] = 0x1F;
        if (n > 0) {
            list[n++] = 0;
            gameTimeCounterGet();
#if TARGET_PC
            s16 icon = list[((u32)fe10_calm_frames() >> 6) % n];
#else
            s16 icon = list[(gameTimeCounterGet() >> 6) % n];
#endif
            if (icon) {
                u8 a = m->unk33 * lbl_804CB741 / 255;
                if (a) {
                    gfxStateBegin();
                    transformSetTranslateScale(p.x, p.y, 980.0f, 1.0f);
                    gfxSetAlphaScale(a);
                    gfxStateEnd();
                    ((KVt*)lbl_803E7290)->draw(0, -0x14, icon);
                    gfxResetState();
                }
            }
        }
        if ((u32)m->flags2 & 0x800) {
#if TARGET_PC
            if ((fe10_calm_frames() & 0x1F) < 0x14) {
#else
            if ((gameTimeCounterGet() & 0x1F) < 0x14) {
#endif
                gfxStateBegin();
                transformSetTranslateScale(p.x, p.y, 980.0f, 1.0f);
                gfxStateEnd();
                ((KVt*)lbl_803E7290)->draw(-0xC, -0x18, 0x5C);
            }
        }
    }
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
