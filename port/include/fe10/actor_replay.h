#pragma once

#ifdef __cplusplus
extern "C" {
#endif

enum { FE10_MAX_REPLAYS = 4 };
void fe10_battle_actor(void* actor);
void fe10_battle_socket(void* weapon, void* owner, int joint);
void fe10_battle_view(const void* view);
int fe10_skin_requested(void* actor);
int fe10_skin_prepare(void* actor, void* mesh, unsigned char* dst, unsigned bytes, void* palette, void* pose,
                      unsigned char* nodes, int count, const void* root, void** matrices, unsigned char** output);
int fe10_map_actor_begin(const void* actor, const void* mesh, const void* world,
                         const void* bones, const void* nodes, int count);
int fe10_map_sprite_begin(const void* actor, const void* world);
void fe10_map_joint(const void* actor, int id, int joint);
void fe10_map_actor_end(void);

#ifdef __cplusplus
}
#endif
