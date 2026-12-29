#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/fn_wf.h"
extern "C" {
void* memset(void*, int, u32);
void* uiTaskWindowFindById(void*, int, int);
#if TARGET_PC
class RObj { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } int rc; };
#else
class RObj { public: virtual void destroy(int); int rc; };
#endif
#if TARGET_PC
struct LB { FE10_P32(u8) x0; u8 p[8]; u8 xc; u8 p2[0xb]; int x18; u8 p3[0x100]; };
#else
struct LB { u8* x0; u8 p[8]; u8 xc; u8 p2[0xb]; int x18; u8 p3[0x100]; };
#endif
extern LB lbl_803CA870;
extern u8 lbl_8038FB98[];
struct It { u8 p[0x1f]; u8 x1f; };
It* skillRecordAt(int);
int skillTableCapacityUsed(void*);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void nodeUnblock(void*);
void procScriptGotoState(void*, int);
int eduSkillCapacityGaugeIsMoving(void*);
int skillTableCountRestricted(void*);
int unitSkillCapacityMax(void*);
int skillIsObtainable(It*, void*);
extern int lbl_804CB7A8;
#if TARGET_PC
FE10_PROTO void skillAddAnimSpawn(void*, ptr32<const void>, ptr32<const void>);
#else
void skillAddAnimSpawn(void*, void*, void*);
#endif
void* skillGetItem(void*);
int unitIndexOfItem(void*, void*);
int unitFindItemSlotById(void*, void*);
void unitRemoveItemSlot(void*, int);
extern u8 lbl_803CAB38[];
int gameDataHasConvoy(void*);
void* convoyListForCurrentArmy(void);
int itemListFindItem(void*, void*);
void itemListClearAt(void*, int);
extern int lbl_804CAA70;
extern u8* lbl_804CB810;
struct WM { u8 p[0xa]; s16 xa, xc; u8 p2[0x3e]; u8 x4c; };
#if TARGET_PC
struct W4C { WF w; f32 x40; int x44; FE10_P32(It) x48; };
#else
struct W4C { WF w; f32 x40; int x44; It* x48; };
#endif
#if TARGET_PC
struct Sl { FE10_P32(It) x0; u8 x4; u8 x5; };
#else
struct Sl { It* x0; u8 x4; u8 x5; };
#endif
#define REL(fld) { RObj* r = (RObj*)o->fld; if (r) { if (--r->rc == 0 && r) r->destroy(1); o->fld = 0; } }
#if TARGET_PC
struct PQ { u8 p[0x54]; FE10_P32(WM) x54; FE10_P32(WM) x58; };
#else
struct PQ { u8 p[0x54]; WM* x54; WM* x58; };
#endif
void eduSkillDropFinishCheck(PQ* o) {
    WM* w = (WM*)uiTaskWindowFindById(o, 0x86, 0);
    if (eduSkillCapacityGaugeIsMoving(w) == 0) {
        {
            s16 q[2];
            s16 y = w->xc;
            q[0] = 0x191;
            q[1] = y;
            uiSlideTaskCreateModeC(o, w, q, 0);
        }
        u8* b = lbl_803CA870.x0;
        Sl* s;
        int off;
        It* it;
        int f;
        int i;
        f = 1;
        i = 0;
        off = 0;
        for (; i < 18; i++) {
            s = (Sl*)(b + 0x12c + off);
            if (s && (it = s->x0) != 0 && it->x1f && !(s->x5 & 1)) {
                f = 0;
                break;
            }
            off += 8;
        }
        if (f) {
            {
                s16 q[2];
                s16 y = o->x58->xc;
                q[0] = 0x198;
                q[1] = y;
                uiSlideTaskCreateModeC(o, o->x58, q, 0);
            }
            REL(x58);
#if TARGET_PC   /* nothing removable left: also slide the skill description (0x87) away, as
                   Cancel in the list does (eduSkillDropSelectUpdate). Without this it stayed on screen over
                   the command menu (2026-11-25) */
            {
                WM* d = (WM*)uiTaskWindowFindById(o, 0x87, 0);
                if (d != NULL) {
                    s16 q[2];
                    q[0] = 0x191;
                    q[1] = d->xc;
                    uiSlideTaskCreateModeC(o, d, q, 0);
                }
            }
#endif
            procScriptGotoState(o, 6);
        } else {
            nodeUnblock(o);
        }
    }
}
void eduSkillGetFinishCheck(PQ* o) {
        u8* w;
    int f;
    int i;
        w = (u8*)uiTaskWindowFindById(o, 0x86, 0);
    if (eduSkillCapacityGaugeIsMoving(w) == 0) {
        {
            s16 q[2];
            s16 y = ((WM*)w)->xc;
            q[0] = 0x191;
            q[1] = y;
            uiSlideTaskCreateModeC(o, w, q, 0);
        }
        w = lbl_803CA870.x0;
        if ((u8)skillTableCountRestricted(w + 0x12c) >= 6) {
            f = 1;
        } else {
            f = unitSkillCapacityMax(w);
            int d = f - skillTableCapacityUsed(w + 0x12c);
            if (d < 0) d = 0;
            if (d == 0) {
                f = 1;
            } else {
                f = 1;
                for (i = 0; i < lbl_804CB7A8; i++) {
                    It* t = skillRecordAt(i);
                    if (t->x1f && skillIsObtainable(t, w)) {
                        f = 0;
                        break;
                    }
                }
            }
        }
        if (f) {
            REL(x54);
            {
                s16 q[2];
                s16 y = o->x58->xc;
                q[0] = 0x198;
                q[1] = y;
                uiSlideTaskCreateModeC(o, o->x58, q, 0);
            }
            REL(x58);
            procScriptGotoState(o, 6);
        } else {
            nodeUnblock(o);
        }
    }
}
}
