#include "game/names.h"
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
void unitInfoCardHpIconRowDraw(BUnit* p, int kind, int x, int y, int dhp) {
    int hp;
    hp = dhp + p->x114;
    if (hp > unitEffectiveMaxHp(p)) hp = unitEffectiveMaxHp(p);
    if (hp < 0) hp = 0;
    unitInfoCardBackdropDraw(x + 0x16, y - 4, 0xde, 0x20);
    gfxDepthAddScoped((-1.0f));
    infoCardFrameDraw(x + 0x1e, y + 0x12, 0xcc, 0xa0);
    gfxStateClearTextureScoped();
    gfxDepthAddScoped((-1.0f));
    textDrawFormattedSized((1.0f), (0.0f), x + 0x28, y, 9, 1, 0, lbl_80361390 + 0x11c, messageTextResolve(lbl_80361390 + 0x11f));
    textDrawFormattedSized((1.0f), (0.0f), x + 0x78, y, 1, 1, 0, lbl_80361390 + 0x125, hp, unitEffectiveMaxHp(p));
    gfxDepthAddScoped((1.0f));
    unitInfoCardBiorhythmIconDraw(kind, x, y);
    gfxDepthAddScoped((1.0f));
}

void unitInfoCardHpPanelDraw(BUnit* p) {
    int i;
    unitInfoNamePlateDraw(p, 0, 0, 1);
#if TARGET_PC
    windowFrameDrawThunk(0, 0x24, 0x108, 0x36, ((WSub*)fe10_p32(p->xf4))->b8, 0x9a);
#else
    windowFrameDrawThunk(0, 0x24, 0x108, 0x36, ((WSub*)p->xf4)->b8, 0x9a);
#endif
    gfxDepthAddScoped((-1.0f));
    gfxStateClearTextureScoped();
    WIN_HP(p, 0, 0x34)
    WIN_ITEMS(p, 0x34)
}

void unitInfoCardHpPreviewPanelDraw(BUnit* p, int dhp) {
    int i;
    WIN_HEAD(p, 0x70)
    gfxStateClearTextureScoped();
    unitInfoCardHpRowDraw(p, 0, 0x6c, dhp, 1);
}

void unitInfoCardHpPreviewPlainDraw(BUnit* p, int dhp) {
    int i;
    WIN_HEAD(p, 0x70)
    gfxStateClearTextureScoped();
    unitInfoCardHpRowDraw(p, 0, 0x6c, dhp, 0);
}

void unitInfoCardHpPanelTwoRowsDraw(BUnit* p) {
    int i;
    WIN_HEAD(p, 0x70)
    gfxStateClearTextureScoped();
    unitInfoCardBackdropDraw(0x16, 0x68, 0xde, 0x20);
    gfxDepthAddScoped((-1.0f));
    infoCardFrameDraw(0x1e, 0x7e, 0xcc, 0xa0);
    gfxStateClearTextureScoped();
    gfxDepthAddScoped((-1.0f));
    textDrawFormattedSized((1.0f), (0.0f), 0x28, 0x6c, 9, 1, 0, lbl_80361390 + 0x11c, messageTextResolve(lbl_80361390 + 0x11f));
    { int v = p->x114; textDrawFormattedSized((1.0f), (0.0f), 0x78, 0x6c, 1, 1, 0, lbl_80361390 + 0x125, v, unitEffectiveMaxHp(p)); }
}

void unitInfoCardBuildPanelDraw(BUnit* p) {
    int i;
    WIN_HEAD(p, 0x56)
    gfxStateClearTextureScoped();
    textDrawFormattedSized((1.0f), (0.0f), 0x28, 0x50, 9, 1, 0, lbl_80361390 + 0x11c, messageTextResolve(lbl_80361390 + 0x190));
    textDrawFormattedSized((1.0f), (0.0f), 0x78, 0x50, 1, 1, 0, lbl_80361390 + 0x184, unitWeightBase(p));
}

void unitInfoCardWeightPanelDraw(BUnit* p) {
    int i;
    WIN_HEAD(p, 0x56)
    gfxStateClearTextureScoped();
    textDrawFormattedSized((1.0f), (0.0f), 0x28, 0x50, 9, 1, 0, lbl_80361390 + 0x11c, messageTextResolve(lbl_80361390 + 0x199));
    textDrawFormattedSized((1.0f), (0.0f), 0x78, 0x50, 1, 1, 0, lbl_80361390 + 0x184, unitWeightEffective(p));
}

void unitInfoCardSkillSpeedPanelDraw(BUnit* p, const char* key) {
    int i;
    WIN_HEAD(p, 0x94)
    unitInfoCardSkillSpeedDraw(p, 0, 0x50, messageTextResolve(key));
}

void unitInfoCardItemListPanelDraw(BUnit* p) {
    u8 buf[8];
    int y;
    int k;
    u8* bb;
    Item* it;

        Item* q;
    u8* b;
    int i;

    unitInfoNamePlateDraw(p, 0, 0, 0);
    it = p->arr1bc;
    b = buf;
    q = it;
    for (i = 0; i < 7; i++) {
        if (q->data == 0) break;
        *b = unitItemUseGateWithPrecheck(p, q->data);
        q++;
        b++;
    }
#if TARGET_PC
    windowFrameDrawThunk(0, 0x24, 0x108, i * 0x1c + 0x18, ((WSub*)fe10_p32(p->xf4))->b8, 0x9a);
#else
    windowFrameDrawThunk(0, 0x24, 0x108, i * 0x1c + 0x18, ((WSub*)p->xf4)->b8, 0x9a);
#endif
    gfxDepthAddScoped((-1.0f));
    bb = buf;
    y = 0x34;
    for (k = 0; k < 7;) {
        if (it == 0 || it->data == 0) break;
        itemRowDrawInfoPanel(it, *bb, 0x1c, y);
        k++;
        y += 0x1c;
        it++;
        bb++;

    }
}

void unitInfoCardItemListForUnitPanelDraw(BUnit* p, BUnit* o) {
    u8 buf[8];
    int y;
    int k;
    u8* bb;
    Item* it;

        Item* q;
    u8* b;
    int i;

    unitInfoNamePlateDraw(p, 0, 0, 1);
    it = p->arr1bc;
    b = buf;
    q = it;
    for (i = 0; i < 7; i++) {
        if (q->data == 0) break;
        *b = unitCanStealItem(o, q);
        q++;
        b++;
    }
#if TARGET_PC
    windowFrameDrawThunk(0, 0x24, 0x108, i * 0x1c + 0x18, ((WSub*)fe10_p32(p->xf4))->b8, 0x9a);
#else
    windowFrameDrawThunk(0, 0x24, 0x108, i * 0x1c + 0x18, ((WSub*)p->xf4)->b8, 0x9a);
#endif
    gfxDepthAddScoped((-1.0f));
    bb = buf;
    y = 0x34;
    for (k = 0; k < 7;) {
        if (it == 0 || it->data == 0) break;
        itemRowDrawInfoPanel(it, *bb, 0x1c, y);
        k++;
        y += 0x1c;
        it++;
        bb++;

    }
}

void unitInfoCardItemListFlagsPanelDraw(BUnit* p) {
    u8 buf[8];
    int y;
    int k;
    u8* bb;
    Item* it;

        Item* q;
    u8* b;
    int i;

    unitInfoNamePlateDraw(p, 0, 0, 1);
    it = p->arr1bc;
    b = buf;
    q = it;
    for (i = 0; i < 7; i++) {
        if (q->data == 0) break;
        *b = itemSlotRepairable(q);
        q++;
        b++;
    }
#if TARGET_PC
    windowFrameDrawThunk(0, 0x24, 0x108, i * 0x1c + 0x18, ((WSub*)fe10_p32(p->xf4))->b8, 0x9a);
#else
    windowFrameDrawThunk(0, 0x24, 0x108, i * 0x1c + 0x18, ((WSub*)p->xf4)->b8, 0x9a);
#endif
    gfxDepthAddScoped((-1.0f));
    bb = buf;
    y = 0x34;
    for (k = 0; k < 7;) {
        if (it == 0 || it->data == 0) break;
        itemRowDrawInfoPanel(it, *bb, 0x1c, y);
        k++;
        y += 0x1c;
        it++;
        bb++;

    }
}

void unitInfoCardWeightHitSpeedPanelDraw(BUnit* p, int v) {
    int i;
    WIN_HEAD(p, 0x6c)
    gfxStateClearTextureScoped();
    textDrawFormattedSized((1.0f), (0.0f), 0x28, 0x50, 1, 1, 0, lbl_80361390 + 0x1a0, messageTextResolve(lbl_80361390 + 0x199), unitWeightEffective(p));
    textDrawFormattedSized((1.0f), (0.0f), 0x92, 0x50, 1, 1, 0, lbl_80361390 + 0x1a0, messageTextResolve(lbl_80361390 + 0x1b0), v);
    textDrawFormattedSized((1.0f), (0.0f), 0x28, 0x6c, 1, 1, 0, lbl_80361390 + 0x1a0, messageTextResolve(lbl_80361390 + 0x13d), unitEffectiveSpeed(p));
}

void unitInfoCardHitPanelDraw(BUnit* p, int v) {
    int i;
    WIN_HEAD(p, 0x56)
    gfxStateClearTextureScoped();
    textDrawFormattedSized((1.0f), (0.0f), 0x28, 0x50, 1, 1, 0, lbl_80361390 + 0x1a0, messageTextResolve(lbl_80361390 + 0x1b0), v);
}

void unitInfoCardHpOnlyPanelDraw(BUnit* p) {
    int i;
    WIN_HEAD(p, 0x36)
    WIN_ITEMS(p, 0x34)
}

void unitInfoCardBiorhythmPanelDraw(BUnit* p) {
    WIN_FRAME(p, 0x70)
    unitInfoCardBiorhythmDraw(unitBiorhythmCategory(p), 0, 0x34, 0);
    gfxStateClearTextureScoped();
    f32 bio = unitBiorhythmWaveAt(p, unitBiorhythmPeakPhase(p));
    unitInfoCardBiorhythmDraw(biorhythmCategoryOf(p, bio), 0, 0x6c, 1);
}

void unitInfoCardBiorhythmTroughPanelDraw(BUnit* p) {
    WIN_FRAME(p, 0x70)
    unitInfoCardBiorhythmDraw(unitBiorhythmCategory(p), 0, 0x34, 0);
    gfxStateClearTextureScoped();
    f32 bio = unitBiorhythmWaveAt(p, unitBiorhythmTroughPhase(p));
    unitInfoCardBiorhythmDraw(biorhythmCategoryOf(p, bio), 0, 0x6c, 1);
}

void unitInfoCardTransformGaugePanelDraw(BUnit* p) {
    WIN_FRAME(p, 0x70)
    unitInfoCardTransformGaugeDraw(p, 0, 0x34, -1);
    gfxStateClearTextureScoped();
    unitInfoCardTransformGaugeDraw(p, 0, 0x6c, 0x1e);
}

void unitInfoCardHpPreviewRowDraw(BUnit* p, int dhp) {
    int i;
    WIN_HEAD(p, 0x70)
    gfxStateClearTextureScoped();
    unitInfoCardHpRowDraw(p, 0, 0x6c, dhp, 0);
}

void unitInfoCardHpBiorhythmPanelDraw(BUnit* p, int dhp) {
    int v;
    WIN_FRAME(p, 0x70)
    v = unitBiorhythmCategory(p);
    WIN_HP(p, 0, 0x34)
    unitInfoCardBiorhythmIconDraw(v, 0, 0x34);
    gfxStateClearTextureScoped();
    f32 bio = unitBiorhythmWaveAt(p, unitBiorhythmPeakPhase(p));
    unitInfoCardHpIconRowDraw(p, biorhythmCategoryOf(p, bio), 0, 0x6c, dhp);
}

void centeredCaptionStackDraw(int x, int y, const char* a, const char* b, const char* c) {
    int w = captionPlateDraw(x, y);
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    if (a) {
        const char* s = messageTextResolve(a);
        textDrawFormattedSimple(x + (w - textWidthEscaped(s, -1, (1.0f))) / 2, y + 0x16, 2, s);
    }
    if (b) {
        const char* s = messageTextResolve(b);
        textDrawFormattedSimple(x + (w - textWidthEscaped(s, -1, (1.0f))) / 2, y + 0x38, 8, s);
    }
    if (c) {
        c = messageTextResolve(c);
        textDrawFormattedSimple(x + (w - textWidthEscaped(c, -1, (1.0f))) / 2, y + 0x50, 8, c);
    }
}

}
