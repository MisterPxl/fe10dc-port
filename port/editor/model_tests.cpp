// Model reader and picture checks on made-up data. No disc bytes.
#include "thumbnail.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <random>

using namespace fe10::editor::rd;

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr, "Model check failed on line %d: %s\n", __LINE__, #test); \
    return 1; \
} } while (false)

using Point = std::array<float, 3>;

static void half(Bytes& b, uint32_t n) {
    b.push_back(uint8_t(n >> 8));
    b.push_back(uint8_t(n));
}
static void set_half(Bytes& b, size_t at, uint32_t n) {
    b[at] = uint8_t(n >> 8);
    b[at+1] = uint8_t(n);
}
static void set_float(Bytes& b, size_t at, float f) {
    uint32_t n;
    std::memcpy(&n, &f, 4);
    set_be(b, at, n);
}

// A .gs: one unlit-or-lit material with one layer, one mesh. Positions have 4 fraction bits, coordinates 8.
struct Shape {
    std::vector<Point> points{{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}, {2, 3, .5f}};
    std::vector<uint32_t> colours{0x11223344, 0xAABBCCDD};
    uint32_t has = 0x200 | 0x1000 | 0x4000;  // position, colour, one coordinate set
    uint32_t kind = 0x90;
    std::vector<int> corners{0, 1, 2};
    std::vector<int> slots;                  // PNMTXIDX of each corner, with has & 1
    std::vector<int> palette;
    int node = -1;
    uint32_t how = 1;                        // layer flags: 1 is no transform
    float transform[5]{0, 0, 1, 1, 0};
};

// Coordinates of point i are (i/4, i/2); corner i takes colour i % 2.
static Bytes gs(const Shape& s) {
    Bytes d(0x60, 0);
    set_be(d, 4, 0x20040723);
    set_half(d, 0x54, 1);
    d[0x5C] = 4;
    d[0x5E] = 8;

    set_be(d, 0x24, uint32_t(d.size()));
    for (auto& p : s.points) for (float v : p) half(d, uint32_t(int(v*16)));
    align(d);
    set_be(d, 0x2C, uint32_t(d.size()));
    for (size_t i = 0; i < s.points.size(); ++i) half(d, uint32_t(i*64)), half(d, uint32_t(i*128));
    set_be(d, 0x30, uint32_t(d.size()));
    for (uint32_t c : s.colours) word(d, c);

    const size_t name = push(d, "m");
    align(d);
    const size_t material = d.size(), layer = material + 0x20, mesh = layer + 0x1C;
    d.resize(mesh + 0x20);
    set_be(d, 0x34, uint32_t(material));
    set_be(d, material, uint32_t(name));
    set_half(d, material + 4, 0x1000);       // unlit
    d[material + 6] = 1;
    for (int i = 0; i < 4; ++i) d[material + 8 + i] = i < 3 ? 204 : 255;  // 204*5/4 = 255
    set_be(d, material + 0x14, uint32_t(layer));
    set_half(d, layer, s.how);
    set_half(d, layer + 4, 3);               // texture
    for (int i = 0; i < 5; ++i) set_float(d, layer + 8 + 4*i, s.transform[i]);

    set_be(d, 0x3C, uint32_t(mesh));
    set_half(d, mesh + 12, uint32_t(s.node));
    set_be(d, mesh + 16, s.has);
    if (!s.palette.empty()) {
        set_be(d, mesh + 28, uint32_t(d.size()));
        d.push_back(0x10);
        d.push_back(uint8_t(s.palette.size()));
        for (int n : s.palette) d.push_back(uint8_t(n));
    }
    const size_t list = d.size();
    d.push_back(uint8_t(s.kind));
    half(d, uint32_t(s.corners.size()));
    for (size_t i = 0; i < s.corners.size(); ++i) {
        if (s.has & 1) d.push_back(uint8_t(s.slots[i]));
        half(d, uint32_t(s.corners[i]));
        if (s.has & 0x1000) half(d, uint32_t(i % 2));
        if (s.has & 0x4000) half(d, uint32_t(s.corners[i]));
    }
    set_be(d, mesh + 20, uint32_t(list));
    set_be(d, mesh + 24, uint32_t(d.size() - list));

    Bytes file(0x20, 0);
    set_be(file, 4, uint32_t(d.size()));
    file.insert(file.end(), d.begin(), d.end());
    if (file.size() < 0x84) file.resize(0x84);
    set_be(file, 0, uint32_t(file.size()));
    return file;
}

struct Node {
    int parent = -1;
    uint32_t flags = 0;
    Point move{}, turn{}, size{1, 1, 1}, bind{};  // bind: translation of the inverse bind matrix
};

static Bytes g(const std::vector<Node>& nodes) {
    Bytes b(0x10 + 0xF4*nodes.size(), 0);
    set_be(b, 8, uint32_t(nodes.size()));
    set_be(b, 12, 0x10);
    for (size_t i = 0; i < nodes.size(); ++i) {
        const Node& n = nodes[i];
        const size_t at = 0x10 + 0xF4*i;
        set_be(b, at, uint32_t(n.parent));
        set_be(b, at + 12, n.flags);
        for (int k = 0; k < 3; ++k) {
            set_float(b, at + 0x10 + 4*(5*k), 1);
            set_float(b, at + 0x10 + 4*(4*k + 3), n.bind[k]);
            set_float(b, at + 0x40 + 4*k, n.size[k]);
            set_float(b, at + 0x4C + 4*k, n.turn[k]);
            set_float(b, at + 0x58 + 4*k, n.move[k]);
        }
        set_be(b, at + 0xEC, 1);              // order xyz
    }
    return b;
}

// Moves node 0 along x: one animated curve on channel 6, and in float mode a constant one on channel 7.
// `mode` is the header flag: 0 float keys, 0x10 halves, 0x20 packed words.
struct Key { int frame; float value; };
static Bytes ga(uint32_t mode, const std::vector<Key>& keys) {
    const bool real = !mode;
    const uint32_t tracks = 0x30, curves = tracks + 16, count = real ? 2 : 1, stride = real ? 0x14 : 12;
    const uint32_t at = curves + count*stride;
    Bytes b(at, 0);
    set_be(b, 12, mode);
    set_be(b, 0x1C, 1);
    set_be(b, 0x20, tracks);
    set_be(b, 0x24, curves);
    set_be(b, 0x2C, at);
    set_be(b, tracks + 4, 0x20);              // translate
    set_be(b, tracks + 12, count);
    if (real) {
        set_be(b, curves, 6);
        set_be(b, curves + 4, uint32_t(keys.size()));
        set_be(b, curves + stride, 7);
        set_float(b, curves + stride + 16, 7);  // the constant
    } else {
        set_half(b, curves, 6);
        b[curves + 2] = 2;                     // fraction bits
        set_half(b, curves + 6, uint32_t(keys.size()));
    }
    for (const Key& k : keys) {
        if (real) {
            word(b, uint32_t(k.frame));
            word(b, 0);
            set_float(b, b.size() - 4, k.value);
            word(b, 0);
            word(b, 0);
        } else if (mode == 0x10) {
            half(b, uint32_t(k.frame));
            half(b, uint32_t(int(k.value*4)));
        } else {
            word(b, uint32_t(k.frame) << 20 | (uint32_t(int(k.value*4)) & 0xFFFFF));
        }
    }
    return b;
}

static bool near(const Point& a, const Point& b) {
    for (int i = 0; i < 3; ++i) if (std::abs(a[i] - b[i]) > 1e-4f) return false;
    return true;
}

// The corners of the only batch are these, in this order.
static bool at(const Model& m, const std::vector<Point>& want) {
    if (m.batches.size() != 1 || m.batches[0].triangles.size() != want.size()) return false;
    for (size_t i = 0; i < want.size(); ++i) if (!near(m.batches[0].triangles[i].at, want[i])) return false;
    return true;
}

static std::vector<Point> corners(const Shape& s, const std::vector<int>& order) {
    std::vector<Point> out;
    for (int i : order) out.push_back(s.points[size_t(s.corners[size_t(i)])]);
    return out;
}

static Model marked() {
    Model m;
    m.batches.resize(1);
    m.batches[0].colour = {9, 8, 7, 6};
    return m;
}
static bool untouched(const Model& m) {
    return m.batches.size() == 1 && m.batches[0].triangles.empty() && m.batches[0].colour[0] == 9 &&
           m.batches[0].colour[3] == 6;
}

struct Files { Bytes shape, nodes, motion; };

// True when the call accepted; `bad` is set if a refusal touched `out`.
static bool read(const Files& f, bool& bad) {
    Model m = marked();
    const bool ok = model_read(f.shape, &f.nodes, &f.motion, m);
    if (!ok && !untouched(m)) bad = true;
    if (ok) draw(m, {}, 8);
    return ok;
}

// Cut one file at every length (each cut its own buffer, for ASan). Lengths below `refused` must be refused.
static bool truncated(const Files& files, Bytes Files::*which, size_t refused) {
    const Bytes& whole = files.*which;
    bool bad = false;
    for (size_t n = 0; n < whole.size(); ++n) {
        Files f = files;
        f.*which = Bytes(whole.begin(), whole.begin() + n);
        if (read(f, bad) && n < refused) return false;
    }
    return !bad;
}

static bool damaged(const Files& files, Bytes Files::*which, uint32_t seed) {
    std::mt19937 random(seed);
    bool bad = false;
    for (int i = 0; i < 2000; ++i) {
        Files f = files;
        Bytes& b = f.*which;
        for (uint32_t k = 1 + random() % 4; k; --k) b[random() % b.size()] = uint8_t(random());
        read(f, bad);
    }
    return !bad;
}

// A square facing the eye of View{0, 0}, unlit, in one colour.
static Model::Batch square(std::array<uint8_t, 4> colour, float z, float half_side = 1) {
    Model::Batch b;
    b.lit = false;
    const float h = half_side;
    for (auto [x, y] : {std::pair{-h, -h}, {h, -h}, {h, h}, {-h, -h}, {h, h}, {-h, h}}) {
        Model::Vertex v;
        v.at = {x, y, z};
        v.colour = colour;
        v.uv[0] = {.5f, .5f};
        b.triangles.push_back(v);
    }
    return b;
}
static std::array<int, 4> pixel(const Picture& p, int x, int y) {
    const uint8_t* c = &p.rgba[size_t(4)*(size_t(y)*p.width + x)];
    return {c[0], c[1], c[2], c[3]};
}

int main() {
    Model m;

    // Triangle: positions, coordinates, vertex colours, material
    Shape s;
    CHECK(model_read(gs(s), nullptr, nullptr, m));
    CHECK(m.vertices() == 3 && at(m, corners(s, {0, 1, 2})));
    {
        const auto& b = m.batches[0];
        CHECK(b.pass == Model::Batch::Opaque && !b.lit && !b.added);
        CHECK((b.colour == std::array<uint8_t, 4>{255, 255, 255, 255}));
        CHECK(b.layers.size() == 1 && b.layers[0].texture == 3 && !b.layers[0].repeat);
        CHECK(b.triangles[1].uv[0][0] == .25f && b.triangles[1].uv[0][1] == .5f);
        CHECK(b.triangles[2].uv[0][0] == .5f && b.triangles[2].uv[0][1] == 1);
        CHECK((b.triangles[0].colour == std::array<uint8_t, 4>{0x11, 0x22, 0x33, 255}));
        CHECK((b.triangles[1].colour == std::array<uint8_t, 4>{0xAA, 0xBB, 0xCC, 255}));
    }
    s.has |= 0x400000;  // colours with alpha
    CHECK(model_read(gs(s), nullptr, nullptr, m));
    CHECK(m.batches[0].triangles[0].colour[3] == 0x44 && m.batches[0].triangles[1].colour[3] == 0xDD);

    // Layer transform: scale (2, 3) from the bottom, move (.25, .5)
    s.how = 0;
    s.transform[0] = .25f, s.transform[1] = .5f, s.transform[2] = 2, s.transform[3] = 3;
    CHECK(model_read(gs(s), nullptr, nullptr, m));
    CHECK(m.batches[0].triangles[1].uv[0][0] == .75f && m.batches[0].triangles[1].uv[0][1] == -1);

    // Quad, strip and fan: winding
    Shape quad;
    quad.kind = 0x80;
    quad.corners = {0, 1, 2, 3};
    CHECK(model_read(gs(quad), nullptr, nullptr, m));
    CHECK(at(m, corners(quad, {0, 1, 2, 0, 2, 3})));
    Shape strip = quad;
    strip.kind = 0x98;
    strip.corners = {0, 1, 3, 2, 4};
    CHECK(model_read(gs(strip), nullptr, nullptr, m));
    CHECK(at(m, corners(strip, {0, 1, 2, 2, 1, 3, 2, 3, 4})));
    Shape fan = strip;
    fan.kind = 0xA0;
    CHECK(model_read(gs(fan), nullptr, nullptr, m));
    CHECK(at(m, corners(fan, {0, 1, 2, 0, 2, 3, 0, 3, 4})));

    // Parent and child: the parent scales by 2, turns 90 degrees about z and moves; the child moves and turns.
    Shape on_child;
    on_child.points = {{1, 2, 3}, {0, 0, 0}, {0, 1, 0}};
    on_child.node = 1;
    std::vector<Node> two(2);
    two[0].flags = 0x38;
    two[0].size = {2, 2, 2};
    two[0].turn = {0, 0, 90};
    two[0].move = {10, 0, 0};
    two[1].parent = 0;
    two[1].flags = 0x30;
    two[1].turn = {90, 0, 0};
    two[1].move = {1, 0, 0};
    const Bytes posed = g(two);
    CHECK(model_read(gs(on_child), &posed, nullptr, m));
    // (1,2,3) -> turn x (1,-3,2) -> move (2,-3,2) -> scale (4,-6,4) -> turn z (6,4,4) -> move (16,4,4)
    CHECK(at(m, {{16, 4, 4}, {10, 2, 0}, {10, 2, 2}}));

    // Skinning: two joints in a matrix palette; an out-of-range slot leaves the vertex alone.
    Shape skin;
    skin.has |= 1;
    skin.palette = {2, 1};
    skin.slots = {0, 3, 6};
    std::vector<Node> joints(3);
    joints[1].flags = 0x22;
    joints[1].move = {0, 10, 0};
    joints[1].bind = {0, 0, -1};
    joints[2].flags = 0x22;
    joints[2].move = {20, 0, 0};
    joints[2].bind = {-5, 0, 0};
    const Bytes bound = g(joints);
    CHECK(model_read(gs(skin), &bound, nullptr, m));
    CHECK(at(m, {{15, 0, 0}, {1, 10, -1}, {1, 1, 0}}));

    // Loops of parents
    for (int first : {0, 1}) {
        std::vector<Node> loop(2);
        loop[0].parent = first;          // itself, or the other
        loop[1].parent = 0;
        const Bytes knot = g(loop);
        Model kept = marked();
        CHECK(!model_read(gs(s), &knot, nullptr, kept) && untouched(kept));
    }

    // Motions: the value at frame 0, in each key mode
    Shape moved;
    moved.node = 0;
    const std::vector<Node> one(1);
    const Bytes rest = g(one);
    const auto shifted = [&](float x, float y) {
        std::vector<Point> want = corners(moved, {0, 1, 2});
        for (auto& p : want) p[0] += x, p[1] += y;
        return want;
    };
    const Bytes floats = ga(0, {{-1, 2}, {3, 10}}), halves = ga(0x10, {{-2, 1}, {2, 9}}),
                words = ga(0x20, {{0, -3.5f}, {4, 100}});
    CHECK(model_read(gs(moved), &rest, &floats, m));
    CHECK(at(m, shifted(4, 7)));
    CHECK(model_read(gs(moved), &rest, &halves, m));
    CHECK(at(m, shifted(5, 0)));
    CHECK(model_read(gs(moved), &rest, &words, m));
    CHECK(at(m, shifted(-3.5f, 0)));

    // Damaged files
    const Files skinned{gs(skin), bound, floats};
    CHECK(model_read(skinned.shape, &skinned.nodes, &skinned.motion, m));
    CHECK(truncated(skinned, &Files::shape, skinned.shape.size()));
    CHECK(truncated(skinned, &Files::nodes, skinned.nodes.size()));
    for (const Bytes* motion : {&floats, &halves, &words}) {
        const Files f{gs(skin), bound, *motion};
        // Unread: the second half of the last float key, and packed words after frame 0.
        const size_t unread = motion == &floats ? 8 : motion == &words ? 4 : 0;
        CHECK(truncated(f, &Files::motion, motion->size() - unread));
        CHECK(damaged(f, &Files::motion, 3));
    }
    CHECK(damaged(skinned, &Files::shape, 1));
    CHECK(damaged(skinned, &Files::nodes, 2));

    // Pictures
    const View front{0, 0};
    Model red;
    red.batches = {square({255, 0, 0, 255}, 0)};
    const Picture picture = draw(red, {}, 64, front);
    CHECK(picture.width == 64 && picture.height == 64 && picture.rgba.size() == 64*64*4);
    for (int i = 0; i < 64; ++i)
        CHECK(!pixel(picture, i, 0)[3] && !pixel(picture, i, 63)[3] && !pixel(picture, 0, i)[3] && !pixel(picture, 63, i)[3]);
    CHECK((pixel(picture, 32, 32) == std::array<int, 4>{255, 0, 0, 255}));
    CHECK(draw(red, {}, 64, front).rgba == picture.rgba);
    CHECK(draw(red, {}, 64).rgba == draw(red, {}, 64).rgba);

    Model cut = red;
    cut.batches[0].pass = Model::Batch::Cutout;
    cut.batches[0].layers = {{0, 0, false}};
    const std::vector<Texture> clear{{1, 1, 0, 0, {255, 255, 255, 0}}};
    const Picture nothing = draw(cut, clear, 64, front);
    CHECK(nothing.rgba.empty() && !nothing.width && !nothing.height);
    const std::vector<Texture> solid{{1, 1, 0, 0, {255, 255, 255, 255}}};
    CHECK(draw(cut, solid, 64, front).rgba == picture.rgba);

    Model glass;
    glass.batches = {square({0, 0, 255, 128}, 0)};
    glass.batches[0].pass = Model::Batch::Blended;
    const Picture faint = draw(glass, {}, 64, front);
    CHECK(!faint.rgba.empty() && std::abs(pixel(faint, 24, 40)[3] - 128) <= 2 && pixel(faint, 24, 40)[2] >= 253);

    Model pair;  // the green one is nearer and smaller, drawn first or last
    pair.batches = {square({0, 255, 0, 255}, 1, .5f), square({255, 0, 0, 255}, 0)};
    for (int order = 0; order < 2; ++order) {
        const Picture p = draw(pair, {}, 64, front);
        CHECK(!p.rgba.empty());
        CHECK((pixel(p, 32, 32) == std::array<int, 4>{0, 255, 0, 255}));
        CHECK((pixel(p, 6, 32) == std::array<int, 4>{255, 0, 0, 255}));
        std::swap(pair.batches[0], pair.batches[1]);
    }

    for (int size : {0, -1, 4096}) CHECK(draw(red, {}, size).rgba.empty());
    CHECK(draw(Model{}, {}, 64).rgba.empty());

    std::puts("Model checks passed");
    return 0;
}
