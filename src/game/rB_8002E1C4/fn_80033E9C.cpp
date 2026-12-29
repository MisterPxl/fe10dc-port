#include "game/names.h"
/* unitInfoCardPairPanelDraw: help window for a unit with its owner (frame, HP line, item icons, owner name and HP). The HP value of the head is a function-level local (vh) for its register rank. */
#include "game/rB_8002E1C4/types.h"

/* Help windows drawn over a unit. Each starts from the same inlined head:
 * background frame, HP line, then the item icons of the unit's skills. */

extern const char lbl_80361390[0x200];

struct VBase { u8 pad[0x44]; };
#if TARGET_PC
struct VObj : VBase {
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void draw(int x, int y, void* item) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, x, y, item); }
};
#else
struct VObj : VBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void draw(int x, int y, void* item);
};
#endif
struct WSub { u8 pad[8]; u8 b8; };
extern void* lbl_804CA4EC;
extern "C" {
extern VObj lbl_803E7290;
s16 unitEffectiveMaxHp(BUnit* p);                 /* max HP */
void unitInfoCardBackdropDraw(int x, int y, int w, int h); /* draw frame */
void gfxDepthAddScoped(f32 a);
void infoCardFrameDraw(int x, int y, int w, int h);
void gfxStateClearTextureScoped(void);
const char* messageTextResolve(const char* key);
void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, int c, int d, int e, const char* fmt, ...);
int unitStatusCountActiveSlots(void* list);
#if TARGET_PC
FE10_PROTO ptr32<void> unitStatusSlotKindAt(void* list, int i);
#else
void* unitStatusSlotKindAt(void* list, int i);
#endif
void unitInfoNamePlateDraw(BUnit* p, int a, int b, int c);
#if TARGET_PC
void windowFrameDrawThunk(int a, int x, int w, int h, int k, int d);
#else
void windowFrameDrawThunk(int a, int x, int w, int h, u8 k, int d);
#endif
void unitInfoCardHpRowDraw(BUnit* p, int x, int y, int dhp, int showItems);
void unitInfoCardSkillSpeedDraw(BUnit* p, int x, int y, const char* s);
void unitInfoCardBiorhythmIconDraw(int kind, int x, int y);
void unitInfoCardHpIconRowDraw(BUnit* p, int kind, int x, int y, int dhp);
s8 unitWeightBase(BUnit* p);
s8 unitWeightEffective(BUnit* p);
s16 unitEffectiveSpeed(BUnit* p);
u8 unitBiorhythmCategory(BUnit* p);
u8 biorhythmCategoryOf(BUnit* p, f32 bio);
f32 unitBiorhythmPeakPhase(BUnit* p);
f32 unitBiorhythmTroughPhase(BUnit* p);
f32 unitBiorhythmWaveAt(BUnit* p, s16 n);
void unitInfoCardBiorhythmDraw(u8 a, int b, int c, int d);
void unitInfoCardTransformGaugeDraw(BUnit* p, int a, int b, int c);
int unitItemUseGateWithPrecheck(BUnit* p, void* it);
int unitCanStealItem(BUnit* p, void* it);
int itemSlotRepairable(void* it);
void itemRowDrawInfoPanel(void* it, u8 c, int a, int b);
s8 unitEffectiveResistance(BUnit* p);
s8 unitLaguzResistance(BUnit* p);
s8 unitBaseResistance(BUnit* p);
int skillTableHasName(void* list, void* key);
void unitInfoStatBarDrawThunk(f32 x, f32 y, const char* s, int a, int b, int c, int d, int e);
void unitInfoLinkedPreviewBackgroundDraw(int x, int y, u8 k);
const char* personDisplayName(void* job);
int textWidthEscaped(const char* s, int n, f32 a);
void textDrawFormattedSimple(s16 x, s16 y, int c, const char* s, ...);
int captionPlateDraw(int x, int y);
void gfxStateBegin(void);
void gfxStateLoadTexture(void* tex, int a);
void gfxStateEnd(void);
}
#if TARGET_PC
#define WIN_FRAME(p, h) \
    unitInfoNamePlateDraw(p, 0, 0, 1); \
    windowFrameDrawThunk(0, 0x24, 0x108, h, ((WSub*)fe10_p32(p->xf4))->b8, 0x9a); \
    gfxDepthAddScoped((-1.0f)); \
    gfxStateClearTextureScoped();
#else
#define WIN_FRAME(p, h) \
    unitInfoNamePlateDraw(p, 0, 0, 1); \
    windowFrameDrawThunk(0, 0x24, 0x108, h, ((WSub*)p->xf4)->b8, 0x9a); \
    gfxDepthAddScoped((-1.0f)); \
    gfxStateClearTextureScoped();
#endif
#define WIN_HP(p, x, y) \
    infoCardFrameDraw(x + 0x1e, y + 0x12, 0xcc, 0xa0); \
    gfxStateClearTextureScoped(); \
    gfxDepthAddScoped((-1.0f)); \
    textDrawFormattedSized((1.0f), (0.0f), x + 0x28, y, 9, 1, 0, lbl_80361390 + 0x11c, messageTextResolve(lbl_80361390 + 0x11f)); \
    { int v = p->x114; textDrawFormattedSized((1.0f), (0.0f), x + 0x78, y, 1, 1, 0, lbl_80361390 + 0x125, v, unitEffectiveMaxHp(p)); } \
    gfxDepthAddScoped((1.0f));
#define WIN_ITEMS(p, y) \
    gfxDepthAddScoped((-1.0f)); \
    for (i = 0; i < unitStatusCountActiveSlots(&p->x110); i++) { \
        ((VObj*)&lbl_803E7290)->draw(0xd8, y, unitStatusSlotKindAt(&p->x110, i)); \
    } \
    gfxDepthAddScoped((1.0f));
#define WIN_HEAD(p, h) \
    WIN_FRAME(p, h) \
    WIN_HP(p, 0, 0x34) \
    WIN_ITEMS(p, 0x34)

extern "C" {
void unitInfoCardPairPanelDraw(BUnit* p) {
    int vh;
    int i;
    BUnit* o;
    int v;
    int d;

    WIN_FRAME(p, 0x7e)
    infoCardFrameDraw(0x1e, 0x34 + 0x12, 0xcc, 0xa0);
    gfxStateClearTextureScoped();
    gfxDepthAddScoped((-1.0f));
    textDrawFormattedSized((1.0f), (0.0f), 0x28, 0x34, 9, 1, 0, lbl_80361390 + 0x11c, messageTextResolve(lbl_80361390 + 0x11f));
    vh = p->x114;
    textDrawFormattedSized((1.0f), (0.0f), 0x78, 0x34, 1, 1, 0, lbl_80361390 + 0x125, vh, unitEffectiveMaxHp(p));
    gfxDepthAddScoped((1.0f));
    WIN_ITEMS(p, 0x34)
#if TARGET_PC
    o = (BUnit*)fe10_p32(*(u32*)p->padf8);   /* 0xF8: 32-bit unit slot (lwz) */
#else
    o = *(BUnit**)p->padf8;
#endif
#if TARGET_PC
    unitInfoLinkedPreviewBackgroundDraw(0x15, 0x50, ((WSub*)fe10_p32(o->xf4))->b8);
#else
    unitInfoLinkedPreviewBackgroundDraw(0x15, 0x50, ((WSub*)o->xf4)->b8);
#endif
    gfxDepthAddScoped((-1.0f));
    gfxStateClearTextureScoped();
    d = 0x84 - textWidthEscaped(personDisplayName(o->xec), -1, (1.0f)) / 2;
    textDrawFormattedSimple(d, 0x54, 6, personDisplayName(o->xec));
    ((VObj*)&lbl_803E7290)->draw(d - 0x18, 0x54, (void*)0x5a);
    infoCardFrameDraw(0x1e, 0x82, 0xcc, 0xa0);
    gfxStateClearTextureScoped();
    gfxDepthAddScoped((-1.0f));
    textDrawFormattedSized((1.0f), (0.0f), 0x28, 0x70, 9, 1, 0, lbl_80361390 + 0x11c, messageTextResolve(lbl_80361390 + 0x11f));
    v = o->x114;
    textDrawFormattedSized((1.0f), (0.0f), 0x78, 0x70, 1, 1, 0, lbl_80361390 + 0x125, v, unitEffectiveMaxHp(o));
    gfxDepthAddScoped((1.0f));
    WIN_ITEMS(o, 0x70)
}
}
