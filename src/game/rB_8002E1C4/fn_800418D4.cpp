#include "game/names.h"
#include "game/rB_8002E1C4/actwin.h"

/* window with a value at +8 and an arrow effect at +0xC */
#if TARGET_PC
class WinV {
public:
    u32 x0;
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void getPos(int* x, int* y, int* col) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, x, y, col); }
    int x8;
    FE10_P32(Effect) xc;
};
#else
class WinV {
public:
    u32 x0;
    virtual void getPos(int* x, int* y, int* col);
    int x8;
    Effect* xc;
};
#endif

#if TARGET_PC
struct BitUnit {
    u8 pad[0x112];
    u16 pad_c : 5;
    u16 x112_8 : 3;
    u16 pad_b : 8;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct BitUnit {
    u8 pad[0x112];
    u16 pad_b : 8;
    u16 x112_8 : 3;
    u16 pad_c : 5;
};
#endif
#if TARGET_PC
struct UnitF8 {
    u8 pad[0xf8];
    FE10_P32(MapUnit) xf8;
};
#else
struct UnitF8 {
    u8 pad[0xf8];
    MapUnit* xf8;
};
#endif

extern "C" {
void unitInfoCardItemListForUnitPanelDraw(MapUnit* u, MapUnit* v);
static inline void fn_80034294_u(MapUnit* u) { unitInfoCardItemListForUnitPanelDraw(u, lbl_803CA870.unit); }
int unitStaffHitRate(MapUnit* a, MapUnit* b);
void unitInfoCardResistanceHitPanelDraw(MapUnit* u, u8 v);
void unitInfoCardResistancePanelDraw(MapUnit* u, int a, int b);
void unitInfoCardHpPanelTwoRowsDraw(MapUnit* u);
void unitInfoCardHpBiorhythmPanelDraw(MapUnit* u, int v);
void unitInfoCardHpPreviewPanelDraw(MapUnit* u, int v);
void unitInfoCardItemListPanelDraw(MapUnit* u);
int unitWeightSpeedRate(MapUnit* a, MapUnit* b);
void unitInfoCardWeightHitSpeedPanelDraw(MapUnit* u, u8 v);
void unitInfoCardHpPanelDraw(MapUnit* u);
void frameCornerDrawB(int a, int b, int c);
void unitInfoCardPairPanelDraw(MapUnit* u);
void unitInfoCardSkillSpeedPanelDraw(MapUnit* u, const char* s);
void unitInfoCardBuildPanelDraw(MapUnit* u);
void unitInfoCardWeightPanelDraw(MapUnit* u);
extern char lbl_80379F08[0xe];
extern char lbl_80379F18[0xe];
extern char lbl_80379F28[0x10];

DRAW_FN(previewDispatchItemForUnit, fn_80034294_u)

#define CMP_FN(name, calcA, calcB) \
    void name(Win8* self, Ctx* c) \
    { \
        int x, y, col; \
        MapUnit* u; \
        u8 r; \
        if (c->x40 == 0) return; \
        self->getPos(&x, &y, &col); \
        gfxStateBegin(); \
        transformSetTranslateScale(x + 0x20, y + 0x30, 120.0f, 1.0f); \
        gfxSetAlphaScale(col); \
        gfxStateEnd(); \
        u = lbl_803CA870.unit; \
        r = calcA(u, armyUnitRecordFromIndex(c->x40)); \
        calcB(armyUnitRecordFromIndex(c->x40), r); \
        gfxStateBegin(); \
        gfxSetAlphaScale(0xff); \
        gfxStateEnd(); \
    }

CMP_FN(previewDispatchStaffHitRate, unitStaffHitRate, unitInfoCardResistanceHitPanelDraw)

#if TARGET_PC
extern int (*fe10_item_raises)(void*); /* fn_801C92D0.c */
u8* selectedItemSlotAddress(char*);
#endif
void previewDispatchResistance(Win8* self, Ctx* c)
{
    int x, y, col;
    self->x8->x30->flags |= 0x10;
    if (c->x40 == 0) return;
    self->getPos(&x, &y, &col);
    gfxStateBegin();
    transformSetTranslateScale(x + 0x20, y + 0x30, 120.0f, 1.0f);
    gfxSetAlphaScale(col);
    gfxStateEnd();
    {
        MapUnit* u = armyUnitRecordFromIndex(c->x40);
#if TARGET_PC   /* it raises another number, which this panel does not know */
        if (fe10_item_raises && fe10_item_raises(fe10_p32(*(u32*)selectedItemSlotAddress((char*)&lbl_803CA870)))) unitInfoCardHpPanelDraw(u);
        else
#endif
        unitInfoCardResistancePanelDraw(armyUnitRecordFromIndex(c->x40), 7, 7 - ((BitUnit*)u)->x112_8);
    }
    self->x8->x30->flags &= ~0x10;
    effectSetPosition(self->x8, x + 0xa4, y + 0xa6, 0.0f);
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
}

DRAW8_FN(previewDispatchHpBackdrop, unitInfoCardHpPanelTwoRowsDraw)

#define DRAWV_FN(name, body) \
    void name(WinV* self, Ctx* c) \
    { \
        int x, y, col; \
        self->xc->x30->flags |= 0x10; \
        if (c->x40 == 0) return; \
        self->getPos(&x, &y, &col); \
        gfxStateBegin(); \
        transformSetTranslateScale(x + 0x20, y + 0x30, 120.0f, 1.0f); \
        gfxSetAlphaScale(col); \
        gfxStateEnd(); \
        body(armyUnitRecordFromIndex(c->x40), self->x8); \
        self->xc->x30->flags &= ~0x10; \
        effectSetPosition(self->xc, x + 0xa4, y + 0x8a, 0.0f); \
        gfxStateBegin(); \
        gfxSetAlphaScale(0xff); \
        gfxStateEnd(); \
    }

DRAWV_FN(previewDispatchHpCategory, unitInfoCardHpBiorhythmPanelDraw)
DRAWV_FN(previewDispatchHpPreview, unitInfoCardHpPreviewPanelDraw)
DRAW_FN(previewDispatchItemList, unitInfoCardItemListPanelDraw)
CMP_FN(previewDispatchWeightHitSpeed, unitWeightSpeedRate, unitInfoCardWeightHitSpeedPanelDraw)

void previewDispatchH(Win8* self, Ctx* c)
{
    int x, y, col;
    if (c->x40 == 0) return;
    self->getPos(&x, &y, &col);
    gfxStateBegin();
    gfxSetAlphaScale(col);
    gfxStateEnd();
    gfxStateBegin();
    transformSetTranslateScale(x + 0x20, y + 0x30, 120.0f, 1.0f);
    gfxStateEnd();
    unitInfoCardHpPanelDraw(((UnitF8*)lbl_803CA870.unit)->xf8);
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
}

#define NOCOL
#define COL gfxSetAlphaScale(col);
#define PAIR_FN(name, calcA, y2, flag, y3, col3, calcB) \
    void name(Win8* self, Ctx* c) \
    { \
        int x, y, col; \
        if (c->x40 == 0) return; \
        self->getPos(&x, &y, &col); \
        gfxStateBegin(); \
        gfxSetAlphaScale(col); \
        gfxStateEnd(); \
        gfxStateBegin(); \
        transformSetTranslateScale(x + 0x20, y + 0x30, 120.0f, 1.0f); \
        gfxStateEnd(); \
        calcA; \
        gfxStateBegin(); \
        transformSetTranslateScale(x + 0x20, y + y2, 119.0f, 1.0f); \
        gfxStateEnd(); \
        frameCornerDrawB(0x76, 0, flag); \
        gfxStateBegin(); \
        transformSetTranslateScale(x + 0x20, y + y3, 120.0f, 1.0f); \
        col3 \
        gfxStateEnd(); \
        calcB; \
        gfxStateBegin(); \
        gfxSetAlphaScale(0xff); \
        gfxStateEnd(); \
    }

PAIR_FN(previewGiveTargetsSlot2CFrameDraw, unitInfoCardPairPanelDraw(lbl_803CA870.unit), 0xd2, 0, 0xea, COL,
        unitInfoCardSkillSpeedPanelDraw(armyUnitRecordFromIndex(c->x40), lbl_80379F08))
PAIR_FN(previewTakeTargetsSlot2CFrameDraw, unitInfoCardSkillSpeedPanelDraw(lbl_803CA870.unit, lbl_80379F18), 0xe8, 1, 0xfe, COL,
        unitInfoCardPairPanelDraw(armyUnitRecordFromIndex(c->x40)))
PAIR_FN(previewRescueTargetsSlot2CFrameDraw, unitInfoCardSkillSpeedPanelDraw(lbl_803CA870.unit, lbl_80379F28), 0xe8, 1, 0xfe, NOCOL,
        unitInfoCardHpPanelDraw(armyUnitRecordFromIndex(c->x40)))
PAIR_FN(previewDispatchBuildWeight, unitInfoCardBuildPanelDraw(lbl_803CA870.unit), 0xaa, 0, 0xc2, NOCOL,
        unitInfoCardWeightPanelDraw(armyUnitRecordFromIndex(c->x40)))
}
