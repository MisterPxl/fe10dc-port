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

struct Colour { uint8_t c[4]; int count; uint16_t value; };
Colour colour(uint16_t v, int count = 0) {
    Colour c{{}, count, v};
    for (int k = 0; k < 3; ++k) c.c[k] = uint8_t(v & 0x8000 ? (v >> (10 - 5*k) & 31)*255/31 : (v >> (8 - 4*k) & 15)*17);
    c.c[3] = uint8_t(v & 0x8000 ? 255 : (v >> 12 & 7)*255/7);
    return c;
}

// At most `most` colours for these, and which one each gets. Too many share the mean of their group (median cut).
struct Palette { std::vector<uint16_t> colours; std::map<uint16_t, uint8_t> number; };
Palette reduced(const std::map<uint16_t, int>& counts, size_t most) {
    std::vector<Colour> colours;
    for (auto [v, n] : counts) colours.push_back(colour(v, n));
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
    while (groups.size() < most) {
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
    Palette out;
    for (auto& g : groups) {
        double sum[4] = {}, count = 0;
        for (size_t i = g.from; i < g.to; ++i) {
            for (int k = 0; k < 4; ++k) sum[k] += double(colours[i].c[k])*colours[i].count;
            count += colours[i].count;
            out.number[colours[i].value] = uint8_t(out.colours.size());
        }
        uint8_t mean[4];
        for (int k = 0; k < 4; ++k) mean[k] = uint8_t(std::lround(sum[k]/count));
        out.colours.push_back(g.to - g.from == 1 ? colours[g.from].value : packed(mean));
    }
    return out;
}

// GX CI8, the only kind that the game draws as a face: 256 colours and a number for each pixel, in blocks of 8 x 4.
struct Indexed { std::vector<uint16_t> palette; Bytes blocks; };
size_t in_block(int x, int y, int width) { return size_t(y/4)*size_t(width)*4 + size_t(x/8)*32 + size_t(y%4*8 + x%8); }
Indexed indexed(const Picture& p) {
    std::map<uint16_t, int> counts;
    for (size_t i = 0; i < p.rgba.size(); i += 4) ++counts[packed(&p.rgba[i])];
    auto [palette, number] = reduced(counts, 256);
    palette.resize(256);
    Bytes blocks(p.rgba.size()/4);
    for (int y = 0; y < p.height; ++y) for (int x = 0; x < p.width; ++x)
        blocks[in_block(x, y, p.width)] = number.at(packed(&p.rgba[(size_t(y)*size_t(p.width) + size_t(x))*4]));
    return {std::move(palette), std::move(blocks)};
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

// The sheet has 12 rows of 32 cells, and the last 8 are the items. All cells share 256 colours: the pictures get those
// that the cells left do not need, and take the closest one when that is not enough. The disc's icons do not change.
bool draw_icons(Bytes& file, const std::map<int, Picture>& icons) {
    constexpr int columns = 32, rows = 12, first = columns*4;
    Bytes raw;
    if (!lz10_read(file, raw) || raw.size() < 12 || be(raw, 0) != 0x0020AF30 || !be(raw, 4)) return false;
    auto fits = [&](uint32_t at, size_t size) { return at <= raw.size() && raw.size() - at >= size; };
    const uint32_t table = be(raw, 8);
    if (!fits(table, 8)) return false;
    const uint32_t head = be(raw, table), palette = be(raw, table + 4);
    if (!fits(head, 0x24) || !fits(palette, 12)) return false;
    const int height = int(be(raw, head) >> 16), width = int(be(raw, head) & 0xffff), across = width/columns;
    const uint32_t pixels = be(raw, head + 8), count = be(raw, palette) >> 16, colours = be(raw, palette + 8);
    if (height != rows*icon_side || width % columns || (across != icon_side && across != 18) || be(raw, head + 4) != 9 ||
        be(raw, palette + 4) != 2 || !fits(pixels, size_t(width)*size_t(height)) || count > 256 || !fits(colours, count*2)) return false;

    std::vector<uint16_t> sheet(size_t(width)*size_t(height)); // the colour of each pixel, in its block
    for (size_t i = 0; i < sheet.size(); ++i) {
        const size_t n = raw[pixels + i];
        if (n >= count) return false;
        sheet[i] = uint16_t(raw[colours + n*2] << 8 | raw[colours + n*2 + 1]);
    }
    std::vector<bool> own(sheet.size());
    std::map<uint16_t, int> wanted;
    for (auto& [number, picture] : icons) {
        if (number < 0 || number >= item_icons) return false;
        // On a 16:9 screen the game stretches a cell of 18 back to 24.
        auto drawn = empty(across, icon_side);
        const double scale = std::min(double(icon_side)/picture.width, double(icon_side)/picture.height), narrower = scale*across/icon_side;
        place(picture, (across - picture.width*narrower)/2, (icon_side - picture.height*scale)/2, narrower, scale, drawn);
        const int left = (first + number)%columns*across, top = (first + number)/columns*icon_side;
        for (int y = 0; y < icon_side; ++y) for (int x = 0; x < across; ++x) {
            const auto at = in_block(left + x, top + y, width);
            own[at] = true;
            sheet[at] = packed(&drawn.rgba[size_t(y*across + x)*4]);
        }
    }
    std::vector<uint16_t> all;
    std::vector<int> number(0x10000, -1); // by color
    auto add = [&](uint16_t v) { if (number[v] < 0) number[v] = int(all.size()), all.push_back(v); };
    for (size_t i = 0; i < sheet.size(); ++i) if (!own[i]) add(sheet[i]);
    for (size_t i = 0; i < sheet.size(); ++i) if (own[i] && number[sheet[i]] < 0) ++wanted[sheet[i]];
    if (!wanted.empty()) {
        const bool exact = wanted.size() <= 256 - all.size();
        if (all.size() < 256) for (auto v : reduced(wanted, 256 - all.size()).colours) add(v);
        if (!exact) for (auto [v, n] : wanted) {
            const auto from = colour(v);
            int best = 0, least = 1 << 30;
            for (size_t i = 0; i < all.size(); ++i) {
                const auto to = colour(all[i]);
                int far = 0;
                for (int k = 0; k < 4; ++k) far += (from.c[k] - to.c[k])*(from.c[k] - to.c[k])*(k == 3 ? 3 : 1);
                if (far < least) best = int(i), least = far;
            }
            if (number[v] < 0) number[v] = best;
        }
    }
    for (size_t i = 0; i < sheet.size(); ++i) raw[pixels + i] = uint8_t(number[sheet[i]]);
    // The palette moves to the end, where it has room for all 256.
    all.resize(256);
    raw.resize((raw.size() + 31) & ~size_t(31));
    set_be(raw, palette, 256u << 16);
    set_be(raw, palette + 8, uint32_t(raw.size()));
    for (auto v : all) raw.push_back(uint8_t(v >> 8)), raw.push_back(uint8_t(v));
    file = lz10_write(raw);
    return true;
}

} // namespace fe10::editor::rd
