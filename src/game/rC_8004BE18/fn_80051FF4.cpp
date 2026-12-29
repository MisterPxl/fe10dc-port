#include "game/names.h"
#include "game/rC_8004BE18/helpbox.h"
#pragma use_lmw_stmw on
#if TARGET_PC
class CmdV {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void _vpad0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void _vpad1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void _vpad2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void _vpad3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void _vpad4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void _vpad5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void _vpad6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void _vpad7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void _vpad8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void _vpad9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void _vpad10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void _vpad11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void _vpad12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void _vpad13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void _vpad14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void _vpad15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void _vpad16() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void _vpad17() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void _vpad18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void _vpad19() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); }
    int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); }
};
#else
class CmdV {
public:
    VPAD(0) VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
    VPAD(8) VPAD(9) VPAD(10) VPAD(11) VPAD(12) VPAD(13) VPAD(14) VPAD(15)
    VPAD(16) VPAD(17) VPAD(18) VPAD(19)
    virtual int v58();
};
#endif
#if TARGET_PC
typedef struct MCEntry {
    u8 pad0[0x34];
    FE10_P32(CmdV) cmd;
    u8 pad38[3];
    u8 b3b;
} MCEntry;
#else
typedef struct MCEntry {
    u8 pad0[0x34];
    CmdV* cmd;
    u8 pad38[3];
    u8 b3b;
} MCEntry;
#endif
extern "C" MCEntry* nodeTableAt(u8 id);
extern char lbl_80361B38[];
extern u8 lbl_804CB3F8;
extern u8 lbl_804CB410[8];
static inline int slotKind(void) {
    int k = 3;
    if (lbl_804CB3F8 == 0x33) {
        k = 0;
    }
    return k;
}
/* The table address goes through a named local (else it was materialised after
 * the kind), and the declaration order (found by a permutation search) puts the
 * loop counter in r27 below the slot byte. */
extern "C" void ordersMenuOpen(void* parent) {
    u8* p;
    CursorRef* slot;
    MCEntry* e;
    u8 b;
    int i;
    FlagTable* t;
    lbl_804CB3F8 = lbl_803CA870.b0c;
    if (lbl_804CB3F8 == 0x33) {
        noticePopupAdd((void*)messageTextResolve(lbl_80361B38), 0, 0x28, 0);
    } else {
        noticePopupAdd((void*)messageTextResolve(lbl_80361B38 + 0xa), 0, 0x28, 0);
    }
    p = (u8*)menuNodeCreate(lbl_804CB410, parent, 0);
    if (p) {
        t = &lbl_803CAB38;
        slot = gameDataArmyOrders(t, slotKind());
        if (slot) {
            for (i = 0; i < *(s8*)(p + 0xa4); i++) {
                e = nodeTableAt(p[0x40 + i]);
                b = slot->b4;
                if (b == (u8)e->cmd->v58()) {
                    p[0xa6] = p[0xa7] = e->b3b;
                    break;
                }
            }
        }
    }
}
