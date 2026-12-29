#include "game/names.h"
/* cursorTargetsPickInput (round 16). */
#include "game/rC_8004BE18/types.h"
#pragma use_lmw_stmw on
#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void _vpad0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void _vpad1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void _vpad2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void _vpad3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void _vpad4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void _vpad5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void _vpad6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void _vpad7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void _vpad8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void _vpad9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void _vpad10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void _vpad11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void _vpad12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void _vpad13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void _vpad14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void _vpad15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Pad {
public:
    VPAD(0) VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
    VPAD(8) VPAD(9) VPAD(10) VPAD(11) VPAD(12) VPAD(13) VPAD(14) VPAD(15)
    virtual u32 v48();
};
#endif
struct GCur { u8 pad[0x934]; f32 x; f32 y; };
struct MapG { u8 pad[0x710e]; s16 cost[0x1000]; u8 p910e[0xf18e - 0x910e]; s8 g5[0x1000]; u8 rest[0x2542c - 0x1018e]; };
extern "C" {
extern Pad* lbl_804CB5B8;
extern GCur lbl_803CAB38;
extern MapG lbl_803EC898;
extern u8 lbl_804CB728;
extern char lbl_80361B38[];
void* unitAtCursor(void);
void noticePopupPopAll(void);
void procScriptGotoState(void*, int);
}
/* Unit-command target cursor: track the cursor tile, confirm (0x400) or cancel (0x800). */
extern "C" void cursorTargetsPickInput(MenuProc* p) {
    u32 t = lbl_804CB5B8->v48();
    unitAtCursor();
    int x = (int)lbl_803CAB38.x;
    int y = (int)lbl_803CAB38.y;
    int i = (s8)x + (s8)y * 0x40;
    CursorRef* c;
    if (lbl_803EC898.g5[i] != 0 || lbl_803EC898.cost[i] < 0) {
        c = p->cursor;
        c->w0 = lbl_803CA870.unit;
        c->b4 = 0;
    } else {
        c = p->cursor;
        c->w0 = lbl_803CA870.unit;
        c->b4 = 3;
        if ((s8)x >= 0) {
            c->x = x;
        }
        if ((s8)y >= 0) {
            c->y = y;
        }
    }
    if (t & 0x400) {
        if (lbl_803EC898.g5[i] == 0 && lbl_803EC898.cost[i] >= 0) {
            lbl_804CB728 = 0;
            lbl_803CA870.pos13.x = x;
            lbl_803CA870.pos13.y = y;
            procScriptGotoState(p, 0x63);
            soundSfxStart(lbl_80361B38 + 0x15, 0.0f);
        }
    } else if (t & 0x800) {
        lbl_804CB728 = 9;
        actionStateSet(&lbl_803CA870, 0);
        noticePopupPopAll();
        *p->cursor = p->saved;
        procScriptGotoState(p, 0x63);
        soundSfxStart(lbl_80361B38 + 0x25, 0.0f);
    }
}
