#include "game/names.h"
/* r19: copied from wip/fn_801C336C.cpp; `sched` level (same instructions per basic block, order differs). */
#include "game/rF_8017F400/drawinl.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
class IconFont {
public:
    u8 pad[0x44];
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void draw(int x, int y, int id) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, x, y, id); }
};
#else
class IconFont {
public:
    u8 pad[0x44];
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void draw(int x, int y, int id);
};
#endif
struct Item { u8 pad[0x1E]; u8 x1E; u8 x1F; };
#if TARGET_PC
struct Slot { FE10_P32(Item) x0; u8 p4; u8 b0 : 1; u8 b1 : 1; u8 x5_0 : 6; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Slot { Item* x0; u8 p4; u8 x5_0 : 6; u8 b1 : 1; u8 b0 : 1; };
#endif
#if TARGET_PC
struct Pn { u8 p0[0x24]; f32 x24, x28; u8 p2C[0x18]; FE10_P32(u8) x44; };
#else
struct Pn { u8 p0[0x24]; f32 x24, x28; u8 p2C[0x18]; u8* x44; };
#endif
#if TARGET_PC
struct Pn2 { u8 p0[0x2C]; FE10_P32(Slot) s; };
#else
struct Pn2 { u8 p0[0x2C]; Slot* s; };
#endif
extern u8 lbl_803E7290[];
extern u8 lbl_803E72D8[];
extern char lbl_8036E118[];
#if TARGET_PC
extern FE10_PROTO ptr32<const char> unitSkillCapacityMax(u8*);
#else
extern const char* unitSkillCapacityMax(u8*);
#endif
extern int skillTableCapacityUsed(u8*);
#if TARGET_PC
extern FE10_PROTO void capacityRingGaugeDraw(ptr32<const void>, f32, f32, f32);
#else
extern void capacityRingGaugeDraw(const char*, f32, f32, f32);
#endif
extern const char* skillGetName(Item*);

static inline void T1(int col, u8 a, int tile, u32 fl, f32 x, f32 y, f32 sc) { TileF(col, a, tile, fl, x, y, sc); }
static inline void T2(int col, u8 a, int tile, u32 fl, f32 x, f32 y, f32 sc) { T1(col, a, tile, fl, x, y, sc); }
static inline void S1(int col, u8 a, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) { Sprite(col, a, tile, fl, x, y, w, h); }
static inline void Row(f32 x0, f32 x1, f32 x2, f32 ry) {
    T2(1, 0xA0, 9, 0, 12.0f + x0, 19.0f + ry, 1.0f);
    S1(1, 0xA0, 0xA, 0, 3.0f + x1, 19.0f + ry, 171.0f, 8.0f);
    TileF(1, 0xA0, 0xB, 0, x2 + 171.0f, 19.0f + ry, 1.0f);
}
void unitInfoCapacityPanelDraw(Pn* p) {
/*P*/
    Slot* v;
    Pn* q;
    int ofs;
    int i;
    u8* u;
    f32 y0;
    f32 ry2;
    f32 sw;
    f32 h0;
    f32 x0;
    f32 xa;
    f32 x2;
    f32 ry;
    f32 x;
    f32 y;
    f32 x1;
    f32 ya;
/*E*/
    x = p->x24;
    y = p->x28;
    u = p->x44;
    SetScale(-1.0f);
    {
    TexH** t = (TexH**)tplGetEntry(lbl_804CB588, 0x1C);
    u16 w = (*t)->x2;
    u16 h = (*t)->x0;
    if (widescreenFlagGet()) sw = 0.764f * w; else sw = w;
    h0 = h;
    }
    Sprite(1, 0xFF, 0x1C, 0, (182.0f + x) - 0.5f * sw, 12.0f + y, sw, h0);
    {
    const char* s = unitSkillCapacityMax(u);
    capacityRingGaugeDraw(s, 20.0f + x, 32.0f + y, skillTableCapacityUsed(u + 0x12C));
    }
    {
    x0 = 152.0f + x;
    y0 = 34.0f + y;
    x1 = 12.0f + x0;
    x2 = 3.0f + x1;
    for (i = 0; i < 6; i++) {
        ry = y0 + (f32)(i * 0x20);
        Row(x0, x1, x2, ry);
    }
    }
    SetScale(-1.0f);
    FontReset();
    {
    xa = 144.0f + x;
    ya = 34.0f + y;
    q = p;
    ofs = 0;
    for (i = 0; i < 6; i++, q = (Pn*)((u8*)q + 4)) {
        ry2 = ya + (f32)ofs;
        v = ((Pn2*)q)->s;
        if (v) {
            if (*((u8*)v + 5) & 1) {
                f32 ix;
                if (widescreenFlagGet()) ix = 3.0f + xa; else ix = xa;
                ((IconFont*)lbl_803E7290)->draw((int)ix, (int)(2.0f + ry2), 0x59);
            }
            ((IconFont*)lbl_803E72D8)->draw((int)(25.0f + xa), (int)ry2, v->x0->x1F);
            FontReset();
            textDrawFormattedSized(1.0f, 0.0f, 60.0f + xa, 2.0f + ry2, 1, 1, 0, skillGetName(v->x0));
            {
            int b = v->b1;
            if (b ? 0 : v->x0->x1E) {
                textDrawFormattedSized(1.0f, 0.0f, 166.0f + xa, 2.0f + ry2, 1, 1, 0, lbl_8036E118 + 0x175, b ? 0 : v->x0->x1E);
            }
            }
            ofs += 0x20;
        }
    }
    }
    SetScale(2.0f);
}
}
