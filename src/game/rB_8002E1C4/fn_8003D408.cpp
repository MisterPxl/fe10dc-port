#include "game/names.h"
extern "C" {
#include "game/rB_8002E1C4/statefn.h"

void adjacentScanItemSlots(MapUnit* u, void* t);

STATE_FN(actionEnterAdjacentItemSlots, INIT_CG, lbl_804CB268, lbl_804CB270, lbl_80379AC8, adjacentScanItemSlots(lbl_803CA870.unit, TARGET))
}

#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 buttons() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } /* +0x48 */
};
#else
class Pad {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual u32 buttons(); /* +0x48 */
};
#endif

struct GameState {
    u8 pad[0x934];
    f32 x934; /* cursor x */
    f32 x938; /* cursor y */
};
struct MapState {
    u8 pad[0x710e];
    s16 x710e[64 * 64];
};

extern "C" {
extern Pad* lbl_804CB5B8;
extern GameState lbl_803CAB38;
extern MapState lbl_803EC898;
extern u8 lbl_804CB728;
void soundSfxStart(const char* name, f32 v);  /* play sound */
void procScriptGotoState(void* proc, int n);

static inline s16 tileAt(s8 x, s8 y)
{
    return lbl_803EC898.x710e[x + (y << 6)];
}

void warpRangeConfirm(void* a)
{
    u32 k = lbl_804CB5B8->buttons();
    if ((k & 0x400) && tileAt(lbl_803CAB38.x934, lbl_803CAB38.x938) >= 0) {
        soundSfxStart(lbl_803615A8 + 0xb, 0.0f);
        lbl_804CB728 = 5;
        procScriptGotoState(a, 0x63);
    } else if (k & 0x800) {
        lbl_804CB728 = 9;
        procScriptGotoState(a, 0x63);
    }
}

void moveLimitViewStop(RangeState* s);
void mapCursorSetTile(GameState* g, MapUnit* u);

void cursorPositionStore(void)
{
    s8 y = lbl_803CAB38.x938;
    s8 x = lbl_803CAB38.x934;
    lbl_803CA870.x14 = y;
    lbl_803CA870.x13 = x;
    moveLimitViewStop(&lbl_803CA870);
    mapCursorSetTile(&lbl_803CAB38, lbl_803CA870.unit);
}
}
