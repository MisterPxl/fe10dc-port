#include "game/names.h"
#include "game/rules.h"
#include "game/rA_800068A0/types.h"
/* Enemy-range / unit-mark selection proc: updates the help text, the info window and handles the pad. */
typedef unsigned long long u64;
extern "C" {
extern char lbl_80361118[];
extern volatile u32 lbl_804CB700;
extern u8 lbl_803EC898[];
extern u8 lbl_803CAB38[];
extern u8 lbl_803CA870[];
struct UDef { u8 x0[8]; u8 x8; };
#if TARGET_PC
struct Unit {
    u8 pad[0xE8];
    FE10_P32(Unit) next;
    u8 pad2[8];
    FE10_P32(UDef) def;
    u8 pad3[0x10];
    fe10_wii_u64 flags;
};
#else
struct Unit {
    u8 pad[0xE8];
    Unit* next;
    u8 pad2[8];
    UDef* def;
    u8 pad3[0x10];
    u64 flags;
};
#endif
#if TARGET_PC
struct UList { u8 pad[0xC]; FE10_P32(Unit) c; };
#else
struct UList { u8 pad[0xC]; Unit* c; };
#endif
extern UList* lbl_804CB814;
extern Unit* lbl_804CB100;
struct Cfg { u8 x0[0x11]; u8 b11; };
extern Cfg* gameDataSettingsPtr(void*);
#if TARGET_PC
struct Z64 { u8 x0[0x64]; FE10_P32(const char) s64; };
#else
struct Z64 { u8 x0[0x64]; const char* s64; };
#endif
struct Proc { u8 x0[0x54]; u8 b54; };
extern Unit* unitAtCursor(void);
extern u8 armyRelationById(int, u8);
extern Z64* uiTaskWindowFindById(void*, int, int);
extern void moveLimitViewStop(void);
extern void moveLimitViewStart(void);
extern void unitMoveRangeComputeWithExtras(Unit*);
extern void infoPanelsHide(void);
extern void moveSessionStartForUnitView(void*, Unit*);
extern void procScriptGotoState(void*, int);
extern void mapUnitsAndFogRefresh(void*);
extern void soundSfxStart(const char*, f32);
#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    u32 v34() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
    void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); }
    int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); }
};
#else
class Pad {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual u32 v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual u32 v48();
    virtual void v4C();
    virtual int v50();
    virtual int v54();
};
#endif
extern Pad* lbl_804CB5B8;
#define MARK 0x800
static inline void setHelp(void* p, const char* const& s) {
    Z64* z = uiTaskWindowFindById(p, -0x1000, 0);
    if (z != 0) {
        z->s64 = s;
    }
}
static inline int blocked(void) {
    u32 f1 = lbl_804CB700;
    u32 f2 = lbl_804CB700;
    int r = 0;
    if ((f1 & 0x10) && !(f2 & 0x20)) {
        r = 1;
    }
    return r;
}
void reinforceViewMapInput(Proc* p) {
    Unit* sel;
    Unit* cur;
    sel = unitAtCursor();
    if (sel != 0) {
        if (armyRelationById(0, sel->def->x8) == 1) {
            if (!(sel->flags & MARK)) {
                { const char* s = lbl_80361118 + 0x28; setHelp(p, s); }
            } else {
                { const char* s = lbl_80361118 + 0x3E; setHelp(p, s); }
            }
        } else {
            { const char* s = lbl_80361118 + 0x54; setHelp(p, s); }
        }
    } else {
        int any = 0;
        Unit* u;
        for (u = lbl_804CB814->c; u != 0; ) {
            u64 f = u->flags;
            u = u->next;
            if (f & MARK) {
                any = 1;
                break;
            }
        }
        if (!any) {
            { const char* s = lbl_80361118 + 0x6A; setHelp(p, s); }
        } else {
            { const char* s = lbl_80361118 + 0x80; setHelp(p, s); }
        }
    }
    if (FE10_NOT_HARD(gameDataSettingsPtr(lbl_803CAB38)->b11, FE10_HELP_RANGES)) {
        cur = unitAtCursor();
        if (cur == 0 && (lbl_804CB700 & 0x400)) {
            moveLimitViewStop();
        }
        if (blocked() || (!(lbl_804CB5B8->v34() & 0xF) && lbl_804CB5B8->v50() == 0 && lbl_804CB5B8->v54() == 0)) {
            if (lbl_804CB100 != cur || !(lbl_804CB700 & 0x400)) {
                lbl_804CB100 = cur;
                if (cur == 0 || cur->def->x8 == 0) {
                    if (lbl_804CB700 & 0x400) {
                        moveLimitViewStop();
                    }
                } else {
                    unitMoveRangeComputeWithExtras(cur);
                    moveLimitViewStart();
                }
            }
        }
    }
    if (blocked()) return;
    u32 in = lbl_804CB5B8->v48();
    if (sel != 0 && (in & 0x2000)) {
        infoPanelsHide();
        if (lbl_804CB700 & 0x400) {
            moveLimitViewStop();
        }
        moveSessionStartForUnitView(lbl_803CA870, sel);
        p->b54 = 2;
        procScriptGotoState(p, 10);
    } else if (in & 0x400) {
        if (sel != 0 && armyRelationById(0, sel->def->x8) == 1) {
            if (FE10_IS_HARD(gameDataSettingsPtr(lbl_803CAB38)->b11, FE10_HELP_RANGES)) return;
            if (!(sel->flags & MARK)) {
                sel->flags |= MARK;
                mapUnitsAndFogRefresh(lbl_803EC898);
                unitMoveRangeComputeWithExtras(sel);
                soundSfxStart(lbl_80361118 + 0x96, 0.0f);
            }
            return;
        }
        goto cancel;
    } else if (in & 0x800) {
        if (sel != 0 && armyRelationById(0, sel->def->x8) == 1) {
            if (sel->flags & MARK) {
                sel->flags &= ~(u64)MARK;
                mapUnitsAndFogRefresh(lbl_803EC898);
                unitMoveRangeComputeWithExtras(sel);
                soundSfxStart(lbl_80361118 + 0xB1, 0.0f);
            }
        } else if (sel == 0) {
            Unit* n;
            int any;
            Unit* u;
            any = 0;
            for (u = lbl_804CB814->c; u != 0; u = n) {
                n = u->next;
                if (u->flags & MARK) {
                    u->flags &= ~(u64)MARK;
                    any = 1;
                }
            }
            if (any) {
                soundSfxStart(lbl_80361118 + 0xB1, 0.0f);
                mapUnitsAndFogRefresh(lbl_803EC898);
            }
        }
    } else if (in & 0x10) {
    cancel:
        if (lbl_804CB700 & 0x400) {
            moveLimitViewStop();
        }
        soundSfxStart(lbl_80361118 + 0xCC, 0.0f);
        procScriptGotoState(p, 1);
    } else if (in & 0x4000) {
        if (lbl_804CB700 & 0x400) {
            moveLimitViewStop();
        }
        p->b54 = 2;
        procScriptGotoState(p, 5);
    }
}
}
