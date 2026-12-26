#include "texture.hpp"

#include <algorithm>
#include <array>

namespace fe10::editor::rd {
namespace {
constexpr uint32_t kMagic = 0x0020AF30, kMaxImages = 4096, kMaxSide = 1024;
constexpr size_t kHeader = 0x24, kMaxTotal = 256u << 20;   // shared data must not multiply memory

enum : uint32_t { I4 = 0, I8 = 1, IA4 = 2, IA8 = 3, RGB565 = 4, RGB5A3 = 5, RGBA8 = 6,
                  CI4 = 8, CI8 = 9, CI14X2 = 10, CMPR = 14 };
using Pixel = std::array<uint8_t, 4>;
struct Format { int bw, bh, bpp; };
struct Palette { size_t data = 0; uint32_t count = 0, format = 0; };

Format format_of(uint32_t f) {
    switch (f) {
    case I4: case CI4: case CMPR: return {8, 8, 4};
    case I8: case IA4: case CI8: return {8, 4, 8};
    case IA8: case RGB565: case RGB5A3: case CI14X2: return {4, 4, 16};
    case RGBA8: return {4, 4, 32};
    default: return {0, 0, 0};
    }
}
bool fits(const Bytes& b, size_t off, size_t n) { return off <= b.size() && n <= b.size() - off; }
uint32_t be16(const Bytes& b, size_t i) { return uint32_t(b[i]) << 8 | b[i+1]; }

Pixel px(uint32_t r, uint32_t g, uint32_t b, uint32_t a) {
    return {uint8_t(r), uint8_t(g), uint8_t(b), uint8_t(a)};
}
Pixel ia8(uint32_t v) { return px(v & 0xFF, v & 0xFF, v & 0xFF, v >> 8); }
Pixel rgb565(uint32_t v) {
    const uint32_t r = v >> 11 & 31, g = v >> 5 & 63, b = v & 31;
    return px(r << 3 | r >> 2, g << 2 | g >> 4, b << 3 | b >> 2, 255);
}
Pixel rgb5a3(uint32_t v) {
    if (v & 0x8000) {
        const uint32_t r = v >> 10 & 31, g = v >> 5 & 31, b = v & 31;
        return px(r << 3 | r >> 2, g << 3 | g >> 2, b << 3 | b >> 2, 255);
    }
    const uint32_t a = v >> 12 & 7;
    return px((v >> 8 & 15) * 0x11, (v >> 4 & 15) * 0x11, (v & 15) * 0x11, a << 5 | a << 2 | a >> 1);
}

Pixel lookup(const Bytes& in, const Palette& pal, uint32_t i) {
    if (i >= pal.count) return {255, 0, 255, 255};
    const uint32_t v = be16(in, pal.data + 2 * size_t(i));
    return pal.format == 0 ? ia8(v) : pal.format == 1 ? rgb565(v) : rgb5a3(v);
}

void put(Texture& t, int x, int y, const Pixel& p) {
    if (x >= t.width || y >= t.height) return;
    const size_t i = (size_t(y) * t.width + x) * 4;
    for (int k = 0; k < 4; ++k) t.rgba[i+k] = p[k];
}

void cmpr_block(const Bytes& in, size_t pos, Texture& t, int x, int y) {
    const uint32_t c0 = be16(in, pos), c1 = be16(in, pos + 2), bits = be(in, pos + 4);
    Pixel pal[4] = {rgb565(c0), rgb565(c1), {0, 0, 0, 255}, {0, 0, 0, 0}};
    for (int k = 0; k < 3; ++k) {
        const int a = pal[0][k], b = pal[1][k];
        if (c0 > c1) {
            pal[2][k] = uint8_t((2 * a + b) / 3);
            pal[3][k] = uint8_t((a + 2 * b) / 3);
        } else {
            pal[2][k] = uint8_t((a + b) / 2);
        }
    }
    if (c0 > c1) pal[3][3] = 255;
    for (int i = 0; i < 16; ++i) put(t, x + i % 4, y + i / 4, pal[bits >> (30 - 2 * i) & 3]);
}

// The caller has checked that every block is inside the buffer.
void decode(const Bytes& in, size_t pos, uint32_t format, const Palette& pal, Texture& t) {
    const Format f = format_of(format);
    for (int y0 = 0; y0 < t.height; y0 += f.bh) {
        for (int x0 = 0; x0 < t.width; x0 += f.bw) {
            if (format == CMPR) {
                for (int sub = 0; sub < 4; ++sub, pos += 8)
                    cmpr_block(in, pos, t, x0 + (sub & 1) * 4, y0 + (sub >> 1) * 4);
                continue;
            }
            if (format == RGBA8) {   // 16 AR pairs, then 16 GB pairs
                for (int i = 0; i < 16; ++i) {
                    const size_t p = pos + 2 * i;
                    put(t, x0 + i % 4, y0 + i / 4, px(in[p+1], in[p+32], in[p+33], in[p]));
                }
                pos += 64;
                continue;
            }
            for (int i = 0; i < f.bw * f.bh; ++i) {
                uint32_t v;
                if (f.bpp == 4) v = i & 1 ? in[pos + i/2] & 15 : in[pos + i/2] >> 4;
                else if (f.bpp == 8) v = in[pos + i];
                else v = be16(in, pos + 2 * i);
                Pixel p;
                switch (format) {
                case I4: p = px(v * 0x11, v * 0x11, v * 0x11, v * 0x11); break;
                case I8: p = px(v, v, v, v); break;
                case IA4: p = px((v & 15) * 0x11, (v & 15) * 0x11, (v & 15) * 0x11, (v >> 4) * 0x11); break;
                case IA8: p = ia8(v); break;
                case RGB565: p = rgb565(v); break;
                case RGB5A3: p = rgb5a3(v); break;
                case CI14X2: p = lookup(in, pal, v & 0x3FFF); break;
                default: p = lookup(in, pal, v); break;
                }
                put(t, x0 + i % f.bw, y0 + i / f.bw, p);
            }
            pos += size_t(f.bw) * f.bh * f.bpp / 8;
        }
    }
}

// Size of one level, or 0 for a format that map models do not use (palettes and 32-bit).
size_t level_size(uint32_t format, size_t w, size_t h) {
    auto blocks = [&](size_t bw, size_t bh) { return ((w + bw - 1)/bw)*((h + bh - 1)/bh)*32; };
    switch (format) {
    case 0: case 14: return blocks(8, 8);
    case 1: case 2: return blocks(8, 4);
    case 3: case 4: case 5: return blocks(4, 4);
    default: return 0;
    }
}
} // namespace

bool packed_read(const Bytes& b, std::vector<PackedTexture>& out) {
    if (b.size() < 12 || be(b, 0) != 0x0020af30) return false;
    const size_t count = be(b, 4), table = be(b, 8);
    if (count > 4096 || table > b.size() || (b.size() - table)/8 < count) return false;
    for (size_t i = 0; i < count; ++i) {
        const size_t head = be(b, table + 8*i);
        if (head > b.size() || b.size() - head < 0x24) return false;
        const size_t h = be16(b, head), w = be16(b, head+2), data = be(b, head+8), levels = b[head+34] + 1u;
        size_t size = 0;
        for (size_t l = 0; l < levels && l < 16; ++l)
            size += level_size(be(b, head+4), std::max<size_t>(1, w >> l), std::max<size_t>(1, h >> l));
        if (be(b, table + 8*i + 4)) size = 0;
        if (data > b.size() || b.size() - data < size) return false;
        out.push_back({Bytes(b.begin() + head, b.begin() + head + 0x24), Bytes(b.begin() + data, b.begin() + data + size)});
    }
    return true;
}

Bytes packed_write(const std::vector<PackedTexture>& pictures) {
    const auto count = uint32_t(pictures.size());
    Bytes b;
    for (uint32_t n : {0x0020af30u, count, 12u}) word(b, n);
    uint32_t at = 12 + 8*count;
    for (uint32_t i = 0; i < count; ++i, at += 0x24) {
        word(b, at);
        word(b, 0);
    }
    at = (at + 31)/32*32;
    for (auto& p : pictures) {
        const size_t head = b.size();
        b.insert(b.end(), p.head.begin(), p.head.end());
        set_be(b, head + 8, at);
        at += uint32_t(p.data.size());
    }
    while (b.size() % 32) b.push_back(0);
    for (auto& p : pictures) b.insert(b.end(), p.data.begin(), p.data.end());
    return b;
}

bool textures_read(const Bytes& in, std::vector<Texture>& out) {
    if (in.size() < 12 || be(in, 0) != kMagic) return false;
    const uint32_t count = be(in, 4);
    const size_t table = be(in, 8);
    if (count > kMaxImages || !fits(in, table, 8 * size_t(count))) return false;
    std::vector<Texture> r;
    r.reserve(count);
    size_t total = 0;
    for (uint32_t n = 0; n < count; ++n) {
        const size_t head = be(in, table + 8 * size_t(n)), phead = be(in, table + 8 * size_t(n) + 4);
        if (!fits(in, head, kHeader)) return false;
        Texture t;
        t.height = int(be16(in, head));
        t.width = int(be16(in, head + 2));
        const uint32_t format = be(in, head + 4);
        const size_t data = be(in, head + 8);
        t.wrap_s = be(in, head + 12);
        t.wrap_t = be(in, head + 16);
        if (uint32_t(t.width) > kMaxSide || uint32_t(t.height) > kMaxSide) return false;
        Palette pal;
        if (phead) {
            if (!fits(in, phead, 12)) return false;
            pal.count = be16(in, phead);
            pal.format = be(in, phead + 4);
            pal.data = be(in, phead + 8);
            if (pal.format > 2 || !fits(in, pal.data, 2 * size_t(pal.count))) return false;
        }
        const Format f = format_of(format);
        if (f.bpp) {
            const size_t size = size_t((t.width + f.bw - 1) / f.bw) * ((t.height + f.bh - 1) / f.bh)
                              * f.bw * f.bh * f.bpp / 8;
            const size_t bytes = size_t(t.width) * t.height * 4;
            if (!fits(in, data, size) || bytes > kMaxTotal - total) return false;
            total += bytes;
            t.rgba.resize(bytes);
            if (bytes) decode(in, data, format, pal, t);
        }
        r.push_back(std::move(t));
    }
    out = std::move(r);
    return true;
}

} // namespace fe10::editor::rd
