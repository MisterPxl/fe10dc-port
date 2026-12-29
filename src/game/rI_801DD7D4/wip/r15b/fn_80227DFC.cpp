#include "game/names.h"
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void uiSlideTaskCreate(void*, void*, void*, int);
s16 eduSkillNearestLiveSlot(void*, int);
void** eduUnitListSelectedSlot(void*);
extern char lbl_80371E1C[];
extern u8 lbl_8038FBD0[];
struct XY { s16 x, y; };
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct Wy { FE10_P32(void) vt; int rc; s16 id; s16 x, y; u8 pe[0x22]; f32 a30, a34; u8 p38[4]; FE10_P32(Wy) parent; FE10_P32(const char) a40; u8 p44[8]; u8 a4c, a4d, a4e, p4f; s16 a50; };
#else
struct Wy { void* vt; int rc; s16 id; s16 x, y; u8 pe[0x22]; f32 a30, a34; u8 p38[4]; Wy* parent; const char* a40; u8 p44[8]; u8 a4c, a4d, a4e, p4f; s16 a50; };
#endif
#if TARGET_PC
struct S5 { u8 p[0x48]; FE10_P32(Wy) a48; u8 p4c[0xc]; FE10_P32(Wy) a58; };
#else
struct S5 { u8 p[0x48]; Wy* a48; u8 p4c[0xc]; Wy* a58; };
#endif
#if TARGET_PC
struct WU { WF w; FE10_P32(void) a40; FE10_P32(void) a44; FE10_P32(void) a48; };
#else
struct WU { WF w; void* a40; void* a44; void* a48; };
#endif
static inline void mv(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeB(s, w, &p, f); }
static inline void mv4(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreate(s, w, &p, f); }
struct WB2 { u8 p[0x4c]; bool a4c; }; struct WB3 { u8 p[0x4c]; u8 b:1; u8 c:7; }; struct WB4 { u8 p[0x4c]; s8 a4c; };
#if TARGET_PC
struct HH { u8 p[0x64]; FE10_P32(const char) a64; };
#else
struct HH { u8 p[0x64]; const char* a64; };
#endif
static inline void setHelpR(void* s, const char* const& str) { HH* h = (HH*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
static inline void clr(Wy* a) { a->a4c = 0; }
static inline void clrb(Wy* a, u8 v) { a->a4c = v; }
static inline void clrb2(Wy* a, bool v) { a->a4c = v; }
static inline void* getZ(Wy* a) { void* r = NULL; if (eduUnitListSelectedSlot(a) != NULL) r = *eduUnitListSelectedSlot(a); return r; }
static inline void* getZ2(Wy* a) { void** p = eduUnitListSelectedSlot(a); return p != NULL ? *eduUnitListSelectedSlot(a) : 0; }
static inline void* getU(Wy* a) { if (eduUnitListSelectedSlot(a) != NULL) return *eduUnitListSelectedSlot(a); return NULL; }
static inline void* getV(Wy* a) { void** p = eduUnitListSelectedSlot(a); if (p != NULL) return *eduUnitListSelectedSlot(a); return NULL; }
static inline void* getW(Wy* a) { return eduUnitListSelectedSlot(a) != NULL ? *eduUnitListSelectedSlot(a) : NULL; }
static inline void getX(Wy* a, void*& u) { if (eduUnitListSelectedSlot(a) != NULL) u = *eduUnitListSelectedSlot(a); else u = NULL; }
void eduSkillDropSelectEnter(S5* s) {
/*P*/
    Wy* a;
    Wy* b;
    void* u;
    Wy* d;
/*E*/
    a = (Wy*)uiTaskWindowFindById(s, 0x82, 0);
    a->a4c = 0;
    {
        int v = eduSkillNearestLiveSlot(a, a->a50);
        a->a50 = v & ~(v >> 31);
    }
    u = getZ(a);
    b = (Wy*)uiTaskWindowFindById(s, 0x87, 0);
    if (b == NULL) {
        WU* o = (WU*)fn_80079150(0x4c);
        b = (Wy*)o;
        if (o != NULL) {
            wfInit(&o->w, 0x191, 0x45, 0x297, 0x10b, 0x106, 0xc6, 0x1cc, 0x10);
            o->w.vt = lbl_8038FBD0;
            o->a40 = 0;
            ((VO0N*)o)->v2C();
        }
        ((WF*)b)->id = 0x87;
        ((WF*)b)->a28 = 8;
        b->a40 = (const char*)u;
        uiSlideTaskInsertEntry(s, b);
    }
    if (b->x != 0x13d) mv(s, b, 0x13d, b->y, 1);
    b = (Wy*)uiTaskWindowFindById(s, 0x88, 0);
    if (b == NULL) { b = s->a58; uiSlideTaskInsertEntry(s, b); }
    if (b->x != 0x144) mv(s, b, 0x144, b->y, 1);
    d = (Wy*)uiTaskWindowFindById(s, 0x83, 0);
    if (d == NULL) {
        b = s->a48;
        uiSlideTaskInsertEntry(s, b);
        if (b->x != 0x150 || b->y != 0x112) mv(s, b, 0x150, 0x112, 0);
    } else {
        if (d->x != 0x150 || d->y != 0x112) mv4(s, d, 0x150, 0x112, 0);
    }
    {
        Wy* t = (Wy*)uiTaskWindowFindById(s, 0x80, 0);
        const char* c = lbl_80371E1C;
        t->a40 = c + 0x8a;
        uiSlideTaskMoveEntryToEnd(s, a);
        setHelpR(s, c + 0x76);
    }
}
}
