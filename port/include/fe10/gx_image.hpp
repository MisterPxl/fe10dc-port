#pragma once

#include <cstdint>
#include <cstring>
#include <vector>

namespace fe10::gx_image {
inline uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
inline uint16_t be16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }

/* LZ10 (the game's .cms/.cmp compression); data without the 0x10 header is returned as is */
inline std::vector<uint8_t> lz10(const std::vector<uint8_t>& in, size_t limit = SIZE_MAX) {
    if (in.size() < 4 || in[0] != 0x10) return in;
    size_t size = in[1] | in[2] << 8 | in[3] << 16, p = 4;
    if (size == 0 && in.size() >= 8) size = in[4] | in[5] << 8 | in[6] << 16 | (size_t)in[7] << 24, p = 8;
    if (size > limit) return {};
    std::vector<uint8_t> out(size);
    size_t o = 0;
    while (o < size && p < in.size()) {
        uint8_t flags = in[p++];
        for (int b = 0; b < 8 && o < size; b++, flags <<= 1) {
            if (flags & 0x80) {
                if (p + 1 >= in.size()) return {};
                uint8_t b1 = in[p++], b2 = in[p++];
                size_t len = (b1 >> 4) + 3, disp = ((size_t)(b1 & 15) << 8 | b2) + 1;
                if (disp > o) return {};
                for (size_t k = 0; k < len && o < size; k++, o++) out[o] = out[o - disp];
            } else {
                if (p >= in.size()) return {};
                out[o++] = in[p++];
            }
        }
    }
    if (o != size) return {};
    return out;
}

/* one GX texture (TPL image or font sheet) -> RGBA. white: intensity formats become white with
   the intensity as alpha (font sheets, the highlight bar) */
inline void rgb5a3(uint16_t v, uint8_t* o) {
    if (v & 0x8000) {
        o[0] = (uint8_t)((v >> 10 & 31) * 255 / 31), o[1] = (uint8_t)((v >> 5 & 31) * 255 / 31), o[2] = (uint8_t)((v & 31) * 255 / 31), o[3] = 255;
    } else {
        o[0] = (uint8_t)((v >> 8 & 15) * 17), o[1] = (uint8_t)((v >> 4 & 15) * 17), o[2] = (uint8_t)((v & 15) * 17), o[3] = (uint8_t)((v >> 12 & 7) * 255 / 7);
    }
}
inline void palColor(uint16_t v, int pfmt, uint8_t* o) {
    if (pfmt == 0) o[0] = o[1] = o[2] = (uint8_t)(v & 0xFF), o[3] = (uint8_t)(v >> 8);   /* IA8 */
    else if (pfmt == 1) o[0] = (uint8_t)((v >> 11) * 255 / 31), o[1] = (uint8_t)((v >> 5 & 63) * 255 / 63), o[2] = (uint8_t)((v & 31) * 255 / 31), o[3] = 255;
    else rgb5a3(v, o);
}
inline size_t texBytes(int fmt, int w, int h) {
    int bw = 8, bh = 8, bpp = 4;
    switch (fmt) {
    case 0: case 8: case 14: bw = 8, bh = 8, bpp = 4; break;
    case 1: case 2: case 9: bw = 8, bh = 4, bpp = 8; break;
    case 3: case 4: case 5: case 10: bw = 4, bh = 4, bpp = 16; break;
    case 6: bw = 4, bh = 4, bpp = 32; break;
    default: return 0;
    }
    size_t bx = (size_t)(w + bw - 1) / bw, by = (size_t)(h + bh - 1) / bh;
    return bx * by * bw * bh * bpp / 8;
}
inline std::vector<uint8_t> decodeGX(const uint8_t* d, int w, int h, int fmt, bool white, const uint8_t* pal = nullptr,
                              int pfmt = 2) {
    std::vector<uint8_t> out((size_t)w * h * 4, 0);
    auto put = [&](int x, int y, const uint8_t* c) {
        if (x < w && y < h) memcpy(&out[((size_t)y * w + x) * 4], c, 4);
    };
    auto inten = [&](int x, int y, uint8_t i, uint8_t a) {
        uint8_t c[4] = {white ? (uint8_t)255 : i, white ? (uint8_t)255 : i, white ? (uint8_t)255 : i, a};
        put(x, y, c);
    };
    const uint8_t* p = d;
    switch (fmt) {
    case 0:   /* I4 */
        for (int ty = 0; ty < h; ty += 8)
            for (int tx = 0; tx < w; tx += 8)
                for (int y = 0; y < 8; y++)
                    for (int x = 0; x < 8; x += 2, p++) {
                        uint8_t a = (uint8_t)((*p >> 4) * 17), b = (uint8_t)((*p & 15) * 17);
                        inten(tx + x, ty + y, a, a);
                        inten(tx + x + 1, ty + y, b, b);
                    }
        break;
    case 1:   /* I8 */
        for (int ty = 0; ty < h; ty += 4)
            for (int tx = 0; tx < w; tx += 8)
                for (int y = 0; y < 4; y++)
                    for (int x = 0; x < 8; x++, p++) inten(tx + x, ty + y, *p, *p);
        break;
    case 2:   /* IA4 */
        for (int ty = 0; ty < h; ty += 4)
            for (int tx = 0; tx < w; tx += 8)
                for (int y = 0; y < 4; y++)
                    for (int x = 0; x < 8; x++, p++) inten(tx + x, ty + y, (uint8_t)((*p & 15) * 17), (uint8_t)((*p >> 4) * 17));
        break;
    case 5:   /* RGB5A3 */
        for (int ty = 0; ty < h; ty += 4)
            for (int tx = 0; tx < w; tx += 4)
                for (int y = 0; y < 4; y++)
                    for (int x = 0; x < 4; x++, p += 2) {
                        uint8_t c[4];
                        rgb5a3(be16(p), c);
                        put(tx + x, ty + y, c);
                    }
        break;
    case 6:   /* RGBA8: separate AR and GB planes within each 4x4 tile */
        for (int ty = 0; ty < h; ty += 4)
            for (int tx = 0; tx < w; tx += 4, p += 64)
                for (int i = 0; i < 32; i += 2) {
                    uint8_t c[4] = {p[i + 1], p[i + 32], p[i + 33], p[i]};
                    put(tx + i / 2 % 4, ty + i / 8, c);
                }
        break;
    case 9:   /* CI8 */
        for (int ty = 0; ty < h; ty += 4)
            for (int tx = 0; tx < w; tx += 8)
                for (int y = 0; y < 4; y++)
                    for (int x = 0; x < 8; x++, p++) {
                        uint8_t c[4] = {0, 0, 0, 0};
                        if (pal) palColor(be16(pal + *p * 2), pfmt, c);
                        put(tx + x, ty + y, c);
                    }
        break;
    case 14:   /* CMPR: 8x8 tiles of four DXT1 blocks */
        for (int ty = 0; ty < h; ty += 8)
            for (int tx = 0; tx < w; tx += 8)
                for (int sb = 0; sb < 4; sb++, p += 8) {
                    uint16_t c0 = be16(p), c1 = be16(p + 2);
                    uint8_t pc[4][4];
                    palColor(c0, 1, pc[0]);
                    palColor(c1, 1, pc[1]);
                    for (int k = 0; k < 3; k++) {
                        if (c0 > c1) {
                            pc[2][k] = (uint8_t)((2 * pc[0][k] + pc[1][k]) / 3);
                            pc[3][k] = (uint8_t)((pc[0][k] + 2 * pc[1][k]) / 3);
                        } else {
                            pc[2][k] = (uint8_t)((pc[0][k] + pc[1][k]) / 2);
                            pc[3][k] = 0;
                        }
                    }
                    pc[2][3] = 255;
                    pc[3][3] = c0 > c1 ? 255 : 0;
                    for (int y = 0; y < 4; y++)
                        for (int x = 0; x < 4; x++)
                            put(tx + (sb & 1) * 4 + x, ty + (sb >> 1) * 4 + y, pc[p[4 + y] >> (6 - 2 * x) & 3]);
                }
        break;
    default:
        break;
    }
    return out;
}

} // namespace fe10::gx_image
