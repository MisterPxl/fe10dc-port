#include "game/names.h"
#include "game/rE_800E5DE4/evproc.h"

/* Separate file: ballistaSceneOpen must not be visible for auto-inlining. */
void* procOnBtSeqSpawn(void* parent) {
    if (*(u32*)(lbl_803C8E80 + 0x15EC) & 0x200) {
        return ballistaSceneOpen(parent);
    }
    return spriteCreateActive(lbl_80384B90, parent);
}

int battlePopupDepthLimit(MsgProc* m, s32* v) {
    if (*v >= m->width) {
        *v = m->width - 1;
    }
    return 0;
}

void effectIconDraw(MsgProc* m) {
    Vec s;
    gCameraProjectPoint(0, &m->pos, &s);
    gfxStateBegin();
    transformSetTranslateScale(s.x, s.y + m->offY, m->width, lbl_804CD9B8);
#if TARGET_PC
    gfxStateLoadSheetTexture(m->font, (void*)0x1C, 0x11);
#else
    gfxStateLoadSheetTexture(m->font, 0x1C, 0x11);
#endif
    gfxSetAlphaScale(m->alpha);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(lbl_804CD9BC, lbl_804CD9C0, lbl_804CD9C0, lbl_804CD9C0, lbl_804CD9C4, lbl_804CD9C8);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxResetState();
}

void effectIconInit(MsgProc* m) {
    m->timer = 0;
    m->alpha = 0xFF;
    m->font = sheetLoad(lbl_80367458);
#if TARGET_PC
    procAutoSpawn((uintptr_t)effectIconDraw, m);
#else
    procAutoSpawn(effectIconDraw, m);
#endif
}

void effectIconSheetRelease(MsgProc* m) {
    sheetHandleRelease(m->font);
}

/* Bounce-in: offY follows a parabola over 8 frames. */
void effectIconBounceUpdate(MsgProc* m) {
    f32 k = 4.0f;
    f32 r;
    m->timer++;
    r = easeOutCurve(2, 0.0f, 2.0f * k, 8.0f, m->timer);
    m->offY = (r - k) * (r - k) - k * k;
    if (m->timer >= 8) {
        m->timer = 0;
        nodeUnblock(m);
    }
}

/* Fade: alpha 255 -> 0 over 12 frames. */
void effectIconFadeUpdate(MsgProc* m) {
    m->timer++;
    m->alpha = lerpFloat(255.0f, 0.0f, 12.0f, m->timer);
    if (m->timer >= 0xC) {
        m->timer = 0;
        nodeUnblock(m);
    }
}

void noDamageIconSpawn(Vec* pos, void* parent) {
    s32 w = 500;
    s32 width;
    MsgProc* m;
    nodeTableFirstResultForScript(lbl_80384E00, battlePopupDepthLimit, &w);
    width = w;
#if TARGET_PC
    m = (MsgProc *)procCreate(lbl_80384E00, parent);
#else
    m = procCreate(lbl_80384E00, parent);
#endif
    MsgProc_SetPos(m, *pos);
    m->width = width;
    m->unk58 = 0;
    m->unk60 = 0;
}

void effectIconSpawnActive(
#if TARGET_PC
fe10_vec3 posv, void* parent
#else
Vec* pos, void* parent
#endif
) {
#if TARGET_PC
    Vec* pos = (Vec*)&posv;
#endif
    s32 w = 500;
    s32 width;
    MsgProc* m;
    nodeTableFirstResultForScript(lbl_80384E00, battlePopupDepthLimit, &w);
    width = w;
    m = (MsgProc*)spriteCreateActive(lbl_80384E00, parent);
    MsgProc_SetPos(m, *pos);
    m->width = width;
    m->unk58 = 0;
    m->unk60 = 0;
}

void missIconDraw(MsgProc* m) {
    Vec s;
    gCameraProjectPoint(0, &m->pos, &s);
    gfxStateBegin();
    transformSetTranslateScale(s.x + m->offY, s.y, m->width, lbl_804CD9B8);
#if TARGET_PC
    gfxStateLoadSheetTexture(m->font, (void*)0x1D, 0x11);
#else
    gfxStateLoadSheetTexture(m->font, 0x1D, 0x11);
#endif
    gfxSetAlphaScale(m->alpha);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(lbl_804CD9EC, lbl_804CD9C0, lbl_804CD9C0, lbl_804CD9C0, lbl_804CD9F0, lbl_804CD9C8);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxResetState();
}

void missIconInit(MsgProc* m) {
    m->timer = 0;
    m->alpha = 0xFF;
    m->font = sheetLoad(lbl_80367458);
    m->offY = -32.0f; /* lbl_804CD9F4 */
#if TARGET_PC
    procAutoSpawn((uintptr_t)missIconDraw, m);
#else
    procAutoSpawn(missIconDraw, m);
#endif
}

void missIconEnd(MsgProc* m) {
    sheetHandleRelease(m->font);
}

void missIconSlideInUpdate(MsgProc* m) {
    m->timer++;
    m->offY = easeOutCurve(2, -32.0f, 0.0f, 8.0f, m->timer);
    if (m->timer >= 8) {
        m->timer = 0;
        nodeUnblock(m);
    }
}

void missIconFadeUpdate(MsgProc* m) {
    m->timer++;
    m->alpha = lerpFloat(255.0f, 0.0f, 12.0f, m->timer);
    if (m->timer >= 0xC) {
        m->timer = 0;
        nodeUnblock(m);
    }
}

void missIconSpawn(
#if TARGET_PC
fe10_vec3 posv, void* parent
#else
Vec* pos, void* parent
#endif
) {
#if TARGET_PC
    Vec* pos = (Vec*)&posv;
#endif
    s32 w = 500;
    s32 width;
    MsgProc* m;
    nodeTableFirstResultForScript(lbl_80384E44, battlePopupDepthLimit, &w);
    width = w;
#if TARGET_PC
    m = (MsgProc *)procCreate(lbl_80384E44, parent);
#else
    m = procCreate(lbl_80384E44, parent);
#endif
    MsgProc_SetPos(m, *pos);
    m->width = width;
    m->unk58 = 0;
    m->unk60 = 0;
}

void missIconSpawnActive(Vec pos, void* parent) {
    s32 w = 500;
    s32 width;
    MsgProc* m;
    nodeTableFirstResultForScript(lbl_80384E44, battlePopupDepthLimit, &w);
    width = w;
    m = (MsgProc*)spriteCreateActive(lbl_80384E44, parent);
    MsgProc_SetPos(m, pos);
    m->width = width;
    m->unk58 = 0;
    m->unk60 = 0;
}

void numberPopupInit(MsgProc* m) {
    m->timer = 0;
    m->offY = 0.0f;
    m->alpha = 0;
    m->font = sheetLoad(lbl_80367458);
#if TARGET_PC
    procAutoSpawn((uintptr_t)numberPopupDraw, m);
#else
    procAutoSpawn(numberPopupDraw, m);
#endif
}

void numberPopupEnd(MsgProc* m) {
    sheetHandleRelease(m->font);
}

void numberPopupPulseUpdate(MsgProc* m) {
    m->timer++;
    m->offY = -lerpPingPongFloat(0xC, m->timer, 0.0f, 20.0f);
    m->alpha = lerpFloat(0.0f, 255.0f, 12.0f, m->timer);
    if (m->timer >= 0xC) {
        m->timer = 0;
        nodeUnblock(m);
    }
}

void numberPopupFadeUpdate(MsgProc* m) {
    m->timer++;
    m->alpha = lerpFloat(255.0f, 0.0f, 16.0f, m->timer);
    if (m->timer == 0x10) {
        nodeUnblock(m);
    }
}

void numberPopupSpawn(
#if TARGET_PC
const Vec* posp, int n, void* parent
#else
Vec pos, int n, void* parent
#endif
) {
#if TARGET_PC
    Vec pos = *posp;
#endif
    s32 w;
    s32 width;
    MsgProc* m;
    if (n) {
        w = 500;
        nodeTableFirstResultForScript(lbl_80384E88, battlePopupDepthLimit, &w);
        width = w;
#if TARGET_PC
        m = (MsgProc *)procCreate(lbl_80384E88, parent);
#else
        m = procCreate(lbl_80384E88, parent);
#endif
        MsgProc_SetPos(m, pos);
        m->width = width;
        m->unk58 = n;
        m->unk60 = 0;
    }
}

void numberPopupSpawnActive(Vec pos, int n, void* parent) {
    s32 w;
    s32 width;
    MsgProc* m;
    if (n) {
        w = 500;
        nodeTableFirstResultForScript(lbl_80384E88, battlePopupDepthLimit, &w);
        width = w;
        m = (MsgProc*)spriteCreateActive(lbl_80384E88, parent);
        MsgProc_SetPos(m, pos);
        m->width = width;
        m->unk58 = n;
        m->unk60 = 0;
    }
}

void effectIconFilesPreload(void) {
    filePreloadByName(lbl_80367458, 0);
}

void effectIconFilesReadyCond(void) {
    fileTableIsReady(lbl_80367458);
}
