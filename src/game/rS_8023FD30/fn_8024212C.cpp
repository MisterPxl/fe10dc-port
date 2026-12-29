#include "game/names.h"
#include "game/rS_8023FD30/types.h"
/* Talk list proc update: tracks the current row, handles confirm, help and cancel input. */
struct Pt16 { s16 x, y; };
#if TARGET_PC
class Item {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); }
};
#else
class Item {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual int v20();
};
#endif
#if TARGET_PC
class ListW {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    u32 v30() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x30); }
};
#else
class ListW {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual u32 v30();
};
#endif
#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48();
};
#endif
extern "C" {
extern u32 lbl_804CB700;
extern Pad* lbl_804CB5B8;
extern u32 lbl_8041EB20[];
extern char lbl_803728A8[];
ListW* uiTaskWindowFindById(void*, s32, s32);
Item* conversationListSelectedEntry(ListW*);
void uiTaskWindowUpdateFirst(void*);
BOOL helpWindowIsOpen(u32*);
void* infoSelectUnitHelp(ListW*);
void helpWindowShowText(u32*, void*, f32, f32);
void procBasePopupHelpSpawn(const char*, void*, f32, f32);
void nodeUnblock(void*);
void soundSfxStart(const char*, f32);
void helpWindowOpenFromList(u32*, void*, void*, f32, f32);
void helpWindowClose(u32*);
void procScriptGotoState(void*, s32);
}
static inline BOOL inputBlocked() {
    u32 a = *(volatile u32*)&lbl_804CB700;
    u32 b = *(volatile u32*)&lbl_804CB700;
    BOOL r = 0;
    if ((a & 0x10) && !(b & 0x20)) r = 1;
    return r;
}
#if TARGET_PC   /* r is the {x, y} pair as the host returns it: x in the low half */
static inline Pt16 mk(u32 r) { Pt16 t; t.x = (s16)r; t.y = (s16)(r >> 16); return t; }
#else
static inline Pt16 mk(u32 r) { Pt16 t; t.x = r >> 16; t.y = r; return t; }
#endif
extern "C" {
void conversationListInputUpdate(void* proc) {
    ListW* a = uiTaskWindowFindById(proc, 0x81, 0);
    Item* cur = conversationListSelectedEntry(a);
    uiTaskWindowUpdateFirst(proc);
    if (cur != conversationListSelectedEntry(a)) {
        cur = conversationListSelectedEntry(a);
        if (helpWindowIsOpen(lbl_8041EB20)) {
            Pt16 p = mk(a->v30()); helpWindowShowText(lbl_8041EB20, infoSelectUnitHelp(a), p.x, p.y);
        }
    }
    if (!inputBlocked()) {
        u32 k = lbl_804CB5B8->v48();
        if ((k & 0x400) && !helpWindowIsOpen(lbl_8041EB20)) {
            if (cur->v20()) {
                Pt16 p = mk(a->v30()); procBasePopupHelpSpawn(lbl_803728A8 + 0x25, proc, p.x, p.y);
            } else {
                nodeUnblock(proc);
                soundSfxStart(lbl_803728A8 + 0x37, 0.0f);
            }
        } else if ((k & 0x2000) && !helpWindowIsOpen(lbl_8041EB20)) {
            Pt16 p = mk(a->v30()); helpWindowOpenFromList(lbl_8041EB20, proc, infoSelectUnitHelp(a), p.x, p.y);
            lbl_8041EB20[0] |= 2;
        } else if ((k & 0x2800) && helpWindowIsOpen(lbl_8041EB20)) {
            helpWindowClose(lbl_8041EB20);
        } else if ((k & 0x800) && !helpWindowIsOpen(lbl_8041EB20)) {
            procScriptGotoState(proc, 7);
            soundSfxStart(lbl_803728A8 + 0x47, 0.0f);
        }
    }
}
}
