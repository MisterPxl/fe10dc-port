// LZ10, pack and IS image checks on made-up data. No disc bytes.
#include "formats.hpp"

#include <algorithm>
#include <cstdio>
#include <string>

using namespace fe10::editor::rd;

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr, "Formats check failed on line %d: %s\n", __LINE__, #test); \
    return 1; \
} } while (false)

static Bytes text(const std::string& s) { return Bytes(s.begin(), s.end()); }

static uint32_t rng_state = 12345;
static uint8_t rnd() {
    rng_state = rng_state * 1664525u + 1013904223u;
    return uint8_t(rng_state >> 24);
}

// Walks a stream written for `size` bytes; reports the match shape. False if malformed.
struct Shape { size_t matches = 0, min_disp = 99999, max_disp = 0, min_len = 99, max_len = 0; };
static bool walk(const Bytes& s, size_t size, Shape& shape) {
    size_t pos = s[1] | s[2] << 8 | s[3] << 16 ? 4 : 8, out = 0;
    while (out < size) {
        if (pos >= s.size()) return false;
        const uint8_t flags = s[pos++];
        for (int bit = 0; bit < 8 && out < size; ++bit) {
            if (flags & (0x80 >> bit)) {
                if (pos + 2 > s.size()) return false;
                const size_t len = (s[pos] >> 4) + 3, disp = ((s[pos] & 15) << 8 | s[pos+1]) + 1;
                pos += 2;
                out += len;
                ++shape.matches;
                shape.min_disp = std::min(shape.min_disp, disp);
                shape.max_disp = std::max(shape.max_disp, disp);
                shape.min_len = std::min(shape.min_len, len);
                shape.max_len = std::max(shape.max_len, len);
            } else {
                ++pos;
                ++out;
            }
        }
    }
    return true;
}

static bool round_trip(const Bytes& in, size_t* packed = nullptr) {
    const Bytes z = lz10_write(in);
    Bytes back{1, 2, 3};
    if (!lz10_read(z, back) || back != in) return false;
    if (z != lz10_write(in)) return false;       // deterministic
    if (packed) *packed = z.size();
    return true;
}

static Bytes sample_image() {
    Image img;
    img.data = Bytes(16, 0);
    set_be(img.data, 0, 12);
    set_be(img.data, 8, 4);
    set_be(img.data, 4, 0x01020304);
    img.pointers = {0, 8};
    img.labels = {{0, "Alpha"}, {8, "Beta"}, {4, "Exp"}};
    img.exports = 1;
    return img.write();
}

int main() {
    // LZ10 round trips
    CHECK(round_trip({}));
    CHECK(round_trip({7}));
    CHECK(round_trip(Bytes(5000, 0x41)));
    Bytes words;
    for (int i = 0; i < 400; ++i) {
        auto w = text(i % 3 ? "the ford " : "bridge of ");
        words.insert(words.end(), w.begin(), w.end());
        words.push_back(uint8_t('a' + i % 26));
    }
    size_t packed = 0;
    CHECK(round_trip(words, &packed) && packed < words.size() / 2);
    Bytes noise(100000), structured(100000);
    for (auto& b : noise) b = rnd();
    for (size_t i = 0; i < structured.size(); ++i)
        structured[i] = i % 36 < 4 ? uint8_t(i / 36) : i % 36 < 8 ? 0 : uint8_t(rnd() & 3);
    CHECK(round_trip(noise));
    CHECK(round_trip(structured, &packed) && packed < structured.size() / 2);
    for (size_t n = 2; n < 60; ++n) CHECK(round_trip(Bytes(n, 0)) && round_trip(Bytes(noise.begin(), noise.begin() + n)));

    // Hand-written streams
    Bytes out{9};
    CHECK(lz10_read({0x10, 8, 0, 0, 0x20, 'a', 'b', 0x00, 0x01, 'c', 'd', 'e'}, out) && out == text("ababacde"));
    CHECK(lz10_read({0x10, 7, 0, 0, 0x20, 'a', 'b', 0x20, 0x01}, out) && out == text("abababa"));
    CHECK(lz10_read({0x10, 0, 0, 0, 3, 0, 0, 0, 0x00, 'a', 'b', 'c', 0, 0, 0}, out) && out == text("abc"));  // u32 size, padding
    CHECK(lz10_read({0x10, 0, 0, 0, 0, 0, 0, 0}, out) && out.empty());
    out = text("keep");
    CHECK(!lz10_read({0x11, 1, 0, 0, 0, 'a'}, out) && out == text("keep"));       // magic
    CHECK(!lz10_read({0x10, 4, 0, 0, 0x80, 0x00, 0x01}, out) && out == text("keep")); // before the start
    CHECK(!lz10_read({0x10, 4, 0, 0, 0x40, 'a', 0x00, 0x02}, out));                // disp 3 with 1 byte out
    CHECK(!lz10_read({0x10, 0, 0, 0, 1, 0, 0, 4, 0, 'a'}, out));                   // 64 MiB + 1
    CHECK(lz10_read({0x10, 0, 0, 0, 0, 0, 0, 4, 0}, out) == false);                 // 64 MiB, no data
    CHECK(!lz10_read({}, out) && !lz10_read({0x10}, out) && !lz10_read({0x10, 0, 0, 0}, out));

    // No displacement-1 match, matches inside the limits
    for (const Bytes* in : {&words, &structured, &noise}) {
        Shape shape;
        CHECK(walk(lz10_write(*in), in->size(), shape));
        CHECK(shape.matches == 0 || (shape.min_disp >= 2 && shape.max_disp <= 4096 && shape.min_len >= 3 && shape.max_len <= 18));
    }
    Shape run;
    CHECK(walk(lz10_write(Bytes(5000, 0x41)), 5000, run) && run.matches > 0 && run.min_disp == 2);
    CHECK(lz10_write(noise)[0] == 0x10 && lz10_write(Bytes(3))[1] == 3);

    // Every truncation of a small stream is refused
    const Bytes small = lz10_write(text("abcabcabcabc hello hello hello"));
    for (size_t n = 0; n < small.size(); ++n) CHECK(!lz10_read(Bytes(small.begin(), small.begin() + n), out));
    const Bytes empty = lz10_write({});
    for (size_t n = 0; n < empty.size(); ++n) CHECK(!lz10_read(Bytes(empty.begin(), empty.begin() + n), out));

    // Speed guard: 2 MB of mixed data
    Bytes big;
    while (big.size() < (2u << 20)) big.insert(big.end(), structured.begin(), structured.end());
    CHECK(round_trip(big));

    // pack
    Pack pack{{"a", Bytes{1, 2, 3}}, {"bc", Bytes(40, 9)}};
    Bytes raw = pack_write(pack);
    CHECK(raw.size() == 160 && std::equal(raw.begin(), raw.begin() + 4, "pack"));
    CHECK(raw[4] == 0 && raw[5] == 2 && be(raw, 8) == 0);
    CHECK(be(raw, 12) == 40 && be(raw, 16) == 64 && be(raw, 20) == 3);
    CHECK(be(raw, 28) == 42 && be(raw, 32) == 96 && be(raw, 36) == 40);
    CHECK(raw[40] == 'a' && raw[41] == 0 && raw[42] == 'b' && raw[44] == 0 && raw[45] == 0);
    CHECK(raw[64] == 1 && raw[66] == 3 && raw[67] == 0 && raw[96] == 9 && raw[135] == 9 && raw[136] == 0);
    Pack back;
    CHECK(pack_read(raw, back) && back.size() == 2 && back[1].name == "bc" && back[1].data == pack[1].data);
    CHECK(pack_write(back) == raw);
    CHECK(pack_write({}).size() == 32 && pack_read(pack_write({}), back) && back.empty());
    Pack odd{{"\x83\x41.bin", {}}, {"dup", Bytes(31, 1)}, {"dup", Bytes(32, 2)}, {"x", Bytes(33, 3)}, {"", Bytes{4}}};
    raw = pack_write(odd);
    CHECK(raw.size() % 32 == 0);
    CHECK(pack_read(raw, back) && pack_write(back) == raw);
    CHECK(back.size() == 5 && back[0].name == odd[0].name && back[2].data == odd[2].data && back[4].name.empty());
    for (size_t i = 0; i < odd.size(); ++i) CHECK(be(raw, 16 + 16 * i) % 32 == 0);
    const size_t last_end = be(raw, 16 + 16 * 4) + 1;
    for (size_t n = 0; n < raw.size(); ++n) {
        Pack t;
        const bool ok = pack_read(Bytes(raw.begin(), raw.begin() + n), t);
        CHECK(ok == (n >= last_end));
    }
    Bytes bad = raw;
    bad[4] = 0xFF; bad[5] = 0xFF;
    back = pack;
    CHECK(!pack_read(bad, back) && back.size() == 2);
    bad = raw; set_be(bad, 12, 0xFFFFFFF0u);
    CHECK(!pack_read(bad, back));                     // name offset
    bad = raw; set_be(bad, 16, 0xFFFFFFF0u);
    CHECK(!pack_read(bad, back));                     // data offset
    bad = raw; set_be(bad, 20, 0xFFFFFFFFu);
    CHECK(!pack_read(bad, back));                     // size wraps
    bad = raw; bad[0] = 'q';
    CHECK(!pack_read(bad, back));
    Pack many(0x10000);
    CHECK(pack_write(many).empty());
    many.pop_back();
    CHECK(pack_write(many).size() >= 8 + 16 * 0xFFFF && pack_read(pack_write(many), back) && back.size() == 0xFFFF);

    // IS image
    const Bytes image = sample_image();
    CHECK(image.size() == 95 && be(image, 0) == 95 && be(image, 4) == 16 && be(image, 8) == 2);
    CHECK(be(image, 12) == 2 && be(image, 16) == 1);
    CHECK(be(image, 48) == 0 && be(image, 52) == 8 && be(image, 56) == 0 && be(image, 60) == 0);
    CHECK(be(image, 64) == 8 && be(image, 68) == 6 && be(image, 72) == 4 && be(image, 76) == 11);
    Image img;
    CHECK(img.read(image) && img.write() == image);
    CHECK(img.data.size() == 16 && img.pointers == std::vector<uint32_t>({0, 8}) && img.exports == 1);
    CHECK(img.labels.size() == 3 && img.labels[2].name == "Exp" && img.labels[2].offset == 4);
    CHECK(img.find("Beta") && img.find("Beta")->offset == 8 && !img.find("beta") && !img.find(""));
    {   // insert in the middle
        Image m = img;
        m.insert(8, Bytes(8, 0xEE));
        CHECK(m.data.size() == 24 && m.pointers == std::vector<uint32_t>({0, 16}));
        CHECK(be(m.data, 0) == 20 && be(m.data, 16) == 4 && be(m.data, 4) == 0x01020304);
        CHECK(m.data[8] == 0xEE && m.data[15] == 0xEE);
        CHECK(m.find("Alpha")->offset == 0 && m.find("Beta")->offset == 16 && m.find("Exp")->offset == 4);
        CHECK(m.exports == 1);
        Image again;
        CHECK(again.read(m.write()) && again.data == m.data);
    }
    {   // at the start everything moves; at the end only things at the end
        Image m = img;
        m.insert(0, Bytes(4, 0));
        CHECK(m.pointers == std::vector<uint32_t>({4, 12}) && be(m.data, 4) == 16 && be(m.data, 12) == 8);
        CHECK(m.find("Alpha")->offset == 4);
        Image e = img;
        e.labels.push_back({16, "End"});
        e.insert(16, Bytes(4, 1));
        CHECK(e.data.size() == 20 && e.find("End")->offset == 20 && e.find("Beta")->offset == 8 && be(e.data, 0) == 12);
    }
    {   // refused inserts change nothing
        Image m = img;
        m.insert(2, Bytes(4)); m.insert(4, Bytes(3)); m.insert(20, Bytes(4));
        CHECK(m.data == img.data && m.pointers == img.pointers && m.write() == image);
    }
    for (size_t n = 0; n < image.size(); ++n) {
        Image t = img;
        CHECK(!t.read(Bytes(image.begin(), image.begin() + n)) && t.write() == image);
    }
    Bytes grown = image;
    grown.push_back(0);
    CHECK(!img.read(grown));
    bad = image; set_be(bad, 4, 0xFFFFFFFFu);
    CHECK(!img.read(bad));                            // data size
    bad = image; set_be(bad, 8, 0x40000000u);
    CHECK(!img.read(bad));                            // pointer count wraps 32 bits when times 4
    bad = image; set_be(bad, 12, 0x20000000u); set_be(bad, 16, 0x20000000u);
    CHECK(!img.read(bad));                            // label count wraps
    bad = image; set_be(bad, 52, 14);
    CHECK(!img.read(bad));                            // field overruns the data
    bad = image; set_be(bad, 32, 17);
    CHECK(!img.read(bad));                            // target past the data
    bad = image; set_be(bad, 64, 17);
    CHECK(!img.read(bad));                            // label past the data
    bad = image; set_be(bad, 68, 90);
    CHECK(!img.read(bad));                            // name offset past the pool
    bad = image; bad.back() = 'x';
    CHECK(!img.read(bad));                            // unterminated name
    CHECK(img.read(image) && img.write() == image);
    std::puts("formats checks passed");
    return 0;
}
