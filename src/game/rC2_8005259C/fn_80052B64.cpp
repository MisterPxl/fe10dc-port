#include "game/names.h"
#include "game/rules.h"
#include "game/rC2_8005259C/base.h"
#if TARGET_PC
#include "fe10/input.h"
#include "fe10/mods.h"
#endif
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
struct CK { u8 pad[8]; u8 b8; };
#if TARGET_PC
struct UX { u8 pad[0xec]; FE10_P32(void) ec; u8 pf0[4]; FE10_P32(CK) f4; u8 pf8[4]; u8 fc; u8 pfd[5]; s8 x; s8 y; u8 p104[4]; fe10_wii_u64 flags; u8 pe[0x3f0 - 0x110]; };
#else
struct UX { u8 pad[0xec]; void* ec; u8 pf0[4]; CK* f4; u8 pf8[4]; u8 fc; u8 pfd[5]; s8 x; s8 y; u8 p104[4]; u64 flags; u8 pe[0x3f0 - 0x110]; };
#endif
struct Opt { u8 pad[0x11]; u8 b11; };
struct Map { u8 pad[0xd]; u8 id[1]; };
extern "C" {
extern u32 lbl_804CB700;
extern Pad* lbl_804CB5B8;
extern UX* lbl_804CB810;
extern u8 lbl_803CAB38[];
extern u8 lbl_803CA870[];
extern Map lbl_803EC898;
extern char lbl_80361B8C[];
UX* unitAtCursor(void);
UX* armyNextActionableUnit(UX*);
void procScriptGotoState(void*, int);
#if TARGET_PC
FE10_PROTO void procXinfoSpawn(ptr32<const void>, void*, int, int, int);
#else
void procXinfoSpawn(UX*, void*, int, int, int);
#endif
void infoPanelsHide(void);
void mapCursorSetTilePos(void*, f32, f32);
void soundSfxStart(const char*, f32);
u8 unitSelectableByCursor(UX*);
Opt* gameDataSettingsPtr(void*);
void mapUnitsAndFogRefresh(Map*);
void unitMoveRangeComputeWithExtras(UX*);
void moveSessionStartForUnit(void*, UX*);
void moveSessionStartForUnitView(void*, UX*);
int commandMenuAvailabilityCheck(void);
void infoPanelsFadeOut(void);
void armyRelationTableBuild(void*, int);
void procJyokyoSpawn(void*);
#if TARGET_PC
FE10_PROTO int mapMenuOpenUnlessHidden(ptr32<const void>);
#else
int mapMenuOpenUnlessHidden(void*);
#endif
void moveLimitViewStop(void);
void ctrlInfoShowNow(void);
}
static inline UX* unitAt(u8 id) {
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}

#if TARGET_PC
extern "C" int fe10_rewind_holds_cursor(void);   /* port/rvl-extra/rewind.cpp */
#endif
extern "C" void inputDispatchForNode(void* p) {
    UX* c;
    u32 m;
    if (lbl_804CB700 & 0x80) {
        return;
    }
#if TARGET_PC
    if (fe10_rewind_holds_cursor()) return;   /* a caught Game Over goes back in a moment: no presses until then */
#endif
    m = lbl_804CB5B8->v48();
#if TARGET_PC
    /* port shortcuts (input.cpp): Next unit (RT) = the game's own B+2 jump to the next unit
       that has not moved; Wii B (Y) tapped alone toggles the mod menu's danger zone, with the
       sounds of marking / unmarking one enemy */
    int demo = lbl_804CB700 & 0x820;   /* a tutorial demonstration plays the pad itself (mouse.cpp demo()) */
    if (fe10_input_take_next_unit() && !demo) m |= 0x1000;
    if (fe10_input_take_b_tap() && !demo) {
        soundSfxStart(lbl_80361B8C + (fe10_map_danger_toggle() ? 0x1c : 0x4c), 0.0f);
        return;
    }
#endif
    c = unitAtCursor();
    if (c && (m & 0x2000)) {
        if (c->flags & 0x10000000) {
            return;
        }
        procScriptGotoState(p, 0);
        procXinfoSpawn(c, p, 0, 0, 0);
        infoPanelsHide();
        return;
    }
    if (m & 0x1000) {
        UX* u = armyNextActionableUnit(unitAtCursor());
        if (u) {
            mapCursorSetTilePos(lbl_803CAB38, u->x, u->y);
            procScriptGotoState(p, 0);
            soundSfxStart(lbl_80361B8C, 0.0f);
            return;
        }
    }
    if (m & 0x400) {
        switch (unitSelectableByCursor(c)) {
        case 0:
            goto cancel;
        case 2:
            if (c->flags & 0x10000000) {
                return;
            }
            if (FE10_IS_HARD(gameDataSettingsPtr(lbl_803CAB38)->b11, FE10_HELP_RANGES)) {
                return;
            }
            if (c->flags & 0x800) {
                return;
            }
            c->flags |= 0x800;
            mapUnitsAndFogRefresh(&lbl_803EC898);
            unitMoveRangeComputeWithExtras(c);
            soundSfxStart(lbl_80361B8C + 0x1c, 0.0f);
            return;
        case 3:
        case 4:
            return;
        case 6:
            moveSessionStartForUnit(lbl_803CA870, c);
            lbl_803EC898.id[c->x + c->y * 0x40] = c->fc;
            soundSfxStart(lbl_80361B8C + 0x37, 0.0f);
            procScriptGotoState(p, 2);
            return;
        case 5:
            moveSessionStartForUnitView(lbl_803CA870, c);
            if (commandMenuAvailabilityCheck()) {
                infoPanelsFadeOut();
                procScriptGotoState(p, 8);
                return;
            }
            goto cancel;
        }
    }
    if (m & 0x800) {
        switch (unitSelectableByCursor(c)) {
        case 1:
            break;
        case 2:
            if (c->flags & 0x800) {
                c->flags &= ~0x800ULL;
                mapUnitsAndFogRefresh(&lbl_803EC898);
                unitMoveRangeComputeWithExtras(c);
                soundSfxStart(lbl_80361B8C + 0x4c, 0.0f);
                return;
            }
            break;
        case 0: {
            u8 buf[0x10];
            int any = 0;
            int i;
            armyRelationTableBuild(buf, 1);
            for (i = 1; i < 0xff; i++) {
                UX* u = unitAt(i);
                if (u->ec && buf[u->f4->b8] && (u->flags & 0x800)) {
                    u->flags &= ~0x800ULL;
                    any = 1;
                }
            }
            mapUnitsAndFogRefresh(&lbl_803EC898);
            if (any) {
                soundSfxStart(lbl_80361B8C + 0x4c, 0.0f);
            }
            return;
        }
        }
    }
    if (m & 0x4000) {
        procJyokyoSpawn(p);
        return;
    }
    if (!(m & 0x10)) {
        return;
    }
cancel:
    if (mapMenuOpenUnlessHidden(p)) {
        moveLimitViewStop();
        infoPanelsFadeOut();
        ctrlInfoShowNow();
        procScriptGotoState(p, 9);
    }
}
