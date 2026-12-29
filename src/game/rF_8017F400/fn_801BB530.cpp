#include "game/names.h"
/* helpListSkillCellDraw (0x2E8): exact (round m7). From equiv/fn_801BB530.cpp; lever: the icon loop's induction variables
   written out (`xp -= 20, q--, i2--` in the for header, declared q, xp, i2) instead of `0xEA + i2 * 20` / `out[i2]`. */
/* r20: `sched` (check_regs.py, 1 word). helpListSkillCellDraw from wip/fn_801BA664.cpp made self-contained with the
   declarations of fn_801BA664.cpp (mkself.py). Fix against the wip: the affinity accessor is the early-return form
   (`if (w == -1) return u->ec->xE1; return w;`, as GetW in fn_801BE4E4.cpp) and affinityIconIndex takes a `u8`; that gives
   the original `clrlwi` after the two byte loads (the draft was one instruction short).
   Moved (dd.py): `addi r27,r3,0xea` and `subi r27,r27,0x14` of the icon x position, each one slot apart. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
typedef struct SkillD { u8 pad[0x1F]; u8 x1F; } SkillD;
#if TARGET_PC
typedef struct Slot { FE10_P32(SkillD) p; u8 pad[4]; } Slot;
#else
typedef struct Slot { SkillD* p; u8 pad[4]; } Slot;
#endif
typedef struct UEc { u8 pad[0xE1]; s8 xE1; u8 padE2[4]; u16 xE6; u8 padE8[4]; u16 xEC; u8 padEE[0x16]; s8 x104; } UEc;
#if TARGET_PC
typedef struct U {
    u8 pad[0xEC];
    FE10_P32(UEc) ec;
    FE10_P32(UEc) xF0;
    u8 padF4[4];
    FE10_P32(struct U) xF8;
    u8 padFC[2]; s8 xFE; u8 padFF[0xD];
    u32 flags;   /* 0x10C: low word of the Wii-order u64 flags */
    struct { u8 d[4]; } x110;
    s8 x114; u8 pad115[3]; s8 x118;
    u8 pad119[0x13];
    Slot x12C[18];
} U;
#else
typedef struct U {
    u8 pad[0xEC];
    UEc* ec;
    UEc* xF0;
    u8 padF4[4];
    U* xF8;
    u8 padFC[2]; s8 xFE; u8 padFF[0xD];
    u32 flags;
    struct { u8 d[4]; } x110;
    s8 x114; u8 pad115[3]; s8 x118;
    u8 pad119[0x13];
    Slot x12C[18];
} U;
#endif
#if TARGET_PC
typedef struct Row { FE10_P32(U) u; u8 pad[4]; FE10_P32(void) x8; FE10_P32(U) xC; FE10_P32(U) x10; u16 x14; u8 x16; u8 x17; u8 x18, x19, x1A, x1B; } Row;
#else
typedef struct Row { U* u; u8 pad[4]; void* x8; U* xC; U* x10; u16 x14; u8 x16; u8 x17; u8 x18, x19, x1A, x1B; } Row;
#endif

extern void* recordDisplayName(UEc*);
extern const char* messageTextResolve(const char*);
extern const char* personDisplayName(UEc*);
extern int fn_80290DDC(char*, const char*, ...);
extern char lbl_80389B48[], lbl_80389B3C[], lbl_80389B30[];
extern char lbl_80389BA0[], lbl_80389B94[];
extern char lbl_804CA804[4], lbl_804CA800[4];
extern char lbl_80389BC0[], lbl_80389BAC[];
extern void unitListTextDrawShaded(int, int, void*, f32, f32);

static inline int SortKey(U* u) {
    int k;
    u32 f;
    if (u == NULL) return 0;
    f = u->flags;
    k = -(int)u->ec->xE6;
    if (f & 0x200000) k -= 2000;
    if (f & 0x10) k -= 1000;
    if (f & 0x400000) k += 1000;
    if (f & 0x10000) k += 2000;
    return k;
}
int helpListClassAnimSortKey(void* self, Row* e, int col);

const void* helpListClassAnimCellText(void* self, Row* e, int col);

char* helpListTalkCellText(char* buf, Row* e, int col);


#define CELLEND *a = 0; *c = 0x38; *d = *b + 0x14

void helpListTalkColumnRect(void* self, int col, int* a, int* b, int* c, int* d);

const char* helpListColumnHelpTalk(void* self, int col);

int helpListTalkSortKey(void* self, Row* e, int col);

void helpListWeaponColumnRect(void* self, int col, int* a, int* b, int* c, int* d);

void helpListSkillColumnRect(void* self, int col, int* a, int* b, int* c, int* d);

void helpListLinkColumnRect(void* self, int col, int* a, int* b, int* c, int* d);

void helpListBuildColumnRect(void* self, int col, int* a, int* b, int* c, int* d);

void helpListCombatColumnRect(void* self, int col, int* a, int* b, int* c, int* d);


struct IconBase { u8 d[0x44]; };
#if TARGET_PC
class IconFont : public IconBase {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v4(int x, int y, int id) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, x, y, id); }
};
#else
class IconFont : public IconBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int x, int y, int id);
};
#endif
extern u8 lbl_803E7290[];
extern u8 lbl_803E72D8[];
#define ICONS ((IconFont*)lbl_803E7290)
#define ICONS2 ((IconFont*)lbl_803E72D8)

extern int unitWeaponRankFor(U* u, int i);
extern const char* weaponRankTextFromExp(int);
extern char lbl_804CA834[4], lbl_804CA830[4], lbl_804CA82C[4], lbl_804CA828[4], lbl_804CA824[4], lbl_804CA820[4], lbl_804CA81C[4], lbl_804CA818[4], lbl_804CA814[4], lbl_804CA810[4], lbl_804CA80C[4], lbl_804CA808[4];
extern char lbl_80389CC4[], lbl_80389CB0[], lbl_80389C9C[], lbl_80389C88[], lbl_80389C74[], lbl_80389C60[], lbl_80389C4C[], lbl_80389C38[], lbl_80389C24[], lbl_80389C10[], lbl_80389BFC[], lbl_80389BE8[], lbl_80389BD4[];
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 w);
extern void gfxStateLoadSheetTexture(void* tex, int a, int b);
#if TARGET_PC   /* the callback slot holds the Wii address (renderDrawListFlush maps it back) */
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
extern void gfxSetStateCallback(void* cb, s16* r);
#endif
extern void gfxSetAlphaScale(int a);
extern u16 buttonKindToGlyphIndex(int);
extern void unitListSetScissorRightFull(void);
extern void unitListSetScissorRightPane(void);
extern int affinityIconIndex(u8);
extern U* unitFindSupportTargetUnit(U*);
extern s8 unitSupportIndexOfUnit(U*, U*);
extern u8 unitGetSupportPoints(U*, int);
extern int unitStatusCountActiveSlots(void*);
extern int unitStatusSlotKindAt(void*, int);
extern void fn_80291110(char*, char*);
extern char lbl_804CA844[4], lbl_804CA840[4], lbl_804CA838[8];
extern char lbl_80389D4C[], lbl_80389D40[], lbl_80389CD8[];
const char* helpListColumnHelpWeapon(void* self, int col);

int helpListWeaponSortKey(void* self, Row* e, int col);


#define WL(i, s) fn_80290DDC(buf, s, weaponRankTextFromExp((s16)unitWeaponRankFor(u, i))); break

char* helpListWeaponCellText(char* buf, Row* e, int col);

void unitListWeaponPageIconsDraw(void* self, void* tex, f32 x, f32 y);


static inline s8 Aff(U* u) { s8 w = u->x118; if (w == -1) return u->ec->xE1; return w; }
static inline BOOL SlotOK(Slot* s) {
    if (s == NULL) return 0;
    if (s->p == NULL) return 0;
    return s->p->x1F != 0;
}
static inline BOOL SOK(Slot* s) { return s && s->p && s->p->x1F; }
static inline BOOL SOK2(Slot* s) { return s->p && s->p->x1F; }
static inline SkillD* G(Slot* s) { return s->p; }
static inline u8 X1F(SkillD* s) { return s->x1F; }
static inline u8 X(Slot* s) { if (s) { SkillD* d = s->p; if (d) return d->x1F; } return 0; }
int helpListLinkSortKey(void* self, Row* e, int col);

char* helpListCellLink(char* buf, Row* e, int col);

extern s8 unitEffectiveMovement(void*);
extern s8 unitWeightBase(void*);
extern s8 unitWeightEffective(void*);
int helpListBuildSortKey(void* self, Row* e, int col);


extern char lbl_804CA874[4], lbl_804CA870[4], lbl_804CA868[8], lbl_804CA860[8], lbl_804CA858[8], lbl_804CA854[4], lbl_804CA850[4], lbl_804CA84C[4], lbl_804CA848[4];
extern char lbl_80389D94[];
char* helpListCellBuild(char* buf, Row* e, int col);

int helpListCombatSortKey(void* self, Row* e, int col);

extern const char* itemDisplayName(void*);
extern char lbl_80389E3C[], lbl_804CA894[4], lbl_804CA88C[8], lbl_804CA888[4], lbl_804CA880[8], lbl_804CA87C[4], lbl_804CA878[4];
char* helpListCellCombat(char* buf, Row* e, int col);

void helpListStatsColumnRect(void* self, int col, int* a, int* b, int* c, int* d);

extern char lbl_80389F94[], lbl_80389F80[], lbl_80389F6C[], lbl_80389F54[], lbl_80389F40[], lbl_80389F2C[], lbl_80389F18[], lbl_80389F04[];
const char* helpListColumnHelpStats(void* self, int col);

extern s16 unitEffectiveStrength(U*), unitEffectiveMagic(U*), unitEffectiveSkill(U*), unitEffectiveSpeed(U*), unitEffectiveLuck(U*), unitEffectiveDefense(U*), unitEffectiveResistance(U*);
int helpListStatsSortKey(void* self, Row* e, int col);

void helpListBasicColumnRect(void* self, int col, int* a, int* b, int* c, int* d);

extern u8 unitGetExperience(U*);
extern s16 unitEffectiveMaxHp(U*);
int helpListBasicSortKey(void* self, Row* e, int col);

extern char lbl_804CA8EC[4], lbl_804CA8E4[8], lbl_804CA8E0[4], lbl_804CA8DC[4], lbl_804CA8D8[4], lbl_804CA8D0[8], lbl_80389FA8[];
const char* helpListCellBasic(char* buf, Row* e, int col);


static inline void Txt(int px, int r5, const void* s, f32 x, f32 y) { unitListTextDrawShaded(2, r5, (void*)s, 32.0f + (x + (f32)px), y); }
}

/* ---- from rF_8017F400/wip/fn_801BA664.cpp ---- */
extern "C" {


#if TARGET_PC
void helpListSkillCellDraw(void* self, Row* e, int r5, int /* column, as the vtable call passes it */, f32 x, f32 y) {
#else
void helpListSkillCellDraw(void* self, Row* e, int r5, f32 x, f32 y) {
#endif
    Slot* out[6];
    U* o;
    int k;
    Slot* s;
    Slot** q;
    int xp;
    int i2;
    SkillD* d;
    int n;
    U* u;
    int i;

    gfxStateBegin();
    transformSetTranslateScale(x, y, 300.0f, 1.0f);
    gfxSetStateCallback((void*)unitListSetScissorRightPane, 0);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    u = e->u;
    {
        n = 0;
        for (i = 0, s = u->x12C; i < 18; s++, i++) { if (s && (d = s->p) && d->x1F && n < 6) out[n++] = s; }
        if (n > 0) {
            for (i2 = n - 1, xp = 0xEA + i2 * 20, q = &out[i2]; i2 >= 0; xp -= 20, q--, i2--) {
                ICONS2->v4(xp, 0, (*q)->p->x1F);
            }
        }
    }
    ICONS->v4(0x174, 0, affinityIconIndex(Aff(u)));
    o = unitFindSupportTargetUnit(u);
    k = 0x1A6;
    if (o) {
        ICONS->v4(k, 0, affinityIconIndex(Aff(o)));
        unitListTextDrawShaded(2, r5, (void*)personDisplayName(o->ec), 32.0f + (x + (f32)k), y);
    } else {
        unitListTextDrawShaded(2, r5, lbl_80389CD8, 32.0f + (x + (f32)k), y);
    }
}
}
