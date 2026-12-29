#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
void fn_80079210(void*);
void* uiTaskWindowFindById(void*, int, int);
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void talkWindowResetForMessage(void*);
void soundSfxStart(const char*, f32);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void uiBrightnessTaskCreate(void*, void*, int, f32);
void uiFadeTaskCreateOut(void*, void*, int);
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
extern u8 lbl_803CA870[0x130];
extern u8 lbl_803CAB38[0x988];
extern char lbl_80372600[];
struct XY { s16 x, y; };
#if TARGET_PC
struct Wi { u8 p[0x40]; FE10_P32(const char) a40; u8 p44[0x20]; FE10_P32(const char) a64; };
#else
struct Wi { u8 p[0x40]; const char* a40; u8 p44[0x20]; const char* a64; };
#endif
struct WY { u8 p[0xa]; s16 x, y; };
#if TARGET_PC
struct Sm { u8 p[0x88]; FE10_P32(u8) a88; };
#else
struct Sm { u8 p[0x88]; u8* a88; };
#endif
static inline void mvx(void* s, WY* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, f); }
static inline void setHelpV(void* s, const char* str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
#define SL12 virtual int s08(); virtual int s0C(); virtual int s10(); virtual int s14(); virtual int s18(); virtual int s1C(); virtual int s20(); virtual int s24(); virtual int s28(); virtual int s2C(); virtual int s30(); virtual int s34();
class V38 { public: SL12 virtual void v38(int); };
class V382 { public: SL12 virtual void v38(int, int); };
void uiSlideTaskInsertEntry(void*, void*);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void uiSlideTaskCreate(void*, void*, void*, int);
void* fn_80079150(int);
void* messageWindowBuildYesNo(const char*, const char*);
void* menuNodeCreate(void*, void*, int);
void* skillRecordAt(int);
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WF { FE10_P32(void) vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26; s16 a28; u8 p2a[2]; f32 sx, sy, sz; int flags; int a3c; };
#else
struct WF { void* vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26; s16 a28; u8 p2a[2]; f32 sx, sy, sz; int flags; int a3c; };
#endif
extern u8 lbl_8038CB1C[];
static inline void wfInit(WF* w, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    w->rc = 0;
    w->vt = lbl_8038CB1C;
    w->id = -1;
    w->x0 = x0; w->y0 = y0; w->x1 = x1; w->y1 = y1;
    w->ix0 = 0; w->iy0 = 0; w->ix1 = ix1; w->iy1 = iy1;
    w->a1a = 0; w->a1c = 0; w->tx = 0; w->ty = 0;
    w->c[0] = 0xff; w->c[1] = 0xff; w->c[2] = 0xff; w->c[3] = 0xff;
    w->a26 = a26; w->a28 = 0;
    w->sx = 1.0f; w->sy = 1.0f; w->sz = 1.0f;
    w->flags = fl; w->a3c = 0;
}

static inline void mv(void* s, WY* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeB(s, w, &p, f); }
static inline void mv2(void* s, WY* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreate(s, w, &p, f); }
static inline void setHelpR(void* s, const char* const& str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
extern char lbl_80371E1C[];
#if TARGET_PC
struct Wa { u8 p[0x40]; FE10_P32(const char) a40; };
#else
struct Wa { u8 p[0x40]; const char* a40; };
#endif
#if TARGET_PC
struct S54 { u8 p[0x48]; FE10_P32(void) a48; u8 p4c[8]; FE10_P32(void) a54; FE10_P32(void) a58; };
#else
struct S54 { u8 p[0x48]; void* a48; u8 p4c[8]; void* a54; void* a58; };
#endif
void eduSkillSelectSkillEnter(S54* s) {
    WY* b;
    WY* a = (WY*)uiTaskWindowFindById(s, 0x85, 0);
    if (a == NULL) {
        a = (WY*)s->a54;
        uiSlideTaskInsertEntry(s, a);
    }
    if (a->x != 0x13d) mv(s, a, 0x13d, a->y, 1);
    *((u8*)a + 0x54) = 0;
    b = (WY*)uiTaskWindowFindById(s, 0x88, 0);
    {
        if (b == NULL) {
            b = (WY*)s->a58;
            uiSlideTaskInsertEntry(s, b);
        }
        if (b->x != 0x144) mv(s, b, 0x144, b->y, 1);
    }
    b = (WY*)uiTaskWindowFindById(s, 0x83, 0);
    if (b == NULL) {
        b = (WY*)s->a48;
        uiSlideTaskInsertEntry(s, b);
        if (b->x != 0x150 || b->y != 0x112) mv(s, b, 0x150, 0x112, 0);
    } else if (b->x != 0x150 || b->y != 0x112) {
        mv2(s, b, 0x150, 0x112, 0);
    }
    { Wa* t = (Wa*)uiTaskWindowFindById(s, 0x80, 0); t->a40 = lbl_80371E1C + 0x8a; }
    uiSlideTaskMoveEntryToEnd(s, a);
    setHelpR(s, lbl_80371E1C + 0x76);
}
extern u8 lbl_8038FBD0[];
extern u8 lbl_803CA888[];
#if TARGET_PC
struct G2 { WF w; FE10_P32(void) a40; };
#else
struct G2 { WF w; void* a40; };
#endif
void eduSkillGetConfirmOpen(void* s) {
    void* u = skillRecordAt(*(int*)(lbl_803CA870 + 0x18));
    G2* o = (G2*)fn_80079150(0x4c);
    if (o != NULL) {
        wfInit(&o->w, 0x191, 0x45, 0x297, 0x10b, 0x106, 0xc6, 0x1cc, 0x10);
        o->w.vt = lbl_8038FBD0;
        o->a40 = 0;
        ((VO0N*)o)->v2C();
    }
    o->w.id = 0x87;
    o->w.a28 = 8;
    o->a40 = u;
    uiSlideTaskInsertEntry(s, o);
    mv(s, (WY*)o, 0x13d, o->w.y0, 1);
    {
        u8* m = (u8*)messageWindowBuildYesNo(0, 0);
        *(s16*)(m + 8) = 0x180;
        *(s16*)(m + 0xa) = 0x1b;
        m[0x24] = 1;
        menuNodeCreate(m, s, 0);
    }
    { Wa* t = (Wa*)uiTaskWindowFindById(s, 0x80, 0); t->a40 = lbl_80371E1C + 0xdf; }
    setHelpR(s, lbl_80371E1C + 0xf8);
}
}
