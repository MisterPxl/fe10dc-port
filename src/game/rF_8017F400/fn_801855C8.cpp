#include "game/names.h"
#include "game/rF_8017F400/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration at normal tempo in turbo */
#endif

#pragma auto_inline off

extern "C" {

extern void tplRelease(void* handle); /* release resource handle */
extern void* spriteCreateActive(void* cls, void* parent); /* create process with parent */

#if TARGET_PC
typedef struct Struct801855C8 {
    u8 pad[0x60];
    FE10_P32(void) res; /* 0x60 */
} Struct801855C8;
#else
typedef struct Struct801855C8 {
    u8 pad[0x60];
    void* res; /* 0x60 */
} Struct801855C8;
#endif

void procArchieveDispDtor(Struct801855C8* p)
{
    if (p->res != NULL) {
        tplRelease(&p->res);
    }
}

#if TARGET_PC
typedef struct Flags80060728 {
    u32 rest : 8;
    u32 flag : 1;
    u32 pad : 23;
} Flags80060728;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct Flags80060728 {
    u32 pad : 23;
    u32 flag : 1;
    u32 rest : 8;
} Flags80060728;
#endif

#if TARGET_PC
typedef struct Struct8008D750 {
    u8 pad[0x120];
    FE10_P32(void) unk120;
    FE10_P32(void) unk124;
} Struct8008D750;
#else
typedef struct Struct8008D750 {
    u8 pad[0x120];
    void* unk120;
    void* unk124;
} Struct8008D750;
#endif

extern u8 lbl_803CAB38[];
extern u8 lbl_80388010[]; /* process class */
extern Flags80060728* gameDataSettingsPtr(void* p);
extern Struct8008D750* achieveStateAddr(void);

void procArchieveDispSpawn(void* parent)
{
    if (gameDataSettingsPtr(lbl_803CAB38)->flag != 1 && achieveStateAddr()->unk120 != NULL && achieveStateAddr()->unk124 != NULL) {
        if (spriteCreateActive(lbl_80388010, parent) == NULL) {
            return;
        }
    }
}

extern void procTerInfoSpawn(void* p);
extern void procUnitInfoSpawn(void* p);
extern void procCtrlInfoSpawn(void* p);
extern void procDeadCountSpawn(void* p);
extern void procTerInfoKill(void);
extern void procUnitInfoKill(void);
extern void procCtrlInfoKill(void);
extern void deadCountDestroy(void);
extern void terInfoFadeIn(void);
extern void unitInfoFadeIn(void);
extern void ctrlInfoStripStartShow(void);
extern void deadCountFadeIn(void);
extern void terInfoFadeOut(void);
extern void unitInfoFadeOut(void);
extern void ctrlInfoStripStartHideDelayed(void);
extern void deadCountFadeOut(void);
extern void terInfoHide(void);
extern void unitInfoHideNow(void);
extern void ctrlInfoStripHideNow(void);
extern void deadCountHide(void);

/* subsystem fan-out: init / ... for four subsystems */
void infoPanelsSpawn(void* p)
{
    procTerInfoSpawn(p);
    procUnitInfoSpawn(p);
    procCtrlInfoSpawn(p);
    procDeadCountSpawn(p);
}

void infoPanelsKillAll(void)
{
    procTerInfoKill();
    procUnitInfoKill();
    procCtrlInfoKill();
    deadCountDestroy();
}

void infoPanelsFadeIn(void)
{
    terInfoFadeIn();
    unitInfoFadeIn();
    ctrlInfoStripStartShow();
    deadCountFadeIn();
}

void infoPanelsFadeOut(void)
{
    terInfoFadeOut();
    unitInfoFadeOut();
    ctrlInfoStripStartHideDelayed();
    deadCountFadeOut();
}

void infoPanelsHide(void)
{
    terInfoHide();
    unitInfoHideNow();
    ctrlInfoStripHideNow();
    deadCountHide();
}

extern int gameTimeCounterGet(void); /* frame counter */
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32 a, f32 b, f32 c, f32 d);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void* tex, p32arg, int b);
#else
extern void gfxStateLoadSheetTexture(void* tex, int a, int b);
#endif
extern void gfxDrawBegin(int a);
extern void gfxSetQuadRect(f32 x0, f32 y0, f32 x1, f32 y1);
extern void gfxSetQuadUv(f32 u0, f32 v0, f32 u1, f32 v1);
extern void gfxSetQuadDepth(f32 z);
extern void gfxDrawEnd(void);
extern void gfxSetColour(int r, int g, int b, int a);

#if TARGET_PC
typedef struct Struct8018574C {
    u8 pad[0x30];
    FE10_P32(void) tex;   /* 0x30 */
    int scroll;  /* 0x34 */
} Struct8018574C;
#else
typedef struct Struct8018574C {
    u8 pad[0x30];
    void* tex;   /* 0x30 */
    int scroll;  /* 0x34 */
} Struct8018574C;
#endif

/* draw scrolling full-screen background (608x480) */
void backDrawUpdate(Struct8018574C* p)
{
#if TARGET_PC
    p->scroll = fe10_calm_frames() & 0x3FF;
#else
    p->scroll = gameTimeCounterGet() & 0x3FF;
#endif
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 900.0f, 1.0f);
    gfxStateLoadSheetTexture(p->tex, 0, 0);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(0.0f, 0.0f, 608.0f, 480.0f);
    gfxSetQuadUv(0.0f, (1.0f / 1024.0f) * p->scroll, 1.0f, (1.0f / 1024.0f) * p->scroll + 0.9375f);
    gfxSetQuadDepth(8.0f);
    gfxDrawEnd();
    gfxStateBegin();
    gfxStateLoadSheetTexture(p->tex, 1, 0x30);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(0.0f, 0.0f, 608.0f, 480.0f);
    gfxSetColour(0x32, 0x32, 0x32, 0);
    gfxSetQuadDepth(-2.0f);
    gfxDrawEnd();
}

void procBackDrawDtor(Struct8018574C* p)
{
    tplRelease(&p->tex);
}

}
