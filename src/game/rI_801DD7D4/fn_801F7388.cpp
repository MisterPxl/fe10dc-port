#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
extern char lbl_8036F03C[];
extern u8 lbl_8038D668[];
typedef struct Pt { s16 x, y; } Pt;
#if TARGET_PC   /* r is the {x, y} pair as the host returns it: x in the low half */
static inline Pt mk(u32 r) { Pt p; p.x = (s16)r; p.y = (s16)(r >> 16); return p; }
#else
static inline Pt mk(u32 r) { Pt p; p.x = r >> 16; p.y = r; return p; }
#endif
struct Win { u32 flags; u8 pad[0x100]; };
extern Win lbl_8041EB20;
#if TARGET_PC
struct LBL { FE10_P32(u8) x0; u8 pad[0x12c]; };
#else
struct LBL { u8* x0; u8 pad[0x12c]; };
#endif
extern LBL lbl_803CA870;
void* unitItemListSelectedSlot(void*);
void uiTaskWindowUpdateFirst(void*);
int helpWindowIsOpen(Win*);
void helpWindowShowItem(Win*, void*, f32, f32);
void helpWindowClose(Win*);
void helpWindowOpenForItem(Win*, void*, void*, f32, f32);
void soundSfxStart(const char*, f32);
void* unitEquipItem(void*, int);
struct UB { u32 x0, x4; };
UB* itemSlotAttrsPtr(void*);
void* spriteCreateActive(void*, void*);
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
#if TARGET_PC
FE10_PROTO struct Inv * unitEquippedWeaponSlot(void*);
#else
int unitEquippedWeaponSlot(void*);
#endif
#if TARGET_PC
FE10_PROTO p32ret unitAccessoryItemNone(...);
#else
int unitAccessoryItemNone(void*);
#endif
void procBasePopupHelpSpawn(const char*, void*, f32, f32);
#if TARGET_PC
struct IN { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
struct IN { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
#endif
extern IN* lbl_804CB5B8;
#if TARGET_PC
struct LV { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } u32 v30() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x30); } void v34(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34, a0); } int v38(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); } };
#else
struct LV { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual u32 v30(); virtual void v34(void*); virtual int v38(void*); };
#endif
struct LM { u8 p[0x4c]; u8 x4c; u8 p2[3]; s16 x50; };
#if TARGET_PC
struct PR { u8 p[0x4c]; FE10_P32(LM) x4c; };
#else
struct PR { u8 p[0x4c]; LM* x4c; };
#endif
#define HEAD \
    prev = unitItemListSelectedSlot(m); \
    uiTaskWindowUpdateFirst(o); \
    if (prev != unitItemListSelectedSlot(m)) { \
        prev = unitItemListSelectedSlot(m); \
        if (helpWindowIsOpen(&lbl_8041EB20)) { \
            if (prev) { \
                Pt q = mk(((LV*)m)->v30()); \
                helpWindowShowItem(&lbl_8041EB20, prev, q.x, q.y); \
            } else { \
                helpWindowClose(&lbl_8041EB20); \
            } \
        } \
    }
void equipItemListRun(PR* o) {
        LM* m;
    void* prev;
    u32 sh;
    s16 sv;
    u32 rep;
    void* u;
    m = o->x4c;
    HEAD;
    if (inputBlocked()) return;
    rep = lbl_804CB5B8->v48();
    if ((rep & 0x400) && prev && !helpWindowIsOpen(&lbl_8041EB20)) {
        sh = (u32)lbl_803CA870.x0;
        if (!((LV*)m)->v38(prev)) {
            soundSfxStart(lbl_8036F03C + 0xf3, 0.0f);
            return;
        }
        soundSfxStart(lbl_8036F03C + 0x11b, 0.0f);
#if TARGET_PC
        u = unitEquipItem(fe10_p32(sh), m->x50);
#else
        u = unitEquipItem((void*)sh, m->x50);
#endif
        if (itemSlotAttrsPtr(u)->x4 & 0x11) {
#if TARGET_PC
            ((LV*)m)->v34(fe10_p32(sh));
#else
            ((LV*)m)->v34((void*)sh);
#endif
        } else {
            sv = m->x50;
#if TARGET_PC
            ((LV*)m)->v34(fe10_p32(sh));
#else
            ((LV*)m)->v34((void*)sh);
#endif
            m->x50 = sv;
        }
#if TARGET_PC
        if ((itemSlotAttrsPtr(u)->x0 & 0x100) || (*(u32*)fe10_p32(sh + 0x10c) & 0x800000))
#else
        if ((itemSlotAttrsPtr(u)->x0 & 0x100) || (*(u32*)(sh + 0x10c) & 0x800000))
#endif
        {
            spriteCreateActive(lbl_8038D668, o);
        }
        return;
    }
    if ((rep & 0x2000) && !helpWindowIsOpen(&lbl_8041EB20) && prev) {
        Pt q = mk(((LV*)m)->v30());
        helpWindowOpenForItem(&lbl_8041EB20, o, prev, q.x, q.y);
        lbl_8041EB20.flags |= 2;
        return;
    }
    if ((rep & 0x2800) && helpWindowIsOpen(&lbl_8041EB20)) {
        helpWindowClose(&lbl_8041EB20);
        return;
    }
    if ((rep & 0x800) && !helpWindowIsOpen(&lbl_8041EB20)) {
        procScriptGotoState(o, 0x15);
        soundSfxStart(lbl_8036F03C + 0x3b, 0.0f);
    }
}

#if TARGET_PC
struct SB { u8 p[0x1c1]; u8 r : 7; u8 f : 1; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct SB { u8 p[0x1c1]; u8 f : 1; u8 r : 7; };
#endif
void unequipListRun(PR* o) {
        LM* m;
    u32 sh;
    int k;
    s16 sv;
    u32 rep;
    void* prev;
    m = o->x4c;
    HEAD;
    if (inputBlocked()) return;
    rep = lbl_804CB5B8->v48();
    if ((rep & 0x400) && prev && !helpWindowIsOpen(&lbl_8041EB20)) {
        sh = (u32)lbl_803CA870.x0;
        if (!((LV*)m)->v38(prev)) {
            soundSfxStart(lbl_8036F03C + 0xf3, 0.0f);
            return;
        }
        soundSfxStart(lbl_8036F03C + 0x148, 0.0f);
        {
            SB* b = (SB*)(lbl_803CA870.x0 + m->x50 * 0x28);
            b->f = 0;
        }
        sv = m->x50;
#if TARGET_PC
        ((LV*)m)->v34(fe10_p32(sh));
#else
        ((LV*)m)->v34((void*)sh);
#endif
        m->x50 = sv;
        k = 1;
#if TARGET_PC
        if (!unitEquippedWeaponSlot(fe10_p32(sh)) && !unitAccessoryItemNone(fe10_p32(sh))) k = 0;
#else
        if (!unitEquippedWeaponSlot((void*)sh) && !unitAccessoryItemNone((void*)sh)) k = 0;
#endif
        if (itemSlotAttrsPtr(prev)->x0 & 0x100) {
            spriteCreateActive(lbl_8038D668, o);
        }
        if (k == 0) goto X;
        return;
    }
    if ((rep & 0x2000) && !helpWindowIsOpen(&lbl_8041EB20) && prev) {
        Pt q = mk(((LV*)m)->v30());
        helpWindowOpenForItem(&lbl_8041EB20, o, prev, q.x, q.y);
        lbl_8041EB20.flags |= 2;
        return;
    }
    if ((rep & 0x2800) && helpWindowIsOpen(&lbl_8041EB20)) {
        helpWindowClose(&lbl_8041EB20);
        return;
    }
    if ((rep & 0x800) && !helpWindowIsOpen(&lbl_8041EB20)) {
X:
        procScriptGotoState(o, 0x18);
        soundSfxStart(lbl_8036F03C + 0x3b, 0.0f);
    }
}
void useItemListRun(PR* o) {
        LM* m;
    void* prev;
    u32 rep;
    m = o->x4c;
    m->x4c = 1;
    HEAD;
    if (inputBlocked()) return;
    rep = lbl_804CB5B8->v48();
    if ((rep & 0x400) && prev && !helpWindowIsOpen(&lbl_8041EB20)) {
        if (!((LV*)m)->v38(prev)) {
            Pt q = mk(((LV*)m)->v30());
            procBasePopupHelpSpawn(lbl_8036F03C + 0x173, o, q.x, q.y);
            return;
        }
        soundSfxStart(lbl_8036F03C + 0x2b, 0.0f);
        nodeUnblock(o);
        return;
    }
    if ((rep & 0x2000) && !helpWindowIsOpen(&lbl_8041EB20) && prev) {
        Pt q = mk(((LV*)m)->v30());
        helpWindowOpenForItem(&lbl_8041EB20, o, prev, q.x, q.y);
        lbl_8041EB20.flags |= 2;
        return;
    }
    if ((rep & 0x2800) && helpWindowIsOpen(&lbl_8041EB20)) {
        helpWindowClose(&lbl_8041EB20);
        return;
    }
    if ((rep & 0x800) && !helpWindowIsOpen(&lbl_8041EB20)) {
        procScriptGotoState(o, 0x1c);
        soundSfxStart(lbl_8036F03C + 0x3b, 0.0f);
    }
}
}
