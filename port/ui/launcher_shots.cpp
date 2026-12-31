// Preview tool: renders the launcher screens to PNG files on the CPU. No GPU and no visible window.
// Usage: fe10_launcher_shots OUTDIR [WIDTHxHEIGHT] [GAMEROOT]
#include "fe10/mods.h"
#include "launcher.hpp"
#include "launcher_runtime.hpp"
#include "setting_pages.hpp"
#include "RuntimeTextureProvider.hpp"

#include <RmlUi/Core.h>
#include <SDL3/SDL.h>
#include <zlib.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <memory>
#include <random>
#include <set>
#include <string>
#include <vector>

namespace {
namespace fs = std::filesystem;

// Premultiplied alpha, 0..1.
struct Pixel {
    float r = 0, g = 0, b = 0, a = 0;
    Pixel operator*(float s) const { return {r * s, g * s, b * s, a * s}; }
    Pixel operator+(const Pixel& o) const { return {r + o.r, g + o.g, b + o.b, a + o.a}; }
    Pixel operator*(const Pixel& o) const { return {r * o.r, g * o.g, b * o.b, a * o.a}; }
};

Pixel fromBytes(const Rml::byte* p) {
    constexpr float s = 1.f / 255.f;
    return {p[0] * s, p[1] * s, p[2] * s, p[3] * s};
}

void blendOver(Pixel& dst, const Pixel& src) { dst = src + dst * (1.f - src.a); }

struct Image {
    int w = 0, h = 0;
    std::vector<Pixel> px;
    Image() = default;
    Image(int width, int height) : w(width), h(height), px(size_t(width) * height) {}
    Pixel& at(int x, int y) { return px[size_t(y) * w + x]; }
    const Pixel& at(int x, int y) const { return px[size_t(y) * w + x]; }
};

// Box filtered copies, so that large pictures drawn small do not alias.
struct Texture {
    std::vector<Image> levels;

    explicit Texture(Image base) {
        levels.push_back(std::move(base));
        while (levels.back().w > 1 || levels.back().h > 1) {
            const Image& from = levels.back();
            Image to(std::max(from.w / 2, 1), std::max(from.h / 2, 1));
            for (int y = 0; y < to.h; ++y)
                for (int x = 0; x < to.w; ++x) {
                    const int x0 = std::min(x * 2, from.w - 1), x1 = std::min(x * 2 + 1, from.w - 1);
                    const int y0 = std::min(y * 2, from.h - 1), y1 = std::min(y * 2 + 1, from.h - 1);
                    to.at(x, y) = (from.at(x0, y0) + from.at(x1, y0) + from.at(x0, y1) + from.at(x1, y1)) * 0.25f;
                }
            levels.push_back(std::move(to));
        }
    }

    // The real sampler repeats.
    static Pixel bilinear(const Image& image, float u, float v) {
        const float x = u * image.w - 0.5f, y = v * image.h - 0.5f;
        const float fx = x - std::floor(x), fy = y - std::floor(y);
        const auto wrap = [](int i, int n) { return ((i % n) + n) % n; };
        const int x0 = wrap(int(std::floor(x)), image.w), y0 = wrap(int(std::floor(y)), image.h);
        const int x1 = x0 + 1 == image.w ? 0 : x0 + 1, y1 = y0 + 1 == image.h ? 0 : y0 + 1;
        return (image.at(x0, y0) * (1 - fx) + image.at(x1, y0) * fx) * (1 - fy) +
               (image.at(x0, y1) * (1 - fx) + image.at(x1, y1) * fx) * fy;
    }
};

struct Geometry {
    std::vector<Rml::Vertex> vertices;
    std::vector<int> indices;
};

struct Gradient {
    enum Kind { Linear, Radial, Conic } kind = Linear;
    bool repeating = false;
    Rml::Vector2f p, v;
    std::vector<std::pair<float, Pixel>> stops;

    Pixel at(float x, float y) const {
        const float dx = x - p.x, dy = y - p.y;
        float t = 0;
        if (kind == Linear) {
            const float length = v.x * v.x + v.y * v.y;
            t = length > 0 ? (v.x * dx + v.y * dy) / length : 0;
        } else if (kind == Radial) {
            t = std::hypot(v.x * dx, v.y * dy);
        } else {
            const float rx = v.x * dx + v.y * dy, ry = -v.y * dx + v.x * dy;
            t = 0.5f + std::atan2(-rx, ry) / 6.2831853f;
        }
        if (repeating) {
            const float t0 = stops.front().first, span = stops.back().first - t0;
            if (span > 0) t = t0 + (t - t0) - span * std::floor((t - t0) / span);
        }
        Pixel color = stops.front().second;
        for (size_t i = 1; i < stops.size(); ++i) {
            const float a = stops[i - 1].first, b = stops[i].first;
            float s = b > a ? std::clamp((t - a) / (b - a), 0.f, 1.f) : (t < b ? 0.f : 1.f);
            s = s * s * (3 - 2 * s); // smoothstep, as the WebGPU shader does
            color = color * (1 - s) + stops[i].second * s;
        }
        return color;
    }
};

struct Filter {
    enum Kind { Opacity, Blur, DropShadow, Mask } kind = Opacity;
    float value = 1, sigma = 0;
    Rml::Vector2f offset;
    Pixel color;
    std::shared_ptr<Image> mask;
};

class SoftwareRenderer final : public Rml::RenderInterface {
public:
    void beginFrame(int width, int height) {
        layers.clear();
        layers.emplace_back(width, height);
        std::fill(layers[0].px.begin(), layers[0].px.end(), Pixel{0, 0, 0, 1});
        clip.assign(size_t(width) * height, 1);
        scissorOn = clipOn = false;
        transform.reset();
    }
    const Image& frame() const { return layers.front(); }

    Rml::CompiledGeometryHandle CompileGeometry(Rml::Span<const Rml::Vertex> vertices,
                                                Rml::Span<const int> indices) override {
        return Rml::CompiledGeometryHandle(new Geometry{{vertices.begin(), vertices.end()},
                                                        {indices.begin(), indices.end()}});
    }
    void ReleaseGeometry(Rml::CompiledGeometryHandle handle) override { delete reinterpret_cast<Geometry*>(handle); }

    void RenderGeometry(Rml::CompiledGeometryHandle handle, Rml::Vector2f translation,
                        Rml::TextureHandle texture) override {
        draw(handle, translation, reinterpret_cast<const Texture*>(texture), nullptr);
    }

    Rml::TextureHandle LoadTexture(Rml::Vector2i& dimensions, const Rml::String& source) override {
        const auto runtime = aurora::rmlui::load_runtime_texture(source);
        if (!runtime || !runtime->width || !runtime->height ||
            runtime->rgba8.size() < size_t(runtime->width) * runtime->height * 4) {
            if (missing.insert(source).second) std::fprintf(stderr, "shots: no texture for %s\n", source.c_str());
            return 0;
        }
        Image image(int(runtime->width), int(runtime->height));
        const auto* bytes = reinterpret_cast<const Rml::byte*>(runtime->rgba8.data());
        for (size_t i = 0; i < image.px.size(); ++i) {
            Rml::byte p[4] = {bytes[i * 4], bytes[i * 4 + 1], bytes[i * 4 + 2], bytes[i * 4 + 3]};
            if (!runtime->premultipliedAlpha)
                for (int c = 0; c < 3; ++c) p[c] = Rml::byte(unsigned(p[c]) * p[3] / 255);
            image.px[i] = fromBytes(p);
        }
        dimensions = {image.w, image.h};
        return Rml::TextureHandle(new Texture(std::move(image)));
    }
    Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte> source, Rml::Vector2i size) override {
        Image image(size.x, size.y);
        for (size_t i = 0; i < image.px.size(); ++i) image.px[i] = fromBytes(source.data() + i * 4);
        return Rml::TextureHandle(new Texture(std::move(image)));
    }
    void ReleaseTexture(Rml::TextureHandle handle) override { delete reinterpret_cast<Texture*>(handle); }

    void EnableScissorRegion(bool enable) override { scissorOn = enable; }
    void SetScissorRegion(Rml::Rectanglei region) override { scissor = region; }

    void SetTransform(const Rml::Matrix4f* matrix) override {
        if (matrix) transform = std::make_unique<Rml::Matrix4f>(*matrix);
        else transform.reset();
    }

    void EnableClipMask(bool enable) override { clipOn = enable; }
    void RenderToClipMask(Rml::ClipMaskOperation operation, Rml::CompiledGeometryHandle handle,
                          Rml::Vector2f translation) override {
        std::vector<uint8_t> coverage(clip.size(), 0);
        const int w = layers[0].w;
        rasterise(handle, translation, {0, 0, w, layers[0].h},
                  [&](int x, int y, float, float, float, const Rml::Vertex* const*, const Derivatives&) {
                      coverage[size_t(y) * w + x] = 1;
                  });
        using Op = Rml::ClipMaskOperation;
        for (size_t i = 0; i < clip.size(); ++i) {
            if (operation == Op::Set) clip[i] = coverage[i];
            else if (operation == Op::SetInverse) clip[i] = !coverage[i];
            else clip[i] = clip[i] && coverage[i];
        }
    }

    Rml::CompiledShaderHandle CompileShader(const Rml::String& name, const Rml::Dictionary& parameters) override {
        auto gradient = std::make_unique<Gradient>();
        if (name == "linear-gradient") {
            gradient->p = Rml::Get(parameters, "p0", Rml::Vector2f(0.f));
            gradient->v = Rml::Get(parameters, "p1", Rml::Vector2f(0.f)) - gradient->p;
        } else if (name == "radial-gradient") {
            gradient->kind = Gradient::Radial;
            gradient->p = Rml::Get(parameters, "center", Rml::Vector2f(0.f));
            gradient->v = Rml::Vector2f(1.f) / Rml::Get(parameters, "radius", Rml::Vector2f(1.f));
        } else if (name == "conic-gradient") {
            gradient->kind = Gradient::Conic;
            gradient->p = Rml::Get(parameters, "center", Rml::Vector2f(0.f));
            const float angle = Rml::Get(parameters, "angle", 0.f);
            gradient->v = {std::cos(angle), std::sin(angle)};
        } else {
            std::fprintf(stderr, "shots: unsupported shader '%s'\n", name.c_str());
            return 0;
        }
        gradient->repeating = Rml::Get(parameters, "repeating", false);
        const auto it = parameters.find("color_stop_list");
        if (it == parameters.end() || it->second.GetType() != Rml::Variant::COLORSTOPLIST) return 0;
        for (const auto& stop : it->second.GetReference<Rml::ColorStopList>()) {
            const Rml::byte p[4] = {stop.color.red, stop.color.green, stop.color.blue, stop.color.alpha};
            gradient->stops.emplace_back(stop.position.number, fromBytes(p));
        }
        if (gradient->stops.empty()) return 0;
        return Rml::CompiledShaderHandle(gradient.release());
    }
    void RenderShader(Rml::CompiledShaderHandle shader, Rml::CompiledGeometryHandle geometry,
                      Rml::Vector2f translation, Rml::TextureHandle) override {
        draw(geometry, translation, nullptr, reinterpret_cast<const Gradient*>(shader));
    }
    void ReleaseShader(Rml::CompiledShaderHandle shader) override { delete reinterpret_cast<Gradient*>(shader); }

    Rml::LayerHandle PushLayer() override {
        layers.emplace_back(layers[0].w, layers[0].h);
        return Rml::LayerHandle(layers.size() - 1);
    }
    void PopLayer() override {
        if (layers.size() > 1) layers.pop_back();
    }
    void CompositeLayers(Rml::LayerHandle source, Rml::LayerHandle destination, Rml::BlendMode mode,
                         Rml::Span<const Rml::CompiledFilterHandle> filters) override {
        Image image = layers[size_t(source)];
        for (auto handle : filters)
            if (handle) apply(*reinterpret_cast<const Filter*>(handle), image);
        Image& to = layers[size_t(destination)];
        const Box box = bounds();
        for (int y = box.y0; y < box.y1; ++y)
            for (int x = box.x0; x < box.x1; ++x) {
                if (clipOn && !clip[size_t(y) * to.w + x]) continue;
                if (mode == Rml::BlendMode::Replace) to.at(x, y) = image.at(x, y);
                else blendOver(to.at(x, y), image.at(x, y));
            }
    }
    Rml::TextureHandle SaveLayerAsTexture() override {
        const Box box = bounds();
        Image image(std::max(box.x1 - box.x0, 1), std::max(box.y1 - box.y0, 1));
        for (int y = box.y0; y < box.y1; ++y)
            for (int x = box.x0; x < box.x1; ++x) image.at(x - box.x0, y - box.y0) = layers.back().at(x, y);
        return Rml::TextureHandle(new Texture(std::move(image)));
    }
    Rml::CompiledFilterHandle SaveLayerAsMaskImage() override {
        auto* filter = new Filter{.kind = Filter::Mask, .mask = std::make_shared<Image>(layers.back())};
        return Rml::CompiledFilterHandle(filter);
    }
    Rml::CompiledFilterHandle CompileFilter(const Rml::String& name, const Rml::Dictionary& parameters) override {
        auto filter = std::make_unique<Filter>();
        if (name == "opacity") {
            filter->value = Rml::Get(parameters, "value", 1.f);
        } else if (name == "blur") {
            filter->kind = Filter::Blur;
            filter->sigma = Rml::Get(parameters, "sigma", 0.f);
        } else if (name == "drop-shadow") {
            filter->kind = Filter::DropShadow;
            filter->sigma = Rml::Get(parameters, "sigma", 0.f);
            filter->offset = Rml::Get(parameters, "offset", Rml::Vector2f(0.f));
            const auto c = Rml::Get(parameters, "color", Rml::Colourb()).ToPremultiplied();
            const Rml::byte p[4] = {c.red, c.green, c.blue, c.alpha};
            filter->color = fromBytes(p);
        } else {
            std::fprintf(stderr, "shots: unsupported filter '%s'\n", name.c_str());
            return 0;
        }
        return Rml::CompiledFilterHandle(filter.release());
    }
    void ReleaseFilter(Rml::CompiledFilterHandle filter) override { delete reinterpret_cast<Filter*>(filter); }

private:
    struct Box { int x0, y0, x1, y1; };
    // Change of the barycentric weights for one pixel to the right and one down.
    struct Derivatives { float dx[3], dy[3]; };

    Box bounds() const {
        Box box{0, 0, layers[0].w, layers[0].h};
        if (scissorOn) {
            box.x0 = std::max(box.x0, scissor.Left());
            box.y0 = std::max(box.y0, scissor.Top());
            box.x1 = std::min(box.x1, scissor.Right());
            box.y1 = std::min(box.y1, scissor.Bottom());
        }
        return box;
    }

    // Calls shade(x, y, w0, w1, w2, vertices, derivatives) for each covered pixel centre, with the
    // top-left rule on a 1/256 pixel grid so shared edges are drawn once.
    template <typename Shade>
    void rasterise(Rml::CompiledGeometryHandle handle, Rml::Vector2f translation, Box box, Shade&& shade) {
        const Geometry& g = *reinterpret_cast<const Geometry*>(handle);
        for (size_t i = 0; i + 2 < g.indices.size(); i += 3) {
            const Rml::Vertex* v[3];
            int64_t x[3], y[3];
            for (int k = 0; k < 3; ++k) {
                v[k] = &g.vertices[g.indices[i + k]];
                Rml::Vector2f p = v[k]->position + translation;
                if (transform) {
                    const Rml::Vector4f t = *transform * Rml::Vector4f(p.x, p.y, 0, 1);
                    p = {t.x / t.w, t.y / t.w};
                }
                x[k] = std::llround(double(p.x) * 256);
                y[k] = std::llround(double(p.y) * 256);
            }
            int64_t area = (x[1] - x[0]) * (y[2] - y[0]) - (y[1] - y[0]) * (x[2] - x[0]);
            if (!area) continue;
            if (area < 0) {
                std::swap(x[1], x[2]);
                std::swap(y[1], y[2]);
                std::swap(v[1], v[2]);
                area = -area;
            }
            const int left = int(std::max<int64_t>(box.x0, std::min({x[0], x[1], x[2]}) >> 8));
            const int right = int(std::min<int64_t>(box.x1, (std::max({x[0], x[1], x[2]}) >> 8) + 1));
            const int top = int(std::max<int64_t>(box.y0, std::min({y[0], y[1], y[2]}) >> 8));
            const int bottom = int(std::min<int64_t>(box.y1, (std::max({y[0], y[1], y[2]}) >> 8) + 1));
            if (left >= right || top >= bottom) continue;
            int64_t stepX[3], stepY[3], row[3], bias[3];
            Derivatives d;
            for (int k = 0; k < 3; ++k) {
                // The edge opposite vertex k.
                const int a = (k + 1) % 3, b = (k + 2) % 3;
                const int64_t ex = x[b] - x[a], ey = y[b] - y[a];
                const bool topLeft = ey < 0 || (ey == 0 && ex > 0);
                bias[k] = topLeft ? 0 : -1;
                stepX[k] = -ey * 256;
                stepY[k] = ex * 256;
                row[k] = ex * ((int64_t(top) * 256 + 128) - y[a]) - ey * ((int64_t(left) * 256 + 128) - x[a]);
                d.dx[k] = float(double(stepX[k]) / area);
                d.dy[k] = float(double(stepY[k]) / area);
            }
            const float inverse = 1.f / float(area);
            for (int py = top; py < bottom; ++py) {
                int64_t e0 = row[0], e1 = row[1], e2 = row[2];
                for (int px = left; px < right; ++px) {
                    if (((e0 + bias[0]) | (e1 + bias[1]) | (e2 + bias[2])) >= 0)
                        shade(px, py, e0 * inverse, e1 * inverse, e2 * inverse, v, d);
                    e0 += stepX[0];
                    e1 += stepX[1];
                    e2 += stepX[2];
                }
                for (int k = 0; k < 3; ++k) row[k] += stepY[k];
            }
        }
    }

    void draw(Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation, const Texture* texture,
              const Gradient* gradient) {
        Image& to = layers.back();
        rasterise(geometry, translation, bounds(), [&](int x, int y, float w0, float w1, float w2,
                                                       const Rml::Vertex* const* v, const Derivatives& d) {
            if (clipOn && !clip[size_t(y) * to.w + x]) return;
            const float w[3] = {w0, w1, w2};
            Pixel color;
            float u = 0, t = 0;
            for (int k = 0; k < 3; ++k) {
                const auto& c = v[k]->colour;
                const Rml::byte p[4] = {c.red, c.green, c.blue, c.alpha};
                color = color + fromBytes(p) * w[k];
                u += v[k]->tex_coord.x * w[k];
                t += v[k]->tex_coord.y * w[k];
            }
            if (gradient) color = color * gradient->at(u, t);
            else if (texture) color = color * sample(*texture, u, t, v, d);
            blendOver(to.at(x, y), color);
        });
    }

    // A box of bilinear taps over the pixel footprint, taken from the nearest larger level.
    static Pixel sample(const Texture& texture, float u, float v, const Rml::Vertex* const* vertex,
                        const Derivatives& d) {
        float ux = 0, vx = 0, uy = 0, vy = 0;
        for (int k = 0; k < 3; ++k) {
            ux += vertex[k]->tex_coord.x * d.dx[k];
            vx += vertex[k]->tex_coord.y * d.dx[k];
            uy += vertex[k]->tex_coord.x * d.dy[k];
            vy += vertex[k]->tex_coord.y * d.dy[k];
        }
        const Image& base = texture.levels.front();
        const float scale = std::max(std::hypot(ux * base.w, vx * base.h), std::hypot(uy * base.w, vy * base.h));
        if (scale <= 1.05f) return Texture::bilinear(base, u, v);
        const int level = std::min(int(std::log2(scale)), int(texture.levels.size()) - 1);
        const int taps = std::clamp(int(std::ceil(scale / float(1 << level) - 0.05f)), 1, 4);
        Pixel sum;
        for (int j = 0; j < taps; ++j)
            for (int i = 0; i < taps; ++i) {
                const float a = (i + 0.5f) / taps - 0.5f, b = (j + 0.5f) / taps - 0.5f;
                sum = sum + Texture::bilinear(texture.levels[level], u + ux * a + uy * b, v + vx * a + vy * b);
            }
        return sum * (1.f / float(taps * taps));
    }

    static void blur(Image& image, float sigma) {
        if (sigma < 0.5f) return;
        const int radius = std::max(1, int(std::ceil(sigma * 2.5f)));
        std::vector<float> kernel(radius * 2 + 1);
        float total = 0;
        for (int i = -radius; i <= radius; ++i) total += kernel[i + radius] = std::exp(-0.5f * i * i / (sigma * sigma));
        for (float& k : kernel) k /= total;
        for (const bool horizontal : {true, false}) {
            const Image from = image;
            for (int y = 0; y < image.h; ++y)
                for (int x = 0; x < image.w; ++x) {
                    Pixel sum;
                    for (int i = -radius; i <= radius; ++i) {
                        const int sx = horizontal ? x + i : x, sy = horizontal ? y : y + i;
                        if (sx >= 0 && sy >= 0 && sx < image.w && sy < image.h)
                            sum = sum + from.at(sx, sy) * kernel[i + radius];
                    }
                    image.at(x, y) = sum;
                }
        }
    }

    static void apply(const Filter& filter, Image& image) {
        if (filter.kind == Filter::Opacity) {
            for (auto& p : image.px) p = p * filter.value;
        } else if (filter.kind == Filter::Blur) {
            blur(image, filter.sigma);
        } else if (filter.kind == Filter::Mask) {
            for (size_t i = 0; i < image.px.size(); ++i) image.px[i] = image.px[i] * filter.mask->px[i].a;
        } else {
            Image shadow(image.w, image.h);
            const int dx = int(std::lround(filter.offset.x)), dy = int(std::lround(filter.offset.y));
            for (int y = std::max(dy, 0); y < std::min(image.h, image.h + dy); ++y)
                for (int x = std::max(dx, 0); x < std::min(image.w, image.w + dx); ++x)
                    shadow.at(x, y) = filter.color * image.at(x - dx, y - dy).a;
            blur(shadow, filter.sigma);
            for (size_t i = 0; i < image.px.size(); ++i) blendOver(shadow.px[i], image.px[i]);
            image = std::move(shadow);
        }
    }

    std::vector<Image> layers;
    std::vector<uint8_t> clip;
    std::set<std::string> missing;
    std::unique_ptr<Rml::Matrix4f> transform;
    Rml::Rectanglei scissor;
    bool scissorOn = false, clipOn = false;
};

class Log final : public Rml::SystemInterface {
    bool LogMessage(Rml::Log::Type type, const Rml::String& message) override {
        if (type == Rml::Log::LT_ERROR || type == Rml::Log::LT_WARNING || type == Rml::Log::LT_ASSERT)
            std::fprintf(stderr, "RmlUi: %s\n", message.c_str());
        return true;
    }
};

void require(bool condition, const std::string& message) {
    if (!condition) {
        std::fprintf(stderr, "shots: %s\n", message.c_str());
        std::exit(1);
    }
}

void write(const fs::path& path, std::string_view text) {
    fs::create_directories(path.parent_path());
    std::ofstream file(path);
    file << text;
    require(static_cast<bool>(file), "could not write " + path.string());
}

void writeMods(const fs::path& mods) {
    write(mods / "hd-portraits/mod.json", R"({"name": "HD Portraits", "version": "1.2.0", "author": "Lantern Works",
        "description": "Replaces the unit portraits with sharper versions."})");
    write(mods / "hd-portraits/files/FE10Data.cms", "a");
    write(mods / "quick-battles/mod.json", R"({"name": "Quick Battles", "version": "0.4", "author": "Mira",
        "description": "Shorter battle animations and faster experience bars.", "settings": [
        {"name": "skip_intro", "type": "bool", "default": true, "label": "Skip the battle introduction"},
        {"name": "speed", "type": "int", "default": 3, "min": 1, "max": 5, "label": "Animation speed"}]})");
    write(mods / "rebalance/mod.json", R"({"name": "Dawn Rebalance", "version": "2.0.1", "author": "Tomas R.",
        "description": "New weapon numbers and growth rates."})");
    write(mods / "rebalance/files/FE10Data.cms", "b");
    write(mods / "old-fonts/mod.json", R"({"name": "Classic Fonts", "version": "1.0", "author": "Quill",
        "description": "The lettering of the earlier games.", "default": false})");
}

// Saves in the layout save_transfer.cpp reads (see docs/formats/save.md).
void writeSaves(const fs::path& profile) {
    constexpr size_t systemSize = 0x4000, slotSize = 0x18000;
    constexpr std::uint64_t ticksPerSecond = 60750000;
    std::string dat(systemSize + 12 * slotSize, '\xFF');
    const auto put = [&](size_t at, std::uint64_t value, int bytes) {
        for (int i = 0; i < bytes; ++i) dat[at + i] = char(value >> (8 * (bytes - 1 - i)));
    };
    const auto seal = [&](size_t at, size_t size) {
        put(at + 0x18, 0, 4);
        put(at + 0x18, crc32(0, reinterpret_cast<const Bytef*>(dat.data() + at), uInt(size)), 4);
    };
    dat.replace(0, 8, "FE10ASYS");
    seal(0, systemSize);
    struct Save { int slot, difficulty, chapter, minutes, turn; bool battle; };
    for (const Save& save : {Save{0, 1, 5, 761, 0, false}, Save{1, 1, 19, 1867, 0, false}, Save{2, 2, 16, 1495, 5, true}}) {
        const size_t at = systemSize + size_t(save.slot + (save.battle ? 6 : 0)) * slotSize;
        std::fill_n(dat.begin() + std::ptrdiff_t(at), 0x100, '\0');
        dat.replace(at, 8, "FE10ADAT");
        put(at + 0x20, std::uint64_t(10 - save.slot) * 3600 * ticksPerSecond, 8);
        put(at + 0x28, std::uint64_t(save.minutes) * 60 * ticksPerSecond, 8);
        dat[at + 0x30] = dat[at + 0x32] = char(save.slot);
        dat[at + 0x31] = char(save.battle);
        dat[at + 0x35] = char(save.difficulty);
        dat[at + 0x36] = char(save.chapter);
        put(at + 0x38, std::uint64_t(save.turn), 2);
        seal(at, slotSize);
    }
    const auto folder = profile / "nand/title/00010000/52464545/data";
    write(folder / "FE10_US.dat", dat);
    write(folder / "banner.bin", std::string(0xf0a0, '\0'));
}

struct Shots {
    SoftwareRenderer renderer;
    Rml::Context* context = nullptr;
    Rml::ElementDocument* document = nullptr;
    fs::path out;
    int width = 1280, height = 720, count = 0;
    std::string pending;
    std::deque<std::function<void()>> steps;

    Rml::Element* find(const std::string& id) { return document->GetElementById(id); }
    void click(const std::string& id) {
        steps.push_back([this, id] {
            auto* element = find(id);
            if (!element) std::fprintf(stderr, "shots: no element #%s\n", id.c_str());
            else element->Click();
        });
    }
    void shot(const std::string& name) {
        steps.push_back([this, name] { pending = name; });
    }

    void present() {
        context->Update();
        if (pending.empty()) return;
        renderer.beginFrame(width, height);
        context->Render();
        const Image& frame = renderer.frame();
        auto* surface = SDL_CreateSurface(width, height, SDL_PIXELFORMAT_RGB24);
        require(surface, SDL_GetError());
        for (int y = 0; y < height; ++y) {
            auto* row = static_cast<uint8_t*>(surface->pixels) + size_t(y) * surface->pitch;
            for (int x = 0; x < width; ++x) {
                const Pixel& p = frame.at(x, y);
                for (const float c : {p.r, p.g, p.b}) *row++ = uint8_t(std::clamp(c, 0.f, 1.f) * 255.f + 0.5f);
            }
        }
        char number[8];
        std::snprintf(number, sizeof(number), "%02d-", ++count);
        const auto path = (out / (number + pending + ".png")).string();
        require(SDL_SavePNG(surface, path.c_str()), SDL_GetError());
        SDL_DestroySurface(surface);
        pending.clear();
    }
};

Shots* active = nullptr;

void script(Shots& s, bool ready, const fs::path& profile) {
    using namespace fe10::ui;
    // Leaving a screen: its Back button, then home again.
    const auto back = [&] { s.click("manager-back"); };
    const auto page = [&](const char* button, const char* name) {
        s.click(button);
        s.shot(name);
        back();
    };

    s.shot("home");
    s.click("settings");
    s.shot("settings-general");
    for (int i = 0; i < (int)pages.size(); ++i) {
        s.click(i == pageIndex("Controls") ? "controls-tab" : "tab" + std::to_string(i));
        std::string name = pages[i].title;
        for (char& c : name) c = c == ' ' ? '-' : char(std::tolower(static_cast<unsigned char>(c)));
        s.shot("settings-" + name);
    }
    s.click("general-tab");
    s.click("direct");
    s.click("cancel");
    s.shot("discard-question");
    s.click("confirm-discard");

    page("mods", "mods-empty");
    s.steps.push_back([&profile] { writeMods(profile / "mods"); });
    s.click("mods");
    s.shot("mods");
    const auto details = [&](const std::string& mod, const char* name) {
        s.steps.push_back([&s, mod] {
            for (int i = 0; auto* row = s.find("mod-toggle-" + std::to_string(i)); ++i)
                if (row->GetInnerRML().find(mod) != Rml::String::npos) return row->Click();
            std::fprintf(stderr, "shots: no mod row for %s\n", mod.c_str());
        });
        s.shot(name);
    };
    details("Quick Battles", "mods-settings");
    details("Dawn Rebalance", "mods-conflict");
    back();

    page("campaigns", "campaigns-empty");
    s.steps.push_back([&profile] {
        fs::create_directories(profile / "campaigns/river-post");
        fs::copy(FE10_SAMPLE_CAMPAIGN, profile / "campaigns/river-post/package", fs::copy_options::recursive);
    });
    page("campaigns", "campaigns");
    page("saves", "saves-empty");
    s.steps.push_back([&profile] { writeSaves(profile); });
    page("saves", "saves");
    s.shot("home-with-saves");

    s.click("settings");
    s.click("controls-tab");
    page("controllers", "controllers");
    s.click("general-tab");
    page("diagnostics", "diagnostics");
    page("appearance", "appearance");
    page("folders", "folders");
    if (ready) page("change-disc", "setup");
    s.click("cancel");
    if (!ready) page("setup", "setup");
}

void setEnvironment(const char* key, const std::string& value) {
#ifdef _WIN32
    _putenv_s(key, value.c_str());
#else
    setenv(key, value.c_str(), 1);
#endif
}
} // namespace

int main(int argc, char** argv) {
    Shots shots;
    if (argc < 2 || argc > 4) {
        std::fprintf(stderr, "Usage: %s OUTDIR [WIDTHxHEIGHT] [GAMEROOT]\n", argv[0]);
        return 2;
    }
    shots.out = argv[1];
    if (argc > 2)
        require(std::sscanf(argv[2], "%dx%d", &shots.width, &shots.height) == 2 && shots.width > 0 && shots.height > 0,
                "bad size, expected WIDTHxHEIGHT");
    const std::string gameRoot = argc > 3 ? argv[3] : "";
    fs::create_directories(shots.out);

    const auto profile = fs::temp_directory_path() /
        ("fe10-launcher-shots-" + std::to_string(std::random_device{}())); // Runs can start at the same moment.
    fs::create_directories(profile / "mods");
    write(profile / "settings.ini", "[audio]\nvolume = 80\n");
    setEnvironment("FE10_USER_DIR", profile.string());
    setEnvironment("FE10_NAND_DIR", (profile / "nand").string());
    setEnvironment("FE10_MODS_DIR", (profile / "mods").string());
    setEnvironment("FE10_CLOUD_DIR", (profile / "cloud").string());
    setEnvironment("FE10_SND_OUT", "null");
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
    SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
    require(SDL_Init(SDL_INIT_VIDEO), SDL_GetError());
    auto* window = SDL_CreateWindow("Launcher shots", shots.width, shots.height, SDL_WINDOW_HIDDEN);
    require(window, SDL_GetError());

    Log log;
    Rml::SetSystemInterface(&log);
    Rml::SetRenderInterface(&shots.renderer);
    require(Rml::Initialise(), "could not initialize RmlUi");
    shots.context = Rml::CreateContext("launcher-shots", {shots.width, shots.height});
    require(shots.context, "could not create the context");
    // The same scale as the real launcher.
    shots.context->SetDensityIndependentPixelRatio(fe10::ui::launcherScale(float(shots.width), float(shots.height)));
    shots.document = fe10::ui::loadLauncherDocument(*shots.context);
    require(shots.document, "could not load the launcher document");

    {
        // Home while a disc is extracted. The import itself needs a disc image, so it is only shown.
        const std::string none;
        fe10::ui::Launcher home(shots.document, window, none);
        home.show(false, "", "Checking and extracting your disc...<br/>This may take a few minutes.");
        home.offerCancel();
        for (int i = 0; i < 40; ++i) {
            home.progress({std::uint64_t(i) << 26, std::uint64_t(64) << 26});
            home.fitBackground();
            SDL_Delay(5);
        }
        shots.pending = "importing";
        shots.present();
    }
    shots.context->Update();
    shots.document = fe10::ui::loadLauncherDocument(*shots.context);
    require(shots.document, "could not reload the launcher document");
    script(shots, !gameRoot.empty(), profile);
    active = &shots;
    const AuroraEvent quit{.type = AURORA_EXIT};
    Uint64 next = SDL_GetTicks() + 300;
    const fe10::ui::LauncherRuntime runtime{
        .window = window,
        .installedDisc = [&](std::string& root) {
            root = gameRoot;
            return std::string{};
        },
        .pollEvents = [&]() -> const AuroraEvent* {
            if (SDL_GetTicks() < next || !shots.pending.empty()) {
                SDL_Delay(5);
                return nullptr;
            }
            if (shots.steps.empty()) return &quit;
            auto step = std::move(shots.steps.front());
            shots.steps.pop_front();
            step();
            // Time for the 0.14 s entry animation of a panel.
            next = SDL_GetTicks() + 220;
            // A shot is taken in this frame, after the wait that followed the step before it.
            return nullptr;
        },
        .present = [] { active->present(); },
    };
    fe10::ui::runLauncher(*shots.document, runtime, "", "");

    Rml::Shutdown();
    SDL_DestroyWindow(window);
    SDL_Quit();
    std::error_code error;
    fs::remove_all(profile, error);
    std::printf("Wrote %d screenshots to %s\n", shots.count, shots.out.string().c_str());
    return 0;
}
