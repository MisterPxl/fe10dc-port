#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// Only mark draw scopes. Never advance the emitter or the battle clock.
void fe10_particle_begin(const void* actor, const void* emitter, const void* particle, float age);
void fe10_ribbon_begin(const void* actor, const void* emitter, const void* particle, float age);
void fe10_material_begin(const void* actor, const void* material, const void* primitive, int pass);
void fe10_effect_model(const void* owner, const void* actor, int screen);
void fe10_map_lighting(const void* owner, int active);
void fe10_flash_begin(const void* flash);
void fe10_fade_begin(const void* owner, int previous, int current);
void fe10_tile_begin(const void* colors, int x, int y, float amount);
void fe10_shadow_begin(const void* unit, const void* owner, int joint);
enum Fe10WeatherDraw { FE10_WEATHER_LAYER, FE10_WEATHER_SPLASH, FE10_WEATHER_STREAK, FE10_WEATHER_POINT };
void fe10_weather_reset(void);
void fe10_weather_begin(enum Fe10WeatherDraw kind, const void* owner, const void* part, float value);
void fe10_cloud_projection(const void* owner, const void* scroll, const void* matrix, unsigned id);
void fe10_effect_end(void);

#ifdef __cplusplus
}
#endif
