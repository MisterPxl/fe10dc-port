/* fe10/texture_backend.h: what the fe10.texture service (port/mods/texture_service.cpp) needs
   from the renderer. port/rvl-extra/mods.cpp installs an Aurora backend at start; the unit tests
   install a fake one. Calls are made on the game thread. */
#ifndef FE10_TEXTURE_BACKEND_H
#define FE10_TEXTURE_BACKEND_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Fe10TextureBackend {
    void* user;
    /* Whether `name` is a replacement file name the renderer understands. */
    int (*valid_name)(void* user, const char* name);
    /* Registers the encoded file `data` (copied) under the virtual `path`, whose last part is
       the file name. Returns a handle, 0 on failure. */
    uint64_t (*add)(void* user, const char* path, const uint8_t* data, size_t size);
    /* Unregisters; returns once the renderer no longer reads the data. */
    void (*remove)(void* user, uint64_t handle);
} Fe10TextureBackend;

/* NULL removes the backend. The struct must stay valid while installed. */
void fe10_texture_set_backend(const Fe10TextureBackend* backend);

#ifdef __cplusplus
}
#endif

#endif
