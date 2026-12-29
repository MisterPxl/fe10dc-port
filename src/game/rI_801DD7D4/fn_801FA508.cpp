#include "game/names.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef float f32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0
#define NULL 0
extern "C" {
extern u32 lbl_804CB700;
extern char lbl_803E7290[];
extern char lbl_803C8E80[];
struct C4 { u8 r, g, b, a; };
int textLineHeightScaled(int, f32);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void*, void*);
#endif
void gfxClearStateCallback(void);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void gfxSetQuadPos(f32, f32);
void gfxTextSetOffsetX(int, f32);
void gfxAppendText(const char*);
void textDrawAligned(int, int, int, const char*);
void scrollListRowFrameDraw(int, int, int, int);
const char* messageTextResolve(const char*);
void textDrawFormattedSized(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);
void textDrawFormattedSimple(int, int, int, const char*, ...);
C4* textColourGet(int i);
void gfxSetColourPacked(C4);
void textDrawNumberAligned(int, int, int, int, int);
u32* uiNodeMapPoint(void*, void*, void*);
void uiWindowApplyScissor(void* p, void* arg);
}
struct DB { u8 pad[0x44]; };
#if TARGET_PC
class DV : public DB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); }
    int v18(int a0, int a1, int a2) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0, a1, a2); }
    int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); }
    int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); }
};
#else
class DV : public DB {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14();
    virtual int v18(int, int, int);
    virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48();
    virtual int v4C(); virtual int v50();
};
#endif
#define FONT ((DV*)lbl_803E7290)
#if TARGET_PC
class WV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } };
#else
class WV { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual int v30(); virtual int v34(); };
#endif
static inline void ALPHA(f32 f) { gfxStateBegin(); gfxDepthAdd(f); gfxStateEnd(); }

extern "C" {
extern u8 lbl_803CA870[0x10];
#if TARGET_PC
#define G0 (((void*)fe10_p32(*(uint32_t*)(lbl_803CA870))))
#else
#define G0 (*(void**)lbl_803CA870)
#endif
extern char lbl_804CA990[8];
int unitEquippedWeaponIndex(void*);
void unitEquipWeapon(void*, int);
void unitAnimRecordStartByName(void*, void*, int, int, int);
void unitPanelModelAttach(void*, void*);
int unitItemListNextSlot(void*, int);
int unitItemListFirstEmptySlot(void*);
void uiSlideTaskMoveEntryToEnd(void*, void*);
s16* fn_801E2204x(void*, void*, void*);
u32* fn_801E2204y(void*, void*, void*);
struct RO { u8 p[0x1e]; s16 x1e, x20; u8 p2[0x36]; s16 x58[12]; };
#if TARGET_PC
struct RM { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } };
#else
struct RM { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual int v30(); virtual int v34(); };
#endif
struct LL { u8 p[0x4c]; u8 x4c; u8 x4d; u8 p4e[2]; s16 x50; u8 p52[2]; s16 x54, x56; };
struct Bx { u8 p[0x40]; int x40, x44; };
#if TARGET_PC
struct OO { u8 p[0x44]; FE10_P32(Bx) x44; u8 p48[4]; FE10_P32(LL) x4c; u8 p50[4]; FE10_P32(u8) x54; FE10_P32(Bx) x58; };
#else
struct OO { u8 p[0x44]; Bx* x44; u8 p48[4]; LL* x4c; u8 p50[4]; u8* x54; Bx* x58; };
#endif
#define CLEAR_MENU(o) \
    if (unitEquippedWeaponIndex(lbl_803CA870) < 0) unitEquipWeapon(lbl_803CA870, -1);
static inline void refresh(void* g) {
    if ((s8)unitEquippedWeaponIndex(g) < 0) unitEquipWeapon(g, -1);
}
static inline void setA(Bx* b, const int& v) { b->x40 = v; b->x44 = v; if (v == 0) b->x40 = v; }
void convoyListsLeave(OO* o) {
    if ((s8)unitEquippedWeaponIndex(G0) < 0) unitEquipWeapon(G0, -1);
    if (G0) unitAnimRecordStartByName(G0, lbl_804CA990, 4, 0, 0);
    if (o->x44 && o->x44->x40) unitPanelModelAttach(o->x44, (void*)o->x44->x40);
    {
    int z = 0;
    o->x54[0x51] = z;
    {
    LL* l = o->x4c;
    l->x50 = unitItemListNextSlot(l, 0);
    }
    {Bx* b = o->x58; b->x40 = z; b->x44 = z; if (!b->x40) b->x40 = z;}
    }
}
void unitRestoreAndIdleList(OO* o) {
    if ((s8)unitEquippedWeaponIndex(G0) < 0) unitEquipWeapon(G0, -1);
    if (G0) unitAnimRecordStartByName(G0, lbl_804CA990, 4, 0, 0);
    if (o->x44 && o->x44->x40) unitPanelModelAttach(o->x44, (void*)o->x44->x40);
    {
    int z = 0;
    LL* l = o->x4c;
    l->x4c = z;
    l->x50 = unitItemListNextSlot(l, 0);
    {Bx* b = o->x58; b->x40 = z; b->x44 = z; if (!b->x40) b->x40 = z;}
    }
}

}
