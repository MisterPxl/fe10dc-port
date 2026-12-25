// TPL decoder checks on made-up data. No disc bytes.
#include "texture.hpp"

#include <cstdio>

using namespace fe10::editor::rd;

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr, "Texture check failed on line %d: %s\n", __LINE__, #test); \
    return 1; \
} } while (false)

static void half(Bytes& b, uint32_t n) {
    b.push_back(uint8_t(n >> 8));
    b.push_back(uint8_t(n));
}

// One image: table at 0x0C, header at 0x14, palette header at 0x38, palette, then data.
static Bytes tpl(int w, int h, uint32_t format, const Bytes& data,
                 const std::vector<uint32_t>& colors = {}, uint32_t pfmt = 2) {
    const uint32_t pdata = 0x44, at = pdata + 2 * uint32_t(colors.size());
    Bytes b;
    for (uint32_t n : {0x0020AF30u, 1u, 0x0Cu, 0x14u, colors.empty() ? 0u : 0x38u}) word(b, n);
    half(b, h);
    half(b, w);
    for (uint32_t n : {format, at, 1u, 2u, 1u, 1u, 0u, 0u}) word(b, n);
    half(b, uint32_t(colors.size()));
    half(b, 0);
    word(b, pfmt);
    word(b, pdata);
    for (uint32_t c : colors) half(b, c);
    b.insert(b.end(), data.begin(), data.end());
    return b;
}

// A full block, starting with `head`, the rest zero.
static Bytes block(Bytes head, size_t n = 32) { head.resize(n); return head; }

static bool pixels(const Bytes& file, const Bytes& want) {
    std::vector<Texture> t;
    if (!textures_read(file, t) || t.size() != 1) return false;
    return t[0].wrap_s == 1 && t[0].wrap_t == 2 && t[0].rgba == want;
}

// Cut at every length: refused, and `out` untouched. Each cut is its own buffer for ASan.
static bool truncated(const Bytes& file) {
    for (size_t n = 0; n < file.size(); ++n) {
        std::vector<Texture> t(3);
        if (textures_read(Bytes(file.begin(), file.begin() + n), t) || t.size() != 3) return false;
    }
    return true;
}

static bool refused(Bytes file, size_t at, uint32_t n) {
    set_be(file, at, n);
    std::vector<Texture> t(3);
    return !textures_read(file, t) && t.size() == 3;
}

int main() {
    const Bytes i4 = tpl(2, 1, 0, block({0x3F}));
    CHECK(pixels(i4, {51,51,51,51, 255,255,255,255}));
    const Bytes i8 = tpl(2, 1, 1, block({7, 200}));
    CHECK(pixels(i8, {7,7,7,7, 200,200,200,200}));
    const Bytes ia4 = tpl(1, 1, 2, block({0xA5}));
    CHECK(pixels(ia4, {0x55,0x55,0x55,0xAA}));
    const Bytes ia8 = tpl(1, 1, 3, block({9, 100}));
    CHECK(pixels(ia8, {100,100,100,9}));
    const Bytes r565 = tpl(2, 1, 4, block({0xF8,0x00, 0x04,0x10}));
    CHECK(pixels(r565, {255,0,0,255, 0,130,132,255}));
    const Bytes r5a3 = tpl(2, 1, 5, block({0xFC,0x01, 0x5F,0x21}));
    CHECK(pixels(r5a3, {255,0,8,255, 255,34,17,182}));

    Bytes rgba = block({4, 1}, 64);
    rgba[32] = 2;
    rgba[33] = 3;
    const Bytes r8 = tpl(1, 1, 6, rgba);
    CHECK(pixels(r8, {1,2,3,4}));

    const std::vector<uint32_t> colors{0x801F, 0xFC00};
    const Bytes ci4 = tpl(3, 1, 8, block({0x10, 0x50}), colors);
    CHECK(pixels(ci4, {255,0,0,255, 0,0,255,255, 255,0,255,255}));
    const Bytes ci8 = tpl(2, 1, 9, block({1, 2}), colors);
    CHECK(pixels(ci8, {255,0,0,255, 255,0,255,255}));
    CHECK(pixels(tpl(1, 1, 9, block({0}), {0x0710}, 0), {0x10,0x10,0x10,0x07}));
    CHECK(pixels(tpl(1, 1, 9, block({0}), {0x07E0}, 1), {0,255,0,255}));
    CHECK(pixels(tpl(1, 1, 9, block({0})), {255,0,255,255}));   // no palette
    const Bytes ci14 = tpl(2, 1, 10, block({0xC0,0x01, 0x3F,0xFF}), colors);
    CHECK(pixels(ci14, {255,0,0,255, 255,0,255,255}));

    // CMPR: indices 0 1 2 3 in the first row, four colours then three colours.
    const Bytes cm = tpl(8, 1, 14, block({0xF8,0x00, 0x00,0x1F, 0x1B,0,0,0,
                                          0x00,0x1F, 0xF8,0x00, 0x1B,0,0,0}));
    CHECK(pixels(cm, {255,0,0,255, 0,0,255,255, 170,0,85,255, 85,0,170,255,
                      0,0,255,255, 255,0,0,255, 127,0,127,255, 0,0,0,0}));

    // Rows and block order
    Bytes two(64, 0);
    two[0] = 1;
    two[8] = 2;
    two[32] = 3;
    std::vector<Texture> t;
    CHECK(textures_read(tpl(9, 2, 1, two), t));
    CHECK(t[0].width == 9 && t[0].height == 2 && t[0].rgba.size() == 72);
    CHECK(t[0].rgba[0] == 1 && t[0].rgba[9*4] == 2 && t[0].rgba[8*4] == 3);

    CHECK(textures_read(tpl(4, 4, 7, {}), t));   // unknown format
    CHECK(t.size() == 1 && t[0].width == 4 && t[0].rgba.empty());
    CHECK(textures_read(tpl(0, 0, 1, {}), t));
    CHECK(t[0].rgba.empty());

    for (const Bytes* f : {&i4, &i8, &ia4, &ia8, &r565, &r5a3, &r8, &ci4, &ci8, &ci14, &cm})
        CHECK(truncated(*f));

    CHECK(refused(i8, 0, 0x0020AF31));
    for (uint32_t n : {2u + 100, 4097u, 0x20000000u, 0xFFFFFFFFu}) CHECK(refused(i8, 4, n));
    for (size_t at : {8, 0x0C, 0x1C})   // table, image header, data offsets
        for (uint32_t n : {uint32_t(i8.size()), 0xFFFFFFF0u, 0xFFFFFFFFu}) CHECK(refused(i8, at, n));
    CHECK(refused(i8, 0x14, 1025u << 16 | 1));
    CHECK(refused(i8, 0x14, 1u << 16 | 1025));
    CHECK(refused(i8, 0x14, 0xFFFFFFFF));
    for (size_t at : {0x10, 0x40})      // palette header, palette data offsets
        for (uint32_t n : {0x7FFFFFFFu, 0xFFFFFFFFu}) CHECK(refused(ci8, at, n));
    CHECK(refused(ci8, 0x38, 0xFFFF0000));   // entry count
    CHECK(refused(ci8, 0x3C, 3));            // palette format

    // Many headers sharing one large image stop at the total size limit.
    Bytes many;
    for (uint32_t n : {0x0020AF30u, 4096u, 0x0Cu}) word(many, n);
    const uint32_t head = 0x0C + 8 * 4096;
    for (int i = 0; i < 4096; ++i) { word(many, head); word(many, 0); }
    word(many, 1024u << 16 | 1024);
    for (uint32_t n : {14u, head + 0x24, 0u, 0u, 0u, 0u, 0u, 0u}) word(many, n);
    many.resize(many.size() + 1024 * 1024 / 2);
    CHECK(!textures_read(many, t));

    std::puts("Texture checks passed");
    return 0;
}
