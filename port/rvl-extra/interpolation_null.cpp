// The same game objects also link into the host with inert GX. Explicit
// hooks keep host_link from substituting abort stubs or mistaking data
// (fe10_menu_active) for a function. Never request a second skin here.
#include "fe10/actor_replay.h"
#include "fe10/effect_replay.h"
#include "fe10/panel_replay.h"

extern "C" {
int fe10_menu_active;
void fe10_battle_actor(void*) {}
void fe10_battle_socket(void*, void*, int) {}
void fe10_battle_view(const void*) {}
int fe10_skin_requested(void*) { return 0; }
int fe10_skin_prepare(void*, void*, unsigned char*, unsigned, void*, void*, unsigned char*, int,
                      const void*, void**, unsigned char**) { return 0; }
int fe10_map_actor_begin(const void*, const void*, const void*, const void*, const void*, int) { return 0; }
int fe10_map_sprite_begin(const void*, const void*) { return 0; }
void fe10_map_joint(const void*, int, int) {}
void fe10_map_actor_end(void) {}

void fe10_particle_begin(const void*, const void*, const void*, float) {}
void fe10_ribbon_begin(const void*, const void*, const void*, float) {}
void fe10_material_begin(const void*, const void*, const void*, int) {}
void fe10_effect_model(const void*, const void*, int) {}
void fe10_flash_begin(const void*) {}
void fe10_fade_begin(const void*, int, int) {}
void fe10_tile_begin(const void*, int, int, float) {}
void fe10_shadow_begin(const void*, const void*, int) {}
void fe10_weather_reset(void) {}
void fe10_weather_begin(Fe10WeatherDraw, const void*, const void*, float) {}
void fe10_cloud_projection(const void*, const void*, const void*, unsigned) {}
void fe10_map_lighting(const void*, int) {}
void fe10_effect_end(void) {}

void fe10_panel_begin(Fe10Panel, const void*, float, float, int) {}
void fe10_panel_end(void) {}
unsigned char fe10_panel_tag(void) { return 0; }
void fe10_panel_draw(unsigned char) {}
void fe10_menu_begin(const void*, const void*, Fe10MenuPart) {}
void fe10_portrait_begin(const void*, const void*, int, int, int, int) {}
void fe10_status_page_begin(const void*, const void*, unsigned) {}
int fe10_dialog_fading(const void*) { return 0; }
void fe10_menu_end(void) {}
void fe10_menu_command(unsigned char*, const float*, int, int) {}
}
