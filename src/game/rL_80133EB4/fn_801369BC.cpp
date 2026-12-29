#include "game/names.h"
#include "game/rL_80133EB4/types.h"
#pragma use_lmw_stmw off
struct Color { u8 r, g, b, a; };
struct Mat { u8 pad[0x25]; u8 x25; u8 pad26[2]; u16 x28; u8 pad2a; Color x2b; };
#if TARGET_PC
struct Obj { u8 pad[0x30]; FE10_P32(Mat) x30; };
#else
struct Obj { u8 pad[0x30]; Mat* x30; };
#endif
#if TARGET_PC
struct MM {
    u8 pad0[0x10];
    FE10_P32(void) x10;
    u8 pad14[0x54 - 0x14];
    u8 x54, x55, x56, x57;
    f32 x58, x5c;
    u8 x60, x61, x62, x63, x64, x65;
    Color x66;
    u8 pad6a[0x8A - 0x6A];
    char name[1];
};
#else
struct MM {
    u8 pad0[0x10];
    void* x10;
    u8 pad14[0x54 - 0x14];
    u8 x54, x55, x56, x57;
    f32 x58, x5c;
    u8 x60, x61, x62, x63, x64, x65;
    Color x66;
    u8 pad6a[0x8A - 0x6A];
    char name[1];
};
#endif
extern "C" {
extern const char lbl_803694D4[];
extern int fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(const char*);
#else
extern int residentSymbolFind(const char*);
#endif
extern u8* residentDataFindByName(const char*);
extern u8 bufReadU8(u8**);
extern u16 bufReadBE16(u8**);
extern Obj* postEffectCreate(int, void*);

static inline void SetC(MM* mm, Color c) { mm->x66 = c; }
static inline void SetM(Mat* m, Color c) { m->x2b = c; }
static inline Color Mk(u8 a, u8 b, u8 c, u8 d) { Color k; k.r = a; k.g = b; k.b = c; k.a = d; return k; }

static inline Color Mk2(u8 a, u8 b, u8 c, u8 d) { return Mk(a, b, c, d); }
static inline void SetM1(Obj* o, Color* c) { SetM(o->x30, *c); }
static inline void SetM2(Obj* o, Color* c) { SetM1(o, c); }
void sceneryLoadShader(MM* mm) {
    char path[0x40];
    u8* r;
    fn_80290DDC(path, lbl_803694D4 + 0xD0, mm->name);
    if (residentSymbolFind(path)) {
        r = residentDataFindByName(path);
        u8 ver = bufReadU8(&r);
        mm->x54 = bufReadU8(&r);
        mm->x55 = bufReadU8(&r);
        mm->x56 = bufReadU8(&r);
        mm->x57 = bufReadU8(&r);
        mm->x58 = bufReadU8(&r) / 100.0f;
        mm->x5c = (s16)bufReadBE16(&r) / 100.0f;
        mm->x64 = bufReadU8(&r);
        mm->x65 = bufReadU8(&r);
        {
            u8 a = bufReadU8(&r);
            u8 b = bufReadU8(&r);
            u8 c = bufReadU8(&r);
            u8 d = bufReadU8(&r);
            SetC(mm, Mk2(a, b, c, d));
        }
        if (ver >= 1) {
            mm->x60 = bufReadU8(&r);
            mm->x61 = bufReadU8(&r);
            mm->x62 = bufReadU8(&r);
            mm->x63 = bufReadU8(&r);
        }
        if (ver >= 2) {
            u8 id = bufReadU8(&r);
            u8 v = bufReadU8(&r);
            u8 w = bufReadU8(&r);
            u8 a = bufReadU8(&r);
            u8 b = bufReadU8(&r);
            u8 c = bufReadU8(&r);
            Color k = {a, b, c, 0xFF}; /* template at 0x804CDE8C (lbl_804CDE8F = its 0xFF) */
            if (id) {
                Obj* o = postEffectCreate((u8)(id - 1), mm->x10);
                o->x30->x25 = v;
                o->x30->x28 = w;
                SetM2(o, &k);
            }
        }
    }
}
}
