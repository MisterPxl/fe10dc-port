#include "launcher_art.hpp"
#include "fe10/gx_image.hpp"
#include <RmlUi/Core/Core.h>
#include <filesystem>
#include <RmlUi/Core/StringUtilities.h>
#include <algorithm>
#include <fstream>

namespace fe10::ui {
using namespace fe10::gx_image;

LauncherArt::LauncherArt() {
    aurora::rmlui::register_texture_provider("fe10ui", [this](std::string_view url)
        -> std::optional<aurora::rmlui::RuntimeTexture> {
        for (auto item : artworkItems) {
            if (url.substr(std::string_view("fe10ui://").size()) != artworkName(item)) continue;
            auto* img = appearance.get(item);
            if (!img || img->pitch != img->w * 4) return std::nullopt;
            return aurora::rmlui::RuntimeTexture{unsigned(img->w), unsigned(img->h),
                {static_cast<const std::byte*>(img->pixels), size_t(img->pitch) * img->h}};
        }
        auto it = images.find(std::string(url));
        if (it == images.end()) return std::nullopt;
        const auto& img = it->second;
        return aurora::rmlui::RuntimeTexture{img.width, img.height, std::as_bytes(std::span(img.pixels))};
    });
}

LauncherArt::~LauncherArt() {
    aurora::rmlui::unregister_texture_provider("fe10ui");
}

void LauncherArt::load(const std::string& root) {
    for (const auto& [key, image] : images) Rml::ReleaseTexture(key);
    images.clear();
    font.clear();
    if (root.empty()) return;
    // The validator returns a host-encoded path, including on Windows.
    const auto files = std::filesystem::path(root) / "files";
    auto read = [&](const char* path) -> std::vector<uint8_t> {
        std::ifstream file(files / path, std::ios::binary | std::ios::ate);
        const auto size = file.tellg();
        if (size <= 0 || size > 4194304) return {};
        std::vector<uint8_t> raw(static_cast<size_t>(size));
        file.seekg(0);
        if (!file.read(reinterpret_cast<char*>(raw.data()), size)) return {};
        return lz10(raw, 4194304);
    };
    auto add = [&](const std::vector<uint8_t>& data, unsigned index, const std::string& name) {
        if (data.size() < 12 || be32(data.data()) != 0x0020af30 || index >= be32(&data[4])) return;
        size_t entry = size_t(be32(&data[8])) + index * 8;
        if (entry + 8 > data.size()) return;
        size_t header = be32(&data[entry]);
        if (header + 12 > data.size()) return;
        unsigned h = be16(&data[header]), w = be16(&data[header + 2]);
        unsigned fmt = be32(&data[header + 4]);
        size_t off = be32(&data[header + 8]);
        if (!w || !h || w > 2048 || h > 1024 || (fmt != 5 && fmt != 6 && fmt != 14) ||
            off + texBytes(fmt, w, h) > data.size()) return;
        auto pixels = decodeGX(&data[off], w, h, fmt, false);
        if (name == "vine") {
            // The scrollwork is drawn on black. Use its intensity as a gold mask.
            for (size_t i = 0; i < pixels.size(); i += 4) {
                pixels[i + 3] = uint8_t(std::min(255, pixels[i] * 3) * pixels[i + 3] / 255);
                pixels[i] = 255;
                pixels[i + 1] = 217;
                pixels[i + 2] = 148;
            }
        }
        images["fe10ui://" + name] = {w, h, std::move(pixels)};
    };
    add(read("s/emn"), 0, "landscape");
    const auto window = read("window/always/always_en.cms");
    add(window, 4, "crest");
    add(window, 11, "corner");
    add(window, 29, "pointer");
    add(window, 38, "vine");
    font = read("Fonts/system.cms");
}

Rml::Vector2i LauncherArt::backgroundSize() const {
    if (const auto* custom = appearance.get(Artwork::Background)) return {custom->w, custom->h};
    auto it = images.find("fe10ui://landscape");
    if (it == images.end()) return {};
    return {int(it->second.width), int(it->second.height)};
}

// Compose each static English label once from the original 256x256 I4 sheets.
// Keep normal RmlUi text for values, help, unsupported glyphs and first setup.
bool LauncherArt::compose(const std::string& key, const std::string& text) {
    if (font.size() < 48 || be32(&font[28]) != 256 || be16(&font[32]) != 256 ||
        be16(&font[22]) != 32768 || text.empty()) return false;
    size_t start = be16(&font[34]), end = be32(&font[36]);
    if (start < 48 || end > font.size() || start >= end) return false;
    std::vector<const uint8_t*> glyphs;
    unsigned width = 4;
    for (unsigned char ch : text) {
        size_t p = start;
        while (p + 16 <= end && be16(&font[p]) != ch) p += 16;
        if (p + 16 > end) return false;
        const auto* g = &font[p];
        if (be16(g + 4) + g[8] > 256 || be16(g + 6) + g[9] > 256 ||
            end + (size_t(be16(g + 2)) + 1) * 32768 > font.size()) return false;
        glyphs.push_back(g);
        width += ch == ' ' ? 6 : g[12] + 1;
    }
    Image result{width, 24, std::vector<uint8_t>(width * 24 * 4)};
    int pen = 2;
    for (auto g : glyphs) {
        const auto* sheet = &font[end + be16(g + 2) * 32768u];
        for (int j = 0; j < g[9]; ++j) {
            for (int i = 0; i < g[8]; ++i) {
                unsigned dx = pen + int8_t(g[10]) + i, dy = 18 - int8_t(g[11]) + j;
                if (dx >= width || dy >= result.height) continue;
                unsigned x = be16(g + 4) + i, y = be16(g + 6) + j;
                auto byte = sheet[((y / 8) * 32 + x / 8) * 32 + y % 8 * 4 + x % 8 / 2];
                auto* pixel = &result.pixels[(dy * width + dx) * 4];
                pixel[0] = pixel[1] = pixel[2] = 255;
                pixel[3] = std::max(pixel[3], uint8_t(((x & 1) ? byte & 15 : byte >> 4) * 17));
            }
        }
        pen += be16(g) == ' ' ? 6 : g[12] + 1;
    }
    images.emplace(key, std::move(result));
    return true;
}

std::string LauncherArt::image(const std::string& name) const {
    auto key = "fe10ui://" + name;
    return images.contains(key) ? "<img class='" + name + "' src='" + key + "'/>" : "";
}

std::string LauncherArt::label(const std::string& text, int height) {
    auto key = "fe10ui://label-" + text;
    std::replace(key.begin(), key.end(), ' ', '_');
    auto title = Rml::StringUtilities::EncodeRml(text);
    // RmlUi does not lay out bare text inside a flex box, so text needs an element.
    if (!images.contains(key) && !compose(key, text)) return "<span>" + title + "</span>";
    auto width = (images.at(key).width * height + 12) / 24;
    return "<img class='ink' alt='" + title + "' src='" + key + "' style='width:" +
           std::to_string(width) + "dp; height:" + std::to_string(height) + "dp;'/>";
}
} // namespace fe10::ui
