#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rF_8017F400/drawinl.h"
#pragma auto_inline off
#pragma pool_strings on
extern "C" {
void StringPool(const char** p) {
    p[0] = "EID_FLAG1";
    p[1] = "EID_ARROW1";
    p[2] = "EID_BIORHYTHM_P";
    p[3] = "SFX_SYS_INFO_WINDOW_OPEN1";
    p[4] = "";
    p[5] = "SFX_SYS_CANCEL1";
    p[6] = "SFX_SYS_INFO_WINDOW_SELECT1";
    p[7] = "SFX_SYS_INFO_WINDOW_UNIT_SELECT1";
    p[8] = "\x83""_\x83""~\x81""[";
    p[9] = "%d";
    p[10] = "%s%s %s%s %s%s %s%s ";
    p[11] = "MD_PAGE";
    p[12] = "MD_HLP";
    p[13] = "MD_RTN";
    p[14] = "MD_NXTCHA";
    p[15] = "MD_LNKCHA";
    p[16] = "MP_LV";
    p[17] = "MP_EX";
    p[18] = "\x81""|\x81""|";
    p[19] = "MP_HP";
    p[20] = "\x81""^";
    p[21] = "MP_ATK";
    p[22] = "MP_ATSPD";
    p[23] = "MP_HIT";
    p[24] = "MP_AVO";
    p[25] = "MP_CRIT";
    p[26] = "MP_CAVO";
    p[27] = "MP_RNG";
    p[28] = "MP_SFX";
    p[29] = "%d\x81""|%d";
    p[30] = "MP_STR";
    p[31] = "MP_MPOW";
    p[32] = "MP_TECH";
    p[33] = "MP_QUICK";
    p[34] = "MP_LUCK";
    p[35] = "MP_DEF";
    p[36] = "MP_MDEF";
    p[37] = "%3d >>";
    p[38] = "%3d";
    p[39] = "%2d";
    p[40] = "MP_BUILD";
    p[41] = "MP_WGT";
    p[42] = "MP_IDO";
    p[43] = "MP_DIV";
    p[44] = "MP_RACE";
    p[45] = "MRACE_HUM";
    p[46] = "MRACE_ANI";
    p[47] = "MRACE_???";
    p[48] = "MP_LINK";
    p[49] = "MP_COND";
    p[50] = "MP_POISON";
    p[51] = "%s %d";
    p[52] = "MP_SLEEP";
    p[53] = "MP_SILENCE";
    p[54] = "MP_SHOCK";
    p[55] = "MP_PARALYZE";
    p[56] = "MP_STONE";
    p[57] = "-";
    p[58] = "--";
    p[59] = "/";
    p[60] = "MD_SPT";
    p[61] = "+%d";
    p[62] = "MP_GUARD";
    p[63] = "MD_BOND_B";
    p[64] = "MD_BELONG";
    p[65] = "\x81""\x9A"" ";
    p[66] = "MD_DIRECTION";
    p[67] = "MD_COMMANDER";
    p[68] = "MD_BOND";
    p[69] = "MD_BIO_BEST";
    p[70] = "MD_BIO_WORST";
    p[71] = "MD_BIO_GOOD";
    p[72] = "MD_BIO_BAD";
    p[73] = "MD_BIO_NORMAL";
    p[74] = "SFX_SYS_INFO_WINDOW_MOVE1";
    p[75] = "_en";
    p[76] = "_w";
}
typedef struct C4 { union { u32 v; struct { u8 r, g, b, a; } c; } u; } C4;
struct C5 { union { u32 v; struct { u8 r, g, b, a; } c; } u; C5(u32 x) { u.v = x; } C5(u32 x, u8 a) { u.v = x; u.c.a = a; } };
extern void gfxSetVertexColours(C5, C5, C5, C5);
extern void* effectSetPosition(void*, f32, f32, f32);
extern void unitInfoTopPanelDraw(u8*);
extern void unitInfoPagesDraw(u8*);
extern const char* controlGlyphBar(void);
extern const char* controlGlyphB(void);
extern const char* controlGlyphY(void);
extern const char* controlGlyphMinus(void);
extern const char* controlGlyphA(void);

void textDrawWithShadow(const char* s, int col, int a, int top) {
    if (s != 0) {
        if (a != 0) {
            gfxStateBegin();
            gfxStateLoadTexture(0, 0x12);
            gfxStateEnd();
            gfxDrawBegin(3);
            gfxSetQuadCorner0(0.0f, 390.0f, 0.0f, 0.0f);
            gfxSetQuadCorner1(608.0f, 420.0f, 0.0f, 0.0f);
            gfxSetVertexColours(C5(0), C5(0), C5(0, a), C5(0, a));
            drawStateQuadFinish(0);
            gfxDrawEnd();
            gfxDrawBegin(3);
            gfxSetQuadCorner0(0.0f, 420.0f, 0.0f, 0.0f);
            gfxSetQuadCorner1(608.0f, 450.0f, 0.0f, 0.0f);
            gfxSetVertexColours(C5(0, a), C5(0, a), C5(0), C5(0));
            drawStateQuadFinish(0);
            gfxDrawEnd();
        }
        SetScale(-1.0f);
        FontReset();
        {
        s16 x;
        if (top != 0) x = 0x18;
        else x = 0x130 - textWidthEscaped(s, -1, 0.75f) / 2;
        gfxDrawBegin(5);
        gfxSetQuadPos(x, 412.0f);
        gfxSetColourPacked(*(GXColor2*)textColourGet(1));
        gfxSetAlpha(col);
        gfxSetQuadCorner1Y(0.75f);
        gfxAppendText(s);
        gfxDrawEnd();
        }
        SetScale(1.0f);
    }
}

void unitInfoWindowDraw(void* proc) {
    if (proc != 0) {
#if TARGET_PC
        u8* d = ((u8*)fe10_p32(*(u32*)((u8*)proc + 0x30)));
#else
        u8* d = *(u8**)((u8*)proc + 0x30);
#endif
        f32 sl[2];
#if TARGET_PC
        *(u8*)(((u8*)fe10_p32(*(u32*)(((u8*)fe10_p32(*(u32*)(d + 0x68))) + 0x30))) + 0x10) = 0;
#else
        *(u8*)(*(u8**)(*(u8**)(d + 0x68) + 0x30) + 0x10) = 0;
#endif
        {
        int i;
        for (i = 0; i < 2; i++) {
            f32* v = (f32*)(d + 0x58);
            v[2 + i] -= 0.15f;
            v[i] += v[2 + i];
            if (v[i] < 0.0f) { v[i] = 0.0f; v[2 + i] = 0.0f; }
            if (v[i] > 100.0f) v[i] = 100.0f;
            if (v[i] > 14.0f) sl[i] = 14.0f; else sl[i] = v[i];
        }
        }
#if TARGET_PC
        effectSetPosition(((void*)fe10_p32(*(u32*)(d + 0x50))), 18.0f - sl[0], 287.0f, 0.0f);
#else
        effectSetPosition(*(void**)(d + 0x50), 18.0f - sl[0], 287.0f, 0.0f);
#endif
#if TARGET_PC
        effectSetPosition(((void*)fe10_p32(*(u32*)(d + 0x54))), 590.0f + sl[1], 287.0f, 0.0f);
#else
        effectSetPosition(*(void**)(d + 0x54), 590.0f + sl[1], 287.0f, 0.0f);
#endif
#if TARGET_PC
        void* unit = fe10_p32(*(u32*)(d + 0x44));
        fe10_menu_begin(d, unit, FE10_STATUS_HEADER);
#endif
        unitInfoTopPanelDraw(d);
#if TARGET_PC
        fe10_menu_end();
        fe10_status_page_begin(d, unit, d[0xA]);
#endif
        unitInfoPagesDraw(d);
#if TARGET_PC
        fe10_menu_end();
        fe10_menu_begin(d, unit, FE10_STATUS_FOOTER);
#endif
        gfxStateBegin();
        gfxSetAlphaScale(*(u8*)(d + 0x14));
        transformSetTranslateScale(0.0f, 0.0f, 160.0f, 1.0f);
        gfxStateEnd();
        {
        char buf[0x80];
        fn_80290DDC(buf, "%s%s %s%s %s%s %s%s ", controlGlyphMinus(), messageTextResolve("MD_PAGE"), controlGlyphY(), messageTextResolve("MD_HLP"), controlGlyphB(), messageTextResolve("MD_RTN"), controlGlyphBar(), messageTextResolve("MD_NXTCHA"));
#if TARGET_PC
        if (*(int*)(((u8*)fe10_p32(*(u32*)(d + 0x44))) + 0xF8) != 0)
#else
        if (*(int*)(*(u8**)(d + 0x44) + 0xF8) != 0)
#endif
        {
            fn_80291110(buf, controlGlyphA());
            fn_80291110(buf, messageTextResolve("MD_LNKCHA"));
        }
        textDrawWithShadow(buf, 0xFF, 0, 0);
        }
        gfxStateBegin();
        gfxSetAlphaScale(0xFF);
        gfxStateEnd();
#if TARGET_PC
        fe10_menu_end();
#endif
    }
}


typedef struct RNode { u8 pad[0x64]; GXColor2 col; } RNode;
#if TARGET_PC
typedef struct RMdl { u8 pad[0x30]; FE10_P32(RNode) n; } RMdl;
#else
typedef struct RMdl { u8 pad[0x30]; RNode* n; } RMdl;
#endif
typedef struct Rect16s { s16 x, y, w, h; } Rect16s;
extern u8 lbl_803C8E80[];
extern s8 lbl_804CB9D8;
extern Rect16s lbl_804CB9E0;
extern void* battleUnitSecondSlotPtr(void*);
extern void** battleUnitUsableWeaponSlotOrDefault(void*);
extern int unitCanUseWeaponItem(void*, void*);
extern void unitInfoScissorSetRect(void* p, void* arg);
#if TARGET_PC
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
extern void gfxSetStateCallback(void*, Rect16s*);
#endif
extern void gfxClearStateCallback(void);
extern void faceDrawWithMouthAndEyes(int, int, int, void*);
extern void biorhythmThresholdsScaled(f32*, f32);
extern f32 unitBiorhythmValue(void*);
extern const char* personDisplayName(void*);
extern const char* recordDisplayName(void*);
extern u32 unitGetExperience(void*);
extern int unitEffectiveMaxHp(void*);
extern u32 itemMaxRangeWithSkill(void*, void*);
extern u32 itemMinRangeBase(void*, void*);
extern void unitInfoBattleValueDraw(const char* name, int a, int b, int mode, f32 x, f32 y);
extern void unitInfoWeaponEffectIconsDraw(const char* name, void* p, f32 x, f32 y);
void unitInfoBattleValueDraw(const char* name, int a, int b, int mode, f32 x, f32 y);
extern void unitInfoWeaponEffectIconsDraw(const char* name, void* p, f32 x, f32 y);
static inline void TileC(int tile, GXColor2 c, u32 fl, f32 x, f32 y, f32 sc) {
    TexH** t = (TexH**)tplGetEntry(lbl_804CB588, tile);
    f32 w = (*t)->x2;
    f32 h = (*t)->x0;
    DrawC(lbl_804CB588, tile, c, fl, x, y, w * sc, h * sc);
}
static inline void MdlCol(RMdl* m, GXColor2 c) { m->n->col = c; }
static inline void TextW(f32 x, f32 y, int col, const char* s) {
    TextCol(s, x, y, col);
}
static inline BOOL Chk(void* b) {
    BOOL r = 0;
#if TARGET_PC   /* battle item record: item data pointer is a 32-bit slot */
    if (*(u32*)battleUnitUsableWeaponSlotOrDefault(b) != 0 && unitCanUseWeaponItem(b, fe10_p32(*(u32*)battleUnitUsableWeaponSlotOrDefault(b))) != 0) r = 1;
#else
    if (*battleUnitUsableWeaponSlotOrDefault(b) != 0 && unitCanUseWeaponItem(b, *battleUnitUsableWeaponSlotOrDefault(b)) != 0) r = 1;
#endif
    return r;
}
#define CX(s, cx) ((cx) - textWidthEscaped(s, -1, 1.0f) / 2)

static inline GXColor2 mk7F(u8 a) { GXColor2 c = {0x7F, 0x7F, 0x7F, a}; return c; }
static inline GXColor2 G0a(void){ GXColor2 c = {0x04, 0xA4, 0x04, 0xFF}; return c; }
static inline GXColor2 G1a(void){ GXColor2 c = {0xC8, 0x18, 0x00, 0xFF}; return c; }
static inline GXColor2 G0b(void){ return G0a(); }
static inline GXColor2 G1b(void){ return G1a(); }
static inline GXColor2 G0(void){ return G0b(); }
static inline GXColor2 G1(void){ return G1b(); }

void unitInfoBattleValueDraw(const char* name, int a, int b, int mode, f32 x, f32 y) {
    SetScale(-1.0f);
    FontReset();
    if (mode != 0) {
        const char* s = "\x81""|\x81""|";
        TextCol(s, x - 0.5f * textWidthEscaped(s, -1, 1.0f), y, 8);
    } else {
        char buf[0x10];
        if (fn_80291188(name, "MP_RNG") == 0) {
            if (a == b) fn_80290DDC(buf, "%d", a);
            else fn_80290DDC(buf, "%d\x81""|%d", a, b);
            TextCol(buf, x - 0.5f * textWidthEscaped(buf, -1, 1.0f), y, 8);
        } else {
            fn_80290DDC(buf, "%d", a);
            TextCol(buf, x - 0.5f * textWidthEscaped(buf, -1, 1.0f), y, 8);
            SetScale(1.0f);
        }
    }
}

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
extern u8 lbl_803E7290[];
static inline BOOL IconIf(u16* p, u32 m, int id, f32 x, f32 y) {
    if (*p & m) {
        ((IconFont*)lbl_803E7290)->draw((int)x, (int)y, id);
        return 1;
    }
    return 0;
}
void unitInfoWeaponEffectIconsDraw(const char* name, void* vp, f32 x, f32 y) {
    u16* p = (u16*)vp;
    f32 z = 0.0f;
    SetScale(-1.0f);
    FontReset();
    if (IconIf(p, 0x20, 0x34, x, y)) x += 28.0f;
    if (IconIf(p, 0x10, 0x35, x, y)) z += 28.0f;
    if (IconIf(p, 4, 0x36, x, y)) x += 28.0f;
    if (IconIf(p, 8, 0x37, x, y)) x += 28.0f;
    if (IconIf(p, 0x40, 0x39, x, y)) x += 28.0f;
    if (IconIf(p, 0x100, 0x3A, x, y)) x += 28.0f;
    if (IconIf(p, 2, 0x38, x, y)) x += 28.0f;
    if (IconIf(p, 0x80, 0x3B, x, y)) x += 28.0f;
    SetScale(2.0f);
}

extern void windowFrameDraw(u8 a, f32 x, f32 y, f32 w, f32 h, f32 s);
extern void unitInfoDrawStatsPage(u8*);
extern void unitInfoDrawItemPanel(u8*);
extern void unitInfoDrawBuildPage(u8*);
extern void weaponRankPanelDraw(u8*);
extern void unitInfoDrawTransformGauge(u8*);
extern void unitInfoCapacityPanelDraw(u8*);
extern void unitInfoDrawSupportBonusPanel(u8*);
extern void unitInfoDrawAffiliationPage(u8*);
extern void unitInfoDrawBiorhythm(u8*);
extern void* unitFindSupportTargetUnit(void*);
extern int unitSupportIndexOfUnit(void*, void*);
extern u32 unitSupportRankAt(void*, int);

#if TARGET_PC
extern FE10_PROTO ptr32<void> skillTableHasName(void*, void*);
#else
extern void* skillTableHasName(void*, void*);
#endif
extern void* lbl_804CA4EC;
extern int unitEffectiveStrength(void*);
extern int unitEffectiveMagic(void*);
extern int unitEffectiveSkill(void*);
extern int unitEffectiveSpeed(void*);
extern int unitEffectiveLuck(void*);
extern int unitEffectiveDefense(void*);
extern int unitEffectiveResistance(void*);
extern int unitLaguzStrength(void*);
extern int unitLaguzMagic(void*);
extern int unitLaguzSkill(void*);
extern int unitLaguzSpeed(void*);
extern int unitLaguzLuck(void*);
extern int unitLaguzDefense(void*);
extern int unitLaguzResistance(void*);
extern int unitBaseStrength(void*);
extern int unitBaseMagic(void*);
extern int unitBaseSkill(void*);
extern int unitBaseSpeed(void*);
extern int unitBaseLuck(void*);
extern int unitBaseDefense(void*);
extern int unitBaseResistance(void*);
extern void unitInfoStatBarDraw(const char* name, s8 a, s8 b, s8 c, s8 e, void* p, f32 x, f32 y);
extern void numberReadoutDraw(int v, int plus, f32 x, f32 y);
#if TARGET_PC
#define UF(o) (*(s8*)(((u8*)fe10_p32(*(uint32_t*)(u + 0xF0))) + (o)))
#else
#define UF(o) (*(s8*)(*(u8**)(u + 0xF0) + (o)))
#endif
void unitInfoDrawStatsPage(u8* d) {
    f32 x = *(f32*)(d + 0x24);
    f32 y = *(f32*)(d + 0x28);
#if TARGET_PC
    u8* u = ((u8*)fe10_p32(*(u32*)(d + 0x44)));
#else
    u8* u = *(u8**)(d + 0x44);
#endif
    void* p;
    SetScale(-1.0f);
    Hdr(0x19, 122.0f + x, 12.0f + y);
    p = skillTableHasName(u + 0x12C, lbl_804CA4EC);
    {
    f32 cx = 26.0f + x;
    f32 cy = 30.0f + y;
    unitInfoStatBarDraw("MP_STR", unitBaseStrength(u), unitLaguzStrength(u), unitEffectiveStrength(u), UF(0x105), p, cx, cy);
    cy += 28.0f;
    unitInfoStatBarDraw("MP_MPOW", unitBaseMagic(u), unitLaguzMagic(u), unitEffectiveMagic(u), UF(0x106), p, cx, cy);
    cy += 28.0f;
    unitInfoStatBarDraw("MP_TECH", unitBaseSkill(u), unitLaguzSkill(u), unitEffectiveSkill(u), UF(0x107), p, cx, cy);
    cy += 28.0f;
    unitInfoStatBarDraw("MP_QUICK", unitBaseSpeed(u), unitLaguzSpeed(u), unitEffectiveSpeed(u), UF(0x108), p, cx, cy);
    cy += 28.0f;
    unitInfoStatBarDraw("MP_LUCK", unitBaseLuck(u), unitLaguzLuck(u), unitEffectiveLuck(u), UF(0x109), p, cx, cy);
    cy += 28.0f;
    unitInfoStatBarDraw("MP_DEF", unitBaseDefense(u), unitLaguzDefense(u), unitEffectiveDefense(u), UF(0x10A), p, cx, cy);
    cy += 28.0f;
    unitInfoStatBarDraw("MP_MDEF", unitBaseResistance(u), unitLaguzResistance(u), unitEffectiveResistance(u), UF(0x10B), p, cx, cy);
    }
    SetScale(1.0f);
}

static inline void GaugeBg(f32 x, f32 y, f32 w) {
    Tile1(1, 0xFF, 0xF, 0, x, y, 1.0f);
    Tile1(1, 0xFF, 0x10, 0, 66.0f + x, y, 1.0f);
    Sprite3(1, 0xFF, 0x11, 0, 67.0f + x, y, w, 8.0f);
    Tile(1, 0xFF, 0x12, 0, 67.0f + x + w, y, 1.0f);
}

extern int fn_8028DB44(int);
extern int timeCycleMs(int, int);
extern double fn_80295940(double);
extern u32 strlen(const char*);
static inline void Digit(void* arch, GXColor2 c, int fl, s16 x, s16 y, s16 u, s16 v) {
    tplEntryQuadDraw(arch, 0x22, c, fl, 0, x, y, x + 0xD, y + 0x14, u, v, 0xD + u, v + 0x14);
}

extern int unitWeightBase(void*);
extern int unitWeightEffective(void*);
extern int unitMovementClamped(void*);
extern int unitEffectiveMovement(void*);
extern int affinityIconIndex(u8);
extern const char* affinityName(u8);
extern char* fn_800D0864_(const char*);
#if TARGET_PC
typedef struct UFl { u16 f : 1; u16 e : 3; u16 d : 3; u16 c : 3; u16 b : 3; u16 a : 3; } UFl;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct UFl { u16 a : 3; u16 b : 3; u16 c : 3; u16 d : 3; u16 e : 3; u16 f : 1; } UFl;
#endif
#define ICONS ((IconFont*)lbl_803E7290)
static inline void Label(f32 x, f32 y, const char* key) {
    textDrawFormattedSized(1.0f, 0.0f, 8.0f + x, y, 9, 1, 0, messageTextResolve(key));
}
static inline void IcoIf(u8* cl, u32 m, int id, f32& px, f32 cy) {
    if (*(u16*)(cl + 0xEE) & m) {
        ICONS->draw((int)px, (int)(1.0f + cy), id);
        px += 32.0f;
    }
}
static inline void Affin(f32 x, f32 y, int icon, const char* key, int n, char* b) {
    ICONS->draw((int)x, (int)(1.0f + y), icon);
    FontReset();
    fn_80290DDC(b, "%s %d", messageTextResolve(key), n);
    textDrawFormattedSized(1.0f, 0.0f, 30.0f + x, y, 1, 1, 0, b);
}
#if TARGET_PC
static inline s8 GetW(u8* u) { s8 w = *(s8*)(u + 0x118); if (w == -1) return *(s8*)(((u8*)fe10_p32(*(u32*)(u + 0xEC))) + 0xE1); return w; }
#else
static inline s8 GetW(u8* u) { s8 w = *(s8*)(u + 0x118); if (w == -1) return *(s8*)(*(u8**)(u + 0xEC) + 0xE1); return w; }
#endif

extern void* unitItemUseGateWithPrecheck(void*, void*);
#if TARGET_PC
extern FE10_PROTO void itemRowDrawInfoPanel(void*, ptr32<const void>, int, int);
#else
extern void itemRowDrawInfoPanel(void*, void*, int, int);
#endif
void unitInfoDrawItemPanel(u8* d) {
    f32 q;
    f32 cx;
    f32 cy;
    f32 lx;
    f32 ly;
    f32 x;
    int i;
    u8* u;
    int j;
    f32 y;
    u8* it;
    f32 iy;
    x = *(f32*)(d + 0x24);
    y = *(f32*)(d + 0x28);
#if TARGET_PC
    u = ((u8*)fe10_p32(*(u32*)(d + 0x44)));
#else
    u = *(u8**)(d + 0x44);
#endif
    SetScale(-1.0f);
    cx = 404.0f + x;
    cy = 12.0f + y;
    Hdr(0x18, cx, cy);
    SetScale(-1.0f);
    lx = 280.0f + x;
    ly = 30.0f + y;
    q = 213.0f;
    for (i = 0; i < 7; i++) {
        Bar(0xA0, 18.0f + lx, 18.0f + ly, q, 9);
        ly += 28.0f;
    }
    SetScale(-1.0f);
    it = u + 0x1BC;
    iy = 30.0f + y;
    for (j = 0; j < 7; j++, it += 0x28) {
#if TARGET_PC
        if (((void*)fe10_p32(*(u32*)(it))) != 0)
#else
        if (*(void**)it != 0)
#endif
        {
#if TARGET_PC
            itemRowDrawInfoPanel(it, unitItemUseGateWithPrecheck(u, ((void*)fe10_p32(*(u32*)(it)))), (int)lx, (int)iy);
#else
            itemRowDrawInfoPanel(it, unitItemUseGateWithPrecheck(u, *(void**)it), (int)lx, (int)iy);
#endif
            iy += 28.0f;
        }
    }
    SetScale(3.0f);
}

extern void* lbl_804CA4E8;
extern int unitGetTransformGauge(void*);
void unitInfoDrawTransformGauge(u8* d) {
    f32 by;
    f32 bx;
    u8* u;
    f32 cx;
    f32 cy;
    f32 x;
    f32 y;
    f32 bw;
    int tile;
    char buf[0x10];
#if TARGET_PC
    u = ((u8*)fe10_p32(*(u32*)(d + 0x44)));
#else
    u = *(u8**)(d + 0x44);
#endif
    x = *(f32*)(d + 0x24);
    y = *(f32*)(d + 0x28);
    if (skillTableHasName(u + 0x12C, lbl_804CA4E8) == 0) return;
    SetScale(-1.0f);
    Hdr(0x1B, 333.0f + x, 205.0f + y);
    skillTableHasName(u + 0x12C, lbl_804CA4EC);
    cx = 450.0f + x;
    cy = 209.0f + y;
    bw = 85.0f * ((s8)unitGetTransformGauge(u) / 30.0f);
    Tile1(1, 0xFF, 0x14, 0, cx, cy, 1.0f);
    SetScale(-1.0f);
    { void* z = skillTableHasName(u + 0x12C, lbl_804CA4EC); tile = 0x16; if (z == 0) tile = 0x15; }
    Sprite3(1, 0xFF, tile, 0, 11.0f + cx, 5.0f + cy, bw, 8.0f);
    FontReset();
    fn_80290DDC(buf, "%d", (s8)unitGetTransformGauge(u));
    textDrawFormattedSized(1.0f, 0.0f, 431.0f + x - 0.5f * textWidthEscaped(buf, -1, 1.0f), 203.0f + y, 1, 1, 0, buf);
    SetScale(2.0f);
}


extern void unitInfoTopPanelDraw(u8* d);

extern void unitInfoPagesDraw(u8* d);

extern void unitInfoStatBarDraw(const char* name, s8 a, s8 b, s8 c, s8 e, void* p, f32 x, f32 y);

extern void numberReadoutDraw(int v, int plus, f32 x, f32 y);

extern void unitInfoDrawBuildPage(u8* d);

extern u8 lbl_803E7290[];
extern int unitWeaponRankFor(void*, u8);
extern char* weaponRankTextFromExp(s16);
extern int weaponExpNextRankThreshold(s16);
extern int weaponExpToRankFloor(s16);
extern u8 buttonKindToGlyphIndex(u8);
extern const char* weaponTypeNameForKind(u8, int);

static inline int GetC(char* buf, char* name, u8* unit, int i) {
    int r = 1;
    if (fn_80291188(name, "-") == 0) {
        strcpy(buf, "--");
        return 1;
    }
    strcpy(buf, name);
    {
#if TARGET_PC
    s16 m = *(s16*)(((u8*)fe10_p32(*(u32*)(unit + 0xF0))) + (u8)i * 2 + 0xD0);
#else
    s16 m = *(s16*)(*(u8**)(unit + 0xF0) + (u8)i * 2 + 0xD0);
#endif
    s16 q = unitWeaponRankFor(unit, (u8)i);
    if (m == q) r = 0x27;
    return r;
    }
}
extern void weaponRankRowDraw(u8* o, int i, f32 x, f32 y);

void weaponRankPanelDraw(u8* o) {
    f32 x = *(f32*)(o + 0x24);
    f32 y = *(f32*)(o + 0x28);
    SetScale(-1.0f);
    Hdr(0x1A, 398.0f + x, 12.0f + y);
    {
    int k, i;
    f32 px, py;
    for (i = 0, k = 0; i < 12; i++, k += 0x1C) {
        if (i <= 5) { px = 248.0f + x; py = 30.0f + y + k; }
        else { px = 410.0f + x; py = 30.0f + y + (k - 0xA8); }
        weaponRankRowDraw(o, i, px, py);
    }
    }
    SetScale(1.0f);
}

typedef struct Rn { u8 pad[0x10]; u8 a; } Rn;
#if TARGET_PC
typedef struct Rm { u8 pad[0x30]; FE10_P32(Rn) n; } Rm;
#else
typedef struct Rm { u8 pad[0x30]; Rn* n; } Rm;
#endif
extern void* unitFindGroupLeader(void*);
extern const char* unitAffiliationName(void*);
extern const char* personDisplayName(void*);
extern int bondCountForUnit(void*);
extern void* bondPartnerAt(void*, int);
#if TARGET_PC
extern FE10_PROTO struct Unit * unitFindByPersonName(void*);
#else
extern int unitFindByPersonName(void*);
#endif
extern void biorhythmThresholdsScaled(f32*, f32);
extern f32 unitBiorhythmValue(void*);
extern f32 unitBiorhythmWaveAt(void*, s16);
extern void unitInfoFrameQuadDraw(const GXColor2&, f32, f32, f32, f32);
extern int lbl_804CB9EC;

static inline void Pair(const char* label, const char* val, f32 x, f32 y) {
    SetScale(-1.0f);
    if (label != 0) textDrawFormattedSized(1.0f, 0.0f, 6.0f + x, y, 9, 1, 0, messageTextResolve(label));
    if (val != 0) textDrawFormattedSized(1.0f, 0.0f, 110.0f + x, y, 1, 1, 0, messageTextResolve(val));
    SetScale(1.0f);
}
extern void unitInfoDrawAffiliationPage(u8* d);

static inline u8 IsTwo(int i) { return i == 2; }
extern void unitInfoDrawBiorhythm(u8* d);

extern volatile u32 lbl_804CB700;
extern u8 lbl_803C8E80[];
extern void unitSupportBonusCollect(void*, void*, int);
extern s8 bondCritBonusSumNearby(void*, int);
#pragma push
static inline void Row(const char* lab, const char* key, int v, f32 x, f32 y) {
    char buf[0x10];
    int col;
    textDrawFormattedSized(1.0f, 0.0f, x, y, 1, 1, 0, messageTextResolve(lab));
    textDrawFormattedSized(1.0f, 0.0f, 107.0f + x, y, 9, 1, 0, messageTextResolve(key));
    if (v > 0) {
        fn_80290DDC(buf, "+%d", v);
        col = 4;
    } else {
        fn_80290DDC(buf, "%d", v);
        col = 1;
    }
    textDrawFormattedSized(1.0f, 0.0f, 172.0f + x - textWidthEscaped(buf, -1, 1.0f) / 2, y, col, 1, 0, buf);
}
#pragma pop
typedef struct Mods { u32 a; s8 v[6]; u8 pad[6]; } Mods;
void unitInfoDrawSupportBonusPanel(u8* d) {
    u8* u;
    u32 m;
    s8 c;
    int k;
    int i;
    f32 q;
    f32 tx;
    f32 ty;
    f32 x;
    f32 y;
    Mods s;
    m = lbl_804CB700 & 0x30000;
    x = *(f32*)(d + 0x24);
    y = *(f32*)(d + 0x28);
#if TARGET_PC
    u = ((u8*)fe10_p32(*(u32*)(d + 0x44)));
#else
    u = *(u8**)(d + 0x44);
#endif
    s.v[5] = 0; s.v[4] = 0; s.v[3] = 0; s.v[2] = 0; s.v[1] = 0; s.v[0] = 0;
    lbl_804CB700 = lbl_804CB700 & ~m;
    unitSupportBonusCollect(lbl_803C8E80, &s, *(int*)(d + 4) != 0);
    c = bondCritBonusSumNearby(u, *(int*)(d + 4) != 0);
    lbl_804CB700 |= m;
    SetScale(-1.0f);
    Hdr(0x1E, 461.0f + x, 62.0f + y);
    q = 191.0f;
    for (i = 0, k = 0; i < 5; i++, k += 0x1C) {
        Bar(0xA0, 361.0f + x, 101.0f + y + k, q, 9);
    }
    SetScale(-1.0f);
    tx = 367.0f + x;
    ty = 83.0f + y;
    Row("MD_SPT", "MP_ATK", s.v[0], tx, ty);
    ty += 28.0f;
    Row("MD_SPT", "MP_GUARD", s.v[1], tx, ty);
    ty += 28.0f;
    Row("MD_SPT", "MP_HIT", s.v[2], tx, ty);
    ty += 28.0f;
    Row("MD_SPT", "MP_AVO", s.v[3], tx, ty);
    ty += 28.0f;
    Row("MD_BOND_B", "MP_CRIT", c, tx, ty);
    SetScale(2.0f);
}

#if TARGET_PC
extern FE10_PROTO ptr32<void> unitSkillCapacityMax(void*);
#else
extern void* unitSkillCapacityMax(void*);
#endif
extern int skillTableCapacityUsed(void*);
#if TARGET_PC
extern FE10_PROTO void capacityRingGaugeDraw(ptr32<const void>, f32, f32, f32);
#else
extern void capacityRingGaugeDraw(void*, f32, f32, f32);
#endif
extern const char* skillGetName(void*);
extern u8 lbl_803E7290[];
extern u8 lbl_803E72D8[];
#if TARGET_PC
typedef struct Sl { FE10_P32(u8) p; u8 x4; u8 x5; } Sl;
#else
typedef struct Sl { u8* p; u8 x4; u8 x5; } Sl;
#endif
extern void unitInfoCapacityPanelDraw(u8* d);

void unitInfoDrawBuildPage(u8* d) {
    f32 cy;
    f32 q;
    f32 ax;
    u8* cl;
    f32 cx;
    f32 lx;
    f32 px;
    f32 ly;
    f32 x;
    f32 y;
    int i;
    f32 ofs;
    u8* u;
    s8 wep;
    UFl* fl;
    char buf[0x18];
#if TARGET_PC
    u = ((u8*)fe10_p32(*(u32*)(d + 0x44)));
#else
    u = *(u8**)(d + 0x44);
#endif
    x = *(f32*)(d + 0x24);
    y = *(f32*)(d + 0x28);
#if TARGET_PC
    cl = ((u8*)fe10_p32(*(u32*)(u + 0xF0)));
#else
    cl = *(u8**)(u + 0xF0);
#endif
    ofs = 10.0f;
    SetScale(-1.0f);
    Hdr(0x1F, 130.0f + x, 12.0f + y);
    SetScale(-1.0f);
    {
    lx = 26.0f + x;
    ly = 30.0f + y;
    q = 183.0f;
    for (i = 0; i < 7; i++) {
        Bar(0xA0, lx, 18.0f + ly, q, 9);
        ly += 28.0f;
    }
    }
    SetScale(-1.0f);
    FontReset();
    {
    cx = 26.0f + x;
    cy = 30.0f + y;
    fn_80290DDC(buf, "%2d", (s8)unitWeightBase(u));
    Label(cx, cy, "MP_BUILD");
    textDrawFormattedSized(1.0f, 0.0f, 68.0f + cx + ofs - 0.5f * textWidthEscaped(buf, -1, 1.0f), cy, 1, 1, 0, buf);
    cy += 28.0f;
    fn_80290DDC(buf, "%2d", (s8)unitWeightEffective(u));
    Label(cx, cy, "MP_WGT");
    textDrawFormattedSized(1.0f, 0.0f, 68.0f + cx + ofs - 0.5f * textWidthEscaped(buf, -1, 1.0f), cy, 1, 1, 0, buf);
    cy += 28.0f;
    fn_80290DDC(buf, "%2d", (s8)unitMovementClamped(u));
    Label(cx, cy, "MP_IDO");
    textDrawFormattedSized(1.0f, 0.0f, 68.0f + cx + ofs - 0.5f * textWidthEscaped(buf, -1, 1.0f), cy, 1, 1, 0, buf);
    numberReadoutDraw((s8)unitEffectiveMovement(u) - (s8)unitMovementClamped(u), 0, 82.0f + cx + ofs, cy);
    cy += 28.0f;
    FontReset();
    Label(cx, cy, "MP_DIV");
    {
    wep = GetW(u);
    ICONS->draw((int)(56.0f + cx + ofs), (int)(1.0f + cy), affinityIconIndex(wep));
    FontReset();
    textDrawFormattedSized(1.0f, 0.0f, 86.0f + cx + ofs, cy, 1, 1, 0, affinityName(wep));
    }
    cy += 28.0f;
    Label(cx, cy, "MP_RACE");
    if (*(u16*)(cl + 0xEE) & 0x20) strcpy(buf, messageTextResolve("MRACE_HUM"));
    else if (*(u16*)(cl + 0xEE) & 0x10) strcpy(buf, messageTextResolve("MRACE_ANI"));
    else strcpy(buf, messageTextResolve("MRACE_???"));
    textDrawFormattedSized(1.0f, 0.0f, 56.0f + cx + ofs, cy, 1, 1, 0, buf);
    {
    px = 120.0f + cx + ofs;
    IcoIf(cl, 4, 0x36, px, cy);
    IcoIf(cl, 8, 0x37, px, cy);
    IcoIf(cl, 0x40, 0x39, px, cy);
    IcoIf(cl, 0x100, 0x3A, px, cy);
    IcoIf(cl, 2, 0x38, px, cy);
    IcoIf(cl, 0x80, 0x3B, px, cy);
    }
    cy += 28.0f;
    FontReset();
    Label(cx, cy, "MP_LINK");
#if TARGET_PC
    if (((u8*)fe10_p32(*(u32*)(u + 0xF8))) != 0)
#else
    if (*(u8**)(u + 0xF8) != 0)
#endif
    {
#if TARGET_PC
        strcpy(buf, personDisplayName(((void*)fe10_p32(*(u32*)(((u8*)fe10_p32(*(u32*)(u + 0xF8))) + 0xEC)))));
#else
        strcpy(buf, personDisplayName(*(void**)(*(u8**)(u + 0xF8) + 0xEC)));
#endif
        textDrawFormattedSized(1.0f, 0.0f, 56.0f + cx + ofs, cy, 1, 1, 0, buf);
    }
    cy += 28.0f;
    Label(cx, cy, "MP_COND");
    {
    ax = 56.0f + cx + ofs;
    fl = (UFl*)(u + 0x110);
    if ((int)fl->a > 0) { int n = fl->a;
        char b[0x40];
        Affin(ax, cy, 0x1A, "MP_POISON", n, b);
    } else if ((int)fl->c > 0) { int n = fl->c;
        char b[0x40];
        Affin(ax, cy, 0x1B, "MP_SLEEP", n, b);
    } else if ((int)fl->d > 0) { int n = fl->d;
        char b[0x40];
        Affin(ax, cy, 0x1C, "MP_SILENCE", n, b);
    } else if ((int)fl->b > 0) { int n = fl->b;
        char b[0x40];
        Affin(ax, cy, 0x1D, "MP_SHOCK", n, b);
    } else if ((int)fl->e > 0) { int n = fl->e;
        char b[0x40];
        Affin(ax, cy, 0x1E, "MP_PARALYZE", n, b);
    } else if ((int)fl->f > 0) { int n = fl->f;
        char b[0x40];
        Affin(ax, cy, 0x1F, "MP_STONE", n, b);
    }
    }
    }
}


static inline u8 GetC5(s16 m,s16 q) { u8 r=1; if (m==q) r=0x27; return r;}
static inline void GetC3v(char* buf, char* name, u8* unit, int i, int& col) {
    if (fn_80291188(name, "-") == 0) { strcpy(buf, "--"); col=1; return; }
    strcpy(buf, name);
#if TARGET_PC
    { s16 m = *(s16*)(((u8*)fe10_p32(*(u32*)(unit + 0xF0))) + (u8)i * 2 + 0xD0);
#else
    { s16 m = *(s16*)(*(u8**)(unit + 0xF0) + (u8)i * 2 + 0xD0);
#endif
    s16 q = unitWeaponRankFor(unit, (u8)i);
    col=GetC5(m,q);
    }}
void weaponRankRowDraw(u8* o, int i, f32 x, f32 y) {
    f32 bx;
    f32 by;
    u8* unit;
    f32 v;
    char* name;
    f32 d;
    f32 r;
    int col;
    const char* s;
    f32 bw;
    char buf[8];
#if TARGET_PC
    unit = ((u8*)fe10_p32(*(u32*)(o + 0x44)));
#else
    unit = *(u8**)(o + 0x44);
#endif
    SetScale(-1.0f);
    Tile(1, 0xFF, 0x13, 0, x, 16.0f + y, 1.0f);
    SetScale(-1.0f);
    v = (s16)unitWeaponRankFor(unit, (u8)i);
    name = weaponRankTextFromExp(v);
    d = (s16)weaponExpNextRankThreshold(v) - (s16)weaponExpToRankFloor(v);
    if (fn_80291188(name, "-") == 0) {
        r = 0.0f;
    } else {
        r = v - (s16)weaponExpToRankFloor(v);
    }
    if (r > 0.0f) {
        bx = 73.0f + x;
        by = 18.0f + y;
        bw = 71.0f * r / d - 6.0f;
        Tile(1, 0xFF, 0xC, 0, bx, by, 1.0f);
        Sprite3(1, 0xFF, 0xD, 0, 3.0f + bx, by, bw, 8.0f);
        Tile(1, 0xFF, 0xE, 0, 3.0f + bx + bw, by, 1.0f);
    }
    SetScale(-1.0f);
    col = buttonKindToGlyphIndex((u8)i);
    s = weaponTypeNameForKind((u8)i, 0);
    ((IconFont*)lbl_803E7290)->draw((int)(4.0f + x), (int)y, col);
    FontReset();
    textDrawFormattedSized(1.0f, 0.0f, 34.0f + x, y, 9, 1, 0, s);
    GetC3v(buf, name, unit, i, col);
    textDrawFormattedSized(1.0f, 0.0f, 119.0f + x - textWidthEscaped(buf, -1, 1.0f) / 2, y, (u8)col, 1, 0, buf);
    SetScale(3.0f);
}

}
