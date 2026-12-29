#include "recipe.hpp"

#include "formats.hpp"
#include "texture.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <map>

namespace fe10::editor::rd {
namespace {
constexpr char magic[] = "FE10MDL1";
constexpr uint32_t most_bytes = 4 << 20; // of a body.gs. The largest of the disc has under 400 KB

struct Reader {
    const Bytes& b;
    size_t at = 0;
    bool good = true;
    bool has(size_t n) { return good = good && n <= b.size() - at; }
    uint32_t number(int bytes) {
        uint32_t v = 0;
        if (has(size_t(bytes))) for (; bytes; --bytes) v = v << 8 | b[at++];
        return v;
    }
    float real() {
        const uint32_t v = number(4);
        float f;
        std::memcpy(&f, &v, 4);
        good = good && std::isfinite(f);
        return f;
    }
    const uint8_t* bytes(size_t n) {
        if (!has(n)) return nullptr;
        at += n;
        return b.data() + at - n;
    }
};

uint32_t crc32(const Bytes& bytes) {
    static const auto table = [] {
        std::array<uint32_t, 256> t{};
        for (uint32_t i = 0; i < 256; ++i) {
            t[i] = i;
            for (int bit = 0; bit < 8; ++bit) t[i] = t[i] & 1 ? 0xedb88320u ^ (t[i] >> 1) : t[i] >> 1;
        }
        return t;
    }();
    uint32_t crc = ~0u;
    for (uint8_t c : bytes) crc = table[uint8_t(crc) ^ c] ^ (crc >> 8);
    return ~crc;
}

bool ends(const string& s, const char* end) {
    const size_t n = std::strlen(end);
    return s.size() > n && s.compare(s.size() - n, n, end) == 0;
}
// zu/FOLDER/pack.cmp or zu/FOLDER/NAME.tpl
bool model_path(const string& s) {
    if (s.rfind("zu/", 0) != 0 || s.find('/', 3) == string::npos || std::count(s.begin(), s.end(), '/') != 2) return false;
    if (s.find("..") != string::npos || !std::all_of(s.begin(), s.end(), [](char c) {
            return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '.' || c == '/'; })) return false;
    return ends(s, "/pack.cmp") || ends(s, ".tpl");
}

// ---- pictures
using Rgb = std::array<uint8_t, 3>;
uint16_t rgb565(const Rgb& c) {
    const auto to = [](int v, int most) { return (v*most + 127)/255; };
    return uint16_t(to(c[0], 31) << 11 | to(c[1], 63) << 5 | to(c[2], 31));
}
Rgb back(uint16_t v) {
    const int r = v >> 11 & 31, g = v >> 5 & 63, b = v & 31;
    return {uint8_t(r << 3 | r >> 2), uint8_t(g << 2 | g >> 4), uint8_t(b << 3 | b >> 2)};
}

struct Level {
    int w, h;
    std::vector<uint8_t> rgba;
    const uint8_t* at(int x, int y) const { return &rgba[size_t(std::min(y, h - 1)*w + std::min(x, w - 1))*4]; }
};

// Four by four pixels in two colors of RGB565 and two between them, as tools/formats/tpl.py does it.
void block(const Level& p, int x0, int y0, Bytes& out) {
    int lo[3] = {255, 255, 255}, hi[3] = {0, 0, 0}, opaque = 0;
    for (int i = 0; i < 16; ++i) {
        const auto* c = p.at(x0 + i % 4, y0 + i/4);
        if (c[3] < 128) continue;
        ++opaque;
        for (int k = 0; k < 3; ++k) lo[k] = std::min<int>(lo[k], c[k]), hi[k] = std::max<int>(hi[k], c[k]);
    }
    if (!opaque) {
        word(out, 0);
        word(out, 0xffffffff);
        return;
    }
    Rgb a, b;
    for (int k = 0; k < 3; ++k) {
        const int inset = (hi[k] - lo[k]) >> 4;
        a[k] = uint8_t(hi[k] - inset);
        b[k] = uint8_t(lo[k] + inset);
    }
    uint16_t c0 = rgb565(a), c1 = rgb565(b);
    if (opaque != 16 ? c0 > c1 : c0 < c1) std::swap(c0, c1); // c0 <= c1: the fourth is no color
    Rgb colors[4] = {back(c0), back(c1), {}, {}};
    for (int k = 0; k < 3; ++k) {
        const int u = colors[0][k], v = colors[1][k];
        colors[2][k] = uint8_t(c0 > c1 ? (2*u + v)/3 : (u + v)/2);
        colors[3][k] = uint8_t((u + 2*v)/3);
    }
    uint32_t bits = 0;
    for (int i = 0; i < 16; ++i) {
        const auto* c = p.at(x0 + i % 4, y0 + i/4);
        uint32_t best = 3;
        if (c[3] >= 128 || c0 > c1) {
            int least = 1 << 30;
            for (uint32_t n = 0; n < (c0 > c1 ? 4u : 3u); ++n) {
                int far = 0;
                for (int k = 0; k < 3; ++k) far += (c[k] - colors[n][k])*(c[k] - colors[n][k]);
                if (far < least) least = far, best = n;
            }
        }
        bits |= best << (30 - 2*i);
    }
    word(out, uint32_t(c0) << 16 | c1);
    word(out, bits);
}

void encode(const Level& p, bool fine, Bytes& out) {
    const int size = fine ? 4 : 8;
    for (int y = 0; y < p.h; y += size)
        for (int x = 0; x < p.w; x += size) {
            if (!fine) {
                for (int i = 0; i < 4; ++i) block(p, x + i % 2*4, y + i/2*4, out);
                continue;
            }
            for (int i = 0; i < 16; ++i) {
                const auto* c = p.at(x + i % 4, y + i/4);
                const auto v = rgb565({c[0], c[1], c[2]});
                out.push_back(uint8_t(v >> 8));
                out.push_back(uint8_t(v));
            }
        }
}

Level half(const Level& p) {
    Level out{std::max(1, p.w/2), std::max(1, p.h/2), {}};
    out.rgba.reserve(size_t(out.w)*out.h*4);
    for (int y = 0; y < out.h; ++y)
        for (int x = 0; x < out.w; ++x)
            for (int k = 0; k < 4; ++k)
                out.rgba.push_back(uint8_t((p.at(2*x, 2*y)[k] + p.at(2*x + 1, 2*y)[k] + p.at(2*x, 2*y + 1)[k] + p.at(2*x + 1, 2*y + 1)[k])/4));
    return out;
}

using Pictures = std::vector<Texture>;

// One layer of paint. False when the bytes make no sense.
bool paint(Reader& in, const std::map<uint32_t, Pictures>& disc, Pictures& now, std::vector<bool>& changed) {
    const uint32_t picture = in.number(1), kind = in.number(1), runs = in.number(4);
    if (!in.good || picture >= now.size() || now[picture].rgba.empty() || kind > 3) return false;
    auto& t = now[picture];
    const size_t pixels = t.rgba.size()/4;
    std::vector<uint8_t> mask;
    mask.reserve(pixels);
    for (uint32_t i = 0; i < runs; ++i) {
        const size_t n = in.number(2) + size_t(1);
        const auto strength = uint8_t(in.number(1));
        if (!in.good || n > pixels - mask.size()) return false;
        mask.insert(mask.end(), n, strength);
    }
    if (mask.size() != pixels) return false;
    changed[picture] = true;
    const auto blend = [&](size_t i, const std::array<double, 3>& color) {
        const double a = mask[i]/255.0;
        for (size_t k = 0; k < 3; ++k) {
            auto& c = t.rgba[i*4 + k];
            c = uint8_t(std::clamp(std::floor(c*(1 - a) + color[k]*a + .5), 0.0, 255.0));
        }
    };
    if (kind == 0) { // brightness to color
        const uint32_t source = in.number(1), other = in.number(1);
        const float gain = in.real(), plus = in.real(), least = in.real();
        struct Stop { float at; std::array<double, 3> color; };
        std::vector<Stop> stops(in.number(1));
        for (auto& s : stops) {
            s.at = in.real();
            for (auto& c : s.color) c = in.number(1);
        }
        const auto file = disc.find(source);
        if (!in.good || stops.empty() || file == disc.end() || other >= file->second.size()) return false;
        const auto& from = file->second[other].rgba;
        if (from.size() != t.rgba.size()) return false;
        for (size_t i = 0; i < pixels; ++i) {
            if (!mask[i]) continue;
            const auto* c = &from[i*4];
            const float value = std::max((c[0]*.3f + c[1]*.59f + c[2]*.11f)/255*gain + plus, least);
            size_t n = 0;
            while (n < stops.size() && stops[n].at <= value) ++n;
            if (!n || n == stops.size()) {
                blend(i, stops[n ? n - 1 : 0].color);
                continue;
            }
            const auto &lo = stops[n-1], &hi = stops[n];
            const double f = (double(value) - lo.at)/(double(hi.at) - lo.at);
            blend(i, {lo.color[0] + (hi.color[0] - lo.color[0])*f, lo.color[1] + (hi.color[1] - lo.color[1])*f,
                      lo.color[2] + (hi.color[2] - lo.color[2])*f});
        }
    } else if (kind == 1) { // brighter or darker
        double by[3];
        for (auto& v : by) v = in.real();
        if (!in.good) return false;
        for (size_t i = 0; i < pixels; ++i) {
            if (!mask[i]) continue;
            const auto* c = &t.rgba[i*4];
            blend(i, {std::min(255.0, c[0]*by[0]), std::min(255.0, c[1]*by[1]), std::min(255.0, c[2]*by[2])});
        }
    } else { // drawn, or one color
        const auto* rgb = in.bytes(kind == 2 ? pixels*3 : 3);
        if (!rgb) return false;
        for (size_t i = 0; i < pixels; ++i) {
            if (!mask[i]) continue;
            const auto* c = kind == 2 ? rgb + i*3 : rgb;
            blend(i, {double(c[0]), double(c[1]), double(c[2])});
        }
    }
    return true;
}

// ---- geometry
bool body(Reader& in, const std::map<uint32_t, Bytes>& disc, Bytes& out) {
    const uint32_t size = in.number(4), steps = in.number(4);
    if (!in.good || size > most_bytes) return false;
    for (uint32_t i = 0; i < steps; ++i) {
        const uint32_t kind = in.number(1);
        if (kind == 1) {
            const uint32_t n = in.number(4);
            const auto* bytes = in.bytes(n);
            if (!bytes || n > size - out.size()) return false;
            out.insert(out.end(), bytes, bytes + n);
            continue;
        }
        const uint32_t source = in.number(1), place = in.number(4), n = in.number(4);
        const auto file = disc.find(source);
        if (!in.good || kind > 2 || file == disc.end() || place > file->second.size() || n > file->second.size() - place ||
            n > size - out.size()) return false;
        const auto* from = file->second.data() + place;
        const auto* add = kind == 2 ? in.bytes(n) : nullptr;
        if (kind == 2 && !add) return false;
        for (uint32_t k = 0; k < n; ++k) out.push_back(uint8_t(from[k] + (add ? add[k] : 0)));
    }
    return out.size() == size;
}

struct Opened {
    std::map<uint32_t, Bytes> bodies; // by the number of the source
    std::map<uint32_t, Pictures> pictures;
    Pack pack; // of the model to change
    std::vector<PackedTexture> packed;
};
string open_sources(const Recipe& recipe, const Disc& disc, Opened& out, bool& other_disc) {
    auto& [bodies, pictures, pack, packed] = out;
    for (uint32_t i = 0; i < recipe.sources.size(); ++i) {
        const auto& s = recipe.sources[i];
        Bytes file, raw;
        if (!disc(s.path, file)) return "your disc has no " + s.path;
        if (ends(s.path, ".tpl")) {
            if (!lz10_read(file, raw)) raw = std::move(file);
        } else {
            Pack entries;
            if (!lz10_read(file, raw) || !pack_read(raw, entries)) return s.path + " has an unknown layout";
            const auto body = std::find_if(entries.begin(), entries.end(), [](auto& e) { return e.name == "body.gs"; });
            if (body == entries.end()) return s.path + " has an unknown layout";
            raw = body->data;
            if (!i) pack = std::move(entries);
        }
        if (raw.size() != s.size || crc32(raw) != s.crc) {
            other_disc = true;
            return "it is made for another version of " + s.path + " than that of your disc";
        }
        if (!ends(s.path, ".tpl")) { bodies.emplace(i, std::move(raw)); continue; }
        if (!textures_read(raw, pictures[i]) || (i == 1 && !packed_read(raw, packed))) return s.path + " has an unknown layout";
    }
    return {};
}
} // namespace

bool recipe_read(const Bytes& file, Recipe& out) {
    Recipe recipe;
    Bytes all;
    if (!lz10_read(file, all) || all.size() < 9 || std::memcmp(all.data(), magic, 8) != 0) return false;
    Reader in{all, 8};
    recipe.sources.resize(in.number(1));
    for (auto& s : recipe.sources) {
        const uint32_t n = in.number(1);
        const auto* text = in.bytes(n);
        if (!text) return false;
        s.path.assign(text, text + n);
        s.size = in.number(4);
        s.crc = in.number(4);
        if (!in.good || !model_path(s.path)) return false;
    }
    const auto& s = recipe.sources;
    if (s.size() < 2 || !ends(s[0].path, "/pack.cmp") || !ends(s[1].path, ".tpl") ||
        s[1].path.compare(0, s[1].path.rfind('/'), recipe.folder()) != 0) return false;
    recipe.steps.assign(all.begin() + long(in.at), all.end());
    out = std::move(recipe);
    return true;
}

string make_model(const Recipe& recipe, const Disc& disc, BattleModel& out, bool& other_disc) {
    other_disc = false;
    Opened files;
    if (auto why = open_sources(recipe, disc, files, other_disc); !why.empty()) return why;
    auto& [bodies, pictures, pack, packed] = files;
    const auto broken = string("the recipe is damaged");
    Reader in{recipe.steps};
    Bytes geometry;
    if (!body(in, bodies, geometry)) return broken;
    for (auto& entry : pack) if (entry.name == "body.gs") entry.data = std::move(geometry);
    auto now = pictures[1];
    std::vector<bool> changed(now.size());
    const uint32_t fine = in.number(4), layers = in.number(2);
    for (uint32_t i = 0; i < layers; ++i) if (!paint(in, pictures, now, changed)) return broken;
    if (!in.good || in.at != recipe.steps.size() || packed.size() != now.size()) return broken;
    constexpr uint32_t rgb = 4, cmpr = 14;
    for (size_t i = 0; i < now.size(); ++i) {
        if (packed[i].data.empty()) return recipe.sources[1].path + " has a picture of an unknown kind"; // or it would be lost
        if (!changed[i]) continue;
        const bool full = i < 32 && fine >> i & 1;
        set_be(packed[i].head, 4, full ? rgb : cmpr);
        packed[i].data.clear();
        Level level{now[i].width, now[i].height, std::move(now[i].rgba)};
        for (int left = packed[i].head[34]; ; --left) {
            encode(level, full, packed[i].data);
            if (left <= 0) break;
            level = half(level);
        }
    }
    out.pack = lz10_write(pack_write(pack));
    out.pictures = packed_write(packed);
    return {};
}

bool recipe_parts(const Recipe& recipe, const Disc& disc, RecipeParts& out) {
    Opened files;
    bool other_disc = false;
    if (!open_sources(recipe, disc, files, other_disc).empty()) return false;
    for (auto& [number, body] : files.bodies) out.disc.push_back(body);
    const auto pixels = [](const Texture& t) {
        Bytes rgb;
        for (size_t i = 0; i + 3 < t.rgba.size(); i += 4) rgb.insert(rgb.end(), &t.rgba[i], &t.rgba[i] + 3);
        return rgb;
    };
    for (auto& [number, all] : files.pictures) for (auto& t : all) out.disc.push_back(pixels(t));
    Reader in{recipe.steps};
    in.number(4);
    for (uint32_t steps = in.number(4); in.good && steps; --steps) {
        const uint32_t kind = in.number(1);
        if (kind != 1) in.bytes(5);
        const uint32_t n = in.number(4);
        const auto* bytes = kind ? in.bytes(n) : nullptr;
        if (kind == 1 && bytes) out.own.insert(out.own.end(), bytes, bytes + n);
    }
    in.number(4);
    for (uint32_t layers = in.number(2); in.good && layers; --layers) {
        const uint32_t picture = in.number(1), kind = in.number(1), runs = in.number(4);
        if (!in.good || runs > recipe.steps.size() || picture >= files.pictures[1].size()) return false;
        in.bytes(runs*size_t(3));
        if (kind == 0) {
            in.bytes(14);
            in.bytes(in.number(1)*size_t(7));
        } else {
            const size_t n = kind == 1 ? 12 : kind == 2 ? files.pictures[1][picture].rgba.size()/4*3 : 3;
            const auto* bytes = in.bytes(n);
            if (kind == 2 && bytes) out.drawn.emplace_back(bytes, bytes + n);
        }
    }
    return in.good && in.at == recipe.steps.size();
}

} // namespace fe10::editor::rd
