#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

/* fade/overlay process (class lbl_803885F0) */
typedef struct FadeProc {
    u8 pad[0x30];
    u16 flags;  /* 0x30 */
    s16 dir;    /* 0x32 */
    s16 speed;  /* 0x34 */
    s16 mode;   /* 0x36 */
    s16 alpha;  /* 0x38 */
} FadeProc;

extern u8 lbl_803885F0[];
extern void controlHelpLineBuild(void* arg);
#if TARGET_PC
extern FE10_PROTO void procAutoSpawn(ptr32<const void>, void* arg); /* register draw callback */
#else
extern void procAutoSpawn(void (*func)(void*), void* arg); /* register draw callback */
#endif
extern void* procFindByScript(void* cls);
extern void* procCreate(void* cls, void* parent);
extern void nodeTableDestroyByScript(void* cls);

static inline FadeProc* Fade_Get(void)
{
    return (FadeProc*)procFindByScript(lbl_803885F0);
}

void procCtrlInfoStep(FadeProc* p)
{
    p->flags = 0;
    p->dir = 1;
    p->speed = 0;
    p->mode = 0;
    p->alpha = 0;
    procAutoSpawn(controlHelpLineBuild, p);
}

void procCtrlInfoDtor(void)
{
}

void procCtrlInfoSpawn(void* parent)
{
    if (Fade_Get() == NULL) {
        procCreate(lbl_803885F0, parent);
    }
}

void procCtrlInfoKill(void)
{
    nodeTableDestroyByScript(lbl_803885F0);
}

void ctrlInfoStripStartShow(void)
{
    FadeProc* f = Fade_Get();
    if (f != NULL) {
        f->dir = 0;
        f->mode = 2;
    }
}

void ctrlInfoStripStartHideDelayed(void)
{
    FadeProc* f = Fade_Get();
    if (f != NULL) {
        f->dir = 1;
        f->mode = 0xE;
    }
}

void ctrlInfoStripStartHideNow(void)
{
    FadeProc* f = Fade_Get();
    if (f != NULL) {
        f->dir = 1;
        f->mode = 0;
    }
}

void ctrlInfoShowNow(void)
{
    FadeProc* f = Fade_Get();
    if (f != NULL) {
        f->dir = 0;
        f->speed = 8;
        f->alpha = 0xFF;
    }
}

void ctrlInfoStripHideNow(void)
{
    FadeProc* f = Fade_Get();
    if (f != NULL) {
        f->dir = 1;
        f->speed = 0;
        f->alpha = 0;
    }
}

void ctrlInfoStripHoldOn(void)
{
    FadeProc* f = Fade_Get();
    if (f != NULL) {
        f->flags |= 1;
    }
}

void ctrlInfoStripHoldOff(void)
{
    FadeProc* f = Fade_Get();
    if (f != NULL) {
        f->flags &= ~1;
    }
}

}
