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
    float brightness;                  /* times the light of the map */
} Fe10Sprite;

/* 1 while an active mod has a sprites/ folder */
int fe10_sprites_active(void);
/* mod switches changed: look at the mods again at the next draw */
void fe10_sprites_reload(void);
typedef struct Fe10SpriteUnit {
    const char* person;                /* "PID_...", or NULL */
    const char* job;                   /* "JID_...", or NULL */
    int side;                          /* 0 player, 1 enemy, 2 ally, 3 other */
    const char* motionPath;            /* as the game builds it: "ymu/<model>/<motion>.ga" */
    const char* texturePath;           /* "ymu/<model>/<texture>.tpl" */
    float yaw;                         /* degrees from the front of the unit to the camera */
    float phase;                       /* 0..1 through the motion */
    unsigned clock;                    /* frames of the game, 60 a second, for sheets with their own timing */
} Fe10SpriteUnit;
/* The picture of a unit: the sprite of the person, else of the class, else of the model.
   0: no mod has a sprite, draw the model. */
int fe10_sprite_get(const Fe10SpriteUnit* unit, Fe10Sprite* out);

#ifdef __cplusplus
}
#endif

#endif
