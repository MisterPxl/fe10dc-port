#include "launcher_art.hpp"
#include "launcher_pictures.hpp"

#include <SDL3/SDL.h>

#include <cstdio>

namespace fe10::ui {
namespace {
constexpr std::string_view scheme = "fe10ui";
constexpr std::string_view map = "map";
}

LauncherArt::LauncherArt() {
    aurora::rmlui::register_texture_provider(std::string(scheme), [this](std::string_view url)
        -> std::optional<aurora::rmlui::RuntimeTexture> {
        const auto* image = picture(url.substr(scheme.size() + std::string_view("://").size()));
        if (!image || image->pitch != image->w * 4) return std::nullopt;
        // Most pictures are drawn smaller than they are.
        return aurora::rmlui::RuntimeTexture{
            .width = unsigned(image->w), .height = unsigned(image->h),
            .rgba8 = {static_cast<const std::byte*>(image->pixels), size_t(image->pitch) * image->h},
            .generateMipmaps = true};
    });
}

LauncherArt::~LauncherArt() {
    aurora::rmlui::unregister_texture_provider(scheme);
}

const SDL_Surface* LauncherArt::picture(std::string_view name) {
    for (auto item : artworkItems)
        if (name == artworkName(item)) return appearance.get(item);
    const std::string key(name);
    if (const auto known = pictures.find(key); known != pictures.end()) return known->second.get();
    Surface image(nullptr, SDL_DestroySurface);
    for (const auto& entry : launcherPictures()) {
        if (entry.name != name) continue;
        const Surface png(SDL_LoadPNG_IO(SDL_IOFromConstMem(entry.png.data(), entry.png.size()), true),
                          SDL_DestroySurface);
        if (png) image.reset(SDL_ConvertSurface(png.get(), SDL_PIXELFORMAT_RGBA32));
        if (!image) std::fprintf(stderr, "fe10: launcher picture %s: %s\n", key.c_str(), SDL_GetError());
    }
    return pictures.emplace(key, std::move(image)).first->second.get();
}

std::string LauncherArt::background() const {
    return appearance.get(Artwork::Background) ? artworkName(Artwork::Background) : std::string(map);
}

Rml::Vector2i LauncherArt::backgroundSize() {
    const auto* image = picture(background());
    return image ? Rml::Vector2i{image->w, image->h} : Rml::Vector2i{};
}
} // namespace fe10::ui
