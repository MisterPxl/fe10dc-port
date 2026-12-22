#include "portrait.hpp"

#include "formats.hpp"

#include <algorithm>
#include <cmath>
#include <map>

namespace fe10::editor::rd {
namespace {
constexpr double narrow = 10.0/13; // measured on the disc's faces: 0.76 to 0.78

// The part of `from` in this rectangle, over the size of `out`. Each pixel is the mean of what it covers: a small
// picture keeps sharp pixels and a large one does not flicker.
void place(const Picture& from, double left, double top, double scale_x, double scale_y, Picture& out) {
    for (int y = 0; y < out.height; ++y) for (int x = 0; x < out.width; ++x) {
        const double x0 = std::max(0.0, (x - left)/scale_x), x1 = std::min(double(from.width), (x + 1 - left)/scale_x);
        const double y0 = std::max(0.0, (y - top)/scale_y), y1 = std::min(double(from.height), (y + 1 - top)/scale_y);
        if (x0 >= x1 || y0 >= y1) continue;
        double sum[4] = {};
        for (int v = int(y0); v < from.height && v < y1; ++v) for (int u = int(x0); u < from.width && u < x1; ++u) {
            const double part = (std::min(x1, u + 1.0) - std::max(x0, double(u)))*(std::min(y1, v + 1.0) - std::max(y0, double(v)));
            const uint8_t* p = &from.rgba[(size_t(v)*size_t(from.width) + size_t(u))*4];
            for (int k = 0; k < 3; ++k) sum[k] += part*p[3]*p[k];
            sum[3] += part*p[3];
        }
        if (sum[3] <= 0) continue;
        uint8_t* to = &out.rgba[(size_t(y)*size_t(out.width) + size_t(x))*4];
        for (int k = 0; k < 3; ++k) to[k] = uint8_t(std::lround(sum[k]/sum[3]));
        to[3] = uint8_t(std::min(255L, std::lround(sum[3]*scale_x*scale_y)));
    }
}

Picture empty(int width, int height) { return {width, height, Bytes(size_t(width)*size_t(height)*4)}; }

// RGB5A3, the colours of the disc's palettes: 5 bits each when opaque, else 4 bits each and 3 of alpha.
uint16_t packed(const uint8_t* p) {
    auto level = [&](int k, int most) { return (p[k]*most + 127)/255; };
    const int alpha = level(3, 7);
    if (!alpha) return 0;
    if (alpha == 7) return uint16_t(0x8000 | level(0, 31) << 10 | level(1, 31) << 5 | level(2, 31));
    return uint16_t(alpha << 12 | level(0, 15) << 8 | level(1, 15) << 4 | level(2, 15));
}

// GX CI8, the only kind that the game draws as a face: 256 colours and a number for each pixel, in blocks of 8 x 4.
// Colours that are too many share the mean of their group (median cut).
struct Indexed { std::vector<uint16_t> palette; Bytes blocks; };
Indexed indexed(const Picture& p) {
    struct Colour { uint8_t c[4]; int count; uint16_t value; };
    std::map<uint16_t, int> counts;
    for (size_t i = 0; i < p.rgba.size(); i += 4) ++counts[packed(&p.rgba[i])];
    std::vector<Colour> colours;
    for (auto [v, n] : counts) {
        Colour c{{}, n, v};
        for (int k = 0; k < 3; ++k) c.c[k] = uint8_t(v & 0x8000 ? (v >> (10 - 5*k) & 31)*255/31 : (v >> (8 - 4*k) & 15)*17);
        c.c[3] = uint8_t(v & 0x8000 ? 255 : (v >> 12 & 7)*255/7);
        colours.push_back(c);
    }
    struct Group { size_t from, to; int channel, spread; };
    auto group = [&](size_t from, size_t to) {
        Group g{from, to, 0, 0};
        for (int k = 0; k < 4; ++k) {
            int low = 255, high = 0;
            for (size_t i = from; i < to; ++i) low = std::min<int>(low, colours[i].c[k]), high = std::max<int>(high, colours[i].c[k]);
            if (high - low > g.spread) g.channel = k, g.spread = high - low;
        }
        return g;
    };
    std::vector<Group> groups{group(0, colours.size())};
    while (groups.size() < 256) {
        auto widest = std::max_element(groups.begin(), groups.end(), [](auto& a, auto& b) { return a.spread < b.spread; });
        if (!widest->spread) break; // every group is one colour
        const auto g = *widest;
        const auto at = [&](size_t i) { return colours.begin() + std::ptrdiff_t(i); };
        std::sort(at(g.from), at(g.to), [&](auto& a, auto& b) {
            return a.c[g.channel] != b.c[g.channel] ? a.c[g.channel] < b.c[g.channel] : a.value < b.value;
        });
        int total = 0, half = 0;
        for (size_t i = g.from; i < g.to; ++i) total += colours[i].count;
        size_t cut = g.from;
        while (cut + 1 < g.to && (cut == g.from || half*2 < total)) half += colours[cut++].count;
        *widest = group(g.from, cut);
        groups.push_back(group(cut, g.to));
    }
    Indexed out;
    std::map<uint16_t, uint8_t> number;
    for (auto& g : groups) {
        double sum[4] = {}, count = 0;
        for (size_t i = g.from; i < g.to; ++i) {
            for (int k = 0; k < 4; ++k) sum[k] += double(colours[i].c[k])*colours[i].count;
            count += colours[i].count;
            number[colours[i].value] = uint8_t(out.palette.size());
        }
        uint8_t mean[4];
        for (int k = 0; k < 4; ++k) mean[k] = uint8_t(std::lround(sum[k]/count));
        out.palette.push_back(g.to - g.from == 1 ? colours[g.from].value : packed(mean));
    }
    out.palette.resize(256);
    for (int y = 0; y < p.height; y += 4) for (int x = 0; x < p.width; x += 8) for (int i = 0; i < 32; ++i)
        out.blocks.push_back(number.at(packed(&p.rgba[(size_t(y + i/8)*size_t(p.width) + size_t(x + i%8))*4])));
    return out;
}
} // namespace

Picture stand(const Picture& picture, int width, int height, bool wide) {
    auto out = empty(width, height);
    const double scale = std::min(double(width)/picture.width, double(height)/picture.height);
    const double across = wide ? scale*narrow : scale;
    place(picture, (width - picture.width*across)/2, height - picture.height*scale, across, scale, out);
    return out;
}

Bytes face_file(const Picture& picture, bool wide) {
    // The icon is the middle of the balloon's picture, half as large. The margin of the wide one is part of it.
    const auto face = stand(picture, face_width, face_height, wide);
    auto icon = empty(face_icon, face_icon);
    constexpr double half = double(face_icon)/face_height;
    place(face, -(face_width - face_height)/2*half, 0, half, half, icon);

    Bytes b;
    constexpr uint32_t table = 12, first = table + 3*8, palette = 12, both = palette + 0x24, data = 0xa0, colours = 2*256;
    static_assert(first + 2*both <= data && data % 32 == 0);
    for (uint32_t n : {0x0020AF30u, 3u, table, first + palette, first, first + palette, first, first + both + palette, first + both}) word(b, n);
    const Picture* pictures[]{&face, &icon};
    Bytes body;
    for (auto* p : pictures) {
        const auto drawn = indexed(*p);
        const uint32_t at = data + uint32_t(body.size());
        for (uint32_t n : {256u << 16, 2u, at}) word(b, n); // RGB5A3
        word(b, uint32_t(p->height) << 16 | uint32_t(p->width));
        for (uint32_t n : {9u, at + colours, 0u, 0u, 0u, 0u, 0u, 0u}) word(b, n); // CI8, the rest as on the disc
        for (auto v : drawn.palette) body.push_back(uint8_t(v >> 8)), body.push_back(uint8_t(v));
        body.insert(body.end(), drawn.blocks.begin(), drawn.blocks.end());
    }
    b.resize(data);
    b.insert(b.end(), body.begin(), body.end());
    return lz10_write(b);
}

} // namespace fe10::editor::rd
