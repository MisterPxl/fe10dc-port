#include "appearance.hpp"
#include "ui_markup.hpp"
#include "fe10/mods.h"
#include <RmlUi/Core/Core.h>
#include <SDL3/SDL.h>
#include <algorithm>
#include <filesystem>
#include <vector>

namespace fe10::ui {
const char* artworkName(Artwork item) {
    switch (item) {
    case Artwork::Background: return "background";
    case Artwork::Logo: return "logo";
    case Artwork::Icon: return "icon";
    }
    return "";
}

namespace {
constexpr char musicVolumeSetting[] = "launcher.music_volume";
constexpr char muteSetting[] = "launcher.mute";

std::string directory() {
    // fe10_user_dir uses native narrow paths. SDL takes UTF-8 even on Windows.
    const auto path = (std::filesystem::path(fe10_user_dir()) / "appearance").u8string();
    return {path.begin(), path.end()};
}

std::string destination(Artwork item) {
    return directory() + "/" + artworkName(item) + ".png";
}

using Surface = std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)>;
Surface decode(Artwork item, const std::string& path, std::vector<Uint8>& bytes) {
    Surface empty(nullptr, SDL_DestroySurface);
    auto* file = SDL_IOFromFile(path.c_str(), "rb");
    if (!file) return empty;
    const auto size = SDL_GetIOSize(file);
    if (size >= 33 && size <= 32 * 1024 * 1024) bytes.resize(size_t(size));
    const auto count = bytes.empty() ? 0 : SDL_ReadIO(file, bytes.data(), bytes.size());
    SDL_CloseIO(file);
    if (!count || count != bytes.size() || SDL_memcmp(bytes.data(), "\x89PNG\r\n\x1a\n", 8) ||
        SDL_memcmp(bytes.data() + 12, "IHDR", 4)) return empty;

    // Check IHDR before asking the decoder to allocate the expanded image.
    Uint32 w, h;
    SDL_memcpy(&w, bytes.data() + 16, 4);
    SDL_memcpy(&h, bytes.data() + 20, 4);
    w = SDL_Swap32BE(w);
    h = SDL_Swap32BE(h);
    if (!w || !h || w > 4096 || h > 4096 || (item == Artwork::Icon && (w != h || w > 1024))) return empty;
    Surface src(SDL_LoadPNG_IO(SDL_IOFromConstMem(bytes.data(), bytes.size()), true), SDL_DestroySurface);
    if (!src || src->w != int(w) || src->h != int(h)) return empty;
    return Surface(SDL_ConvertSurface(src.get(), SDL_PIXELFORMAT_RGBA32), SDL_DestroySurface);
}
} // namespace

void applyGameIcon(SDL_Window* window) {
    if (!window) return;
    std::vector<Uint8> bytes;
    auto icon = decode(Artwork::Icon, destination(Artwork::Icon), bytes);
    if (icon) SDL_SetWindowIcon(window, icon.get());
}

void Appearance::load(SDL_Window* window) {
    for (auto item : artworkItems) {
        auto path = destination(item);
        std::vector<Uint8> bytes;
        assets[size_t(item)] = decode(item, path, bytes);
        invalid[size_t(item)] = !get(item) && SDL_GetPathInfo(path.c_str(), nullptr);
    }
    if (auto* icon = get(Artwork::Icon); icon && window) SDL_SetWindowIcon(window, icon);
}

std::string Appearance::change(Artwork item, const std::string& path, SDL_Window* window) {
    const auto dest = destination(item);
    Surface next(nullptr, SDL_DestroySurface);
    if (path.empty()) {
        if (!SDL_RemovePath(dest.c_str())) return "Could not remove the profile copy.";
    } else {
        std::vector<Uint8> bytes;
        next = decode(item, path, bytes);
        if (!next) return item == Artwork::Icon ? "Choose a square PNG up to 1024 x 1024 and 32 MB."
                                                : "Choose a valid PNG up to 4096 x 4096 and 32 MB.";
        const auto tmp = dest + ".tmp";
        if (!SDL_CreateDirectory(directory().c_str()) || !SDL_SaveFile(tmp.c_str(), bytes.data(), bytes.size()) ||
            !SDL_RenamePath(tmp.c_str(), dest.c_str())) {
            SDL_RemovePath(tmp.c_str());
            return "Could not save artwork. Check profile folder permissions.";
        }
    }
    assets[size_t(item)] = std::move(next);
    invalid[size_t(item)] = false;
    Rml::ReleaseTexture(std::string("fe10ui://") + artworkName(item));
    if (item == Artwork::Icon) {
        if (!get(item)) return "Default icon restored. Restart the app to refresh its running icon.";
        if (!window || !SDL_SetWindowIcon(window, get(item))) return "Icon saved. This window could not display it.";
    }
    return path.empty() ? "Default restored." : "Saved to this profile.";
}

std::string Appearance::preview(Artwork item, int width, int height) const {
    auto* img = get(item);
    if (!img) return {};
    float scale = std::min(float(width) / img->w, float(height) / img->h);
    return std::string("<img src='fe10ui://") + artworkName(item) + "' style='width:" +
           std::to_string(std::max(1, int(img->w * scale))) + "dp;height:" +
           std::to_string(std::max(1, int(img->h * scale))) + "dp;'/>";
}

LauncherPreferences Appearance::preferences() const {
    const LauncherPreferences defaults;
    return {
        .reduceMotion = fe10_setting_bool(reduceMotionSetting, defaults.reduceMotion) != 0,
        .volume = std::clamp(fe10_setting_int(musicVolumeSetting, defaults.volume), 0, 100),
        .muted = fe10_setting_bool(muteSetting, defaults.muted) != 0,
    };
}

std::optional<std::string> Appearance::changePreference(std::string_view action) {
    const auto current = preferences();
    if (action == "motion-toggle")
        fe10_setting_set(reduceMotionSetting, current.reduceMotion ? "off" : "on");
    else if (action == "audio-toggle")
        fe10_setting_set(muteSetting, current.muted ? "off" : "on");
    else if (action == "music-less" || action == "music-more") {
        const int next = std::clamp(current.volume + (action == "music-less" ? -5 : 5), 0, 100);
        if (next == current.volume) return std::string{};
        fe10_setting_set_int(musicVolumeSetting, next);
    } else {
        return std::nullopt;
    }

    if (fe10_settings_save()) return std::string{};
    fe10_settings_load();
    return "Could not save launcher preferences. Check profile folder permissions.";
}

std::string Appearance::rows() const {
    const auto settings = preferences();
    std::string result = "<div class='appearance-option'><span>Reduce motion</span>" +
        managerButton("motion-toggle", settings.reduceMotion ? "On" : "Off",
                      {.help = "Keep the background and interface still."}) +
        "</div><div class='appearance-option'><span>Launcher music</span>" +
        managerButton("music-less", "−", {.classes = "stepper", .help = "Lower the launcher music volume.",
                                         .title = "Lower launcher music volume"}) +
        "<span class='music-volume'>" + std::to_string(settings.volume) + "%</span>" +
        managerButton("music-more", "+", {.classes = "stepper", .help = "Raise the launcher music volume.",
                                         .title = "Raise launcher music volume"}) +
        "</div><div class='appearance-option'><span>Mute launcher</span>" +
        managerButton("audio-toggle", settings.muted ? "On" : "Off",
                      {.help = "Silence launcher music and navigation sounds."}) + "</div>";
    for (auto item : artworkItems) {
        std::string id = artworkName(item);
        std::string title = item == Artwork::Background ? "Background" : item == Artwork::Logo ? "Title logo" : "App icon";
        std::string hint = item == Artwork::Background ? "Wide landscape" :
                           item == Artwork::Logo ? "Transparent PNG" : "Square PNG · up to 1024 px";
        auto thumb = preview(item, 108, 72);
        if (thumb.empty()) thumb = invalid[size_t(item)] ? "<div>Invalid PNG</div>" : "<div>Default</div>";
        result += "<div class='art-row'><div class='art-thumb'>" + thumb + "</div><div class='art-description'>" +
                  title + "<div class='art-hint'>" + hint + "</div></div>" +
                  managerButton("pick-" + id, "Choose PNG", {.help = "Copy a PNG into this profile and apply it now."});
        if (get(item) || invalid[size_t(item)])
            result += managerButton("reset-" + id, "Restore",
                                    {.help = "Remove the custom PNG and restore the default artwork."});
        result += "</div>";
    }
    return result + "<p>Changes apply immediately to this profile. The icon is used while the app runs.</p>";
}
} // namespace fe10::ui
