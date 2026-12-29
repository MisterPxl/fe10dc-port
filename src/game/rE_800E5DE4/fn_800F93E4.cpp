#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
extern void gActorSetRgb(void*, u8, u8, u8);
extern void gActorSetAlpha(void*, u8);
extern void gModelFlatGreyOverlayQueue(void*);
extern void gModelQueueLayers(void*);
extern void gActorPoseUpdate(void*);
#if TARGET_PC
extern void fe10_bm_weapon_draw(MapUnit* m);
extern int fe10_sprite_unit(MapUnit* m);
#endif
static inline int Vis(MapUnit* m) {
    if (m->flags2 & 0x40100009CULL) return 0;
    if ((m->flags2 & 0x240) == 0x40) return 0;
    if ((m->flags & 0x22U) != 2) return 0;
    return m->unk33 != 0;
}
static inline void SetC(MapUnit* m, int i) {
    GXColor t[14] = {{0x80,0x80,0x80,0xFF}, {0xFF,0xFF,0xE0,0xFF}, {0x40,0x40,0x40,0xFF}, {0xFF,0xFF,0xFF,0x00}, {0xFF,0xFF,0xFF,0xFF}, {0x00,0x00,0x00,0xFF}, {0x80,0x00,0x00,0xFF}, {0x00,0x80,0x00,0xFF}, {0x00,0x00,0x80,0xFF}, {0x80,0x80,0x00,0xFF}, {0x80,0x00,0x80,0xFF}, {0x40,0x40,0x40,0xFF}, {0xFF,0xFF,0xFF,0xFF}, {0xFF,0xFF,0xFF,0x00}};
    GXColor c = t[i];
    void* mdl = m->model;
    if (mdl) {
        gActorSetRgb(mdl, c.r, c.g, c.b);
        gActorSetAlpha(mdl, c.a);
    }
}
void unitFigureTintedDraw(MapUnit* m) {
    void* mdl = m->model;
    if (!Vis(m) && (m->flags & 0x22U) == 2 && (((const MapUnit*)m)->flags2 & 0x10000DCULL) == 0x40) {
        SetC(m, 11);
        gModelFlatGreyOverlayQueue(mdl);
#if TARGET_PC
        if (fe10_sprite_unit(m)) {   /* mod: 2.5D sprites (fn_800F7890.cpp) */
            gActorPoseUpdate(mdl);
            return;
        }
#endif
        gModelQueueLayers(mdl);
        gActorPoseUpdate(mdl);
#if TARGET_PC
        fe10_bm_weapon_draw(m);   /* mod: battle models on the map (fn_800F7890.cpp) */
#endif
    }
}
}
