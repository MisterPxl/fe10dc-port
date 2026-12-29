// PNG reader and the face made of a picture, on made-up data. No disc bytes.
#include "formats.hpp"
#include "portrait.hpp"
#include "recipe.hpp"
#include "texture.hpp"
#include "world.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>

using namespace fe10::editor::rd;

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr, "Picture check failed on line %d: %s\n", __LINE__, #test); \
    return 1; \
} } while (false)

// 24 x 20 pixels of `wanted`, written with zlib: every filter in turn, own codes in several chunks, then the fixed codes.
static const char* dynamic =
    "89504e470d0a1a0a0000000d494844520000001800000014080600000097b5fd83000000644944415478dab5945f685b6518c6df343d393df973"
    "927e495ae4d88a2c83397740abc43f2b1ce7458d0eb5816d62b629987a510d451dc1ce8b18058d17511bff0466146235174b2fa2920b73b14c09"
    "cc20d4427ad15de4261709b842098c1268468f4f9aaf3681ae49ba94970000006449444154e064172f4f7e3cf9c879f37ccf2122d24592b66462"
    "9b6e529af79267fd10a98da3e4ad3d4c5af571f2ad69e4af4c5160f9790a964f51a87496c2c5d7285298a558fe2d5ac8bd4b97b2115acc7c444b"
    "e938e5535fd295e437742df13dadc40d469274d1d0608ad16800000064494441546a8b06a57d3774003f40468342c6813a198d2d320e8205b009"
    "2c8287c012d80cb680ad601b5806dbc10ef03098819d6017d80d1e018f824dc4a2c2406b5b3012063ae8c14005b00035814d50112c4287c04350"
    "092c41cd6033d402b640ad602bd406b6b5d546f91e0000006449444154b607bb1b306c003562067fef6ed137ace7f37ff3c94eaa3e2278b6c6cc"
    "daa6c7ee6d3ee892d627eea1c613e34aeda943acfacc91f0da0b6aa8727a22b67ceeb1483938e92fbd71c2577c7b2a58983f19c8bf3f7d25f7f1"
    "e97cf6d3c04ae6ab57afa553331530c379000000644944415497528bb30bc9cb734b899f2e2cc6f1ec5e5d34496dd1546fefafe1f6fff179c82d"
    "fe17ed86dc0947ea09196a967a4286ca524fc85026f5840c1d91ba21cbf440541018025578a02ac2f4623484e9c35c44987f6256116615534798"
    "1b3c500469f5234c9c0ac10f050000006449444154b7e1bc8cf332cedb71de7e755b70947743ee6cc0f8068c6fc0fa3790d86df476beb2a3344e"
    "01fdb039b875cce5db7c64dcdf7cf24864fdc444ace19b0cd55e9c0a57cf4cb3b5f301a5323343cb6fce49e577e6bda58b1f6ac568dc538825d5"
    "fc67e91bb922f504560000006449444154afb337b3dfe6af677e28d6d2d9b29cfab9329afcb57a2b71b521c40df75350172d68debfa3b5fb39d7"
    "3ed85f39d0ef69b28abf48ebde6361759f26c3b7c0b7c2b7adeed364f84ef82ef8eed5bd26bb498b761bca7843377843196fe86ea08c377463a7"
    "a11010e93b0000006449444154820c96a1f60806eaf802031d9edb161250069ff535b9ce9bdcb9a68c6f20f10d187f1749fc9ab2ee069dabba33"
    "ca1e77aea9bce7934a31fd517b64ebf87878f36935d47c7632b83e7d32d07829e0afbd32ebabbe3eafad8562deca85a4bafc5ec653fe20e02a85"
    "170000006449444154af943e29b1e2e715a990ac51febbe668ee475dce2ec942e697b15be9c2b19ba9df8edf48fef15c2df1d7cbd7e386876841"
    "171d68de1dcfdf07fa77bfc9637426da0db4ce5fb90a0fb4ce5fb90a0f146c07db533c50f0701463e181829df09df8be0bec02689dcef0000000"
    "1649444154bba9b7c977b041e7891df7f56fe0ecd77f00a0bb2f45d2d166570000000049454e44ae426082";
static const char* fixed =
    "89504e470d0a1a0a0000000d494844520000001800000014080600000097b5fd83000003d949444154780163606060f8cfcec0f98b8f41e8ab28"
    "83f407190695d7ca0cbacfb418cc1e1a32d8dfb160f0b86ecf1078c98d21eaac2f43f28910869cc3d10ca5fb9218ea766632b46f296098b0be9c"
    "61e6aa3a86454b5b19562fe861d8327b32c3de69b3188e4d5cc870be87919981f33f3be3f7dfec8cd2bf694133012d606066946660667acac0cc"
    "fc9d819905c86705f2d9807c76209f03c8e704f2b9807c6e209f07c8e705f2f9807c7e205f00c81704f285807c61205f04c81705f2c5807c7120"
    "9f8d41a88195e9fb3f5666062006d22c2a400ca459817c5620cd06e4b3016976209f1d487300f91c409a13c8e704d25c403e1790e606f2b98134"
    "0f90cf03a479817cdeefff58203e1002fa0048330331cb41882f50b010129b3479067e06ddff62ac2abf64b9ecbfaaf09b7dd016e17c6d24c9f0"
    "cc524efaa183b2d01d778dd2eb7eba3997428ddacfc698d79d48b6093c9ce5e8b1afd02d79678577d496fa80bdebdb42b7acea8d3abf744afcb1"
    "05b35366ce5e943961dacabcd51337142fea01baddec3f3b1be76f76b6a7bfb1d3a5bf29918746f2776810c1221914399c48910ca4b938912219"
    "48f3712245329016e2448a64202dc60989643e06cd0656562160844a43235417189966406c0f8c4c0f20ae0446e62920be0c8ccc3b40fc141899"
    "efa0110a8c489e40606402f5f302f5f301f5f301f5f303f5f3efffc72a700216c9201f08417d2004f58110aa0f388570d0b8e4a5c134831c43d4"
    "7f55aee45f3a221e5f8de5023f5869d4bd76346a7fe66193f3d0dfadf44e5880d0f5d828e94b29290c67b3f3384f1455981dae6cb2dfd7d0a3b2"
    "b37d9aee96be05afd64f5df579d59c2d37962edef770c1aa137cb3375e129fb6e3ce9f89fb9fb1f6302a3224ff67e706e63c38b6ff8dca5fff1b"
    "bffc79bcf2483959171844f69074cc7a194b4e06ca7303e57980f2bc97b1e464a0bc30505e04282f7a1991934519ec1b203954089a43df4173a8"
    "103487c22254089a43df8173282b1f90cf07a4f9eb8018480b4c0262202d98f78f7522901602ca0ba1e4e4a7d09c0c4aa642501f70427d20042d"
    "8b38a1c95408e2035052056369041f944cf910f20cba0cedff4df8eb7e59cb957e75d2cdf9e06993fc3ac03bea597854e0c3b84c8f3ba915f6d7"
    "73dacd2e154fd33d5bb554e544e316e9c31d8785f6f55fe2dc39ed21c396b91fc4d72ff9cfb76a351febd24db27f16ecd4f93cfb80f5ab69c7bd"
    "1e4e3c1779a387d18061c27f760160ce231bbfc42b4ffb9c2ccb10d60089d0a7d022571a1aa14fa145ae343442817c7e209f7f363442817cc106"
    "20e6864628902f0c941706aa1701f245807c5106e49c4c860f402e169047f581302a0d00a0bb2f45eaca52680000000049454e44ae426082";

// What moves over a portrait: the sheet, its place, the pose and the rhythm.
static int check_moving() {
    auto blank = [](int width, int height) { return Picture{width, height, Bytes(size_t(width)*size_t(height)*4, 255)}; };
    auto dot = [](Picture& p, int x, int y, int r, int g, int b) {
        const uint8_t to[4]{uint8_t(r), uint8_t(g), uint8_t(b), 255};
        std::copy(to, to + 4, &p.rgba[(size_t(y)*size_t(p.width) + size_t(x))*4]);
    };
    auto still = blank(96, 80);
    for (int y = 0; y < 80; ++y) for (int x = 0; x < 96; ++x) dot(still, x, y, x*2, y*3, (x*7 + y*13) % 251);
    // Six frames of 20 x 8: the third is the portrait itself at 31, 47.
    auto sheet = blank(20, 48);
    for (int y = 0; y < 48; ++y) for (int x = 0; x < 20; ++x) dot(sheet, x, y, y < 24 && y >= 16 ? (31 + x)*2 : 9*(y/8), y < 24 && y >= 16 ? (47 + y - 16)*3 : 200, y < 24 && y >= 16 ? ((31 + x)*7 + (47 + y - 16)*13) % 251 : 40);
    Moving mouth, eyes;
    CHECK(cut(sheet, 6, still, {0, 0}, mouth).empty() && mouth.frames.size() == 6 && mouth.frames[0].width == 20 && mouth.frames[0].height == 8);
    CHECK(place_of(mouth.frames, still, true).x == 31 && place_of(mouth.frames, still, true).y == 47);
    CHECK(cut(sheet, 6, still, {76, 72}, mouth).empty() && !cut(sheet, 6, still, {77, 72}, mouth).empty() && !cut(sheet, 6, still, {0, 73}, mouth).empty() && !cut(sheet, 6, still, {-1, 0}, mouth).empty());
    CHECK(cut(sheet, 5, still, {0, 0}, mouth).find("5 frames") == 0 && !cut(blank(4, 2), 3, still, {0, 0}, mouth).empty() && !cut(blank(97, 3), 3, still, {0, 0}, mouth).empty());
    // Nothing alike, or all alike: a likely place, the eyes above the mouth. Too large: the corner.
    const std::vector<Picture> white{blank(20, 8)};
    const auto low = place_of(white, still, true), high = place_of(white, still, false), same = place_of(white, blank(96, 80), true);
    CHECK(low.x == 38 && high.x == 38 && high.y < low.y && low.y + 8 < 80 && same.x == low.x && same.y == low.y);
    CHECK(place_of(white, blank(10, 80), true).x == 0);
    // Only the pixels of the frame change, and clear ones do not.
    auto parts = blank(2, 6);
    for (int y = 0; y < 6; ++y) for (int x = 0; x < 2; ++x) dot(parts, x, y, 10 + y/2, 0, 0);
    parts.rgba[3] = 0;
    CHECK(cut(parts, 3, still, {5, 6}, eyes).empty());
    const auto open = posed(still, {}, eyes, {2, 0}), closed = posed(still, {}, eyes, {2, 2});
    auto red = [](const Picture& p, int x, int y) { return int(p.rgba[(size_t(y)*size_t(p.width) + size_t(x))*4]); };
    CHECK(red(open, 5, 6) == 10 && red(open, 6, 6) == 10 && red(open, 7, 6) == 14 && red(closed, 5, 6) == 12);
    CHECK(posed(still, {}, {}, {5, 2}).rgba == still.rgba);
    // Ten seconds: every mouth while it speaks, only the closed one when it does not, and the eyes close now and then.
    Acting acting;
    int mouths[6] = {}, lids[3] = {}, blinks = 0, before = 0;
    for (int i = 0; i < 6000; ++i) {
        const auto pose = acting.step(true, false);
        ++mouths[pose.mouth], ++lids[pose.eyes];
        CHECK(std::abs(pose.eyes - before) <= 1); // never without the half open one
        blinks += pose.eyes == 2 && before == 1;
        before = pose.eyes;
    }
    CHECK(mouths[0] > 400 && mouths[1] > 800 && mouths[2] > 1500 && !mouths[3] && !mouths[4] && !mouths[5]);
    CHECK(lids[0] > 5000 && blinks > 8 && blinks < 60);
    for (int i = 0; i < 100; ++i) CHECK(acting.step(false, false).mouth == 2 && acting.step(false, true).mouth == 5);
    return 0;
}

static Bytes wanted() {
    Bytes out;
    for (int y = 0; y < 20; ++y) for (int x = 0; x < 24; ++x)
        for (int v : {x*7 + y*3, x*y, (x ^ y)*9, 255 - x*5}) out.push_back(uint8_t(v));
    return out;
}

static Bytes hex(const char* text) {
    Bytes out;
    auto digit = [](char c) { return c <= '9' ? c - '0' : c - 'a' + 10; };
    for (; *text; text += 2) out.push_back(uint8_t(digit(text[0])*16 + digit(text[1])));
    return out;
}

// Rows with their filter byte, stored without compression. The reader does not look at the checksums.
static Bytes png(int w, int h, int depth, int kind, const Bytes& rows, const Bytes& palette = {}, const Bytes& clear = {}) {
    Bytes out{0x89, 'P', 'N', 'G', 13, 10, 26, 10};
    auto chunk = [&](const char* name, const Bytes& data) {
        word(out, uint32_t(data.size()));
        out.insert(out.end(), name, name + 4);
        out.insert(out.end(), data.begin(), data.end());
        word(out, 0);
    };
    Bytes head;
    word(head, uint32_t(w));
    word(head, uint32_t(h));
    for (int v : {depth, kind, 0, 0, 0}) head.push_back(uint8_t(v));
    chunk("IHDR", head);
    if (!palette.empty()) chunk("PLTE", palette);
    if (!clear.empty()) chunk("tRNS", clear);
    const auto n = rows.size();
    Bytes data{0x78, 0x01, 1, uint8_t(n), uint8_t(n >> 8), uint8_t(~n), uint8_t(~n >> 8)};
    data.insert(data.end(), rows.begin(), rows.end());
    word(data, 0);
    chunk("IDAT", data);
    chunk("IEND", {});
    return out;
}

// LZ10 without a match: quick to write.
static Bytes stored(const Bytes& data) {
    Bytes out{0x10, uint8_t(data.size()), uint8_t(data.size() >> 8), uint8_t(data.size() >> 16)};
    for (size_t i = 0; i < data.size(); ++i) {
        if (i%8 == 0) out.push_back(0);
        out.push_back(data[i]);
    }
    return out;
}

static bool reads(const Bytes& file, const Bytes& rgba) {
    Picture p;
    return png_read(file, p).empty() && p.rgba == rgba;
}
static bool refused(const Bytes& file) {
    Picture p{1, 1, {9, 9, 9, 9}};
    return !png_read(file, p).empty() && p.width == 1 && p.rgba.size() == 4;
}
template <class T> static const uint8_t* at(const T& p, int x, int y) { return &p.rgba[(size_t(y)*size_t(p.width) + size_t(x))*4]; }

// A battle model out of a recipe: made-up files of a disc, and changes to them.
static int recipes() {
    const auto number = [](Bytes& b, uint32_t v, int bytes) { while (bytes) b.push_back(uint8_t(v >> 8*--bytes)); };
    const auto real = [&](Bytes& b, float f) { uint32_t v; std::memcpy(&v, &f, 4); number(b, v, 4); };
    const auto text = [&](Bytes& b, const string& s) { number(b, uint32_t(s.size()), 1), b.insert(b.end(), s.begin(), s.end()); };
    const auto crc = [](const Bytes& b) {
        uint32_t c = ~0u;
        for (uint8_t x : b) { c ^= x; for (int i = 0; i < 8; ++i) c = c & 1 ? 0xedb88320u ^ (c >> 1) : c >> 1; }
        return ~c;
    };
    Bytes body;
    for (int i = 0; i < 40; ++i) body.push_back(uint8_t(7*i));
    const Pack pack{{"body.gs", body}, {"skeleton.g", {1, 2, 3}}};
    // Two pictures of 8 x 8 in CMPR, with a smaller size: white, and black.
    Bytes tpl;
    for (uint32_t n : {0x0020af30u, 2u, 12u, 0x20u, 0u, 0x50u, 0u}) number(tpl, n, 4);
    tpl.resize(0x20);
    for (uint32_t data : {0x80u, 0xc0u}) {
        const size_t at = tpl.size();
        number(tpl, 8 << 16 | 8, 4), number(tpl, 14, 4), number(tpl, data, 4);
        tpl.resize(at + 0x30);
        tpl[at + 34] = 1;
    }
    for (uint32_t two : {0xffff0000u, 0u}) for (int i = 0; i < 8; ++i) number(tpl, two, 4), number(tpl, 0, 4);
    std::map<string, Bytes> files{{"zu/hero/pack.cmp", lz10_write(pack_write(pack))}, {"zu/hero/hero.tpl", tpl}};
    const Disc disc = [&](const string& path, Bytes& out) { return files.count(path) ? out = files[path], true : false; };
    std::vector<Texture> before;
    CHECK(textures_read(tpl, before) && before.size() == 2 && before[0].rgba[0] == 255 && before[1].rgba[0] == 0);

    Bytes b{'F', 'E', '1', '0', 'M', 'D', 'L', '1', 2};
    text(b, "zu/hero/pack.cmp"), number(b, uint32_t(body.size()), 4), number(b, crc(body), 4);
    text(b, "zu/hero/hero.tpl"), number(b, uint32_t(tpl.size()), 4), number(b, crc(tpl), 4);
    const size_t head = b.size();
    number(b, 16, 4), number(b, 3, 4);
    number(b, 0, 1), number(b, 0, 1), number(b, 4, 4), number(b, 10, 4);              // bytes 4 to 13
    number(b, 1, 1), number(b, 2, 4), number(b, 0xabcd, 2);                           // two new ones
    number(b, 2, 1), number(b, 0, 1), number(b, 0, 4), number(b, 4, 4), number(b, 0x01ff0000, 4); // 0 7 14 21 and so much
    number(b, 2, 4), number(b, 3, 2);                                                 // the second picture as RGB565; three layers
    number(b, 0, 1), number(b, 0, 1), number(b, 2, 4), number(b, 31, 2), number(b, 255, 1), number(b, 31, 2), number(b, 0, 1);
    number(b, 1, 1), number(b, 0, 1), real(b, .5f), real(b, 0), real(b, 0), number(b, 2, 1); // upper half: white times .5
    real(b, 0), number(b, 0, 3), real(b, 1), number(b, 0xff0000, 3);
    number(b, 1, 1), number(b, 3, 1), number(b, 1, 4), number(b, 63, 2), number(b, 255, 1), number(b, 0x00ff00, 3); // green
    number(b, 1, 1), number(b, 1, 1), number(b, 1, 4), number(b, 63, 2), number(b, 255, 1); // half as bright
    for (int i = 0; i < 3; ++i) real(b, .5f);

    Recipe recipe;
    BattleModel model;
    bool other = true;
    CHECK(recipe_read(lz10_write(b), recipe) && recipe.folder() == "zu/hero" && recipe.sources.size() == 2);
    CHECK(make_model(recipe, disc, model, other).empty() && !other);
    Bytes raw;
    Pack made;
    CHECK(lz10_read(model.pack, raw) && pack_read(raw, made) && made.size() == 2 && made[1].data == pack[1].data);
    CHECK((made[0].data == Bytes{28, 35, 42, 49, 56, 63, 70, 77, 84, 91, 0xab, 0xcd, 1, 6, 14, 21}));
    std::vector<Texture> now;
    CHECK(textures_read(model.pictures, now) && now.size() == 2);
    const auto pixel = [&](int picture, int i) { auto* c = &now[size_t(picture)].rgba[size_t(i)*4]; return c[0] << 16 | c[1] << 8 | c[2]; };
    CHECK(std::abs((pixel(0, 0) >> 16) - 128) < 8 && !(pixel(0, 0) & 0xffff) && pixel(0, 63) == 0xffffff);
    CHECK(std::abs((pixel(1, 5) >> 8 & 255) - 128) < 4 && !(pixel(1, 5) & 0xff00ff));
    std::vector<PackedTexture> packed;
    CHECK(packed_read(model.pictures, packed) && packed[0].head[7] == 14 && packed[1].head[7] == 4);

    RecipeParts parts; // what the packager compares
    CHECK(recipe_parts(recipe, disc, parts) && parts.own == (Bytes{0xab, 0xcd}) && parts.drawn.empty() && parts.disc.size() == 3);
    // Another disc: the reason says so. A missing file, and bytes that make no sense, are errors of another kind.
    files["zu/hero/hero.tpl"].back() ^= 1;
    CHECK(!make_model(recipe, disc, model, other).empty() && other);
    files["zu/hero/hero.tpl"] = tpl;
    files.erase("zu/hero/pack.cmp");
    CHECK(make_model(recipe, disc, model, other) == "your disc has no zu/hero/pack.cmp" && !other);
    files["zu/hero/pack.cmp"] = lz10_write(pack_write(pack));
    for (size_t n = head; n < b.size(); ++n) {
        Recipe cut;
        CHECK(recipe_read(lz10_write(Bytes(b.begin(), b.begin() + long(n))), cut) && !make_model(cut, disc, model, other).empty() && !other);
        CHECK(!recipe_parts(cut, disc, parts));
    }
    for (size_t n = 0; n < head; ++n) CHECK(!recipe_read(lz10_write(Bytes(b.begin(), b.begin() + long(n))), recipe) || n == head);
    for (size_t n = head; n < b.size(); ++n) for (int bit : {0, 7}) { // any answer, no crash
        auto broken = recipe;
        broken.steps[n - head] ^= uint8_t(1 << bit);
        make_model(broken, disc, model, other);
        recipe_parts(broken, disc, parts);
    }
    for (const char* path : {"zu/hero/../x.tpl", "Mess/e_common.m", "/zu/hero/hero.tpl", "zu/hero.tpl", "zu/hero/a/b.tpl"}) {
        Bytes bad{'F', 'E', '1', '0', 'M', 'D', 'L', '1', 2};
        text(bad, "zu/hero/pack.cmp"), bad.resize(bad.size() + 8), text(bad, path), bad.resize(bad.size() + 8);
        CHECK(!recipe_read(lz10_write(bad), recipe));
    }
    return 0;
}

int main() {
    if (check_moving() || recipes()) return 1;
    for (auto* text : {dynamic, fixed}) {
        const auto file = hex(text);
        CHECK(reads(file, wanted()));
        // Cut at every length, each in its own buffer for ASan. Then one bit wrong: any answer, but no crash.
        for (size_t n = 0; n < file.size(); ++n) CHECK(refused(Bytes(file.begin(), file.begin() + std::ptrdiff_t(n))));
        for (size_t i = 0; i < file.size()*8; ++i) {
            auto broken = file;
            broken[i/8] ^= uint8_t(1 << i%8);
            Picture p;
            if (png_read(broken, p).empty()) CHECK(p.rgba.size() == size_t(p.width)*size_t(p.height)*4);
        }
    }
    // The kinds of pixels.
    CHECK(reads(png(3, 1, 8, 2, {0, 1,2,3, 4,5,6, 7,8,9}, {}, {0,4, 0,5, 0,6}), {1,2,3,255, 4,5,6,0, 7,8,9,255}));
    CHECK(reads(png(3, 1, 4, 3, {0, 0x20, 0x10}, {1,2,3, 4,5,6, 7,8,9}, {0, 128}), {7,8,9,255, 1,2,3,0, 4,5,6,128}));
    CHECK(reads(png(9, 1, 1, 0, {0, 0xA0, 0x80}), {255,255,255,255, 0,0,0,255, 255,255,255,255, 0,0,0,255, 0,0,0,255,
                                                  0,0,0,255, 0,0,0,255, 0,0,0,255, 255,255,255,255}));
    CHECK(reads(png(2, 1, 2, 0, {0, 0x60}, {}, {0, 2}), {85,85,85,255, 170,170,170,0}));
    CHECK(reads(png(1, 2, 16, 4, {0, 10,99,20,99, 2, 1,0,2,0}), {10,10,10,20, 11,11,11,22}));
    // What it refuses.
    CHECK(refused({}) && refused(png(3, 1, 4, 3, {0, 0x30, 0}, {1,2,3, 4,5,6, 7,8,9}))); // a colour past the palette
    CHECK(refused(png(1, 1, 8, 3, {0, 0})) && refused(png(1, 1, 4, 2, {0, 0, 0})) && refused(png(1, 1, 8, 0, {5, 0})));
    CHECK(refused(png(1, 1, 8, 0, {0})) && refused(png(1, 1, 8, 0, {0, 0, 0}))); // too little and too much
    CHECK(refused(png(0, 1, 8, 0, {0})) && refused(png(largest_png + 1, 1, 8, 0, {0})));
    auto woven = png(1, 1, 8, 0, {0, 0});
    woven[28] = 1;
    CHECK(refused(woven));

    // A small picture grows with sharp pixels and stands on the bottom edge: 4 x 4, half red, half clear.
    Picture small{4, 4, Bytes(64)};
    for (int y = 0; y < 4; ++y) for (int x = 0; x < 2; ++x) small.rgba[size_t(y*4 + x)*4] = small.rgba[size_t(y*4 + x)*4 + 3] = 255;
    auto big = stand(small, face_width, face_height);
    CHECK(at(big, 31, 64)[3] == 0 && at(big, 32, 0)[3] == 255 && at(big, 95, 127)[0] == 255 && at(big, 96, 64)[3] == 0);
    auto narrow = stand(small, face_width, face_height, true);
    CHECK(at(narrow, 45, 0)[3] == 0 && at(narrow, 47, 0)[3] == 255 && at(narrow, 95, 0)[3] == 255 && at(narrow, 96, 0)[3] == 0);
    CHECK(at(narrow, 46, 0)[3] > 0 && at(narrow, 46, 0)[3] < 255 && at(narrow, 46, 0)[0] == 255); // no dark edge
    Picture flat{400, 100, Bytes(400*100*4, 200)};
    big = stand(flat, face_width, face_height);
    CHECK(at(big, 0, 79)[3] == 0 && at(big, 0, 80)[3] == 200 && at(big, 191, 127)[0] == 200);
    // One of the right size stays as it is.
    Picture exact{face_width, face_height, Bytes(size_t(face_width*face_height)*4)};
    for (size_t i = 0; i < exact.rgba.size(); ++i) exact.rgba[i] = i%4 == 3 ? 255 : uint8_t(i*31 >> 3);
    CHECK(stand(exact, face_width, face_height).rgba == exact.rgba);

    Bytes raw;
    std::vector<Texture> images;
    CHECK(lz10_read(face_file(exact, false), raw) && textures_read(raw, images) && images.size() == 3);
    CHECK(images[0].width == face_width && images[0].height == face_height && images[1].rgba == images[0].rgba);
    for (size_t i = 0; i < 3; ++i) { // the headers end before the data, with one mip level
        const uint32_t head = be(raw, 12 + 8*i);
        CHECK(be(raw, head + 0x20) == 0 && head + 0x24 <= be(raw, head + 8) && be(raw, head + 8) % 32 == 0);
    }
    // 256 colours of 5 bits a channel: close, never far.
    for (size_t i = 0; i < exact.rgba.size(); ++i) CHECK(std::abs(int(images[0].rgba[i]) - int(exact.rgba[i])) < 48);
    CHECK(images[2].width == face_icon && images[2].height == face_icon);
    const int mean = (at(exact, 32, 0)[0] + at(exact, 33, 0)[0] + at(exact, 32, 1)[0] + at(exact, 33, 1)[0] + 2)/4;
    CHECK(std::abs(int(images[2].rgba[0]) - mean) < 48 && images[2].rgba[3] == 255);
    // Few colours stay exact, and so does what is clear.
    CHECK(lz10_read(face_file(small, false), raw) && textures_read(raw, images) && images[0].rgba == stand(small, face_width, face_height).rgba);
    CHECK(face_file(exact, true) != face_file(exact, false));
    // Eyes and mouth that move. The game draws them behind the portrait, which is open there.
    auto filled = [](int width, int height, uint8_t r, uint8_t g, uint8_t b) {
        Picture p{width, height, {}};
        for (int i = 0; i < width*height; ++i) for (uint8_t v : {r, g, b, uint8_t(255)}) p.rgba.push_back(v);
        return p;
    };
    const auto head = filled(96, 64, 200, 0, 0); // twice as large in the balloon
    const Moving mouth{{filled(9, 5, 0, 200, 0), filled(9, 5, 0, 100, 0), filled(9, 5, 0, 50, 0)}, {40, 40}};
    const Moving eyes{{filled(10, 4, 0, 0, 200), filled(10, 4, 0, 0, 100), filled(10, 4, 0, 0, 50)}, {38, 20}};
    auto moved = face(head, mouth, eyes, false, false);
    CHECK(moved.mouth.x == 80 && moved.mouth.y == 80 && moved.eyes.x == 76 && moved.eyes.y == 40 && moved.icon == 14);
    CHECK(lz10_read(moved.file, raw) && textures_read(raw, images) && images.size() == 15);
    CHECK(images[2].width == 18 && images[2].height == 10 && images[8].width == 20 && images[8].height == 8 && images[14].width == face_icon);
    for (int y = 0; y < face_height; ++y) for (int x = 0; x < face_width; ++x) {
        const bool open = (x >= 80 && x < 98 && y >= 80 && y < 90) || (x >= 76 && x < 96 && y >= 40 && y < 48);
        CHECK((at(images[0], x, y)[3] == 0) == open && (at(images[1], x, y)[3] == 0) == open);
    }
    CHECK(images[14].rgba[(32*64 + 32)*4 + 3] == 255); // the icon is whole
    CHECK(images[2].rgba[1] > 190 && images[3].rgba[1] > 90 && images[3].rgba[1] < 110 && images[8].rgba[2] > 190 && images[8].rgba == images[11].rgba);
    for (uint32_t i = 0; i < 15; ++i) CHECK(be(raw, 12 + i*8 + 4) == be(raw, 16)); // one palette, as on the disc
    moved = face(head, mouth, {}, false, true);
    CHECK(moved.mouth.x > 80 && moved.eyes.x == -1 && moved.icon == 8 && lz10_read(moved.file, raw) && textures_read(raw, images) && images.size() == 9);
    moved = face(head, mouth, eyes, true, false); // 96 x 64 becomes 288 x 192
    CHECK(lz10_read(moved.file, raw) && textures_read(raw, images) && images[0].width == large_width && images[0].height == 192);
    CHECK(moved.mouth.x == 120 && moved.mouth.y == 120 && images[2].width == 27 && images[2].height == 15);

    // A background covers its frame, and what does not fit is cut off.
    Picture striped = filled(4, 1, 255, 0, 0);
    for (int x : {1, 2}) striped.rgba[size_t(x)*4] = 0, striped.rgba[size_t(x)*4 + 2] = 255;
    const auto view = background_file(striped);
    CHECK(textures_read(view, images) && images.size() == 1 && images[0].width == background_width && images[0].height == background_height);
    for (int x : {0, 604}) CHECK(at(images[0], x, 148)[0] == 255 && at(images[0], x, 148)[2] == 0); // 8 pixels are left of the ends
    for (int x : {20, 304, 590}) CHECK(at(images[0], x, 148)[2] == 255 && at(images[0], x, 148)[0] == 0);
    CHECK(view.size() == 0x40 + size_t(background_width)*size_t(background_height)*2);

    // An illustration shows whole, on black.
    CHECK(textures_read(illustration_file(striped), images) && images.size() == 1 && images[0].width == background_width && images[0].height == illustration_height);
    for (int y : {100, 144, 303, 340}) { // 152 of 448 rows, in the middle
        const auto end = at(images[0], 4, y), middle = at(images[0], 304, y);
        const bool there = y > 148 && y < 300;
        CHECK((end[0] == 255) == there && (middle[2] == 255) == there && end[2] == 0);
    }
    CHECK(at(images[0], 4, 224)[0] == 255 && at(images[0], 604, 224)[0] == 255 && at(images[0], 304, 224)[2] == 255);

    // Icons on a sheet of 12 rows of 32 cells, made up: each cell has a colour of its own out of 200, as wide as the one for 16:9.
    for (int across : {icon_side, 18}) {
        const int width = 32*across, height = 12*icon_side;
        auto shade = [](int cell) { return uint16_t(0x8000 | (cell%200)*5); };
        Bytes sheet;
        for (uint32_t n : {0x0020AF30u, 1u, 12u, 32u, 20u, 200u << 16, 2u, 96u}) word(sheet, n);
        sheet.resize(32);
        for (uint32_t n : {uint32_t(height) << 16 | uint32_t(width), 9u, 512u, 0u, 0u, 0u, 0u, 0u, 0u}) word(sheet, n);
        sheet.resize(96);
        for (int i = 0; i < 200; ++i) sheet.push_back(uint8_t(shade(i) >> 8)), sheet.push_back(uint8_t(shade(i)));
        sheet.resize(512);
        for (int y = 0; y < height; y += 4) for (int x = 0; x < width; x += 8) for (int i = 0; i < 32; ++i)
            sheet.push_back(uint8_t(((y + i/8)/icon_side*32 + (x + i%8)/across)%200));
        const auto plain = stored(sheet);
        auto drawn = [&](const std::map<int, Picture>& icons, Texture& out) {
            auto file = plain;
            const bool good = draw_icons(file, icons) && lz10_read(file, raw) && textures_read(raw, images) && images.size() == 1;
            if (good) out = images[0];
            return good;
        };
        Texture before, after;
        CHECK(drawn({}, before) && before.width == width && before.height == height);
        // Few colours stay exact, in their own cells only: number 0 is the first of the fifth row, 255 the last one.
        Picture square{icon_side, icon_side, Bytes(size_t(icon_side*icon_side)*4)};
        for (size_t i = 0; i < square.rgba.size(); ++i) square.rgba[i] = i%4 == 1 || i%4 == 2 ? 0 : 255;
        CHECK(drawn({{0, square}, {255, square}}, after));
        for (int y = 0; y < height; ++y) for (int x = 0; x < width; ++x) {
            const int cell = y/icon_side*32 + x/across;
            const uint8_t* p = &after.rgba[size_t(y*width + x)*4];
            if (cell == 128 || cell == 383) CHECK(p[0] == 255 && p[1] == 0 && p[2] == 0 && p[3] == 255);
            else CHECK(std::equal(p, p + 4, &before.rgba[size_t(y*width + x)*4]));
        }
        // Far more colours than the 56 left: close ones, and the other cells still do not change.
        Picture rich{96, 96, Bytes(96*96*4, 255)};
        for (int y = 0; y < 96; ++y) for (int x = 0; x < 96; ++x)
            rich.rgba[size_t(y*96 + x)*4] = uint8_t(x*255/95), rich.rgba[size_t(y*96 + x)*4 + 1] = uint8_t(y*255/95);
        CHECK(drawn({{40, rich}}, after));
        double far = 0;
        for (int y = 0; y < height; ++y) for (int x = 0; x < width; ++x) {
            const uint8_t* p = &after.rgba[size_t(y*width + x)*4];
            if (y/icon_side*32 + x/across != 168) CHECK(std::equal(p, p + 4, &before.rgba[size_t(y*width + x)*4]));
            else far += std::abs(p[0] - (x%across + .5)*255/across) + std::abs(p[1] - (y%icon_side + .5)*255/icon_side) + std::abs(p[2] - 255);
        }
        CHECK(far/(across*icon_side) < 40);
        // A long picture is centred, with clear bands.
        Picture band{48, 12, Bytes(48*12*4, 255)};
        CHECK(drawn({{1, band}}, after));
        auto alpha = [&](int y) { return after.rgba[size_t((4*icon_side + y)*width + across + across/2)*4 + 3]; };
        CHECK(alpha(8) == 0 && alpha(9) == 255 && alpha(14) == 255 && alpha(15) == 0);
        auto refused_icons = [&](Bytes file, int number) { return !draw_icons(file, {{number, square}}); };
        CHECK(refused_icons(plain, 256) && refused_icons(plain, -1) && refused_icons({}, 0));
        for (size_t n = 0; n < 512; n += 7) CHECK(refused_icons(stored(Bytes(sheet.begin(), sheet.begin() + std::ptrdiff_t(n))), 0));
        if (across != icon_side) continue;
        for (size_t i = 0; i < 44; ++i) for (uint8_t v : {0, 255}) { // the fields it reads: any answer, but no crash
            if (sheet[i] == v) continue;
            auto broken = sheet;
            broken[i] = v;
            broken = stored(broken);
            draw_icons(broken, {{0, square}});
        }
    }
    { // World maps: the texture, the camera and the routes.
        const auto sea = world_of("sea.png", 0, 480, 320), tall = world_of("tall.png", 1, 100, 400), disc = world_of("tellius", 2, 0, 0);
        CHECK(sea.across == 1024 && sea.down == 680 && tall.across == 256 && tall.down == 1024 && disc.width == 1024 && disc.down == 760);
        CHECK(sea.gid != tall.gid && sea.file != tall.file && sea.gid != disc.gid && tall.gid != disc.gid && sea.file != disc.file && tall.file != disc.file);
        CHECK(world_of("small.png", 0, 24, 16).across == 96); // no more than four times as large
        Picture red{480, 320, Bytes(480*320*4, 255)};
        for (size_t i = 0; i < red.rgba.size(); ++i) if (i%4 == 1 || i%4 == 2) red.rgba[i] = 0;
        Bytes raw;
        std::vector<Texture> images;
        for (bool wide : {false, true}) {
            CHECK(lz10_read(world_file(red, sea, wide), raw) && textures_read(raw, images) && images.size() == 1);
            CHECK(images[0].width == 1024 && images[0].height == 680);
            auto shade = [&](int x) { return images[0].rgba[size_t(340*1024 + x)*4]; };
            CHECK(shade(512) == 255 && shade(130) == 255 && (shade(60) == 255) == !wide && (shade(960) == 255) == !wide); // squeezed towards the middle
        }
        const auto all = camera(sea, {}), near = camera(sea, fe10::campaign::View{{0, 0}, 32}), far = camera(sea, fe10::campaign::View{{479, 319}, 32}), whole = camera(sea, fe10::campaign::View{{0, 0}, 320});
        CHECK(all.x == 512 && all.y == 340 && all.scale == int(std::round(608/(1024*0.7638191)*10000)));
        CHECK(near.scale == int(std::round(448/68.0*10000)) && near.y == 34 && near.x > 34 && near.x < 70 && far.x == 1024 - near.x && far.y == 680 - near.y); // stays on the picture
        CHECK(whole.x == 512 && whole.y == 340 && near.scale > closest_view);
        const auto curve = route_curve("own_1_0", {{{0, 0}, {240, 160}, {479, 0}}, "blue"}, sea);
        CHECK(curve.file.size() == 0x30 + 3*24 && curve.file[4] == 'o' && curve.file[0x1f] == curve.frames && curve.file[0x23] == 3 && curve.file[0x2b] == 2);
        auto number = [&](size_t at) {
            const uint32_t bits = uint32_t(curve.file[at]) << 24 | uint32_t(curve.file[at+1]) << 16 | uint32_t(curve.file[at+2]) << 8 | curve.file[at+3];
            float f;
            std::memcpy(&f, &bits, 4);
            return f;
        };
        CHECK(number(0x30) == 0 && number(0x48) == 304 && number(0x4c) == 224 && number(0x3c) == 304); // 608 x 448 for the whole picture
    }
    std::puts("Picture checks passed.");
}
