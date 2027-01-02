#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
/* Config menu list draw, plus two small neighbours. StringPool is scaffolding: it sets the pool offsets and is not game code. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
#pragma pool_strings on
extern "C" {
/* (not force_active, and a name of its own: MWLD strips it, and the global name does not clash with the
   other files' StringPool scaffolding in the link) */
#pragma push
#pragma force_active off
void StringPool_8018732C(const char** p) {
    p[0] = "%s %s %s";
    p[1] = "MCFG_SELE_ITEMS";
    p[2] = "MCFG_SELE_CONTENTS";
    p[3] = "MCFG_RETURN";
    p[4] = "MCFG_CHANGE";
    p[5] = "[%s]";
    p[6] = "MCFG_MAP";
    p[7] = "MCFG_IDENT";
    p[8] = "dummy";
    p[9] = "MCFG_OFF";
    p[10] = "MCFG_NORMAL_2";
    p[11] = "MCFG_HORIZON";
    p[12] = "MCFG_NORMAL";
    p[13] = "MCFG_MANUAL";
    p[14] = "MCFG_FAST";
    p[15] = "MCFG_SLOW";
    p[16] = "MCFG_MAXSPEED";
    p[17] = "MCFG_ON";
    p[18] = "1";
    p[19] = "2";
    p[20] = "3";
    p[21] = "4";
    p[22] = "5";
    p[23] = "6";
    p[24] = "MCFG_SIMPLE";
    p[25] = "MCFG_DETAIL";
    p[26] = "MCFG_CAPTION";
    p[27] = "MCFG_RM_VERTICAL";
    p[28] = "MCFG_RM_HORIZON";
    p[29] = "MCFG_NORMAL_E";
    p[30] = "MCFG_REVERSE";
    p[31] = "MCFG_WIDE";
    p[32] = "MCFG_ADJUST_A";
    p[33] = "MCFG_MONO";
    p[34] = "MCFG_STEREO";
    p[35] = "MCFG_SURROUND";
    p[36] = "MCFG_AUTO";
    p[37] = "window/configmode/configmode";
    p[38] = ".cms";
    p[39] = "SFX_SYS_CURSOR_WINDOW_MOVE2";
    p[40] = "SFX_SYS_CANCEL1";
    p[41] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    p[42] = "SFX_SYS_SELECT1";
}
#pragma pop
typedef struct Rect16 { s16 x, y, w, h; } Rect16;
#if TARGET_PC
typedef struct CfgEnt { u8 k; u8 a; u8 b; u8 pad[5]; FE10_P32(const char) name; } CfgEnt;
#else
typedef struct CfgEnt { u8 k; u8 a; u8 b; u8 pad[5]; const char* name; } CfgEnt;
#endif
typedef struct Cfg { u8 pad[0x36]; s16 x36; u8 pad38[4]; f32 x3c; s16 x40, x42, x44, x46; u8 x48; u8 x49; u8 pad4a[0x7D-0x4a]; u8 x7D[1]; } Cfg;
#if TARGET_PC
class Pad { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
class Pad { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
#endif
extern Pad* lbl_804CB5B8;
extern u8 lbl_803881E8[];
extern s8 lbl_804CB918;
extern Rect16 lbl_804CB920;
extern f32 easeValue(int, f32, f32, f32, f32);
extern void gfxDepthAddInState(f32);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
extern void gfxSetStateCallback(void*, Rect16*);
#endif
extern void gfxClearStateCallback(void);
extern void optionMenuScissorSetRect(void* p, void* arg);
extern u8* saveSystemBlockAddress(void);
extern void configMenuRowDraw(Cfg* c, CfgEnt* e, f32 x0, f32 y, int hl);
extern void configMenuUpdate(void*);
extern void soundSfxStart(const char*, f32);
static inline CfgEnt* EntAt(int k) { CfgEnt* p; if (k < 0) return 0; p = (CfgEnt*)(lbl_803881E8 + (k << 4)); if (k >= 0x1D) p = 0; return p; }
static inline int Vis(CfgEnt* e) {
    u32 f;
    int t;
    if (e == 0) return 0;
    f = *(u32*)(saveSystemBlockAddress() + 0x20);
    t = f & 1;
    if (t == 0) t = (f >> 1) & 1;
    if (t == 0) t = (f >> 2) & 1;
    if (t == 0) t = (f >> 3) & 1;
    if (t) return e->b;
    return e->a;
}
void optionMenuRowsDraw(Cfg* c) {
    int i;
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): options list on screen, a click on the values steps the row */
    {
        extern void fe10_mouse_option_row(void);
        fe10_mouse_option_row();
    }
#endif
    if (!lbl_804CB918) lbl_804CB918 = 1;
    lbl_804CB920.x = 0x28; lbl_804CB920.y = 0x5f; lbl_804CB920.w = 0x208; lbl_804CB920.h = 0x119;
    if (c->x44 > 0) {
        c->x44--;
        c->x3c = easeValue(0, c->x40, c->x42, c->x46 - c->x44, c->x46);
    }
    gfxDepthAddInState(-2.0f);
    gfxStateBegin();
    gfxSetStateCallback(optionMenuScissorSetRect, &lbl_804CB920);
    gfxStateEnd();
    for (i = 0; i < 0xb; i++) {
        u8* p;
        int line = i + (int)c->x3c - 1;
        p = (u8*)c + line;
        if (Vis(EntAt(p[0x7d]))) {
            f32 fr = c->x3c - (int)c->x3c;
            CfgEnt* e = EntAt(p[0x7d]);
#if TARGET_PC
            // The first visible row changes at each whole-line boundary.
            // Values belong to the setting, even when its draw order shifts.
            fe10_menu_begin(c, e, FE10_CONFIG_ROWS);
#endif
            configMenuRowDraw(c, e, 22.0f, 32.0f * (i - fr) + 64.0f, line == c->x48 && c->x49 == 0);
#if TARGET_PC
            fe10_menu_end();
#endif
        }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    gfxDepthAddInState(-2.0f);
}
void procConfigModeUpdate(Cfg* c) {
    switch (c->x36) { case 0: configMenuUpdate(c); break; default: break; }
}
u8 configMenuCycleValue(int v, const u8* tbl, int n) {
    int sel = 0;
    int old;
    int i;
    for (i = 0; i < n; i++) if (v == tbl[i]) { sel = i; break; }
    old = sel;
    if (sel > 0) { if (lbl_804CB5B8->v3C() & 0x100001) sel--; }
    else { if (lbl_804CB5B8->v48() & 0x100001) sel = n - 1; }
    if (sel < n - 1) { if (lbl_804CB5B8->v3C() & 0x200002) sel++; }
    else { if (lbl_804CB5B8->v48() & 0x200002) sel = 0; }
    if (sel != old) soundSfxStart("SFX_SYS_CURSOR_WINDOW_MOVE2", 0.0f);
    return tbl[sel];
}
}
