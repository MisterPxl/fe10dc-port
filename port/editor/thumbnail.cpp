#include "thumbnail.hpp"

#include <algorithm>
#include <cmath>

namespace fe10::editor::rd {
namespace {
using Pixel = std::array<float, 4>; // 0 to 1

struct Level { int width = 0, height = 0; std::vector<Pixel> pixels; };
using Levels = std::vector<Level>; // each half as large as the one before

Levels levels(const Texture& t) {
    Levels out;
    if (t.rgba.empty()) return out;
    Level first{t.width, t.height, std::vector<Pixel>(size_t(t.width)*t.height)};
    for (size_t i = 0; i < first.pixels.size(); ++i)
        for (int c = 0; c < 4; ++c) first.pixels[i][c] = t.rgba[4*i + c]/255.f;
    out.push_back(std::move(first));
    while (out.back().width > 1 || out.back().height > 1) {
        const auto& from = out.back();
        Level to{std::max(1, from.width/2), std::max(1, from.height/2), {}};
        to.pixels.resize(size_t(to.width)*to.height);
        for (int y = 0; y < to.height; ++y)
            for (int x = 0; x < to.width; ++x) {
                Pixel sum{};
                for (int k = 0; k < 4; ++k) {
                    const auto& p = from.pixels[size_t(std::min(2*y + k/2, from.height - 1))*from.width +
                                                std::min(2*x + k%2, from.width - 1)];
                    for (int c = 0; c < 3; ++c) sum[c] += p[c]*p[3]; // a clear pixel has no colour to give
                    sum[3] += p[3];
                }
                if (sum[3] > 0) for (int c = 0; c < 3; ++c) sum[c] /= sum[3];
                sum[3] /= 4;
                to.pixels[size_t(y)*to.width + x] = sum;
            }
        out.push_back(std::move(to));
    }
    return out;
}

int wrap(int i, int n, uint32_t mode) {
    if (mode == 0) return std::clamp(i, 0, n - 1);
    if (mode == 1) return ((i % n) + n) % n;
    i = ((i % (2*n)) + 2*n) % (2*n);
    return i < n ? i : 2*n - 1 - i;
}

struct Look { const Levels* levels; uint32_t wrap_s, wrap_t; int level, blend; };

Pixel sample(const Look& look, float s, float t) {
    const auto& level = (*look.levels)[size_t(look.level)];
    // Far coordinates of a broken file must not leave the range of an int.
    const int x = int(std::floor(std::clamp(s, -4096.f, 4096.f)*level.width)),
              y = int(std::floor(std::clamp(t, -4096.f, 4096.f)*level.height));
    return level.pixels[size_t(wrap(y, level.height, look.wrap_t))*level.width + wrap(x, level.width, look.wrap_s)];
}

struct Point { float x, y, z; std::array<float, 4> colour; const Model::Vertex* from; };
} // namespace

Picture draw(const Model& model, const std::vector<Texture>& textures, int size, View view) {
    if (size < 1 || size > 2048 || !model.vertices()) return {};
    // Smoke and flames start clear and an animation shows them: without anything else, show them whole.
    const bool all_clear = std::all_of(model.batches.begin(), model.batches.end(), [](auto& b) { return b.colour[3] == 0; });
    const int side = 2*size; // four samples in a pixel
    const float cy = std::cos(view.yaw*0.017453292f), sy = std::sin(view.yaw*0.017453292f),
                cp = std::cos(view.pitch*0.017453292f), sp = std::sin(view.pitch*0.017453292f);
    auto turn = [&](const std::array<float, 3>& p) -> std::array<float, 3> { // x right, y up, z to the eye
        const float x = cy*p[0] - sy*p[2], z = sy*p[0] + cy*p[2];
        return {x, cp*p[1] - sp*z, sp*p[1] + cp*z};
    };
    float low[2]{1e30f, 1e30f}, high[2]{-1e30f, -1e30f};
    for (auto& b : model.batches) {
        if (!b.colour[3] && !all_clear) continue;
        for (auto& v : b.triangles) {
            const auto p = turn(v.at);
            for (int i = 0; i < 2; ++i) low[i] = std::min(low[i], p[i]), high[i] = std::max(high[i], p[i]);
        }
    }
    const float extent = std::max(high[0] - low[0], high[1] - low[1]);
    if (!(extent > 0) || !std::isfinite(extent)) return {};
    const float scale = side*.94f/extent, middle[2]{(low[0] + high[0])/2, (low[1] + high[1])/2};

    std::vector<Levels> images(textures.size());
    std::vector<Pixel> canvas(size_t(side)*side); // premultiplied
    std::vector<float> depth(canvas.size(), -1e30f);
    const float light[3]{-.40f, .72f, .57f}; // from above the left shoulder of the viewer

    // The three lists come in the order the game draws them.
    for (auto& b : model.batches) {
        const float opacity = all_clear ? 1 : b.colour[3]/255.f;
        if (opacity <= 0) continue;
        std::vector<Look> looks;
        for (auto& l : b.layers) {
            Look look{nullptr, 1, 1, 0, l.blend};
            if (l.texture < int(textures.size())) {
                auto& t = textures[size_t(l.texture)];
                auto& made = images[size_t(l.texture)];
                if (made.empty()) made = levels(t);
                if (!made.empty()) look.levels = &made;
                if (!l.repeat) look.wrap_s = t.wrap_s, look.wrap_t = t.wrap_t;
            }
            looks.push_back(look);
        }
        for (size_t i = 0; i + 2 < b.triangles.size(); i += 3) {
            Point p[3];
            for (int k = 0; k < 3; ++k) {
                const auto& v = b.triangles[i + k];
                const auto at = turn(v.at);
                float lit = 1;
                if (b.lit) {
                    const auto n = turn(v.normal);
                    const float length = std::sqrt(n[0]*n[0] + n[1]*n[1] + n[2]*n[2]);
                    if (length > 0) lit = .62f + .68f*std::max(0.f, (n[0]*light[0] + n[1]*light[1] + n[2]*light[2])/length);
                }
                p[k] = {side*.5f + (at[0] - middle[0])*scale, side*.5f - (at[1] - middle[1])*scale, at[2], {}, &v};
                for (int c = 0; c < 3; ++c) p[k].colour[c] = lit*v.colour[c]/255.f*b.colour[c]/255.f;
                p[k].colour[3] = v.colour[3]/255.f*opacity;
            }
            const float area = (p[1].x - p[0].x)*(p[2].y - p[0].y) - (p[2].x - p[0].x)*(p[1].y - p[0].y);
            if (!(std::abs(area) > 1e-6f)) continue;
            for (size_t l = 0; l < looks.size(); ++l) { // one texel for each sample
                if (!looks[l].levels) continue;
                const auto &a = p[0].from->uv[l], &d = p[1].from->uv[l], &e = p[2].from->uv[l];
                const auto& full = looks[l].levels->front();
                const float texels = std::abs((d[0] - a[0])*(e[1] - a[1]) - (e[0] - a[0])*(d[1] - a[1]))*full.width*full.height;
                looks[l].level = std::clamp(int(.5f*std::log2(std::min(1e12f, std::max(1.f, texels/std::abs(area)))) + .3f), 0,
                                            int(looks[l].levels->size()) - 1);
            }
            const int left = std::max(0, int(std::floor(std::min({p[0].x, p[1].x, p[2].x})))),
                      right = std::min(side - 1, int(std::ceil(std::max({p[0].x, p[1].x, p[2].x})))),
                      top = std::max(0, int(std::floor(std::min({p[0].y, p[1].y, p[2].y})))),
                      bottom = std::min(side - 1, int(std::ceil(std::max({p[0].y, p[1].y, p[2].y}))));
            for (int y = top; y <= bottom; ++y)
                for (int x = left; x <= right; ++x) {
                    const float px = x + .5f, py = y + .5f;
                    const float w[3]{((p[1].x - px)*(p[2].y - py) - (p[2].x - px)*(p[1].y - py))/area,
                                     ((p[2].x - px)*(p[0].y - py) - (p[0].x - px)*(p[2].y - py))/area,
                                     ((p[0].x - px)*(p[1].y - py) - (p[1].x - px)*(p[0].y - py))/area};
                    if (w[0] < 0 || w[1] < 0 || w[2] < 0) continue;
                    const size_t at = size_t(y)*side + x;
                    const float z = w[0]*p[0].z + w[1]*p[1].z + w[2]*p[2].z;
                    if (z < depth[at]) continue;
                    Pixel ink{};
                    for (int k = 0; k < 3; ++k) for (int c = 0; c < 4; ++c) ink[c] += w[k]*p[k].colour[c];
                    for (size_t l = 0; l < looks.size(); ++l) {
                        if (!looks[l].levels || looks[l].blend == 5 || looks[l].blend == 6) continue;
                        float s = 0, t = 0;
                        for (int k = 0; k < 3; ++k) s += w[k]*p[k].from->uv[l][0], t += w[k]*p[k].from->uv[l][1];
                        const auto texel = sample(looks[l], s, t);
                        const int blend = l ? looks[l].blend : looks[l].blend == 7 ? 7 : 0;
                        for (int c = 0; c < 3; ++c)
                            ink[c] = blend == 1 ? ink[c] + (texel[c] - ink[c])*texel[3]
                                   : blend == 4 ? std::max(0.f, ink[c] - texel[c])
                                   : blend == 7 ? ink[c] : ink[c]*texel[c];
                        if (blend == 0 || blend == 7) ink[3] *= texel[3];
                    }
                    for (float& c : ink) c = std::clamp(c, 0.f, 1.f);
                    auto& below = canvas[at];
                    if (b.pass == Model::Batch::Blended || b.added) {
                        if (ink[3] <= 0) continue;
                        const float keep = b.added ? 1 : 1 - ink[3];
                        const float cover = b.added ? ink[3]*std::max({ink[0], ink[1], ink[2]}) : ink[3];
                        for (int c = 0; c < 3; ++c) below[c] = std::min(1.f, below[c]*keep + ink[c]*ink[3]);
                        below[3] += (1 - below[3])*cover;
                    } else {
                        // Averaged leaves are thinner than their edges: half of the game's threshold keeps them.
                        if (b.pass == Model::Batch::Cutout && ink[3] <= .35f) continue;
                        below = {ink[0], ink[1], ink[2], 1};
                        depth[at] = z;
                    }
                }
        }
    }

    Picture out{size, size, Bytes(size_t(4)*size*size)};
    bool seen = false;
    for (int y = 0; y < size; ++y)
        for (int x = 0; x < size; ++x) {
            Pixel sum{};
            for (int k = 0; k < 4; ++k)
                for (int c = 0; c < 4; ++c) sum[c] += canvas[size_t(2*y + k/2)*side + 2*x + k%2][c]/4;
            auto* to = &out.rgba[size_t(4)*(size_t(y)*size + x)];
            for (int c = 0; c < 3; ++c) to[c] = uint8_t(std::min(255.f, sum[3] > 0 ? sum[c]/sum[3]*255 + .5f : 0));
            to[3] = uint8_t(sum[3]*255 + .5f);
            seen = seen || to[3] > 8;
        }
    return seen ? out : Picture{};
}
} // namespace fe10::editor::rd
