#include "game/names.h"
#include "game/rC2_8005259C/base.h"
#if TARGET_PC
class Pad { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Pad { public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual u32 v48();
};
#endif
struct MU { u8 pad[0x102]; s8 x; s8 y; };
#if TARGET_PC
struct Ctx { FE10_P32(MU) p0; u8 pad4[0x12]; s8 b16; };
#else
struct Ctx { MU* p0; u8 pad4[0x12]; s8 b16; };
#endif
struct GD { u8 pad[0x934]; f32 x; f32 y; };
extern "C" {
extern u32 lbl_804CB700;
extern Pad* lbl_804CB5B8;
extern Ctx lbl_803CA870;
extern GD lbl_803CAB38;
extern u8 lbl_803EC898[];
extern char lbl_80361B8C[];
void* unitAtCursor(void);
void procScriptGotoState(void*, int);
#if TARGET_PC
FE10_PROTO void procXinfoSpawn(ptr32<const void>, void*, int, int, int);
#else
void procXinfoSpawn(void*, void*, int, int, int);
#endif
void infoPanelsHide(void);
int mapCellSelectableCheck(s8, s8);
void soundSfxStart(const char*, f32);
void moveLimitViewStop(void);
void noticePopupPopNewest(void);
void mapUnitsAndFogRefresh(void*);
int unitEffectiveMovement(MU*);
void cursorPathBegin(int, int, int);
void mapCursorSetTilePos(GD*, f32, f32);
}

static inline int tryAt(s8 x, s8 y) {
    return mapCellSelectableCheck(x, y);
}

static inline void tl() {
    MU* u = lbl_803CA870.p0;
    s8 x;
    s8 y;
    y = u->y;
    x = u->x;
    int k = unitEffectiveMovement(u);
    cursorPathBegin(x, y, (s8)k);
    mapCursorSetTilePos(&lbl_803CAB38, u->x, u->y);
    soundSfxStart(lbl_80361B8C + 0x85, 0.0f);
}
extern "C" void inputDispatch(void* p) {
    u32 m;
    void* v;
    if (lbl_804CB700 & 0x80) {
        return;
    }
    m = lbl_804CB5B8->v48();
    v = unitAtCursor();
    if (v && (m & 0x2000)) {
        procScriptGotoState(p, 3);
        procXinfoSpawn(v, p, 0, 0, 0);
        infoPanelsHide();
        return;
    }
    if (m & 0x400) {
        {s8 fy=lbl_803CAB38.y; s8 fx=lbl_803CAB38.x; if (!mapCellSelectableCheck(fx,fy)) {
            soundSfxStart(lbl_80361B8C + 0x67, 0.0f);
            return;
        }}
        procScriptGotoState(p, 6);
        moveLimitViewStop();
        noticePopupPopNewest();
        soundSfxStart(lbl_80361B8C + 0x75, 0.0f);
        return;
    }
    if (m & 0x800) {
        if (lbl_803CA870.b16 == 0) {
            mapUnitsAndFogRefresh(lbl_803EC898);
            procScriptGotoState(p, 0xa);
            moveLimitViewStop();
            noticePopupPopNewest();
            soundSfxStart(lbl_80361B8C + 0x85, 0.0f);
            return;
        }
    } else if (!(m & 0x1000)) {
        return;
    }
    tl();
}
