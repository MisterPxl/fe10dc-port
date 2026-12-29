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
void uiWindowTaskDestroy(void*, int);
void itemSlotDtor(void*, int);
void forgeShopKindListSlideIn(void*);
void rectFadeProcSpawnIn(void*, int);
#if TARGET_PC
class RO { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } int rc; };
#else
class RO { public: virtual void destroy(int); int rc; };
#endif
#define REL(o, f) { RO* p = o->f; if (p != NULL) { if (--p->rc == 0 && p != NULL) p->destroy(1); o->f = NULL; } }
#if TARGET_PC
struct R7 { u8 p[0x44]; FE10_P32(RO) a44; FE10_P32(RO) a48; FE10_P32(RO) a4c; FE10_P32(RO) a50; FE10_P32(RO) a54; FE10_P32(RO) a58; FE10_P32(RO) a5c; };
#else
struct R7 { u8 p[0x44]; RO* a44; RO* a48; RO* a4c; RO* a50; RO* a54; RO* a58; RO* a5c; };
#endif
void procBaseAssignSkillDtor(R7* o) {
    if (o != NULL) {
        REL(o, a5c)
        REL(o, a44)
        REL(o, a48)
        REL(o, a4c)
        REL(o, a50)
        REL(o, a58)
        REL(o, a54)
        uiWindowTaskDestroy(o, 0);
    }
}
extern u32 lbl_804CB878;
#if TARGET_PC
struct R6 { u8 p[0x40]; u8 a40[0x28]; FE10_P32(RO) a68; FE10_P32(RO) a6c; FE10_P32(RO) a70; FE10_P32(RO) a74; FE10_P32(RO) a78; FE10_P32(RO) a7c; };
#else
struct R6 { u8 p[0x40]; u8 a40[0x28]; RO* a68; RO* a6c; RO* a70; RO* a74; RO* a78; RO* a7c; };
#endif
void procBaseForgeShopDtor(R6* o) {
    lbl_804CB878 &= ~0x10;
    if (o != NULL) {
        REL(o, a68)
        REL(o, a6c)
        REL(o, a70)
        REL(o, a74)
        REL(o, a78)
        REL(o, a7c)
        itemSlotDtor(o->a40, -1);
        uiWindowTaskDestroy(o, 0);
    }
}
#if TARGET_PC
struct R3 { u8 p[0x6c]; FE10_P32(RO) a6c; FE10_P32(RO) a70; u8 p74[8]; FE10_P32(RO) a7c; u8 p80[8]; FE10_P32(u8) a88; FE10_P32(void) a8c; };
#else
struct R3 { u8 p[0x6c]; RO* a6c; RO* a70; u8 p74[8]; RO* a7c; u8 p80[8]; u8* a88; void* a8c; };
#endif
void forgeShopReturnToKindList(R3* s) {
    WY* a = (WY*)uiTaskWindowFindById(s, 6, 0);
    WY* c;
    WY* d;
    WY* e;
    uiTaskWindowFindById(s, 0xa, 0);
    c = (WY*)uiTaskWindowFindById(s, 7, 0);
    d = (WY*)uiTaskWindowFindById(s, 9, 0);
    e = (WY*)uiTaskWindowFindById(s, 8, 0);
    mvx(s, a, a->x, -0x24, 0);
    mvx(s, c, -0x34, c->y, 0);
    if (d != NULL) mvx(s, d, 0x1a4, d->y, 0);
    mvx(s, e, 0x17e, e->y, 0);
    REL(s, a6c)
    REL(s, a70)
    REL(s, a7c)
    forgeShopKindListSlideIn(s);
#if TARGET_PC
    talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 8))));
#else
    talkWindowResetForMessage(*(void**)(s->a88 + 8));
#endif
    rectFadeProcSpawnIn(s->a8c, 0xc);
    procScriptGotoState(s, 3);
}
}
