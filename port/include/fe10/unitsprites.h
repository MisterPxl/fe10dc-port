/* 2.5D sprites instead of the 3D map units (docs/port/UNIT_SPRITES.md).
   Implementation: port/rvl-extra/unitsprites.cpp; drawing: rE fe10_sprite_unit (fn_800F7890.cpp). */
#ifndef FE10_UNITSPRITES_H
#define FE10_UNITSPRITES_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Fe10Sprite {
    const void* tex;                   /* a GXTexObj as the game keeps it (0x20 bytes) */
    float u0, v0, u1, v1;              /* the frame: left, top, right, bottom */
    float left, right, top, bottom;    /* its edges in map tiles, from the feet; bottom is negative */
} Fe10Sprite;

/* 1 while an active mod has a sprites/ folder */
int fe10_sprites_active(void);
/* mod switches changed: look at the mods again at the next draw */
void fe10_sprites_reload(void);
/* The picture of a unit. Paths as the game builds them ("ymu/<model>/<motion>.ga", ".../<texture>.tpl");
   yaw: degrees from the front of the unit to the camera; phase: 0..1 through the motion.
   0: no mod has a sprite, draw the model. */
int fe10_sprite_get(const char* motionPath, const char* texturePath, float yaw, float phase, Fe10Sprite* out);

#ifdef __cplusplus
}
#endif

#endif
