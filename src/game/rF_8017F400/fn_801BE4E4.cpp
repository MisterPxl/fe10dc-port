#include "game/names.h"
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

extern void textDrawWithShadow(const char* s, int col, int a, int top);

extern void unitInfoWindowDraw(void* proc);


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

extern void unitInfoBattleValueDraw(const char* name, int a, int b, int mode, f32 x, f32 y);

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
extern void unitInfoWeaponEffectIconsDraw(const char* name, void* vp, f32 x, f32 y);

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
extern void unitInfoDrawStatsPage(u8* d);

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

#if TARGET_PC
extern FE10_PROTO ptr32<void> unitItemUseGateWithPrecheck(void*, void*);
#else
extern void* unitItemUseGateWithPrecheck(void*, void*);
#endif
#if TARGET_PC
extern FE10_PROTO void itemRowDrawInfoPanel(void*, ptr32<const void>, int, int);
#else
extern void itemRowDrawInfoPanel(void*, void*, int, int);
#endif
extern void unitInfoDrawItemPanel(u8* d);

extern void* lbl_804CA4E8;
extern int unitGetTransformGauge(void*);
extern void unitInfoDrawTransformGauge(u8* d);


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

extern void weaponRankPanelDraw(u8* o);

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
extern void unitInfoDrawSupportBonusPanel(u8* d);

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

extern void unitInfoDrawBuildPage(u8* d);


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
extern void weaponRankRowDraw(u8* o, int i, f32 x, f32 y);


#if TARGET_PC   /* item slot of the battle unit: 32-bit item data pointer */
static inline u8 RngP(void** ls, void* bs) { if (*(u32*)ls != 0) return itemMaxRangeWithSkill(fe10_p32(*(u32*)ls), bs); return 0; }
static inline u8 RngQ(void** ls, void* bs) { if (*(u32*)ls != 0) return itemMinRangeBase(fe10_p32(*(u32*)ls), bs); return 0; }
#else
static inline u8 RngP(void** ls, void* bs) { if (*ls != 0) return itemMaxRangeWithSkill(*ls, bs); return 0; }
static inline u8 RngQ(void** ls, void* bs) { if (*ls != 0) return itemMinRangeBase(*ls, bs); return 0; }
#endif
void unitInfoTopPanelDraw(u8* d) {
    void* ec;
    void** ls;
    void* cl;
#if TARGET_PC
    u8* u = ((u8*)fe10_p32(*(u32*)(d + 0x44)));
#else
    u8* u = *(u8**)(d + 0x44);
#endif
    f32 ox0 = 0.0f;
    f32 ox = ox0;
    void* bs;
    char buf[0x40];
    f32 rk[6];
#if TARGET_PC
    ec = ((void*)fe10_p32(*(u32*)(u + 0xEC)));
#else
    ec = *(void**)(u + 0xEC);
#endif
#if TARGET_PC
    cl = ((void*)fe10_p32(*(u32*)(u + 0xF0)));
#else
    cl = *(void**)(u + 0xF0);
#endif
    if (!lbl_804CB9D8) lbl_804CB9D8 = 1;
    bs = lbl_803C8E80;
    ls = (void**)battleUnitSecondSlotPtr(bs);
    gfxStateBegin();
    gfxSetAlphaScale(*(u8*)(d + 0x14));
    transformSetTranslateScale(0.0f, 0.0f, 170.0f, 1.0f);
    gfxStateEnd();
    Tile1(1, 0xFF, 0, 0, ox, ox, 1.0f);
    SetScale(-1.0f);
#if TARGET_PC
    if (((RMdl*)fe10_p32(*(u32*)(d + 0x4C))) != 0)
#else
    if (*(RMdl**)(d + 0x4C) != 0)
#endif
    {
#if TARGET_PC
        effectSetPosition(((RMdl*)fe10_p32(*(u32*)(d + 0x4C))), 122.0f + ox, 40.0f + ox, 169.5f);
#else
        effectSetPosition(*(RMdl**)(d + 0x4C), 122.0f + ox, 40.0f + ox, 169.5f);
#endif
#if TARGET_PC
        MdlCol(((RMdl*)fe10_p32(*(u32*)(d + 0x4C))), mk7F(*(u8*)(d + 0x14)));
#else
        MdlCol(*(RMdl**)(d + 0x4C), mk7F(*(u8*)(d + 0x14)));
#endif
    }
    {
GXColor2 c0 = G0(); GXColor2 c1 = G1();
    biorhythmThresholdsScaled(rk, 1.0f);
    {
    f32 v = unitBiorhythmValue(u);
    f32 ax = 70.0f + ox, ay = 80.0f + ox;
    if (v >= rk[0]) {
        TileC(7, c0, 2, ax, ay, 1.0f);
    } else if (v <= rk[4]) {
        TileC(7, c1, 0, ax, ay, 1.0f);
    } else if (v >= rk[1]) {
        TileC(8, c0, 2, ax, 25.0f + ay, 1.0f);
    } else if (v <= rk[3]) {
        TileC(8, c1, 0, ax, 25.0f + ay, 1.0f);
    }
    }
    }
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(d + 0x48))) != 0)
#else
    if (*(void**)(d + 0x48) != 0)
#endif
    {
        f32 fx = 197.0f + ox;
        f32 fy = 32.0f + ox;
        {
        s16 ix, iy;
        ix = fx;
        iy = fy;
        lbl_804CB9E0.x = ix;
        lbl_804CB9E0.y = iy;
        lbl_804CB9E0.w = 0x8C;
        lbl_804CB9E0.h = 0x80;
        }
        gfxStateBegin();
        gfxSetStateCallback((void*)unitInfoScissorSetRect, &lbl_804CB9E0);
        gfxStateEnd();
#if TARGET_PC
        faceDrawWithMouthAndEyes((int)(76.0f + fx), (int)(128.0f + fy), 0xFF, ((void*)fe10_p32(*(u32*)(d + 0x48))));
#else
        faceDrawWithMouthAndEyes((int)(76.0f + fx), (int)(128.0f + fy), 0xFF, *(void**)(d + 0x48));
#endif
        gfxStateBegin();
        gfxClearStateCallback();
        gfxStateEnd();
    }
    SetScale(-1.0f);
    FontReset();
    TextW(CX(personDisplayName(ec), 116.0f + ox), 26.0f + ox, 8, personDisplayName(ec));
    TextW(CX(recordDisplayName(cl), 112.0f + ox), 82.0f + ox, 8, recordDisplayName(cl));
    {
    strcpy(buf, messageTextResolve("MP_LV"));
    TextW(CX(buf, 55.0f + ox), 111.0f + ox, 8, buf);
    fn_80290DDC(buf, "%d", *(s8*)(u + 0xFE));
    TextW(CX(buf, 88.0f + ox), 111.0f + ox, 8, buf);
    strcpy(buf, messageTextResolve("MP_EX"));
    TextW(CX(buf, 130.0f + ox), 111.0f + ox, 8, buf);
    if ((u8)unitGetExperience(u) == 0xFF) strcpy(buf, "\x81""|\x81""|");
    else fn_80290DDC(buf, "%d", (u8)unitGetExperience(u));
    TextW(CX(buf, 163.0f + ox), 111.0f + ox, 8, buf);
    }
    {
    strcpy(buf, messageTextResolve("MP_HP"));
    TextW(CX(buf, 55.0f + ox), 139.0f + ox, 8, buf);
    fn_80290DDC(buf, "%d", *(s8*)(u + 0x114));
    TextW(CX(buf, 92.0f + ox), 139.0f + ox, 8, buf);
    TextW(112.0f + ox, 139.0f + ox, 8, "\x81""^");
    fn_80290DDC(buf, "%d", (s16)unitEffectiveMaxHp(u));
    TextW(CX(buf, 148.0f + ox), 139.0f + ox, 0xC, buf);
    }
    {
    BOOL b = Chk(bs);
    unitInfoBattleValueDraw("MP_ATK", *(s16*)((u8*)bs + 0x448), 0, b == 0, 440.0f + ox, 27.0f + ox);
    unitInfoBattleValueDraw("MP_ATSPD", *(s16*)((u8*)bs + 0x44C), 0, 0, 549.0f + ox, 27.0f + ox);
    }
    {
    BOOL b = Chk(bs);
    unitInfoBattleValueDraw("MP_HIT", *(s16*)((u8*)bs + 0x44E), 0, b == 0, 440.0f + ox, 55.0f + ox);
    unitInfoBattleValueDraw("MP_AVO", *(s16*)((u8*)bs + 0x450), 0, 0, 549.0f + ox, 55.0f + ox);
    }
    {
    BOOL b = Chk(bs);
    unitInfoBattleValueDraw("MP_CRIT", *(s16*)((u8*)bs + 0x454), 0, b == 0, 440.0f + ox, 83.0f + ox);
    unitInfoBattleValueDraw("MP_CAVO", *(s16*)((u8*)bs + 0x456), 0, 0, 549.0f + ox, 83.0f + ox);
    }
    {
    BOOL b = Chk(bs);
    u8 p = RngP(ls, bs); u8 q = RngQ(ls, bs);
    unitInfoBattleValueDraw("MP_RNG", q, p, b == 0, 440.0f + ox, 111.0f + ox);
    unitInfoWeaponEffectIconsDraw("MP_SFX", (u8*)bs + 0x45E, 430.0f + ox, 139.0f + ox);
    }
}


}
