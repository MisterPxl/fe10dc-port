#include "game/names.h"
#if TARGET_PC
#include "fe10/effect_replay.h"
#endif
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void gModelQueueLayers(void *);
FE10_PROTO void gModelQueueAttachmentDraw(void *);
FE10_PROTO void gModelCaptureMaterialsQueue(char *);
FE10_PROTO void gModelFlag4MaterialsQueue(unsigned char *);
FE10_PROTO void gModelFlatGreyOverlayQueue(void *);
#else
M2C_UNK gModelQueueLayers();
M2C_UNK gModelQueueAttachmentDraw();
M2C_UNK gModelCaptureMaterialsQueue();
M2C_UNK gModelFlag4MaterialsQueue();
M2C_UNK gModelFlatGreyOverlayQueue();
#endif
M2C_UNK gfxStateBegin();
M2C_UNK gfxStateEnd();
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(void *, unsigned short);
FE10_PROTO void transformSetTranslateScale(float, float, float, float);
FE10_PROTO void gfxSetAlphaScale(unsigned char);
FE10_PROTO void gfxDrawBegin(unsigned int);
#else
M2C_UNK gfxStateLoadTexture();
void transformSetTranslateScale(s32, f32, f32, f32, f32); /* prototyped: with float literals for the labels (the build's rw=), an unprototyped call would pass them as double constants */
M2C_UNK gfxSetAlphaScale();
M2C_UNK gfxDrawBegin();
#endif
M2C_UNK gfxDrawEnd();
#if TARGET_PC
FE10_PROTO void drawStateCallbackSet(const void *, const void *);
#else
M2C_UNK drawStateCallbackSet();
#endif
extern u8 effectApplyAlpha[0x80];
extern f32 lbl_804CD8D8;
extern f32 lbl_804CD8FC;

void effectDraw(s8 *arg0) {
    s32 temp_r3;
#if TARGET_PC
    s8 *temp_r31; /* host: a GActor pointer (32-bit slot) */
#else
    s32 temp_r31;
#endif
    s8 *temp_r4;
    s32 temp_r5;

#if TARGET_PC
    temp_r4 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)));
#else
    temp_r4 = M2C_FIELD(arg0, s8 **, 0x30);
#endif
#if TARGET_PC
    temp_r31 = (s8 *)fe10_p32(M2C_FIELD(temp_r4, u32 *, 0));
#else
    temp_r31 = M2C_FIELD(temp_r4, s32 *, 0);
#endif
    if (temp_r31 != 0) {
        temp_r5 = M2C_FIELD(temp_r4, s32 *, 0x18);
#if TARGET_PC
        if (!(temp_r5 & 8) && !(fe10_ld16((u8 *)fe10_p32(M2C_FIELD(temp_r4, u32 *, 0xC4)) + 8) & 7))   /* ModelDef flags: big-endian */
#else
        if (!(temp_r5 & 8) && !(M2C_FIELD(M2C_FIELD(temp_r4, s8 **, 0xC4), u16 *, 8) & 7))
#endif
        {
#if TARGET_PC
            fe10_effect_model(arg0, temp_r31, 0);
#endif
            if (temp_r5 & 0x100) {
                gModelFlatGreyOverlayQueue(temp_r31);
            }
            gModelQueueLayers(temp_r31);
            gModelCaptureMaterialsQueue(temp_r31);
            gModelQueueAttachmentDraw(temp_r31);
            gModelFlag4MaterialsQueue(temp_r31);
            return;
        }
        gfxStateBegin();
#if TARGET_PC
        temp_r3 = M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), s16 *, 8);
#else
        temp_r3 = M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), s16 *, 8);
#endif
#if TARGET_PC   /* f1..f4 of the original: 0, 0, priority, 1.0 (r3 was a leftover) */
        transformSetTranslateScale(lbl_804CD8D8, lbl_804CD8D8, (f32) temp_r3, lbl_804CD8FC);
#else
        transformSetTranslateScale(temp_r3, lbl_804CD8D8, lbl_804CD8D8, (f32) temp_r3, lbl_804CD8FC);
#endif
        gfxStateLoadTexture(0, 0x410);
        gfxSetAlphaScale(0xFF);
        gfxStateEnd();
        gfxDrawBegin(0xB);
#if TARGET_PC
        fe10_effect_model(arg0, temp_r31, 1);
        drawStateCallbackSet(effectApplyAlpha, temp_r31);
#else
        drawStateCallbackSet(effectApplyAlpha, temp_r31);
#endif
        gfxDrawEnd();
    }
}
