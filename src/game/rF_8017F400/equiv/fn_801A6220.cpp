#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
#pragma pool_strings on
extern "C" {
void StringPool(const char** p) {
    p[0] = "%7d"; p[1] = "%s%s %s%s"; p[2] = "MD_TOMAP"; p[3] = "MD_LEADER"; p[4] = "MD_CUR"; p[5] = "MD_RTN"; p[6] = "E_TutEvent"; p[7] = "MCTTUT00_0"; p[8] = "MCTTUT00_1"; p[9] = "MCTTUT00_2"; p[10] = "%3d"; p[11] = "%02d"; p[12] = ":"; p[13] = "%s"; p[14] = "MP_LV"; p[15] = "%2d"; p[16] = "MP_HP"; p[17] = "/%3d";
}
struct C4 { u8 r, g, b, a; };
struct TexH { u16 x0, x2; };
struct Vec3 { f32 x, y, z; };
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
struct ItemDef { u8 pad[0x16]; u16 x16; };
#if TARGET_PC
struct ItemRef { FE10_P32(ItemDef) d; };
#else
struct ItemRef { ItemDef* d; };
#endif
struct UDef { u8 pad[0xE1]; u8 xE1; };
#if TARGET_PC
struct Unit { u8 pad[0xEC]; FE10_P32(UDef) xEC; FE10_P32(void) xF0; u8 pF4[0xA]; s8 xFE; u8 pFF[0x15]; s8 x114; u8 p115[3]; u8 x118; };
#else
struct Unit { u8 pad[0xEC]; UDef* xEC; void* xF0; u8 pF4[0xA]; s8 xFE; u8 pFF[0x15]; s8 x114; u8 p115[3]; u8 x118; };
#endif
#if TARGET_PC
struct Sel { int x0; u8 p4[0x10]; FE10_P32(Unit) u; };
#else
struct Sel { int x0; u8 p4[0x10]; Unit* u; };
#endif
#if TARGET_PC
typedef struct OData { u8 pad[0xC]; FE10_P32(void) arch; u8 p10[0x310]; FE10_P32(Sel) x320; u8 p324[0x10]; FE10_P32(void) x334; u8 p338; u8 x339; } OData;
#else
typedef struct OData { u8 pad[0xC]; void* arch; u8 p10[0x310]; Sel* x320; u8 p324[0x10]; void* x334; u8 p338; u8 x339; } OData;
#endif
extern OData* lbl_804CB964;
extern u8 lbl_803E7290[];
extern char lbl_8036D22C[];
extern void drawAllLayersBlended(void* p);
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern void* tplGetEntry(void*, int);
extern const u8* textColourGet(int);
#if TARGET_PC
extern FE10_PROTO void tplEntryQuadDraw(void* a, int b, fe10_rgba, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_801BC88C(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12) tplEntryQuadDraw(a0, a1, *(const fe10_rgba*)(a2), a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)  /* FE10_PROTO */
#else
extern void tplEntryQuadDraw(void* a, int b, C4* c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
#endif
extern void windowFrameDrawFull(f32, f32, f32, f32);
extern void infoCardFrameDraw(int, int, int, int);
extern const char* personDisplayName(void*);
extern const char* recordDisplayName(void*);
extern int fn_80290DDC(char*, const char*, ...);
extern void textDrawFormattedSimple(s16, s16, int, const char*, ...);
extern int affinityIconIndex(u8);
extern const char* messageTextResolve(const char*);
extern s16 unitEffectiveMaxHp(Unit*);
extern ItemRef* unitEquippedWeaponSlot(Unit*);
extern const char* itemSlotNameText(ItemRef*);
extern Vec3 unitModelCardOffset(Unit*, f32);
extern void fn_80312654(void*, int, f32);
extern void fn_80312DB4(void*, Vec3*, Vec3*);
extern void fn_8031292C(void*, f32, f32, f32);
extern void fn_803128AC(void*, f32, f32, f32);
extern void fn_80312378(void*, void*, void*);
extern void fn_80312344(void*, void*);
extern void gActorSetAlpha(void*, u8);
extern void gActorSetAltAlpha(void*, int);
extern void gAnimClockAdvance(void*);
extern void gActorPoseUpdate(void*);
extern void unitModelHideListedParts(Unit*, void*);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void gfxDrawBegin(int);
#if TARGET_PC
extern void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
extern void drawStateCallbackSet(void (*)(void*), void*);
#endif
extern void gfxDrawEnd(void);
extern void modelGlowRender(int);

static inline void F(int tile, u8 a, int x, int y, f32 w, f32 h) {
    C4 c;
    C4 t;
    const u8* cp = textColourGet(1);
    c.r = cp[0]; c.g = cp[1]; c.b = cp[2]; c.a = a;
    TexH* q = *(TexH**)tplGetEntry(lbl_804CB964->arch, tile);
    f32 tw = q->x2;
    f32 th = q->x0;
    *(u32*)&t = *(u32*)&c;
    tplEntryQuadDraw(lbl_804CB964->arch, tile, &t, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
static inline void G(int tile, int x, int y, f32 sc) {
    C4 c;
    C4 t;
    const u8* cp = textColourGet(1);
    c.r = cp[0]; c.g = cp[1]; c.b = cp[2]; c.a = 0xFF;
    TexH* q = *(TexH**)tplGetEntry(lbl_804CB964->arch, tile);
    f32 tw = q->x2;
    f32 th = q->x0;
    *(u32*)&t = *(u32*)&c;
    tplEntryQuadDraw(lbl_804CB964->arch, tile, &t, 0x11, 0, x, y, tw * sc + x, th * sc + y, 0.0f, 0.0f, tw, th);
}

static inline u8 Cls(Unit* u) { u8 b = u->x118; if ((s8)b == -1) return u->xEC->xE1; return b; }
void jyokyoModelDraw(f32 x, f32 y) {
    char buf[0x40];
    u8 m0[0x30];
    u8 m1[0x30];
    u8 m2[0x30];
    u8 m3[0x30];
    u8 m4[0x30];
    u8 m5[0x30];
/*P*/
    int xi;
    void* def;
    int w;
    int h;
    int i;
    int yi;
    Unit* u;
    Sel* sel;
    ItemRef* it;
/*E*/
    sel = lbl_804CB964->x320;
    if (sel == 0) return;
    if (sel->u == 0) return;
    gfxDepthAddInState(-1.0f);
    xi = (int)x;
    yi = (int)(17.0f + y);
    {
    u16 tile = sel->x0 + 0xB;
    w = 0x150; h = 0x90;
    F(tile, 0xC4, xi, yi, w, h);
    }
    gfxDepthAddInState(-1.0f);
    windowFrameDrawFull(xi, yi, w, h);
    u = sel->u;
    def = u->xEC;
    gfxDepthAddInState(-1.0f);
    for (i = 0; i < 4; i++) infoCardFrameDraw(xi + 0xC, yi + 0x28 + i * 0x1C, 200, 160);
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    fn_80290DDC(buf, "%s", personDisplayName(def));
    textDrawFormattedSimple(xi + 0x2A, yi + 0x14, 1, buf);
    {
    ((IconFont*)lbl_803E7290)->draw(xi + 0x12, yi + 0x14, affinityIconIndex(Cls(u)));
    }
    gfxSelectScreenMatrix();
    fn_80290DDC(buf, "%s", recordDisplayName(u->xF0));
    textDrawFormattedSimple(xi + 0x12, yi + 0x30, 1, buf);
    textDrawFormattedSimple(xi + 0x12, yi + 0x4C, 9, messageTextResolve("MP_LV"));
    textDrawFormattedSimple(xi + 0x32, yi + 0x4C, 1, "%2d", u->xFE);
    textDrawFormattedSimple(xi + 0x56, yi + 0x4C, 9, messageTextResolve("MP_HP"));
    textDrawFormattedSimple(xi + 0x72, yi + 0x4C, 1, "%3d", u->x114);
    textDrawFormattedSimple(xi + 0x9E, yi + 0x4C, 0xC, "/%3d", unitEffectiveMaxHp(u));
    if (unitEquippedWeaponSlot(u)) {
        it = unitEquippedWeaponSlot(u);
        fn_80290DDC(buf, "%s", itemSlotNameText(it));
        textDrawFormattedSimple(xi + 0x2A, yi + 0x68, 1, buf);
        ((IconFont*)lbl_803E7290)->draw(xi + 0x12, yi + 0x68, (u8)(it->d ? it->d->x16 : 0) + 0x81);
    }
    {
    int y2;
    int x2;
    x2 = (int)(4.0f + x);
    y2 = (int)y;
    G(0xF, x2, y2, 1.0f);
    {
    int ww = 0x128, hh = 0x18;
    F(0x10, 0xFF, x2 + 0x10, y2, ww, hh);
    }
    G(0x11, x2 + 0x138, y2, 1.0f);
    gfxDepthAddInState(-1.0f);
    G(0x12, x2 + 0x10, y2 + 6, 1.0f);
    {
    Vec3 v = unitModelCardOffset(u, 1.0f);
    f32 fy, fx;
    fy = v.y;
    fn_80312654(m0, 0x7A, 0.0f);
    fn_80312DB4(m0, &v, &v);
    fx = v.x;
    fn_8031292C(m1, 4.0f, 4.0f, 4.0f);
    fn_80312654(m3, 0x78, 3.14159265f);
    fn_80312654(m4, 0x79, 0.5235988f);
    fn_80312654(m5, 0x78, 0.5235988f);
    fn_803128AC(m2, (f32)(x2 + 0x104) + fx, (f32)(y2 + 0x82) + fy, 120.0f);
    fn_80312378(m3, m1, m0);
    fn_80312378(m4, m0, m0);
    fn_80312378(m5, m0, m0);
    fn_80312378(m2, m0, m0);
    }
    }
    fn_80312344(m0, (u8*)lbl_804CB964->x334 + 0x10);
    gActorSetAlpha(lbl_804CB964->x334, lbl_804CB964->x339);
    gActorSetAltAlpha(lbl_804CB964->x334, 0xFF);
    gAnimClockAdvance(lbl_804CB964->x334);
    gActorPoseUpdate(lbl_804CB964->x334);
    unitModelHideListedParts(u, lbl_804CB964->x334);
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 120.0f, 1.0f);
    gfxStateLoadTexture(0, 0x410);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxDrawBegin(0xB);
    drawStateCallbackSet(drawAllLayersBlended, lbl_804CB964->x334);
    gfxDrawEnd();
    modelGlowRender(0x32);
    gfxDepthAddInState(5.0f);
}
}
