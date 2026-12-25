// fe10.texture: replacement textures from a script (fe10/svc.h).
//
// This file checks and counts; Aurora does the work through a backend that the graphics side
// installs (port/rvl-extra/mods.cpp, aurora::texture::register_virtual_replacement). Without a
// backend (no Aurora, the unit tests before they install a fake one) every call that would
// change textures gives FE10_UNAVAILABLE. Built without exceptions.
#include "script_mod.hpp"
#include "service_util.hpp"

#include "fe10/texture_backend.h"

#include <cstring>
#include <map>
#include <string>

namespace {

constexpr size_t maxTextureBytes = size_t(32) << 20;
constexpr size_t maxModBytes = size_t(256) << 20;
constexpr size_t maxTextures = 512;
constexpr size_t maxNameBytes = 128;

struct Texture {
    uint64_t handle = 0;
    size_t size = 0;
};
struct Owned {
    std::map<std::string, Texture> textures;
    size_t bytes = 0;
};

const Fe10TextureBackend* gBackend = nullptr;
std::map<Fe10Mod*, Owned> gOwned;

bool ends_with(const std::string& s, const char* tail) {
    const size_t n = strlen(tail);
    return s.size() >= n && s.compare(s.size() - n, n, tail) == 0;
}

// The name as a file name of the Dolphin scheme, with the data it announces.
bool texture_name(const char* name) {
    if (!fe10::script::util::word(name, "_$.", maxNameBytes) || strncmp(name, "tex1_", 5) != 0) return false;
    const std::string s(name);
    return (ends_with(s, ".png") || ends_with(s, ".dds")) && strchr(name, '.') == strrchr(name, '.');
}

bool matching_data(const char* name, const uint8_t* data, size_t size) {
    static const uint8_t png[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    if (ends_with(name, ".png")) return size >= 8 && memcmp(data, png, 8) == 0;
    return size >= 128 && memcmp(data, "DDS ", 4) == 0;
}

void drop(Owned& owned, std::map<std::string, Texture>::iterator it) {
    if (gBackend && it->second.handle) gBackend->remove(gBackend->user, it->second.handle);
    owned.bytes -= it->second.size;
    owned.textures.erase(it);
}

Fe10Result texture_replace(Fe10Mod* mod, const char* name, const uint8_t* data, size_t size) {
    if (!mod || !texture_name(name) || !data || size > maxTextureBytes || !matching_data(name, data, size))
        return FE10_INVALID_ARGUMENT;
    if (mod->failed || !gBackend) return FE10_UNAVAILABLE;
    // The final name is parsed the way Aurora parses texture pack files.
    if (!gBackend->valid_name(gBackend->user, name)) return FE10_INVALID_ARGUMENT;
    Owned& owned = gOwned[mod];
    const auto old = owned.textures.find(name);
    const size_t before = old == owned.textures.end() ? 0 : old->second.size;
    if (old == owned.textures.end() && owned.textures.size() >= maxTextures) return FE10_ERROR;
    if (owned.bytes - before + size > maxModBytes) return FE10_ERROR;
    // "<folder>/<name>": unique per mod, and the last part is what Aurora parses.
    const std::string path = mod->manifest.id + "/" + name;
    const uint64_t handle = gBackend->add(gBackend->user, path.c_str(), data, size);
    if (!handle) return FE10_ERROR;
    if (old != owned.textures.end()) drop(owned, old);
    owned.textures[name] = {handle, size};
    owned.bytes += size;
    return FE10_OK;
}

Fe10Result texture_remove(Fe10Mod* mod, const char* name) {
    if (!mod || !texture_name(name)) return FE10_INVALID_ARGUMENT;
    const auto owned = gOwned.find(mod);
    if (owned == gOwned.end()) return FE10_NOT_FOUND;
    const auto it = owned->second.textures.find(name);
    if (it == owned->second.textures.end()) return FE10_NOT_FOUND;
    drop(owned->second, it);
    return FE10_OK;
}

Fe10Result texture_clear(Fe10Mod* mod) {
    if (!mod) return FE10_INVALID_ARGUMENT;
    fe10::script::texture_release(*mod);
    return FE10_OK;
}

const Fe10TextureService gTexture = {FE10_SERVICE_HEADER(Fe10TextureService, 1, 0), texture_replace, texture_remove,
                                     texture_clear};
} // namespace

namespace fe10::script {
void register_texture_service() { fe10_service_register(FE10_TEXTURE_SERVICE, &gTexture.header); }

void texture_release(Fe10Mod& mod) {
    const auto owned = gOwned.find(&mod);
    if (owned == gOwned.end()) return;
    while (!owned->second.textures.empty()) drop(owned->second, owned->second.textures.begin());
    gOwned.erase(owned);
}
} // namespace fe10::script

extern "C" void fe10_texture_set_backend(const Fe10TextureBackend* backend) { gBackend = backend; }
