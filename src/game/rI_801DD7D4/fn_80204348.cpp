#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
void* procFindByScript(void*);
void* uiTaskWindowFindById(void*, int, int);
extern u8 lbl_8038FF24[];
#if TARGET_PC
struct E5 { u8 p[0x5c]; FE10_P32(u8) x5c; };
#else
struct E5 { u8 p[0x5c]; u8* x5c; };
#endif
struct It { u8 p[0x1f]; u8 x1f; };
#if TARGET_PC
struct Sl { FE10_P32(It) x0; u8 x4; u8 x5; };
#else
struct Sl { It* x0; u8 x4; u8 x5; };
#endif
int skillMenuRowStateGetOff(void) {
        u8* b;
    Sl* s;
    int off;
    It* q;
    int f;
    int i;
    b = ((E5*)uiTaskWindowFindById(procFindByScript(lbl_8038FF24), 0x82, 0))->x5c;
    f = 0;
    i = 0;
    off = 0;
    for (; i < 18; i++) {
        s = (Sl*)(b + 0x12c + off);
        if (s && (q = s->x0) != 0 && q->x1f && !(s->x5 & 1)) {
            f = 1;
            break;
        }
        off += 8;
    }
    int r = 2;
    if (f) r = 0;
    return r;
}
int skillTableCountRestricted(void*);
int unitSkillCapacityMax(void*);
int skillTableCapacityUsed(void*);
It* skillRecordAt(int);
int skillIsObtainable(It*, void*);
extern int lbl_804CB7A8;
struct X4 { u8 p[4]; s8 x4; };
int skillMenuRowStateGetOn(X4* o) {
    int found;
    u8* u;
    int i;
    o->x4 = 0;
    u = ((E5*)uiTaskWindowFindById(procFindByScript(lbl_8038FF24), 0x82, 0))->x5c;
    if ((u8)skillTableCountRestricted(u + 0x12c) >= 6) {
        o->x4 = -1;
        return 2;
    }
    {
        found = unitSkillCapacityMax(u);
        int d = found - skillTableCapacityUsed(u + 0x12c);
        if (d < 0) d = 0;
        if (d <= 0) {
            o->x4 = -2;
            return 2;
        }
    }
    found = 0;
    for (i = 0; i < lbl_804CB7A8; i++) {
        It* t = skillRecordAt(i);
        if (t->x1f && skillIsObtainable(t, u)) {
            found = 1;
            break;
        }
    }
    if (!found) {
        o->x4 = -3;
        return 2;
    }
    return 0;
}
void* spriteCreateActive(void*, void*);
void* procCreate(void*, void*);
void uiWindowTaskInit(void*);
u8 shopPersonLookupSell(void);
#if TARGET_PC   /* the proc scripts are the window table lbl_8038E1D0 (the host placeholders were empty: the
                   shop Sell process never started) */
extern "C" u8 lbl_8038E1D0[];
#define s_t0 (lbl_8038E1D0 + 0x0)
#define s_t1 (lbl_8038E1D0 + 0x13C)
#define s_t2 (lbl_8038E1D0 + 0x180)
#define s_t3 (lbl_8038E1D0 + 0x1C4)
#define s_t4 (lbl_8038E1D0 + 0x208)
#define s_t5 (lbl_8038E1D0 + 0x24C)
#define s_t6 (lbl_8038E1D0 + 0x290)
#define SADDR(p) ((int)fe10_c32(p))
#else
static u8 s_t0[0x13c];
static u8 s_t1[0x44];
static u8 s_t2[0x44];
static u8 s_t3[0x44];
static u8 s_t4[0x44];
static u8 s_t5[0x44];
static u8 s_t6[0x44];
#define SADDR(p) ((int)(p))
#endif
struct O4 { u8 p[0x40]; int x40; u8 x44; int x48; int x4c; };
O4* procBaseSellShopSpawn(void* p) {
    O4* o;
    if (p) o = (O4*)spriteCreateActive(s_t0, p); else o = (O4*)procCreate(s_t0, p);
    if (o) {
        uiWindowTaskInit(o);
        o->x40 = 0;
        o->x44 = 0;
        o->x48 = 0;
        o->x4c = 0;
    }
    o->x44 = shopPersonLookupSell();
    switch (o->x44) {
    case 1: o->x48 = SADDR(s_t1); break;
    case 2: o->x48 = SADDR(s_t2); break;
    case 3: o->x48 = SADDR(s_t3); break;
    case 4: o->x48 = SADDR(s_t4); break;
    case 5: o->x48 = SADDR(s_t5); break;
    case 6: o->x48 = SADDR(s_t6); break;
    }
    return o;
}
#if TARGET_PC
struct WV { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } const char* v0c() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } };
#else
struct WV { virtual void v08(); virtual const char* v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); };
#endif
int textWidthEscaped(const char*, int, f32);
int textHeightMeasureEscaped(const char*, int, f32);
void uiTextDrawColour(s16, s16, int, const char*, ...);
struct TF { u8 p[0x30]; s16 x30, x32; u8 p2[5]; u8 x39; };
void outfitMenuRowDrawLabel(WV* o, void* a, TF* t) {
    f32 x, y;
    int c;
    o->v50();
    x = t->x30;
    y = t->x32;
    x -= (f32)(textWidthEscaped(o->v0c(), -1, 1.0f) >> 1);
    y += (f32)((0x20 - textHeightMeasureEscaped(o->v0c(), -1, 1.0f)) >> 1);
    c = 0x1f;
    if (t->x39 == 2) c = 0;
    uiTextDrawColour(x, y, c, o->v0c());
}
}
