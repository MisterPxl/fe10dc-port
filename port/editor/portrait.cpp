#include "portrait.hpp"

#include "formats.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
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
Bytes numbered(const Picture& p, const std::map<uint16_t, uint8_t>& number) {
    const int width = (p.width + 7) & ~7, height = (p.height + 3) & ~3; // whole blocks
    Bytes blocks(size_t(width)*size_t(height));
    for (int y = 0; y < p.height; ++y) for (int x = 0; x < p.width; ++x)
        blocks[in_block(x, y, width)] = number.at(packed(&p.rgba[(size_t(y)*size_t(p.width) + size_t(x))*4]));
    return blocks;
}
void count(const Picture& p, std::map<uint16_t, int>& counts) {
    for (size_t i = 0; i < p.rgba.size(); i += 4) ++counts[packed(&p.rgba[i])];
}
Indexed indexed(const Picture& p) {
    std::map<uint16_t, int> counts;
    count(p, counts);
    auto [palette, number] = reduced(counts, 256);
    return {std::move(palette), numbered(p, number)};
}
} // namespace

Picture stand(const Picture& picture, int width, int height, bool wide) {
    auto out = empty(width, height);
    const double scale = std::min(double(width)/picture.width, double(height)/picture.height);
    const double across = wide ? scale*narrow : scale;
    place(picture, (width - picture.width*across)/2, height - picture.height*scale, across, scale, out);
    return out;
}

namespace {
// Images of 256 colours, and which one stands at each place of the file. Several places may share one. With `one_palette`
// they also share their colours, as on the disc.
Bytes tpl(const std::vector<Picture>& pictures, const std::vector<size_t>& places, bool one_palette) {
    Bytes b;
    constexpr uint32_t table = 12, palette = 12, both = palette + 0x24, colours = 2*256;
    const uint32_t first = table + uint32_t(places.size())*8;
    const uint32_t data = (first + uint32_t(pictures.size())*both + 31) & ~31u;
    for (uint32_t n : {0x0020AF30u, uint32_t(places.size()), table}) word(b, n);
    for (auto n : places) for (uint32_t part : {palette, 0u}) word(b, first + uint32_t(part || !one_palette ? n : 0)*both + part);
    std::map<uint16_t, int> counts;
    if (one_palette) for (auto& p : pictures) count(p, counts);
    const auto common = one_palette ? reduced(counts, 256) : Palette{};
    Bytes body;
    for (auto& p : pictures) {
        auto drawn = one_palette ? Indexed{common.colours, numbered(p, common.number)} : indexed(p);
        drawn.palette.resize(256);
        const bool colourless = one_palette && !body.empty(); // the palette is already there
        const uint32_t at = data + uint32_t(body.size());
        for (uint32_t n : {256u << 16, 2u, one_palette ? data : at}) word(b, n); // RGB5A3
        word(b, uint32_t(p.height) << 16 | uint32_t(p.width));
        for (uint32_t n : {9u, colourless ? at : at + colours, 0u, 0u, 0u, 0u, 0u, 0u}) word(b, n); // CI8, the rest as on the disc
        if (!colourless) for (auto v : drawn.palette) body.push_back(uint8_t(v >> 8)), body.push_back(uint8_t(v));
        body.insert(body.end(), drawn.blocks.begin(), drawn.blocks.end());
        body.resize((body.size() + 31) & ~size_t(31));
    }
    b.resize(data);
    b.insert(b.end(), body.begin(), body.end());
    return b;
}

// `part` over `picture`, in its pixels.
Picture over(Picture picture, const Picture& part, int left, int top) {
    for (int y = 0; y < part.height; ++y) for (int x = 0; x < part.width; ++x) {
        const int u = left + x, v = top + y;
        const uint8_t* from = &part.rgba[(size_t(y)*size_t(part.width) + size_t(x))*4];
        if (u < 0 || v < 0 || u >= picture.width || v >= picture.height || from[3] < 128) continue;
        std::copy(from, from + 4, &picture.rgba[(size_t(v)*size_t(picture.width) + size_t(u))*4]);
    }
    return picture;
}
} // namespace

std::string cut(const Picture& sheet, int count, const Picture& still, Tile at, Moving& out) {
    const int height = sheet.height/count;
    if (!height || sheet.height % count) return std::to_string(count) + " frames of one height, one below the other, are needed";
    if (at.x < 0 || at.y < 0 || at.x + sheet.width > still.width || at.y + height > still.height) return "its frames do not fit in the portrait";
    out = {{}, at};
    const size_t bytes = size_t(height)*size_t(sheet.width)*4;
    for (size_t n = 0; n < size_t(count); ++n) {
        const auto from = sheet.rgba.begin() + std::ptrdiff_t(n*bytes);
        out.frames.push_back({sheet.width, height, Bytes(from, from + std::ptrdiff_t(bytes))});
    }
    return {};
}

Tile place_of(const std::vector<Picture>& frames, const Picture& still, bool mouth) {
    const int across = still.width - frames[0].width, down = still.height - frames[0].height;
    if (across < 0 || down < 0) return {0, 0};
    const Tile likely{across/2, std::min(down, std::max(0, still.height*(mouth ? 13 : 9)/20 - frames[0].height/2))};
    // Some pixels of each frame stand for all: few enough for a second at most.
    constexpr double most = 3e8;
    const double tries = (across + 1.0)*(down + 1.0)*double(frames.size());
    const int side = std::clamp(int(std::sqrt(most/tries)), 4, 24);
    struct Spot { int x, y; const uint8_t* p; };
    long best = -1; // in thousandths, a pixel
    Tile at = likely;
    for (auto& frame : frames) {
        std::vector<Spot> spots;
        for (int j = 0; j < std::min(side, frame.height); ++j) for (int i = 0; i < std::min(side, frame.width); ++i) {
            const int x = (2*i + 1)*frame.width/(2*std::min(side, frame.width)), y = (2*j + 1)*frame.height/(2*std::min(side, frame.height));
            const uint8_t* p = &frame.rgba[(size_t(y)*size_t(frame.width) + size_t(x))*4];
            if (p[3] >= 128) spots.push_back({x, y, p});
        }
        if (spots.empty()) continue;
        const long whole = long(spots.size());
        for (int y = 0; y <= down; ++y) for (int x = 0; x <= across; ++x) {
            const long limit = best < 0 ? -1 : best*whole/1000;
            long sum = 0;
            for (auto& s : spots) {
                const uint8_t* p = &still.rgba[(size_t(y + s.y)*size_t(still.width) + size_t(x + s.x))*4];
                sum += p[3] < 128 ? 765 : std::abs(p[0] - s.p[0]) + std::abs(p[1] - s.p[1]) + std::abs(p[2] - s.p[2]);
                if (limit >= 0 && sum > limit) break;
            }
            if (limit >= 0 && sum > limit) continue;
            const long mean = sum*1000/whole;
            auto far = [&](Tile t) { return (t.x - likely.x)*(t.x - likely.x) + (t.y - likely.y)*(t.y - likely.y); };
            if (best < 0 || mean < best || (mean == best && far({x, y}) < far(at))) best = mean, at = {x, y};
        }
    }
    return best >= 0 && best < 60000 ? at : likely; // 20 of 255 in each color
}

Picture posed(const Picture& still, const Moving& mouth, const Moving& eyes, Pose pose) {
    auto out = still;
    if (size_t(pose.mouth) < mouth.frames.size()) out = over(std::move(out), mouth.frames[size_t(pose.mouth)], mouth.at.x, mouth.at.y);
    if (size_t(pose.eyes) < eyes.frames.size()) out = over(std::move(out), eyes.frames[size_t(pose.eyes)], eyes.at.x, eyes.at.y);
    return out;
}

int Acting::random(int below) {
    chance = chance*1103515245 + 12345;
    return int((chance >> 16) & 0x7fff) % below;
}
Pose Acting::step(bool speaks, bool smiles) {
    if (--hold <= 0) hold = random(8) + 1, lips = (lips + 1) & 3;
    breath = (breath + 1) % 160;
    if (closing) closing = ++lid < 5;
    else if (lid > 0) --lid;
    else if (--wait < 0) wait = random(512) + 60, closing = true;
    const int mouth = !speaks || breath >= 120 ? 2 : lips == 3 ? 1 : lips;
    return {mouth + (smiles ? 3 : 0), lid == 0 ? 0 : lid < 3 ? 1 : 2};
}

Bytes face_file(const Picture& picture, bool wide) { return face(picture, {}, {}, false, wide).file; }

Face face(const Picture& picture, const Moving& mouth, const Moving& eyes, bool large, bool wide) {
    int width = face_width, height = face_height;
    if (large) { // as large as it fits, in whole blocks
        const double scale = std::min(double(large_width)/picture.width, double(large_height)/picture.height);
        width = (int(std::lround(picture.width*scale)) + 7) & ~7;
        height = (int(std::lround(picture.height*scale)) + 3) & ~3;
    }
    std::vector<Picture> images{stand(picture, width, height, wide)};
    std::vector<size_t> places{0, 0};
    Face out;
    const double scale = std::min(double(width)/picture.width, double(height)/picture.height), across = wide ? scale*narrow : scale;
    const double left = (width - picture.width*across)/2, top = height - picture.height*scale;
    // What a frame changes is cut out of the whole portrait, drawn with that frame: no seam around it.
    auto part = [&](const Moving& m, Tile& at) {
        std::vector<size_t> drawn;
        if (m.frames.empty()) return drawn;
        at = {std::max(0, int(std::lround(left + m.at.x*across))), std::max(0, int(std::lround(top + m.at.y*scale)))};
        const int right = int(std::lround(left + (m.at.x + m.frames[0].width)*across)), bottom = int(std::lround(top + (m.at.y + m.frames[0].height)*scale));
        for (auto& frame : m.frames) {
            const auto whole = stand(over(picture, frame, m.at.x, m.at.y), width, height, wide);
            auto cut = empty(std::max(1, std::min(right, width) - at.x), std::max(1, std::min(bottom, height) - at.y));
            for (int y = 0; y < cut.height && at.y + y < height; ++y) for (int x = 0; x < cut.width && at.x + x < width; ++x) {
                const uint8_t* from = &whole.rgba[(size_t(at.y + y)*size_t(width) + size_t(at.x + x))*4];
                std::copy(from, from + 4, &cut.rgba[(size_t(y)*size_t(cut.width) + size_t(x))*4]);
            }
            drawn.push_back(images.size());
            images.push_back(std::move(cut));
        }
        return drawn;
    };
    // The game counts six mouths, the first three with a smile, then three of the left eye and three of the right one.
    // It draws no left eye that stands where the right one does: here one image holds both.
    if (auto n = part(mouth, out.mouth); !n.empty())
        for (size_t i : {3, 4, 5, 0, 1, 2}) places.push_back(n[i % n.size()]);
    if (auto n = part(eyes, out.eyes); !n.empty())
        for (size_t i = 0; i < 6; ++i) places.push_back(n[i % 3]);
    out.icon = int(places.size());
    if (large) places.push_back(0); // nobody shows the icon of a large one
    else {
        // The icon is the middle of the balloon's picture, half as large. The margin of the wide one is part of it.
        auto icon = empty(face_icon, face_icon);
        constexpr double half = double(face_icon)/face_height;
        place(images[0], -(face_width - face_height)/2*half, 0, half, half, icon);
        places.push_back(images.size());
        images.push_back(std::move(icon));
    }
    // The game draws the frames behind the portrait, which is open there.
    for (auto& [m, at] : {std::pair{&mouth, out.mouth}, {&eyes, out.eyes}}) {
        if (m->frames.empty()) continue;
        const auto& frame = images[places[m == &mouth ? 2 : size_t(out.icon) - 1]];
        for (int y = 0; y < frame.height; ++y) for (int x = 0; x < frame.width; ++x)
            images[0].rgba[(size_t(at.y + y)*size_t(width) + size_t(at.x + x))*4 + 3] = 0;
    }
    out.file = lz10_write(tpl(images, places, out.mouth.x >= 0 || out.eyes.x >= 0));
    return out;
}

// RGB565 in blocks of 4 x 4.
Bytes plain_file(const Picture& picture, int width, int height, double left, double top, double scale_x, double scale_y) {
    auto frame = empty(width, height);
    place(picture, left, top, scale_x, scale_y, frame);
    Bytes b;
    constexpr uint32_t head = 20, data = 0x40;
    for (uint32_t n : {0x0020AF30u, 1u, 12u, head, 0u, uint32_t(height) << 16 | uint32_t(width), 4u, data, 0u, 0u, 1u, 1u, 0u, 0u}) word(b, n);
    b.resize(data);
    for (int y0 = 0; y0 < height; y0 += 4) for (int x0 = 0; x0 < width; x0 += 4)
        for (int y = y0; y < y0 + 4; ++y) for (int x = x0; x < x0 + 4; ++x) {
            const uint8_t* p = &frame.rgba[(size_t(y)*size_t(width) + size_t(x))*4];
            auto level = [&](int k, int most) { return (p[k]*p[3]/255*most + 127)/255; };
            const int v = level(0, 31) << 11 | level(1, 63) << 5 | level(2, 31);
            b.push_back(uint8_t(v >> 8)), b.push_back(uint8_t(v));
        }
    return b;
}

// The picture covers the whole frame; what does not fit is cut off on both sides.
Bytes background_file(const Picture& picture) {
    const double scale_y = std::max(double(background_width)/picture.width/background_stretch, double(background_height)/picture.height);
    const double scale_x = scale_y*background_stretch;
    return plain_file(picture, background_width, background_height, (background_width - picture.width*scale_x)/2,
                      (background_height - picture.height*scale_y)/2, scale_x, scale_y);
}

Bytes illustration_file(const Picture& picture) {
    const double scale = std::min(double(background_width)/picture.width, double(illustration_height)/picture.height);
    return plain_file(picture, background_width, illustration_height, (background_width - picture.width*scale)/2, (illustration_height - picture.height*scale)/2, scale, scale);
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
