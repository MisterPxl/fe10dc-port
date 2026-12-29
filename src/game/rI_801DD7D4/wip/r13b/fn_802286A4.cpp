#include "game/names.h"
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void uiBrightnessTaskCreate(void*, void*, int, f32);
void uiFadeTaskCreate(void*, void*, int);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
f32 uiWindowChainAlpha(void*);
f32 uiWindowChainBrightness(void*);
void unitPanelModelAttach(void*, void*);
void nodeUnblock(void*);
void procScriptGotoState(void*, int);
void* skillRecordAt(int);
int skillTableCapacityUsed(void*);
#if TARGET_PC
FE10_PROTO void talkWindowResetForMessage(void*);
#else
void* talkWindowResetForMessage(void*);
#endif
extern char lbl_80371E1C[];
extern u8 lbl_803CA870[0x130];
extern u8 lbl_8038FB98[];
#if TARGET_PC
FE10_PROTO void warehouseRecipientCanReceiveItem(void* p, ptr32<const void>);
#else
void warehouseRecipientCanReceiveItem(void* p, void* arg);
#endif
struct XY { s16 x, y; };
#if TARGET_PC
class MV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); } };
#else
class MV { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*); };
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct Wy { FE10_P32(void) vt; int rc; s16 id; s16 x, y; u8 pe[0x22]; f32 a30, a34; u8 p38[4]; FE10_P32(Wy) parent; FE10_P32(const char) a40; u8 p44[8]; u8 a4c, a4d, a4e, p4f; u8 a50, a51; u8 p52[2]; FE10_P32(void) a54; u8 p58[8]; u8 a60; u8 p61[7]; u8 a68; u8 p69[0x13]; FE10_P32(void) a7c; int a80; };
#else
struct Wy { void* vt; int rc; s16 id; s16 x, y; u8 pe[0x22]; f32 a30, a34; u8 p38[4]; Wy* parent; const char* a40; u8 p44[8]; u8 a4c, a4d, a4e, p4f; u8 a50, a51; u8 p52[2]; void* a54; u8 p58[8]; u8 a60; u8 p61[7]; u8 a68; u8 p69[0x13]; void* a7c; int a80; };
#endif
static inline void mv(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeB(s, w, &p, f); }
static inline void mv3(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, f); }
#if TARGET_PC
struct HH { u8 p[0x64]; FE10_P32(const char) a64; };
#else
struct HH { u8 p[0x64]; const char* a64; };
#endif
#if TARGET_PC
struct WU { WF w; f32 a40; FE10_P32(void) a44; FE10_P32(void) a48; };
#else
struct WU { WF w; f32 a40; void* a44; void* a48; };
#endif
static inline WU* newU(void) {
    WU* o = (WU*)fn_80079150(0x4c);
    if (o != NULL) {
        wfInit(&o->w, 0x191, 0x45, 0x297, 0x13b, 0x106, 0xf6, 0x1b8, 0x10);
        o->w.vt = lbl_8038FB98;
        o->a40 = -1.0f;
        o->a44 = 0;
        o->a48 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline void newUnit(void* s, void* u) {
    WU* o = newU();
    o->w.id = 0x86;
    o->w.a28 = 8;
    {
#if TARGET_PC
        void* g = ((void*)fe10_p32(*(u32*)(lbl_803CA870)));
#else
        void* g = *(void**)lbl_803CA870;
#endif
        f32 f;
        o->a44 = g;
        f = g != NULL ? (f32)skillTableCapacityUsed((u8*)g + 0x12c) : -1.0f;
        o->a40 = f;
    }
    o->a48 = u;
    uiSlideTaskInsertEntry(s, o);
    mv(s, (Wy*)o, 0x13d, o->w.y0, 1);
}
struct B3 { u8 p[0x4c]; u8 a4c; };
static inline void c0(B3* q) { q->a4c = 0; }
void eduSkillDropPanelsOpen(void* s) {
    /*P*/
    u8* g;
    void* u;
    Wy* a;
    Wy* b;
/*E*/
    g = lbl_803CA870;
    u = skillRecordAt(*(int*)(g + 0x18));
    a = (Wy*)uiTaskWindowFindById(s, 0x83, 0);
    b = (Wy*)uiTaskWindowFindById(s, 0x87, 0);
    switch (g[0xc]) {
    case 0x81:
        /*Q*/
#if TARGET_PC   /* the original does this; the draft does not */
        c0((B3*)uiTaskWindowFindById(s, 0x82, 0));
        mv3(s, b, 0x191, b->y, 0);
#endif
        mv3(s, a, 0x1a4, a->y, 0);
        newUnit(s, u);
        nodeUnblock(s);
        break;
    case 0x80:
        procScriptGotoState(s, 0xd);
        break;
    }
}
}
