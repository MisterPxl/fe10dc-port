#include "png.hpp"

#include <array>
#include <cstdlib>
#include <cstring>

namespace fe10::editor::rd {
namespace {
// Deflate (RFC 1951). `size` bytes are expected, no more and no less.
class Inflate {
public:
    Inflate(const Bytes& in, size_t at, size_t size) : in(in), at(at), size(size) {}

    bool run(Bytes& out) {
        out.reserve(size);
        for (bool last = false; !last;) {
            last = bits(1);
            const uint32_t kind = bits(2);
            if (bad || kind == 3 || !(kind ? packed(out, kind == 2) : stored(out))) return false;
        }
        return !bad && out.size() == size;
    }

private:
    struct Codes {
        std::array<uint16_t, 16> count{};
        std::array<uint16_t, 288> symbol{};
        bool set(const uint8_t* length, int n) { // false when the lengths ask for more codes than there are
            count = {};
            for (int i = 0; i < n; ++i) ++count[length[i]];
            count[0] = 0;
            std::array<uint16_t, 16> next{};
            int left = 1;
            for (int i = 1; i < 16; ++i) {
                if ((left = left*2 - count[i]) < 0) return false;
                next[i] = uint16_t(next[i-1] + count[i-1]);
            }
            for (int i = 0; i < n; ++i) if (length[i]) symbol[next[length[i]]++] = uint16_t(i);
            return true;
        }
    };

    const Bytes& in;
    size_t at, size;
    uint32_t hold = 0;
    int held = 0;
    bool bad = false;

    uint32_t bits(int n) {
        while (held < n) {
            if (at >= in.size()) { bad = true; return 0; }
            hold |= uint32_t(in[at++]) << held;
            held += 8;
        }
        const uint32_t v = hold & ((1u << n) - 1);
        hold >>= n;
        held -= n;
        return v;
    }

    int symbol(const Codes& codes) { // -1 for a code that means nothing
        int code = 0, first = 0, index = 0;
        for (int length = 1; length < 16; ++length) {
            code |= int(bits(1));
            if (bad) return -1;
            const int count = codes.count[size_t(length)];
            if (code - first < count) return codes.symbol[size_t(index + code - first)];
            index += count;
            first = (first + count)*2;
            code *= 2;
        }
        return -1;
    }

    bool stored(Bytes& out) {
        hold = 0;
        held = 0;
        if (in.size() - at < 4) return false;
        const size_t n = in[at] | in[at+1] << 8;
        if ((n ^ size_t(in[at+2] | in[at+3] << 8)) != 0xFFFF) return false;
        at += 4;
        if (n > in.size() - at || n > size - out.size()) return false;
        out.insert(out.end(), in.begin() + std::ptrdiff_t(at), in.begin() + std::ptrdiff_t(at + n));
        at += n;
        return true;
    }

    bool packed(Bytes& out, bool own) {
        uint8_t length[320] = {};
        Codes letters, distances;
        if (own) {
            const int n = int(bits(5)) + 257, d = int(bits(5)) + 1, c = int(bits(4)) + 4;
            static constexpr uint8_t order[]{16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15};
            for (int i = 0; i < c; ++i) length[order[i]] = uint8_t(bits(3));
            if (bad || n > 286 || d > 30 || !letters.set(length, 19)) return false;
            std::memset(length, 0, sizeof length);
            for (int i = 0; i < n + d;) {
                const int s = symbol(letters);
                if (s < 0) return false;
                if (s < 16) { length[i++] = uint8_t(s); continue; }
                if (s == 16 && !i) return false;
                const uint8_t value = s == 16 ? length[i-1] : 0;
                const int times = s == 16 ? 3 + int(bits(2)) : s == 17 ? 3 + int(bits(3)) : 11 + int(bits(7));
                if (bad || times > n + d - i) return false;
                for (int k = 0; k < times; ++k) length[i++] = value;
            }
            if (!letters.set(length, n) || !distances.set(length + n, d)) return false;
        } else {
            for (int i = 0; i < 288; ++i) length[i] = i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8;
            letters.set(length, 288);
            std::memset(length, 5, 30);
            distances.set(length, 30);
        }
        static constexpr uint16_t base[]{3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258};
        static constexpr uint8_t extra[]{0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0};
        static constexpr uint16_t far[]{1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,
                                        4097,6145,8193,12289,16385,24577};
        for (;;) {
            const int s = symbol(letters);
            if (s < 0 || s > 285) return false;
            if (s == 256) return true;
            if (s < 256) {
                if (out.size() >= size) return false;
                out.push_back(uint8_t(s));
                continue;
            }
            const size_t n = base[s-257] + bits(extra[s-257]);
            const int d = symbol(distances);
            if (d < 0 || d > 29) return false;
            const size_t back = far[d] + bits(d < 4 ? 0 : d/2 - 1);
            if (bad || back > out.size() || n > size - out.size()) return false;
            for (size_t i = 0; i < n; ++i) out.push_back(out[out.size() - back]);
        }
    }
};
} // namespace

std::string png_read(const Bytes& in, Picture& out) {
    static constexpr uint8_t magic[]{0x89, 'P', 'N', 'G', 13, 10, 26, 10};
    if (in.size() < 33 || std::memcmp(in.data(), magic, 8) || be(in, 8) != 13 || std::memcmp(&in[12], "IHDR", 4))
        return "it is not a PNG picture";
    const uint32_t width = be(in, 16), height = be(in, 20);
    const int depth = in[24], kind = in[25];
    if (!width || !height || width > uint32_t(largest_png) || height > uint32_t(largest_png))
        return "it must be 1 to " + std::to_string(largest_png) + " pixels a side";
    if (in[28]) return "it is interlaced. Save it again without that option";
    const int channels = kind == 0 || kind == 3 ? 1 : kind == 4 ? 2 : kind == 2 ? 3 : kind == 6 ? 4 : 0;
    const bool small = depth == 1 || depth == 2 || depth == 4;
    const char* damaged = "the PNG file is damaged";
    if (!channels || in[26] || in[27] || !(depth == 8 || (depth == 16 && kind != 3) || (small && channels == 1))) return damaged;

    Bytes packed, palette, clear;
    bool ended = false;
    for (size_t at = 33; !ended;) {
        if (in.size() - at < 12) return damaged;
        const size_t n = be(in, at);
        if (n > in.size() - at - 12) return damaged;
        const auto from = in.begin() + std::ptrdiff_t(at + 8);
        const std::string name(in.begin() + std::ptrdiff_t(at + 4), from);
        if (name == "IDAT") packed.insert(packed.end(), from, from + std::ptrdiff_t(n));
        else if (name == "PLTE") palette.assign(from, from + std::ptrdiff_t(n));
        else if (name == "tRNS") clear.assign(from, from + std::ptrdiff_t(n));
        ended = name == "IEND";
        at += n + 12;
    }
    if (packed.size() < 6 || (packed[0] & 15) != 8 || (packed[1] & 32) || (packed[0]*256 + packed[1]) % 31 ||
        (kind == 3 && palette.empty())) return damaged;

    const size_t row = (size_t(width)*size_t(channels*depth) + 7)/8, step = std::max<size_t>(1, size_t(channels*depth)/8);
    Bytes raw;
    if (!Inflate(packed, 2, (row + 1)*height).run(raw)) return damaged;
    for (uint32_t y = 0; y < height; ++y) {
        uint8_t* line = &raw[y*(row + 1)];
        const uint8_t* up = y ? line - row : nullptr; // of the pixels
        const int filter = *line++;
        if (filter > 4) return damaged;
        for (size_t i = 0; i < row; ++i) {
            const int a = i >= step ? line[i - step] : 0, b = up ? up[i] : 0, c = up && i >= step ? up[i - step] : 0;
            const int p = a + b - c, pa = std::abs(p - a), pb = std::abs(p - b), pc = std::abs(p - c);
            line[i] = uint8_t(line[i] + (filter == 1 ? a : filter == 2 ? b : filter == 3 ? (a + b)/2 :
                                         filter == 4 ? (pa <= pb && pa <= pc ? a : pb <= pc ? b : c) : 0));
        }
    }

    Picture picture{int(width), int(height), Bytes(size_t(width)*height*4)};
    for (uint32_t y = 0; y < height; ++y) for (uint32_t x = 0; x < width; ++x) {
        const uint8_t* line = &raw[y*(row + 1) + 1];
        auto sample = [&](int channel) -> uint32_t {
            const size_t i = size_t(x)*size_t(channels) + size_t(channel);
            if (depth == 16) return uint32_t(line[i*2]) << 8 | line[i*2 + 1];
            return depth == 8 ? line[i] : line[i*size_t(depth)/8] >> (8 - depth - int(i*size_t(depth) % 8)) & ((1 << depth) - 1);
        };
        auto shade = [&](int channel) { return uint8_t(depth == 16 ? sample(channel) >> 8 : sample(channel)*255/((1u << depth) - 1)); };
        uint8_t* to = &picture.rgba[(size_t(y)*width + x)*4];
        to[3] = 255;
        if (kind == 3) {
            const size_t i = sample(0);
            if (i*3 + 2 >= palette.size()) return damaged;
            std::copy_n(&palette[i*3], 3, to);
            if (i < clear.size()) to[3] = clear[i];
            continue;
        }
        const int colours = channels < 3 ? 1 : 3;
        for (int k = 0; k < 3; ++k) to[k] = shade(colours == 3 ? k : 0);
        if (channels != colours) to[3] = shade(colours);
        else if (clear.size() == size_t(colours)*2) { // one colour stands for clear
            bool same = true;
            for (int k = 0; k < colours; ++k) same &= sample(k) == (uint32_t(clear[size_t(k)*2]) << 8 | clear[size_t(k)*2 + 1]);
            if (same) to[3] = 0;
        }
    }
    out = std::move(picture);
    return {};
}

} // namespace fe10::editor::rd
