#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void tplGetTextureObject(void *, void *, unsigned int);
#else
M2C_UNK tplGetTextureObject();
#endif
M2C_UNK gfxStateBegin();
M2C_UNK gfxStateEnd();
#if TARGET_PC
FE10_PROTO void gfxDepthAdd(float);
FE10_PROTO void spriteQuadDrawRect(int, int, int, int, int, void *, int);
#else
M2C_UNK gfxDepthAdd();
M2C_UNK spriteQuadDrawRect();
#endif
extern u8 lbl_8041EF60[0x20];
extern u8 lbl_804CBB50[0x8];
extern u8 lbl_804CBB98[0x8];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CBDF8;
#else
extern s32 lbl_804CBDF8;
#endif
extern f32 lbl_804CF7F4;
#if TARGET_PC
/* lbl_804CF7F8 is a 7-byte .sdata2 object in symbols.txt (no data:float), so the host image keeps
   it big-endian as on disc (3D CC CC CD = 0.1f); a plain f32 load read -4.29e8 and pushed the panel
   body to the front of the 2D sort, over the class name and the Lv/Exp/HP numbers. */
extern u8 lbl_804CF7F8[0x7];
static f32 fe10_be_f32_804CF7F8(void) {
    union { u32 u; f32 f; } v;
    v.u = ((u32)lbl_804CF7F8[0] << 24) | ((u32)lbl_804CF7F8[1] << 16) | ((u32)lbl_804CF7F8[2] << 8) | lbl_804CF7F8[3];
    return v.f;
}
#define lbl_804CF7F8 fe10_be_f32_804CF7F8()
#else
extern f32 lbl_804CF7F8;
#endif

void unitInfoPanelFrameDraw(s32 arg0, s16 arg1, s32 arg2) {
    tplGetTextureObject(lbl_804CBDF8, lbl_8041EF60, 0x2D);
    spriteQuadDrawRect(arg0, (s16) (arg1 - 0x1A), (s16) (M2C_FIELD(lbl_804CBB98, s16 *, 4) - M2C_FIELD(lbl_804CBB98, s16 *, 0)), (s16) (M2C_FIELD(lbl_804CBB98, s16 *, 6) - M2C_FIELD(lbl_804CBB98, s16 *, 2)), arg2, lbl_804CBB98, 0);
    gfxStateBegin();
    gfxDepthAdd(lbl_804CF7F8);
    gfxStateEnd();
    tplGetTextureObject(lbl_804CBDF8, lbl_8041EF60, 0x24);
    spriteQuadDrawRect(arg0, arg1, (s16) (M2C_FIELD(lbl_804CBB50, s16 *, 4) - M2C_FIELD(lbl_804CBB50, s16 *, 0)), (s16) (M2C_FIELD(lbl_804CBB50, s16 *, 6) - M2C_FIELD(lbl_804CBB50, s16 *, 2)), arg2, lbl_804CBB50, 0);
    gfxStateBegin();
    gfxDepthAdd(lbl_804CF7F4);
    gfxStateEnd();
}
