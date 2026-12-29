#include "game/names.h"
/* moviePlayerUpdate: ['DIFF moviePlayerUpdate: 10 of 128 words differ'] */
void moviePlayerUpdate(MovProc* p) {
    gfxStateBegin();
    transformSetTranslateScale((0x260 - p->w) / 2, (0x1C0 - p->h) / 2, 10.0f, 1.0f);
    gfxSetAlphaScale(0xFF);
    gfxSetRgbScale(0x80);
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    if (widescreenFlagGet() == 0 && p->b59) {
        Bars();
    }
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x410);
    gfxStateEnd();
    gfxDrawBegin(0xC);
    drawStateCallbackSetAlt(moviePlayerDrawScaled, p);
    gfxDrawEnd();
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    if (IsEnd(p)) {
        nodeUnblock(p);
    }
    if (moviePlayerGetState() == 5) {
        nodeUnblock(p);
    }
}

/* moviePlayWithCaptions: ['DIFF moviePlayWithCaptions: 18 of 114 words differ'] */
void moviePlayWithCaptions(const char* name, u8 a, u8 b) {
    MovProc* p;
    if (fileTableFlagsOfName(name) == 0x40000) {
        name = lbl_80366474;
    }
    p = (MovProc*)procCreate(lbl_80383CC0, (void*)3);
    p->name = (char*)heapAllocMain(0x100);
    fn_802910CC(p->name, name, 0xFE);
    p->name[0xFF] = 0;
    CapCreate(p, p->name);
    p->o54 = 100;
    p->b58 = a;
    p->b59 = b;
    p->o30 = 0;
}

/* moviePlayWithCaptionsVolume: ['DIFF moviePlayWithCaptionsVolume: 18 of 114 words differ'] */
void moviePlayWithCaptionsVolume(const char* name, int vol, u8 a, u8 b) {
    MovProc* p;
    if (fileTableFlagsOfName(name) == 0x40000) {
        name = lbl_80366474;
    }
    p = (MovProc*)procCreate(lbl_80383CC0, (void*)3);
    p->name = (char*)heapAllocMain(0x100);
    fn_802910CC(p->name, name, 0xFE);
    p->name[0xFF] = 0;
    CapCreate(p, p->name);
    p->o54 = vol;
    p->b58 = a;
    p->b59 = b;
    p->o30 = 0;
}

