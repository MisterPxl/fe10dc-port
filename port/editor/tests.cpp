#include "document.hpp"
#include "build.hpp"
#include "radiant.hpp"
#include "pack.hpp"
#include "channel.hpp"
#include "pick.hpp"
#include "bytes.hpp"
#include "formats.hpp"
#include "scenery.hpp"
#include "gallery.hpp"

#include <utility>
#include <set>
#include <tuple>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <memory>
#include <thread>

using namespace fe10::editor;

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr, "Editor check failed on line %d: %s\n", __LINE__, #test); \
    return 1; \
} } while (false)

struct Scratch {
    fs::path path;
    ~Scratch() { std::error_code ec; fs::remove_all(path, ec); }
};

static string read(const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    return string(std::istreambuf_iterator<char>(in), {});
}

// A made-up 32 x 30 scene. Every tile shares main panel 0. The roof layer has panels of its own.
// A flat map reads the header, light, fog and shader settings only.
static rd::Bytes small_scene(const string& map, int version = 4, bool light = true) {
    rd::Image image;
    auto label = [&](const char* name) { image.labels.push_back({uint32_t(image.data.size()), map + ":" + name}); };
    std::vector<uint32_t> names;
    auto panel = [&](int height) {
        const uint8_t hi = uint8_t(height >> 8), lo = uint8_t(height);
        image.data.insert(image.data.end(), {hi, lo, hi, lo, hi, lo, hi, lo, 0, 0, 0, 0});
        names.push_back(uint32_t(image.data.size()) - 4);
    };
    auto fill = [&](size_t size, int first) {
        for (size_t i = 0; i < size; ++i) image.data.push_back(uint8_t(first + i));
    };
    label("mapdata");
    image.data.resize(40);
    image.data[0] = uint8_t(version);
    image.data[2] = rd::scene_width;
    image.data[3] = rd::scene_height;
    for (int i = 4; i < 20; ++i) image.data[i] = uint8_t(0xB0 + i);
    rd::set_be(image.data, 20, 0x10000005); // with a roof layer
    for (const char* layer : {"panel", "roof"}) {
        const bool roof = layer[0] == 'r';
        label(roof ? "roofindex" : "panelindex");
        image.data.resize(image.data.size() + 2*rd::scene_width*rd::scene_height);
        label(roof ? "roofpanel" : "uniquepanel");
        panel(roof ? 9 : 3);
        if (!roof) panel(4);
    }
    if (light) {
        label("maplight");
        fill(32, 0x40);
    }
    label("mapfog");
    fill(12, 0x60);
    label("mapshader");
    fill(24, 1);
    for (auto field : names) {
        rd::set_be(image.data, field, uint32_t(image.data.size()));
        image.pointers.push_back(field);
    }
    for (char c : string("old", 4)) image.data.push_back(uint8_t(c));
    return rd::lz10_write(rd::pack_write({{map + ".gs", {7, 7, 7}}, {map + ".g", {1, 2, 3, 4, 5}},
                                          {"texpack.tpl", {9, 8, 7}}, {"unrelated.bin", {6}},
                                          {"map.bin", image.write()}}));
}

static bool open_scene(const rd::Bytes& archive, rd::Pack& pack, rd::Image& image) {
    rd::Bytes raw;
    if (!rd::lz10_read(archive, raw) || !rd::pack_read(raw, pack)) return false;
    for (auto& e : pack) if (e.name == "map.bin") return image.read(e.data);
    return false;
}

// The maps that lend a flat map its ground, with sheets of our own: each block of 8 x 8 pixels says where it is.
static rd::Bytes sheet_block(int map, int picture, int level, int x, int y) {
    rd::Bytes b(32, uint8_t(map*16 + picture));
    b[0] = uint8_t(level);
    b[1] = uint8_t(x);
    b[2] = uint8_t(y);
    return b;
}
static const std::vector<string> sheets = [] {
    std::set<string> maps;
    for (auto& l : rd::looks) maps.insert(l.map);
    return std::vector<string>(maps.begin(), maps.end());
}();
static int look(const string& key) { return int(&rd::look_of(key) - rd::looks); }
// The looks on a map, in the order of its textures.
static std::vector<int> used(const std::vector<int>& tiles) {
    const std::set<int> found(tiles.begin(), tiles.end());
    return {found.begin(), found.end()};
}
static bool ground_disc(const string& path, rd::Bytes& to) {
    static const auto made = [] {
        rd::Files out;
        for (int m = 0; m < int(std::size(sheets)); ++m) {
            rd::Bytes t;
            for (uint32_t n : {0x0020af30u, 3u, 12u}) rd::word(t, n);
            for (uint32_t i = 0; i < 3; ++i) rd::word(t, 36 + 36*i), rd::word(t, 0);
            uint32_t at = 160;
            rd::Bytes data;
            for (int i = 0; i < 3; ++i) {
                const int w = i ? 256 : 512, h = i ? 256 : 1024;
                for (uint32_t n : {uint32_t(h << 16 | w), 14u, at + uint32_t(data.size()), 0u, 0u, 5u, 1u, 0u, 0x00000200u}) rd::word(t, n);
                for (int l = 0; l < 3; ++l)
                    for (int y = 0; y < (h >> l)/8; ++y)
                        for (int x = 0; x < (w >> l)/8; ++x) {
                            const auto b = sheet_block(m, i, l, x, y);
                            data.insert(data.end(), b.begin(), b.end());
                        }
            }
            t.resize(at);
            t.insert(t.end(), data.begin(), data.end());
            rd::Pack pack;
            rd::Image image;
            open_scene(small_scene(sheets[m]), pack, image);
            pack.push_back({"texpack.tpl", t});
            out["zmap/" + sheets[m] + "/map.cmp"] = rd::lz10_write(rd::pack_write(pack));
        }
        return out;
    }();
    const auto found = made.find(path);
    if (found != made.end()) to = found->second;
    return found != made.end();
}

#define REQUIRE(test) do { if (!(test)) { \
    std::fprintf(stderr, "Editor check failed on line %d: %s\n", __LINE__, #test); \
    return false; \
} } while (false)

static int half_at(const rd::Bytes& b, size_t at) { return int16_t(b[at] << 8 | b[at+1]); }
static size_t unsigned_at(const rd::Bytes& b, size_t at) { return size_t(b[at]) << 8 | b[at+1]; }

// Decodes a flat map's ground model on its own: `want` is the texture of each tile of the
// width x height area, row by row, as an index of `looks`. Every tile must be drawn once, at the plan's heights, with its texture.
static bool check_ground(const rd::Bytes& file, int width, int height, const std::vector<int>& want, const rd::Plan& plan) {
    auto up = [&](int x, int z) { return plan.height_at(x - rd::apron, z - rd::apron); };
    const auto shown = used(want);
    rd::Image image;
    REQUIRE(image.read(file));
    const auto& d = image.data;
    REQUIRE(d.size() > 0x60 && !image.find("none") && d[0x5c] == 5 && d[0x5e] == 14);
    const size_t points = unsigned_at(d, 0x4c), normals = unsigned_at(d, 0x4e), coords = unsigned_at(d, 0x50);
    const size_t materials = unsigned_at(d, 0x54), meshes = unsigned_at(d, 0x58);
    const size_t at_points = rd::be(d, 0x24), at_normals = rd::be(d, 0x28), at_coords = rd::be(d, 0x2c);
    const size_t at_materials = rd::be(d, 0x34), at_meshes = rd::be(d, 0x3c);
    REQUIRE(points && (normals == 1) == plan.heights.empty() && coords == 80 && materials && materials == meshes);
    REQUIRE(at_points + 6*points <= d.size() && at_normals + 3*normals <= d.size());
    REQUIRE(at_coords + 4*coords <= d.size() && at_materials + 0x20*materials <= d.size());
    REQUIRE(rd::be(d, 0x38) + 0x24 <= d.size() && at_meshes + 0x20 <= d.size());
    std::vector<int> drawn(size_t(width)*height, 0), texture(size_t(width)*height, -1);
    size_t seen = 0;
    for (size_t mesh = at_meshes; mesh; mesh = rd::be(d, mesh+4), ++seen) {
        REQUIRE(seen < meshes && mesh + 0x20 <= d.size());
        const size_t m = at_materials + 0x20*(rd::be(d, mesh+8) & 0xffff), layer = rd::be(d, m+20);
        REQUIRE((rd::be(d, mesh+8) & 0xffff) < materials && layer + 0x1c <= d.size());
        const int tex = int(unsigned_at(d, layer+4));
        // The game darkens a ground with the texture of the last layer: a white one, after those of the terrains.
        REQUIRE(d[m+6] == 2 && layer + 0x38 <= d.size() && d[layer+3] == 0 && unsigned_at(d, layer+0x20) == shown.size());
        REQUIRE(tex < int(shown.size()));
        const size_t list = rd::be(d, mesh+20), size = rd::be(d, mesh+24);
        REQUIRE(list % 32 == 0 && size % 32 == 0 && size && list + size <= d.size());
        size_t o = 0;
        for (; o < size && (d[list+o] == 0x98 || d[list+o] == 0xa0); o += 3 + 6*unsigned_at(d, list+o+1)) {
            const bool fan = d[list+o] == 0xa0; // of a tile that is no plane: its centre, then its corners in a ring
            REQUIRE(unsigned_at(d, list+o+1) == (fan ? 6u : 4u) && o + (fan ? 39 : 27) <= size);
            constexpr int ring[]{1, 2, 4, 3};
            int x[4], z[4], s[4], t[4], light[4][3];
            for (int v = 0; v < 4; ++v) {
                const size_t vertex = list + o + 3 + 6*(fan ? ring[v] : v);
                const size_t p = unsigned_at(d, vertex), n = unsigned_at(d, vertex+2), c = unsigned_at(d, vertex+4);
                REQUIRE(p < points && n < normals && c < coords);
                const int px = half_at(d, at_points + 6*p), py = half_at(d, at_points + 6*p + 2);
                const int pz = half_at(d, at_points + 6*p + 4);
                REQUIRE(px % 160 == 0 && pz % 160 == 0 && py == 16*up(px/160, pz/160)); // 5 units a tile, 5 fraction bits
                for (int i = 0; i < 3; ++i) light[v][i] = int8_t(d[at_normals + 3*n + i]);
                x[v] = px/160;
                z[v] = pz/160;
                s[v] = half_at(d, at_coords + 4*c);
                t[v] = half_at(d, at_coords + 4*c + 2);
            }
            // Strip order: (0,0) (0,1) (1,0) (1,1). A quarter of a texture, 0x1000 of 0x4000, per tile.
            REQUIRE(x[0] == x[1] && x[2] == x[3] && z[0] == z[2] && z[1] == z[3] && x[2] > x[0] && z[1] > z[0]);
            for (int v = 1; v < 4; ++v) REQUIRE(s[v] - s[0] == (x[v]-x[0])*0x1000 && t[v] - t[0] == (z[v]-z[0])*0x1000);
            REQUIRE((s[0] - x[0]*0x1000) % 0x4000 == 0 && (t[0] - z[0]*0x1000) % 0x4000 == 0); // goes on in the next tile
            REQUIRE(x[0] >= 0 && z[0] >= 0 && x[3] <= width && z[3] <= height);
            // A large rectangle is level. Light comes from the outside of the tile, at unit length.
            for (int j = z[0]; j <= z[3]; ++j)
                for (int i = x[0]; i <= x[3]; ++i)
                    REQUIRE((x[3] - x[0] == 1 && z[3] - z[0] == 1) || up(i, j) == up(x[0], z[0]));
            const int a = up(x[0], z[0]), b = up(x[3], z[0]), c = up(x[0], z[3]), e = up(x[3], z[3]);
            REQUIRE(fan == (a + e != b + c));
            if (fan) {
                const size_t vertex = list + o + 3, p = at_points + 6*unsigned_at(d, vertex), q = at_coords + 4*unsigned_at(d, vertex+4);
                for (int i = 0; i < 6; ++i) REQUIRE(d[vertex + 6 + i] == d[vertex + 30 + i]);
                REQUIRE(unsigned_at(d, vertex+2) < normals && q + 4 <= d.size() && p + 6 <= d.size());
                REQUIRE(half_at(d, p) == x[0]*160 + 80 && half_at(d, p+4) == z[0]*160 + 80 && half_at(d, p+2) == 4*(a + b + c + e));
                REQUIRE((half_at(d, q) - s[0] - 0x800) % 0x4000 == 0 && (half_at(d, q+2) - t[0] - 0x800) % 0x4000 == 0);
            }
            for (auto& n : light) {
                REQUIRE(std::abs(n[0]*n[0] + n[1]*n[1] + n[2]*n[2] - 64*64) < 260);
                REQUIRE(n[0]*(a + c - b - e) + n[1]*20 + n[2]*(a + b - c - e) > 0);
            }
            for (int j = z[0]; j < z[3]; ++j)
                for (int i = x[0]; i < x[3]; ++i) {
                    ++drawn[size_t(j)*width + i];
                    texture[size_t(j)*width + i] = shown[tex];
                }
        }
        for (; o < size; ++o) REQUIRE(d[list+o] == 0);
    }
    REQUIRE(seen == meshes);
    for (size_t i = 0; i < drawn.size(); ++i) REQUIRE(drawn[i] == 1 && texture[i] == want[i]);
    return true;
}

// Each square is cut out of the sheet it names, at every mip level. One of 512 pixels leaves its largest level out.
static bool check_textures(const rd::Bytes& b, const std::vector<int>& want) {
    const auto shown = used(want);
    const size_t count = shown.size();
    REQUIRE(b.size() > 20 + 8*count && rd::be(b, 0) == 0x0020af30 && rd::be(b, 4) == count + 1 && rd::be(b, 8) == 12);
    for (size_t i = 0; i < count; ++i) {
        const auto& from = rd::looks[shown[i]];
        const int skip = from.side == 512;
        const int map = int(std::find(std::begin(sheets), std::end(sheets), from.map) - std::begin(sheets));
        const size_t head = rd::be(b, 12 + 8*i);
        REQUIRE(rd::be(b, 16 + 8*i) == 0 && head + 0x24 <= b.size());
        REQUIRE(unsigned_at(b, head) == 256 && unsigned_at(b, head+2) == 256 && rd::be(b, head+4) == 14);
        REQUIRE(rd::be(b, head+12) == 1 && rd::be(b, head+16) == 1 && b[head+34] == 2 - skip); // repeat, three levels
        size_t at = rd::be(b, head+8);
        REQUIRE(at % 32 == 0 && at + 32*(1024 + 256 + 64) <= b.size());
        for (int l = skip; l < 3; ++l)
            for (int y = 0; y < 32 >> (l - skip); ++y)
                for (int x = 0; x < 32 >> (l - skip); ++x, at += 32) {
                    const int side = from.side/8 >> l;
                    const auto want = sheet_block(map, from.picture, l, (from.x/8 >> l) + x % side, (from.y/8 >> l) + y % side);
                    REQUIRE(std::equal(want.begin(), want.end(), b.begin() + std::ptrdiff_t(at)));
                }
    }
    const size_t white = rd::be(b, 12 + 8*count), data = rd::be(b, white + 8);
    REQUIRE(unsigned_at(b, white) == 8 && rd::be(b, white + 4) == 0 && data + 32 <= b.size());
    for (int i = 0; i < 32; ++i) REQUIRE(b[data + i] == 0xff);
    return true;
}

// A map whose first texture is too small for a ground sheet.
static rd::Bytes flat_sheets() {
    rd::Bytes file, raw, t;
    rd::Pack pack;
    ground_disc("zmap/bmap0404/map.cmp", file);
    rd::lz10_read(file, raw);
    rd::pack_read(raw, pack);
    for (uint32_t n : {0x0020af30u, 1u, 12u, 20u, 0u, 8u << 16 | 8u, 14u, 64u, 0u, 0u, 5u, 1u, 0u, 0u}) rd::word(t, n);
    t.resize(96);
    pack.back().data = t;
    return rd::lz10_write(rd::pack_write(pack));
}

struct Panel { int height = -1; string terrain; };
static Panel panel_at(const rd::Bytes& archive, const string& map, int x, int y, bool roof = false) {
    rd::Pack pack;
    rd::Image image;
    if (!open_scene(archive, pack, image) || pack.size() != 5 || pack[0].name != map + ".gs" ||
        pack[0].data != rd::Bytes{7, 7, 7}) return {};
    auto cell = image.find(map + (roof ? ":roofindex" : ":panelindex"))->offset + 2*(y*rd::scene_width + x);
    auto at = image.find(map + (roof ? ":roofpanel" : ":uniquepanel"))->offset +
              12*(image.data[cell]*256 + image.data[cell+1]);
    auto tail = image.find(map + ":mapshader")->offset;
    if (image.data[tail] != 1 || image.data[tail+3] != 4) return {};
    return {image.data[at+1], reinterpret_cast<const char*>(image.data.data() + rd::be(image.data, at+8))};
}

// A synthetic camera as the game builds it (C_MTXLookAt, GX perspective) over a 6 x 5 map with a block
// two tiles high. Points on every tile go to the picture and back, or hit something nearer.
static int check_picking() {
    const auto f = std::make_unique<rd::Frame>();
    f->map_width = 6;
    f->map_height = 5;
    float raised[6][7]{}; // corner heights, down is positive
    for (int y = 2; y <= 3; ++y) for (int x = 2; x <= 4; ++x) raised[y][x] = -2;
    for (int y = 0; y < 5; ++y)
        for (int x = 0; x < 6; ++x)
            for (int i = 0; i < 4; ++i) f->ground[x + 64*y][i] = raised[y + i/2][x + i%2];
    const float yaw = 20*0.017453292f, pitch = 50*0.017453292f, distance = 12, at[3] = {3, 2.5f, 0};
    const float back[3] = {-std::sin(yaw)*std::sin(pitch), std::cos(yaw)*std::sin(pitch), -std::cos(pitch)};
    float eye[3], right[3], up[3];
    for (int i = 0; i < 3; ++i) eye[i] = at[i] + distance*back[i];
    const float sky[3] = {0, 0, -1};
    right[0] = sky[1]*back[2] - sky[2]*back[1];
    right[1] = sky[2]*back[0] - sky[0]*back[2];
    right[2] = sky[0]*back[1] - sky[1]*back[0];
    const float length = std::sqrt(right[0]*right[0] + right[1]*right[1] + right[2]*right[2]);
    for (auto& r : right) r /= length;
    up[0] = back[1]*right[2] - back[2]*right[1];
    up[1] = back[2]*right[0] - back[0]*right[2];
    up[2] = back[0]*right[1] - back[1]*right[0];
    for (int i = 0; i < 3; ++i) {
        f->view[0][i] = right[i];
        f->view[1][i] = up[i];
        f->view[2][i] = back[i];
    }
    for (int r = 0; r < 3; ++r) f->view[r][3] = -(f->view[r][0]*eye[0] + f->view[r][1]*eye[1] + f->view[r][2]*eye[2]);
    const float cot = 1/std::tan(15*0.017453292f), near = 1, far = 1000;
    f->projection[0][0] = cot*733/1280;
    f->projection[1][1] = cot;
    f->projection[2][2] = -near/(far - near);
    f->projection[2][3] = -far*near/(far - near);
    f->projection[3][2] = -1;

    auto away = [&](const float p[3]) {
        return std::sqrt((p[0]-eye[0])*(p[0]-eye[0]) + (p[1]-eye[1])*(p[1]-eye[1]) + (p[2]-eye[2])*(p[2]-eye[2]));
    };
    int seen = 0, hidden = 0;
    for (int y = 0; y < 5; ++y)
        for (int x = 0; x < 6; ++x) {
            float c[4][3];
            for (int i = 0; i < 4; ++i) rd::corner_point(*f, x, y, i, c[i]);
            // (0.7, 0.3) of the tile lies on its first triangle: corners 0, 1 and 3.
            const float p[3] = {x + .7f, y + .3f, c[0][2] + .7f*(c[1][2] - c[0][2]) + .3f*(c[3][2] - c[1][2])};
            float u, v;
            CHECK(rd::on_picture(*f, p, u, v) && u > 0 && u < 1 && v > 0 && v < 1);
            const auto hit = rd::pick(*f, u, v);
            CHECK(hit);
            bool same = hit->x == x && hit->y == y;
            for (int i = 0; i < 3; ++i) same = same && std::fabs(hit->point[i] - p[i]) < 1e-3f;
            if (same) ++seen;
            else {
                CHECK(away(hit->point) < away(p) - 1e-3f); // behind the block or the slope
                ++hidden;
            }
        }
    std::printf("Picking: %d tiles found, %d behind the block\n", seen, hidden);
    CHECK(seen == 20 && hidden == 10);
    const float off[3] = {-.5f, 2, 0};
    float u, v;
    CHECK(rd::on_picture(*f, off, u, v) && !rd::pick(*f, u, v));
    CHECK(!rd::pick(*f, -.1f, .5f) && !rd::pick(rd::Frame{}, .5f, .5f));
    // A box stands on the lowest corner of its tiles. Pointing at its top picks it, not the ground behind,
    // and the level plane there gives the same point back.
    const auto box = rd::stand(*f, 0, 3, 1, 1, 1.5f); // clear of the block
    CHECK(box.low[0] == 0 && box.high[0] == 1 && box.low[1] == 3 && box.high[1] == 4);
    CHECK(std::fabs(box.high[2] - box.low[2] - 1.5f) < 1e-5f);
    const float top[3] = {.5f, 3.5f, box.low[2]};
    CHECK(rd::on_picture(*f, top, u, v));
    const auto bare = rd::pick(*f, u, v), boxed = rd::pick(*f, u, v, {box});
    CHECK(bare && bare->box == -1 && bare->y < 3);
    CHECK(boxed && boxed->box == 0 && boxed->x == 0 && boxed->y == 3);
    const auto level = rd::pick_level(*f, u, v, top[2]);
    CHECK(level && std::fabs(level->point[0] - top[0]) < 1e-3f && std::fabs(level->point[1] - top[1]) < 1e-3f);
    // A box under the ground is hidden by it.
    const rd::Box buried{{box.low[0], box.low[1], box.high[2] + 1}, {box.high[0], box.high[1], box.high[2] + 2}};
    const float under[3] = {.5f, 3.5f, buried.low[2]};
    CHECK(rd::on_picture(*f, under, u, v));
    const auto ground = rd::pick(*f, u, v, {buried});
    CHECK(ground && ground->box == -1);
    // The depth of a picture where something level stands at `top`, everywhere: only what is behind it is hidden.
    float looked[3];
    for (int r = 0; r < 3; ++r) looked[r] = f->view[r][0]*top[0] + f->view[r][1]*top[1] + f->view[r][2]*top[2] + f->view[r][3];
    const float kept = 1 + (f->projection[2][2]*looked[2] + f->projection[2][3])/-looked[2];
    std::vector<uint32_t> depth(size_t(rd::depth_width)*rd::depth_height, uint32_t(double(kept)*0xffffff));
    CHECK(!rd::hidden(*f, depth, top) && rd::hidden(*f, depth, under) && !rd::hidden(*f, {}, under));
    const float nearer[3] = {top[0], top[1], top[2] - .5f};
    CHECK(!rd::hidden(*f, depth, nearer));
    std::fill(depth.begin(), depth.end(), 0xffffffu); // nothing drawn there
    CHECK(!rd::hidden(*f, depth, under));
    return 0;
}

// The rules of a project go along when it is played, not into the Scene.
int check_rules_staged(const Project& sample) {
    Project p = blank(), out;
    p.modules = {"main.luau"};
    std::vector<int> from;
    CHECK(rd::stage(p, 0, out, from, true).empty() && out.modules == p.modules);
    CHECK(rd::stage(p, 0, out, from, false).empty() && out.modules.empty());
    CHECK(rd::stage(sample, 0, out, from, true).empty() && out.modules.empty()); // format 1: its preview has no rules
    return 0;
}

// A terrain with bonuses takes a record of its own, in the order of the project, and only when the chapter is played.
int check_terrain_bonuses() {
    Project p = blank(), out;
    std::vector<int> from;
    p.terrain[0].own = {{"avoid", 20}};
    p.terrain[2].own = {{"heal", 10}};
    CHECK(string(rd::own_terrain(p, 0)) == rd::own_terrains[0] && !rd::own_terrain(p, 1) && string(rd::own_terrain(p, 2)) == rd::own_terrains[1]);
    p.chapters[0].map[0][0] = p.terrain[2].id;
    p.chapters[0].map[0][1] = p.terrain[1].id;
    rd::Plan played, still;
    CHECK(rd::plan(p, 0, played, false).empty() && rd::stage(p, 0, out, from, false).empty() && rd::plan(out, 0, still, true).empty());
    CHECK(played.terrain[0].rules() == rd::own_terrains[1] && played.terrain[0].name == still.terrain[0].rules() && played.terrain[1].own.empty());
    { // so does a fight somewhere else, and every fight has its scene
        auto q = p;
        CHECK(string(rd::fight_scene(q.terrain[1])) != rd::fight_scene(q.terrain[0]) || q.terrain[1].radiant == q.terrain[0].radiant);
        q.terrain[1].fight = "cave";
        CHECK(string(rd::own_terrain(q, 1)) == rd::own_terrains[1] && string(rd::own_terrain(q, 2)) == rd::own_terrains[2]);
        CHECK(string(rd::fight_scene(q.terrain[1])) == std::end(rd::fights)[-1].scene && !rd::fight_scene({}));
        for (size_t i = 0; i < std::size(rd::fights); ++i) CHECK(string(rd::fights[i].key) == terrain_fights[i]);
        for (auto& g : rd::grounds) {
            Terrain t;
            t.fight = g.fight;
            CHECK(rd::fight_scene(t));
        }
    }
    p.classes[0].own.ranks = {{"sword", "A"}, {"lance", "A"}};
    p.classes[0].looks = {{"lance", "JID_LANCEKNIGHT"}};
    CHECK(rd::stage(p, 0, out, from, true).empty() && out.classes[0].looks == p.classes[0].looks);
    CHECK(rd::stage(p, 0, out, from, false).empty() && out.classes[0].looks.empty() && out.classes[0].own.ranks.empty());
    { // a class brings the ones after it, and references follow its ID
        auto q = p;
        const auto first = q.classes[0].id;
        for (const char* id : {"middle", "highest", "other"}) q.classes.push_back({{id, id}, 5, {}, "JID_BLADE"});
        q.classes[0].promotes = "middle";
        q.classes[size_t(find_id(q.classes, "middle"))].promotes = "highest";
        q.promotion_by_item = true;
        CHECK(rd::stage(q, 0, out, from, true).empty() && out.promotion_by_item && find_id(out.classes, "highest") >= 0 && find_id(out.classes, "other") < 0);
        CHECK(rd::stage(q, 0, out, from, false).empty() && find_id(out.classes, "middle") < 0 && !fe10::campaign::own_promotions(out));
        q.items[0].classes = {"other", "middle"};
        CHECK(references(q, Table::Classes, "middle").size() == 2);
        rename_refs(q, Table::Classes, "middle", "highest");
        CHECK(q.classes[0].promotes == "highest" && q.items[0].classes == (std::vector<string>{"other", "highest"}));
        CHECK(q.classes[size_t(find_id(q.classes, "middle"))].promotes == "highest");
        rename_refs(q, Table::Classes, "other", "highest");
        CHECK(q.items[0].classes == std::vector<string>{"highest"});
        q.items[0].classes.clear(), q.classes[0].promotes.clear(); // the units here are the last of their lines, and stay so
        CHECK(rd::stage(q, 0, out, from, true).empty() && fe10::campaign::own_promotions(out) && find_id(out.classes, first) >= 0);
    }
    { // nothing that format 1 does not know stays in the scene, or the game refuses to show it
        auto q = p;
        q.items.push_back({{"axe", "Axe"}, 5, {}, "IID_IRONAXE"});
        q.items[1].icon = "i.png", q.items[1].effective = {"armor"}, q.items[1].reaver = q.items[1].magic = true, q.items[1].effect = "halves", q.items[1].only = "foe";
        auto who = q.characters[0];
        who.id = "foe", who.portrait = "a.png", who.models = {"a.model"}, who.mouth = {"m.png", {1, 2}}, who.eyes = {"e.png", {3, 4}}, who.own.level = 3;
        q.characters.push_back(who);
        auto& c = q.chapters[0];
        auto foe = c.units[0];
        foe.id = foe.character = "foe", foe.side = "enemy", foe.deploy.clear(), foe.items = {"axe"}, foe.drop = "axe";
        foe.position = {c.units[0].position.x ? 0 : 1, c.units[0].position.y};
        c.units.push_back(foe);
        c.prize = "axe";
        c.places.push_back({"wall", {2, 2}, {}, {}, {}, 1, 20});
        c.moments.push_back({"end", "death"}), c.moments.back().unit = "foe";
        c.events.push_back({"end", "foe", "No..."});
        CHECK(rd::stage(q, 0, out, from, false).empty() && out.characters.size() == 2 && validate(out, ".").empty());
        CHECK(out.characters[1].mouth.picture.empty() && out.characters[1].eyes.picture.empty() && out.characters[1].models.empty() && out.characters[1].hp == who.hp);
        CHECK(rd::stage(q, 0, out, from, true).empty() && out.characters[1].mouth.picture == "m.png" && out.characters[1].models == std::vector<std::string>{"a.model"} && out.chapters[0].moments.size() == 1);
    }
    CHECK(rd::stage(p, 0, out, from, true).empty() && out.terrain[0].own == p.terrain[0].own);
    CHECK(rd::stage(p, 0, out, from, false).empty() && out.terrain[0].own.empty() && out.terrain[2].own.empty());
    // Costs also need a record. They open a closed preset, or close another one.
    {
        auto q = p;
        q.terrain[1].radiant = "cliff";
        q.terrain[1].costs = {{"rider", 0}, {"foot", 4}};
        auto& c = q.chapters[0];
        const auto at = c.units[0].position;
        c.map[at.y][at.x] = q.terrain[1].id;
        CHECK(string(rd::own_terrain(q, 1)) == rd::own_terrains[1]);
        CHECK(rd::lay(q, c, played).empty() && rd::stage(q, 0, out, from, false).empty() && !out.terrain[1].changed());
        CHECK(rd::plan(out, 0, still, true).empty() && !rd::plan(out, 0, still, false).empty());
        q.terrain[1].costs = {{"flier", 2}};
        CHECK(rd::stage(q, 0, out, from, false).find("nobody can stand") != string::npos);
        q.terrain[1].radiant = "plain";
        CHECK(rd::stage(q, 0, out, from, false).empty());
        for (auto who : terrain_walkers) q.terrain[1].costs[who] = 0;
        CHECK(rd::stage(q, 0, out, from, false).find("nobody can stand") != string::npos);
    }
    for (int i = 0; i < 20; ++i) p.terrain.push_back(p.terrain[0]), p.terrain.back().id = "own-" + std::to_string(i);
    CHECK(!rd::own_terrain(p, p.terrain.size() - 1));
    return 0;
}

// Units of the disc: the records they add, the weapon in hand and the projection.
int check_disc_units(const Project& sample) {
    rd::Catalog catalog;
    catalog.jobs = {{"JID_BLADE", "Myrmidon", "IID_BRONZESWORD", 6, 18, 30},
                    {"JID_BEASTTRIBE_C/F", "Cat", "IID_CLAW", 7, 20, 40}};
    catalog.people = {{"PID_EDDIE", "Edward", "JID_BLADE", 2, false}, {"PID_NOBODY", "Myrmidon", "JID_BLADE", 0, true}};
    catalog.gear = {{"IID_BRONZESWORD", "Bronze Sword", "sword", "E", 50, 7}, {"IID_CLAW", "Claw", "blow", "E", 0, 0}};

    Project p = sample;
    p.overlays.clear(); // files of the folder, not needed here
    p.modules.clear();
    const auto own = p.items.size();
    CHECK(place_unit(p, 0, catalog, "PID_EDDIE", {2, 2}, "enemy") >= 0); // the project has no weapon of the disc: none is added
    CHECK(p.chapters[0].units.back().items.empty() && p.items.size() == own);
    p = sample;
    p.overlays.clear();
    p.modules.clear();
    CHECK(adopt_item(p, catalog, "IID_BRONZESWORD") == "iid_bronzesword" && adopt_item(p, catalog, "IID_CLAW") == "iid_claw");
    auto& c = p.chapters[0];
    rd::Plan before, after;
    CHECK(rd::plan(p, 0, before).empty());
    const Tile free{2, 2};
    CHECK(occupant(c, free) < 0);
    const int unit = place_unit(p, 0, catalog, "PID_EDDIE", free, "enemy");
    CHECK(unit == int(before.units.size()) && c.units[size_t(unit)].items.size() == 1);
    CHECK(rd::plan(p, 0, after).empty());
    const auto& d = after.units.back();
    CHECK(d.disc && d.pid == "PID_EDDIE" && d.jid == "JID_BLADE" && d.hp == 20);
    // The game has one movement per class, and the Runner's preset is this class: the disc's 6 gives way.
    CHECK(d.move == 5 && after.units[0].jid == "JID_BLADE" && after.units[0].move == 5);
    {
        auto split = p;
        split.classes[size_t(find_id(split.classes, "jid_blade"))].move = 6;
        CHECK(validate(split, {}).empty());
        rd::Plan again;
        const auto why = rd::plan(split, 0, again);
        CHECK(why.find("Runner and Myrmidon") == 0 && why.find("same movement") != string::npos);
        split.classes[size_t(find_id(split.classes, "runner"))].move = 6;
        CHECK(rd::plan(split, 0, again).empty());
    }
    CHECK(d.inventory.size() == 1 && d.inventory[0] == "IID_BRONZESWORD" && d.uses == std::vector<int>{50});

    // Two of a class are two characters of one class; the same person is one.
    CHECK(adopt_person(p, catalog, "PID_EDDIE") == "pid_eddie");
    CHECK(adopt_class(p, catalog, "JID_BEASTTRIBE_C/F") != adopt_class(p, catalog, "JID_BEASTTRIBE_C/F"));
    CHECK(find_id(p.classes, "jid_beasttribe_c-f") >= 0 && find_id(p.items, "iid_bronzesword") >= 0);
    CHECK(adopt_person(p, catalog, "PID_UNKNOWN").empty() && validate(p, {}).empty());

    // Onto a unit: same place and side, another person.
    CHECK(place_unit(p, 0, catalog, "JID_BEASTTRIBE_C/F", free, "player") == unit);
    CHECK(c.units.size() == before.units.size() + 1 && c.units[size_t(unit)].side == "enemy");

    // A new class for one unit of two that share a character: the other keeps its own.
    const int twin = place_unit(p, 0, catalog, "PID_EDDIE", {3, 2}, "enemy");
    CHECK(place_unit(p, 0, catalog, "PID_EDDIE", free, "enemy") == unit);
    CHECK(reclass(p, 0, unit, catalog, "JID_BEASTTRIBE_C/F"));
    CHECK(c.units[size_t(unit)].character != "pid_eddie" && c.units[size_t(twin)].character == "pid_eddie");
    CHECK(c.units[size_t(unit)].items == std::vector<string>{"iid_claw"} && validate(p, {}).empty());
    return 0;
}

// Format 2: nothing is lost between the disk and the editor, and an edit keeps the army in step.
static int check_army(const fs::path& copy) {
    const fs::path sample = "../river-post-2";
    Document doc;
    CHECK(doc.open(sample).empty() && doc.army() && doc.problem.empty() && doc.limits.empty() && !doc.dirty());
    const auto original = encode(doc.project);
    CHECK(doc.save(copy).empty());
    for (const auto& [name, contents] : original) {
        std::ifstream source(sample / name, std::ios::binary), saved(copy / name, std::ios::binary);
        string from(std::istreambuf_iterator<char>(source), {}), to(std::istreambuf_iterator<char>(saved), {});
        from.erase(std::remove(from.begin(), from.end(), '\r'), from.end());
        CHECK(from == contents && to == contents);
    }
    // One change writes one file; undo brings every byte back.
    doc.before_change();
    doc.project.chapters[1].name = "The hill";
    CHECK(doc.save().empty());
    Document again;
    CHECK(again.open(copy).empty() && encode(again.project) == encode(doc.project));
    auto changed = encode(doc.project);
    changed["chapters/beacon.json"] = original.at("chapters/beacon.json");
    CHECK(changed == original);
    doc.undo();
    CHECK(encode(doc.project) == original && doc.save().empty());

    using Names = std::vector<string>;
    // A character and a flag keep their references under another ID.
    auto p = doc.project;
    p.characters[0].id = "messenger";
    rename_refs(p, Table::Characters, "nell", "messenger");
    p.chapters[1].events.back().unless = "beacon_warned";
    rename_flag(p, "beacon_warned", "warned");
    CHECK(p.chapters[1].events.back().unless == "warned");
    p.chapters[1].events.back().unless.clear();
    CHECK(validate(p, copy).empty() && p.army == Names({"messenger", "ivo"}));
    CHECK(p.chapters[0].sets == Names{"warned"} && p.chapters[1].events[0].flag == "warned" && flag_used(p, "warned"));
    CHECK(references(p, Table::Characters, "ivo").front().path == "campaign.json#/army/1");
    rename_refs(p, Table::Characters, "ivo", "messenger"); // a replacement who is in the army already
    CHECK(p.army == Names{"messenger"});

    // A visit: it follows its records, keeps its tile in the map and on ground where somebody can stand.
    p = doc.project;
    p.chapters[0].places = {{"visit", {1, 0}, "watch", "Go.", "lamp"}};
    CHECK(validate(p, copy).empty() && scene_problem(p, 0).empty());
    CHECK(references(p, Table::Items, "lamp").back().path == "chapters/crossing.json#/places/0");
    CHECK(same(locate(p, "chapters/crossing.json#/places/0").tile, {1, 0}));
    for (auto& i : p.items) if (i.id == "lamp") i.id = "lantern";
    for (auto& who : p.characters) if (who.id == "watch") who.id = "guard";
    rename_refs(p, Table::Items, "lamp", "lantern");
    rename_refs(p, Table::Characters, "watch", "guard");
    CHECK(p.chapters[0].places[0].item == "lantern" && p.chapters[0].places[0].speaker == "guard" && validate(p, copy).empty());
    { // whom a visit brings: only somebody who joins
        auto q = p;
        auto& c = q.chapters[0];
        const auto guide = std::find_if(c.units.begin(), c.units.end(), [&](auto& u) { return u.side == "player" && u.id != c.lose_if_lost; });
        CHECK(guide != c.units.end() && guide->deploy == "join");
        c.places[0].unit = guide->id;
        CHECK(validate(q, copy).empty() && scene_problem(q, 0).empty() && c.late(*guide));
        CHECK(deploy_unit(q, 0, int(guide - c.units.begin()), "player", "free").empty() && c.places[0].unit.empty() && validate(q, copy).empty());
    }
    p.items.push_back({{"salve", "Salve"}, 2, {}, "IID_HERB"}); // carried by nobody
    p.chapters[0].places[0].item = "salve";
    Project shown;
    std::vector<int> from;
    CHECK(rd::stage(p, 0, shown, from).empty() && shown.chapters[0].places.empty() && find_id(shown.items, "salve") < 0);
    CHECK(rd::stage(p, 0, shown, from, true).empty() && find_id(shown.items, "salve") >= 0 && find_id(shown.characters, "guard") >= 0);
    CHECK(needed(p.chapters[0], {1, 0}) && !needed(p.chapters[0], {1, 1}) && !fits(p.chapters[0], {"well", {1, 0}}));
    // A chest closes its tile and takes no scenery. The Scene shows its model.
    p.chapters[0].places[0] = {"chest", {1, 0}, {}, {}, "salve"};
    CHECK(validate(p, copy).empty() && scene_problem(p, 0).empty());
    CHECK(!needed(p.chapters[0], {1, 0}) && barred(p.chapters[0], {1, 0}) && !fits(p.chapters[0], {"tree", {1, 0}, 0, false}));
    CHECK(!move_unit(p.chapters[0], 1, {1, 0}));
    CHECK(references(p, Table::Items, "salve").back().label.find("Chest 1") != string::npos);
    CHECK(rd::stage(p, 0, shown, from).empty() && shown.chapters[0].places.empty() && shown.chapters[0].props.back().model == rd::chest.key);
    CHECK(rd::stage(p, 0, shown, from, true).empty() && shown.chapters[0].places.size() == 1 && find_id(shown.items, "salve") >= 0);
    rd::Plan plan;
    CHECK(rd::lay(p, p.chapters[0], plan).empty() && plan.props.back().kind == &rd::chest);
    p.chapters[0].props.push_back({"tree", {1, 0}});
    CHECK(scene_problem(p, 0).find("chest at 1, 0") != string::npos);
    p.chapters[0].props.pop_back();
    // A door does the same, and the Scene shows it closed and turned.
    p.chapters[0].places[0] = {"door", {1, 0}, {}, {}, {}, 1};
    CHECK(validate(p, copy).empty() && scene_problem(p, 0).empty());
    CHECK(!needed(p.chapters[0], {1, 0}) && barred(p.chapters[0], {1, 0}) && !move_unit(p.chapters[0], 1, {1, 0}));
    CHECK(rd::stage(p, 0, shown, from).empty() && shown.chapters[0].places.empty());
    CHECK(shown.chapters[0].props.back().model == rd::door.key && shown.chapters[0].props.back().turn == 1);
    CHECK(rd::lay(shown, shown.chapters[0], plan = {}).empty() && plan.props.back().kind == &rd::door);
    CHECK(rd::lay(p, p.chapters[0], plan = {}).empty() && plan.props.back().kind == &rd::door && plan.props.back().turn == 1);
    CHECK(plan.terrain[1].rules() == rd::door.terrain && plan.terrain[1].name != rd::door.terrain);
    // So does a cracked wall.
    p.chapters[0].places[0] = {"wall", {1, 0}, {}, {}, {}, 1, 20};
    CHECK(validate(p, copy).empty() && scene_problem(p, 0).empty() && barred(p.chapters[0], {1, 0}));
    CHECK(rd::stage(p, 0, shown, from).empty() && shown.chapters[0].props.back().model == rd::cracked.key);
    CHECK(rd::lay(shown, shown.chapters[0], plan = {}).empty() && plan.props.back().kind == &rd::cracked);
    CHECK(rd::lay(p, p.chapters[0], plan = {}).empty() && plan.props.back().kind == &rd::cracked && plan.terrain[1].rules() == rd::cracked.terrain);
    { // A dead tree closes its tile too, and keeps the one it falls on free. The Scene shows it standing.
        auto wood = p;
        auto& c = wood.chapters[0];
        Place tree{"tree", {1, 0}};
        tree.hp = 20, tree.terrain = "path";
        CHECK(turn_tree(c, tree));
        c.places = {tree};
        CHECK(validate(wood, copy).empty() && scene_problem(wood, 0).empty() && barred(c, {1, 0}) && falls_on(c, tree.to) && !fits(c, {"barrel", tree.to}));
        CHECK(encode(wood).at("chapters/crossing.json").find("\"terrain\": \"path\"}") != string::npos);
        CHECK(rd::stage(wood, 0, shown, from).empty() && shown.chapters[0].props.back().model == rd::snag.key);
        CHECK(rd::lay(shown, shown.chapters[0], plan = {}).empty() && plan.props.back().kind == &rd::snag);
        CHECK(rd::lay(wood, c, plan = {}).empty() && plan.props.back().kind == &rd::trunk && plan.props[plan.props.size()-2].kind == &rd::snag);
        CHECK(same(plan.props.back().root(), plan.props[plan.props.size()-2].tile) && plan.terrain[1].rules() == rd::snag.terrain);
        CHECK(!can_resize(c, 1, 1));
        rename_refs(wood, Table::Terrain, "path", "ford");
        CHECK(c.places[0].terrain == "ford");
        wood.terrain.push_back({{"lake", "Lake"}});
        wood.terrain.back().radiant = "deep";
        c.places[0].terrain = "lake";
        CHECK(rd::lay(wood, c, plan = {}).find("nobody can stand on it") != string::npos);
    }
    { // Units stand on a ballista. Its model is in the Scene.
        auto range = p;
        range.items.push_back({{"arbalest", "Arbalest"}, 5, {}, "IID_LONGARCH"});
        auto& c = range.chapters[0];
        c.places[0] = {"ballista", {1, 0}, {}, {}, "arbalest", 3};
        CHECK(validate(range, copy).empty() && scene_problem(range, 0).empty() && needed(c, {1, 0}) && !barred(c, {1, 0}));
        CHECK(encode(range).at("chapters/crossing.json").find("{\"kind\": \"ballista\", \"x\": 1, \"y\": 0, \"item\": \"arbalest\", \"turn\": 3}") != string::npos);
        CHECK(rd::stage(range, 0, shown, from).empty() && shown.chapters[0].places.empty() && shown.chapters[0].props.back().model == rd::ballista.key);
        CHECK(rd::lay(shown, shown.chapters[0], plan = {}).empty() && plan.props.back().kind == &rd::ballista);
        CHECK(rd::lay(range, c, plan = {}).empty() && plan.props.back().kind == &rd::ballista && plan.props.back().turn == 3 && plan.terrain[1].rules() == rd::ballista_ground);
        c.units[0].position = {1, 0};
        CHECK(validate(range, copy).empty() && scene_problem(range, 0).empty());
        CHECK(references(range, Table::Items, "arbalest").back().label.find("Ballista 1") != string::npos);
        CHECK(rd::arch("IID_KILLERARCH") && !rd::arch("IID_ONAGER") && !rd::arch(""));
    }
    { // A house next to a visit that can be destroyed gets the ruin that it leaves, on its own tiles.
        rd::Piece cottage;
        cottage.key = "bmap0202/house_crm01", cottage.label = "Cottage", cottage.map = "bmap0202", cottage.model = "house_crm01";
        cottage.width = 3, cottage.depth = 2, cottage.terrain = "\x96\xaf\x89\xc6";
        rd::learn(std::vector<rd::Piece>{cottage});
        auto town = p;
        auto& c = town.chapters[0];
        c.map.assign(4, std::vector<string>(8, c.map[0][0]));
        c.heights.clear(), c.units.clear(), c.reach.reset();
        c.props = {{cottage.key, {0, 0}}, {cottage.key, {4, 0}}};
        c.places = {{"visit", {1, 2}, {}, "Go."}};
        const auto ruins = [&] { return std::count_if(plan.props.begin(), plan.props.end(), [](auto& prop) { return prop.kind == &rd::ruin; }); };
        CHECK(rd::lay(town, c, plan = {}).empty() && plan.props.size() == 2 && ruins() == 0);
        c.places[0].destroyable = true;
        CHECK(rd::lay(town, c, plan = {}).empty() && plan.props.size() == 3 && ruins() == 1 && plan.props[0].kind == &rd::ruin && same(plan.props[0].tile, plan.props[1].tile));
        c.places[0].position = {1, 3}; // too far from both
        CHECK(rd::lay(town, c, plan = {}).empty() && ruins() == 0);
    }
    // The item of a victory and the character of a personal weapon follow their records, also to a chapter tried alone.
    p.chapters[0].places.clear();
    p.chapters[0].prize = "salve";
    p.items[size_t(find_id(p.items, "salve"))].only = "guard";
    CHECK(references(p, Table::Items, "salve").back().label.find("Victory") != string::npos && references(p, Table::Characters, "guard").front().path.find("/items/") != string::npos);
    CHECK(rd::stage(p, 0, shown, from, true).empty() && find_id(shown.items, "salve") >= 0 && find_id(shown.characters, "guard") >= 0);
    rename_refs(p, Table::Items, "salve", "balm");
    rename_refs(p, Table::Characters, "guard", "keeper");
    CHECK(p.chapters[0].prize == "balm" && p.items[size_t(find_id(p.items, "salve"))].only == "keeper");
    rename_refs(p, Table::Characters, "keeper", "guard");
    p.items[size_t(find_id(p.items, "salve"))].only.clear();
    p.chapters[0].prize.clear();
    p.chapters[0].places.emplace_back();
    p.chapters[0].places[0] = {"visit", {1, 0}, "guard", "Go.", "salve"};
    p.terrain[0].radiant = "deep"; // the bank
    p.chapters[0].units[2].position = {3, 1};
    p.chapters[0].units[1].position = {1, 1};
    CHECK(scene_problem(p, 0).find("1, 0") != string::npos);
    p.chapters[0].places.clear();
    CHECK(scene_problem(p, 0).empty());

    // A shop: units stand on it, its stock follows the items, and a chapter tried alone takes them and the gold along.
    p.items.push_back({{"balm", "Balm"}, 3, {}, "IID_HERB"});
    p.items.back().price = 300;
    p.gold = 1200;
    p.chapters[0].places.emplace_back();
    p.chapters[0].places[0].position = {1, 1};
    p.chapters[0].units[1].position = {4, 0};
    p.chapters[0].places[0].kind = "vendor";
    p.chapters[0].places[0].stock = {"salve", "balm"};
    CHECK(validate(p, copy).empty() && scene_problem(p, 0).empty() && needed(p.chapters[0], {1, 1}) && !barred(p.chapters[0], {1, 1}));
    CHECK(references(p, Table::Items, "balm").back().label.find("Vendor 1") != string::npos);
    CHECK(rd::stage(p, 0, shown, from, true).empty() && find_id(shown.items, "balm") >= 0 && shown.gold == 1200);
    CHECK(rd::stage(p, 0, shown, from).empty() && shown.chapters[0].places.empty() && find_id(shown.items, "balm") < 0);
    p.items.back().id = "ointment";
    rename_refs(p, Table::Items, "balm", "ointment");
    CHECK((p.chapters[0].places[0].stock == Names{"salve", "ointment"}) && validate(p, copy).empty());
    rename_refs(p, Table::Items, "ointment", "salve"); // which it sells already
    CHECK(p.chapters[0].places[0].stock == Names{"salve"} && validate(p, copy).empty());
    CHECK(rd::sells("armory", "flame") && rd::sells("vendor", "flame") && rd::sells("vendor", "rod") && !rd::sells("armory", "rod"));
    CHECK(rd::sells("secret", "sword") && rd::sells("secret", "rod") && rd::sells("secret", "item") && !rd::sells("secret", "blow"));
    CHECK(rd::sells("armory", "sword") && !rd::sells("vendor", "sword") && !rd::sells("armory", "blow") && !rd::sells("vendor", "blow"));

    // Moments: they live with their lines, take the units they need, and stay out of the Scene.
    p = doc.project;
    auto& crossing = p.chapters[0];
    const auto talks = crossing.events.size();
    crossing.events.push_back({"start", "nell", "Now.", {}, "left"});
    add_moment(crossing, int(talks));
    CHECK(crossing.moments.size() == 1 && crossing.moments[0].id == crossing.events[talks].trigger && moment_name(crossing.moments[0]) == "Turn 2");
    CHECK(moment_of(crossing, crossing.moments[0].id) == 0 && moment_of(crossing, "start") == -1 && validate(p, copy).empty());
    for (auto* kind : {"area", "talk", "battle", "death", "turn", "talk"}) {
        CHECK(set_moment(crossing, 0, kind, {4, 1}).empty() && crossing.moments[0].kind == kind && validate(p, copy).empty());
        CHECK(rd::stage(p, 0, shown, from).empty() && shown.chapters[0].moments.empty());
        CHECK(rd::stage(p, 0, shown, from, true).empty() && shown.chapters[0].moments.size() == 1 && shown.chapters[0].events.back().side == "left");
        if (string(kind) == "area") CHECK(!can_resize(crossing, 4, 3) && crossing.moments[0].position.x == 4);
    }
    { // an arrival needs somebody who comes later
        auto q = p;
        auto& c = q.chapters[0];
        CHECK(!set_moment(c, 0, "arrival", {4, 1}).empty() && c.moments[0].kind == "talk");
        c.units[2].turn = 2;
        CHECK(set_moment(c, 0, "arrival", {4, 1}).empty() && c.moments[0].unit == c.units[2].id && moment_name(c.moments[0]) == "Arrival" && validate(q, copy).empty());
        c.units[2].turn = 1; // in the enemies' phase
        CHECK(!validate(q, copy).empty());
        c.units[2].enemy_phase = true;
        CHECK(validate(q, copy).empty());
        // Another one may come to the same tile at another time. The scene shows the first, a try has both.
        auto second = c.units[2];
        second.id = "second";
        second.enemy_phase = false;
        second.turn = 2;
        c.units.insert(c.units.begin() + 2, second);
        CHECK(validate(q, copy).empty() && occupant(c, second.position) == 3 && occupant(c, second.position, "second") == 2 && occupant(c, {4, 1}, "second") != 2);
        CHECK(unit_label(q, c, c.units[2]) != unit_label(q, c, c.units[3]));
        CHECK(rd::stage(q, 0, shown, from).empty() && shown.chapters[0].units.size() == 3 && from[2] == 3);
        CHECK(rd::stage(q, 0, shown, from, true).empty() && shown.chapters[0].units.size() == 4);
        { // under a condition. In a try the flags of the chapters before are known, those of this one are not
            auto more = q;
            auto& d = more.chapters[0];
            auto& u = d.units[2];
            const string flag = more.flags[0];
            u.flag = flag;
            CHECK(validate(more, copy).empty() && flag_used(more, flag) && arrival_name(u) == "Turn 2, if " + flag);
            auto renamed = more;
            rename_flag(renamed, flag, "alarm");
            CHECK(renamed.chapters[0].units[2].flag == "alarm" && validate(renamed, copy).empty());
            CHECK(rd::stage(more, 0, shown, from).empty() && !shown.chapters[0].units[2].sometimes());
            CHECK(rd::stage(more, 0, shown, from, true).empty() && shown.chapters[0].units[2].flag == flag && shown.flags == Names{flag}); // never set: never there
            CHECK(validate(shown, copy).empty());
            u.unless = std::exchange(u.flag, {});
            CHECK(rd::stage(more, 0, shown, from, true).empty() && !shown.chapters[0].units[2].sometimes());
            d.moments[0].sets = {flag};
            CHECK(rd::stage(more, 0, shown, from, true).empty() && shown.chapters[0].units[2].unless == flag && shown.flags == Names{flag});
            u.players();
            CHECK(!u.sometimes());
        }
        c.units[2].turn = 1;
        c.units[2].enemy_phase = true;
        CHECK(!validate(q, copy).empty());
        c.units.erase(c.units.begin() + 2);
        CHECK(rd::stage(q, 0, shown, from, true).empty() && shown.chapters[0].moments.size() == 1);
    }
    { // the enemy joins after the talk: its character is in the army as long as that lasts
        auto q = p;
        auto& c = q.chapters[0];
        const auto army = q.army;
        const string foe = c.units[2].id;
        c.moments[0].with = foe;
        CHECK(!set_joins(q, 0, 0, true).empty()); // the watch fights the player in the second chapter too
        q = p;
        q.characters.push_back(q.characters.back());
        q.characters.back().id = "turncoat";
        c.units[2].character = "turncoat";
        c.units[2].drop = c.units[2].items.front();
        c.moments[0].with = foe;
        auto apart = q;
        CHECK(set_joins(q, 0, 0, true).empty() && c.recruits(foe) && c.units[2].drop.empty() && q.army.back() == "turncoat" && validate(q, copy).empty());
        CHECK(deployed(q, "turncoat", true) && !deployed(q, "turncoat", false) && joined_before(q, 1, "turncoat") && !joined_before(q, 0, "turncoat"));
        CHECK(rd::stage(q, 0, shown, from).empty() && rd::stage(q, 0, shown, from, true).empty() && shown.army.back() == "turncoat" && shown.chapters[0].recruits(foe));
        CHECK(!set_victory(c, "boss", {0, 0}).empty()); // nobody else is left to defeat
        auto later = q; // the next chapter shows it, with what it carried
        later.chapters[1].units[1] = {"friend", "turncoat", "player", later.chapters[1].units[1].position, {}, "forced"};
        CHECK(validate(later, copy).empty() && rd::stage(later, 1, shown, from).empty() && shown.chapters[0].units[1].items == c.units[2].items);
        { // then it starts a talk of its own, which sets a flag for a line of this chapter
            auto more = q;
            auto from_unless = q;
            auto& d = more.chapters[0];
            d.moments.push_back({"after", "talk", 0, {}, 1, 1, foe, d.units[1].id, false, {p.flags[0]}});
            d.events.push_back({"after", d.events.back().speaker, "Hello."});
            d.events.push_back({"victory", d.events.back().speaker, "They talked."});
            d.events.back().flag = p.flags[0];
            CHECK(validate(more, copy).empty() && !set_joins(more, 0, 0, false).empty());
            CHECK(rd::stage(more, 0, shown, from, true).empty() && shown.flags == Names{p.flags[0]});
            std::swap(d.events.back().flag, d.events.back().unless);
            CHECK(rd::stage(more, 0, from_unless, from, true).empty() && from_unless.chapters[0].events.back().unless == p.flags[0]);
            CHECK(shown.chapters[0].events.back().flag == p.flags[0] && shown.chapters[0].moments.back().sets == Names{p.flags[0]});
        }
        { // and one more with it, whose character is in the army as long as that lasts
            auto more = q;
            auto& d = more.chapters[0];
            more.characters.push_back(more.characters.back());
            more.characters.back().id = "comrade";
            d.units.push_back(d.units[2]);
            d.units.back().id = d.units.back().character = "comrade";
            d.units.back().position = {0, 0};
            while (occupant(d, d.units.back().position) != int(d.units.size()) - 1) ++d.units.back().position.x;
            d.units.back().turn = 2;
            auto tardy = more;
            CHECK(!set_also(tardy, 0, 0, "comrade", true).empty()); // it could come after the talk
            d.units.back().turn = 0;
            const auto alone = encode(more);
            CHECK(set_also(more, 0, 0, "comrade", true).empty() && d.recruits("comrade") && d.recruits(foe) && more.army.back() == "comrade" && validate(more, copy).empty());
            CHECK(rd::stage(more, 0, shown, from, true).empty() && shown.chapters[0].recruits("comrade"));
            auto turned = more;
            CHECK(deploy_unit(turned, 0, int(d.units.size()) - 1, "player").empty() && turned.chapters[0].moments[0].also.empty() && validate(turned, copy).empty());
            turned = more;
            CHECK(deploy_unit(turned, 0, 2, "player").empty() && !turned.chapters[0].recruits("comrade") && !deployed(turned, "comrade", true) && validate(turned, copy).empty());
            turned = more;
            CHECK(set_joins(turned, 0, 0, false).empty() && turned.army == army && validate(turned, copy).empty());
            CHECK(set_also(more, 0, 0, "comrade", false).empty() && encode(more) == alone);
        }
        auto silent = q;
        silent.chapters[0].events.pop_back();
        drop_silent_moments(silent, 0);
        CHECK(silent.army == army && validate(silent, copy).empty());
        auto turned = q;
        CHECK(deploy_unit(turned, 0, 2, "ally").empty() && turned.army == q.army && turned.chapters[0].recruits(foe) && validate(turned, copy).empty());
        CHECK(deploy_unit(turned, 0, 2, "player").empty() && !turned.chapters[0].recruits(foe) && turned.chapters[0].units[2].deploy == "join" && validate(turned, copy).empty());
        CHECK(set_joins(q, 0, 0, false).empty() && q.army == army && validate(q, copy).empty());
        apart.chapters[0].boss = foe;
        CHECK(!set_joins(apart, 0, 0, true).empty());
    }
    crossing.events[talks].flag = p.flags[0]; // not set yet in the first chapter: nothing is left to say
    CHECK(rd::stage(p, 0, shown, from, true).empty() && shown.chapters[0].moments.empty());
    crossing.units[2].character = "nell"; // a twin
    CHECK(!singular(crossing, crossing.units[0]) && !set_moment(crossing, 0, "battle", {0, 0}).empty() && crossing.moments[0].kind == "talk");
    crossing.events.pop_back();
    drop_silent_moments(crossing);
    CHECK(crossing.moments.empty());

    // The next line of a conversation, and who says it from where.
    p = doc.project;
    {
        auto& c = p.chapters[0];
        auto say = [&](const string& who, const string& side = {}) { c.events.push_back({"start", who, "Words."}); c.events.back().side = side; return int(c.events.size()) - 1; };
        c.events.clear();
        int at = say("nell");
        CHECK(reply(p, c, at).speaker == "nell" && reply(p, c, at).trigger == "start" && reply(p, c, at).text.empty()); // nobody else yet
        at = say("ivo");
        CHECK(reply(p, c, at).speaker == "nell" && reply(p, c, 0).speaker == "nell");
        c.events[size_t(at)].flag = "seen";
        CHECK(reply(p, c, at).flag == "seen");
        c.events.push_back({"victory", "watch", "Words."});
        CHECK(reply(p, c, 2).speaker == "watch" && reply(p, c, 2).trigger == "victory"); // each moment by itself
        CHECK(voices(c, 2).front() == "watch" && voices(c, 0).front() == "nell" && voices(c, 0).size() >= 3);
        // On the map with portraits: from their side, a newcomer from across.
        c.events.clear();
        say("nell", "left"), at = say("ivo", "right");
        CHECK(reply(p, c, at).side == "left");
        recast(c, at, "watch");
        CHECK(c.events[size_t(at)].side == "right" && reply(p, c, at).speaker == "nell");
        // In a scene whoever has a place keeps it, a newcomer takes a free one, and who has left does not answer.
        c.events.clear();
        say("nell", "left"), c.events[0].background = "s/f94";
        at = say("ivo", "right");
        CHECK(reply(p, c, at).speaker == "nell" && reply(p, c, at).side.empty());
        at = say("watch");
        recast(c, at, "watch");
        CHECK(c.events[size_t(at)].side == "center" && validate(p, copy).empty());
        c.events[size_t(at)].mood = "smile";
        recast(c, at, "ivo");
        CHECK(c.events[size_t(at)].side.empty() && c.events[size_t(at)].mood == "smile" && validate(p, copy).empty());
        c.events.push_back({"start", "nell", ""}), c.events.back().leave = true;
        CHECK(reply(p, c, int(c.events.size()) - 1).speaker == "ivo");
        c.events.push_back({"start", "", "The wind."});
        CHECK(reply(p, c, int(c.events.size()) - 1).speaker.empty()); // a text without a name goes on
        c.events.push_back({"start", "nell", "Words."}), c.events.back().illustration = "s/f94";
        at = say("ivo");
        recast(c, at, "ivo");
        CHECK(c.events[size_t(at)].side.empty() && validate(p, copy).empty()); // nobody stands in front of it
    }

    // Units that walk in a line: the first who can, to the tile asked for or the nearest free one.
    p = doc.project;
    {
        auto& c = p.chapters[0];
        const int at = int(c.events.size());
        c.events.push_back({"start", "", ""});
        CHECK(add_walk(c, at, {1, 1}).empty() && add_walk(c, at, {1, 1}).empty() && add_walk(c, at, c.units[0].position).empty());
        auto& walks = c.events.back().walks;
        CHECK(walks.size() == 3 && walks[0].unit == "courier" && same(walks[0].to, {1, 1}) && walks[1].unit == "guide" && walks[2].unit == "sentry");
        CHECK(!same(walks[1].to, {1, 1}) && !same(walks[2].to, c.units[0].position) && validate(p, copy).empty());
        CHECK(!add_walk(c, at, {2, 2}).empty() && walks.size() == 3);
        walks.resize(1);
        walks.push_back({"guide", {int(c.map.front().size())-1, 2}, true});
        CHECK(walk_text(p, c, c.events.back()) == unit_label(p, c, c.units[size_t(find_id(c.units, "courier"))]) + " to 1,1, " + unit_label(p, c, c.units[size_t(find_id(c.units, "guide"))]) + " leaves by 4,2" && validate(p, copy).empty());
        CHECK(!can_resize(c, 4, 3) && can_resize(c, 5, 3));
        // F5 of a chapter whose units are all there keeps the line, and the still scene has no dialogue to play.
        CHECK(rd::stage(p, 0, shown, from, true).empty() && shown.chapters[0].events.back().walks.size() == 2);
        add_moment(c, at);
        CHECK(set_moment(c, 0, "battle", {0, 0}).empty() && c.moments[0].unit == "sentry");
        walks.clear();
        CHECK(add_walk(c, at, {1, 1}).empty() && add_walk(c, at, {2, 2}).empty() && !add_walk(c, at, {3, 2}).empty()); // the sentry is about to fight
        c.units[1].character = "nell"; // a twin
        walks.clear();
        CHECK(!add_walk(c, at, {1, 1}).empty() && walks.empty());
    }

    // An enemy becomes a player: its character enters the army, and joins or is forced as the story asks.
    p = doc.project;
    auto& ford = p.chapters[0];
    auto& hill = p.chapters[1];
    CHECK(deploy_unit(p, 0, 1, "enemy").empty()); // Ivo changes side and leaves the army
    CHECK(ford.units[1].deploy.empty() && ford.units[1].items == Names{"knife"} && p.army == Names{"nell"});
    CHECK(validate(p, copy).empty());
    p.chapters[0].units[1].ai = "walk";
    p.chapters[0].units[1].to = Tile{int(ford.map.front().size())-1,0};
    CHECK(!can_resize(ford,int(ford.map.front().size())-1,int(ford.map.size())));
    p.chapters[0].units[1].turn = 4;
    CHECK(validate(p, copy).empty());
    CHECK(deploy_unit(p, 0, 1, "player").empty()); // and has no behaviour again, but comes at the same turn
    CHECK(ford.units[1].ai.empty() && !ford.units[1].to && ford.units[1].turn == 4 && ford.units[1].deploy == "join" && p.army == Names({"nell", "ivo"}) && validate(p, copy).empty());
    p.chapters[0].units[1].turn = 0;
    // The free place takes a name, then an enemy, then is free again.
    CHECK(deploy_unit(p, 1, 1, "player").empty());
    CHECK(hill.units[1].character == "ivo" && hill.units[1].deploy == "forced" && validate(p, copy).empty());
    CHECK(deploy_unit(p, 1, 1, "player", "free").empty() && hill.units[1].character.empty() && encode(p) == original);
    CHECK(deploy_unit(p, 1, 1, "enemy").empty());
    CHECK(hill.units[1].character == "watch" && hill.units[1].deploy.empty() && validate(p, copy).empty());
    // A forced unit brings no items; one that needs somebody says when nobody is left.
    p = doc.project;
    p.chapters[1].units[2].character = "ivo";
    CHECK(deploy_unit(p, 1, 2, "player").empty() && p.chapters[1].units[2].items.empty());
    CHECK(!deploy_unit(p, 1, 1, "player").empty());
    p.characters.pop_back();
    CHECK(!deploy_unit(p, 1, 1, "enemy").empty());

    // A new chapter is led by someone who cannot have died: Nell, whom every defeat names.
    p = doc.project;
    auto next = blank_chapter(p);
    CHECK(next.units[0].character == "nell" && next.units[0].deploy == "forced" && next.reach->kind == "arrive");
    p.chapters.push_back(next);
    CHECK(validate(p, copy).empty());
    std::swap(p.army[0], p.army[1]); // whatever the order of the army
    CHECK(blank_chapter(p).units[0].character == "nell");
    { // Ways: they follow the names, and go with the chapter they lead to
        auto q = p;
        q.chapters[0].next = {{q.chapters[2].id, "beacon_warned", {}, {"beacon_warned"}, 0, 9, {}, 0, {"nell"}, {"ivo"}}};
        CHECK(validate(q, copy).empty() && flag_used(q, "beacon_warned"));
        CHECK((earlier(q, 2) == std::vector<size_t>{0, 1}) && earlier(q, 1) == std::vector<size_t>{0} && earlier(q, 0).empty());
        CHECK(shown_numbers(q) == (std::vector<int>{1, 2, 3})); // the last one also follows the first
        q.chapters[1].next = {{}}; // to the ending
        CHECK(shown_numbers(q) == (std::vector<int>{1, 2, 2}));
        CHECK(earlier(q, 2) == std::vector<size_t>{0});
        q.chapters[1].next.clear();
        rename_flag(q, "beacon_warned", "seen");
        CHECK(q.chapters[0].next[0].flag == "seen" && q.chapters[0].next[0].flags[0] == "seen" && validate(q, copy).empty());
        q.characters[size_t(find_id(q.characters, "ivo"))].id = "ivor";
        rename_refs(q, Table::Characters, "ivo", "ivor");
        CHECK(q.chapters[0].next[0].above == std::vector<string>{"ivor"} && validate(q, copy).empty());
        auto gone = q;
        gone.chapters[1].departs = {"ivor", "nell"};
        rename_refs(gone, Table::Characters, "ivor", "ivo");
        CHECK(gone.chapters[1].departs == (std::vector<string>{"ivo", "nell"}));
        rename_refs(gone, Table::Characters, "ivo", "nell"); // a replacement that leaves too
        CHECK(gone.chapters[1].departs == std::vector<string>{"nell"});
        q.chapters[0].next[0].flag.clear(), q.chapters[0].next[0].flags.clear(), q.chapters[0].next[0].turns = 0, q.chapters[0].next[0].gained.clear(), q.chapters[0].next[0].above.clear();
        CHECK(validate(q, copy).find("campaign.json#/chapters/1: no way leads to") == 0);
        remove_chapter(q, 2);
        CHECK(q.chapters.size() == 2 && q.chapters[0].next.empty() && validate(q, copy).empty());
    }
    // A broken order stays editable, but is never written.
    doc.before_change();
    std::swap(doc.project.chapters[0], doc.project.chapters[1]);
    doc.refresh();
    CHECK(doc.problem.find("chapters/beacon.json#/units/0/deploy") == 0 && !doc.save().empty());
    CHECK(locate(doc.project, doc.problem).kind == Location::Cell);
    CHECK(!doc.replace(doc.project).empty());
    doc.force(doc.project);
    doc.undo();
    doc.undo();
    CHECK(encode(doc.project) == original && !doc.dirty());
    return 0;
}

// Format 2 in Scene: the chapter as the story brings it if nobody died, and units placed from the disc.
static int check_stage() {
    Document doc;
    CHECK(doc.open("../river-post-2").empty());
    using Names = std::vector<string>;
    using Places = std::vector<int>;
    Project shown;
    Places from;
    rd::Plan layout;
    CHECK(doc.unplayable.empty());
    {
        // Two classes with one base are two classes in the package: they may move differently.
        auto split = doc.project;
        auto other = split.classes[size_t(find_id(split.classes, split.characters[0].class_id))];
        other.id = "other";
        other.move += 1;
        split.classes.push_back(other);
        split.characters[size_t(find_id(split.characters, "ivo"))].class_id = "other";
        CHECK(validate(split, "../river-post-2").empty() && scene_problem(split, 0).empty());
    }
    // Nell and Ivo copy one person: both come in as guests, whichever is first.
    CHECK(rd::stage(doc.project, 0, shown, from).empty() && from == Places({0, 1, 2}));
    CHECK(shown.format == 1 && shown.army.empty() && validate(shown, {}).empty());
    CHECK(!rd::plan(shown, 0, layout).empty() && rd::plan(shown, 0, layout, true).empty());
    CHECK(layout.units[0].player && layout.units[1].player && layout.units[0].pid == layout.units[1].pid);
    CHECK(layout.units[0].guest && layout.units[1].guest && !layout.units[2].guest && layout.units[2].side == 1);
    // The next chapter: Nell with what she joined with, Ivo on the free place.
    CHECK(rd::stage(doc.project, 1, shown, from).empty() && from == Places({0, 1, 2, 3}));
    auto& units = shown.chapters[0].units;
    CHECK(units[0].items == Names({"knife", "lamp"}) && units[1].character == "ivo" && units[1].items == Names{"knife"});
    CHECK(validate(shown, {}).empty() && rd::plan(shown, 0, layout, true).empty());
    const auto first = encode(shown);
    // Another name for the project, a character or the chapter shows nothing new. A free place too many stays empty.
    auto p = doc.project;
    p.name = "Another";
    p.chapters[1].name = "The hill";
    CHECK(rd::stage(p, 1, shown, from).empty() && encode(shown) == first);
    auto& hill = p.chapters[1];
    hill.units.insert(hill.units.begin() + 2, Unit{"third", {}, "player", {1, 1}, {}, "free"});
    CHECK(validate(p, "../river-post-2").empty());
    CHECK(rd::stage(p, 1, shown, from).empty() && from == Places({0, 1, 3, 4}) && encode(shown) == first);
    // Allies and others stand on the map that nobody plays, not in a chapter that is.
    hill.units[3].side = "ally";
    hill.units[4].side = "other";
    CHECK(rd::stage(p, 1, shown, from).empty() && rd::plan(shown, 0, layout, true).empty());
    CHECK(layout.units[2].side == 2 && layout.units[2].guest && layout.units[3].side == 3 && layout.units[3].guest);
    CHECK(!rd::stage(p, 2, shown, from).empty() && !rd::stage(p, -1, shown, from).empty());

    // The other goals: the scene has none of them, a chapter that is played has them all.
    p = doc.project;
    {
        auto& c = p.chapters[0];
        const auto kept = c.reach;
        CHECK(victory_kind(c) == "arrive" && set_victory(c, "boss", {0, 0}).empty() && c.boss == c.units[2].id && !c.reach && c.names(c.boss));
        c.also_lost = {c.units[1].id};
        c.limit = 4;
        CHECK(validate(p, "../river-post-2").empty());
        CHECK(rd::stage(p, 0, shown, from).empty() && shown.chapters[0].boss.empty() && !shown.chapters[0].limit && validate(shown, {}).empty());
        CHECK(rd::stage(p, 0, shown, from, true).empty() && shown.chapters[0].boss == c.boss && shown.chapters[0].limit == 4 && validate(shown, "../river-post-2").empty());
        CHECK(set_victory(c, "survive", {0, 0}).empty() && c.survive == 3 && c.boss.empty() && validate(p, "../river-post-2").empty());
        CHECK(rd::stage(p, 0, shown, from).empty() && !shown.chapters[0].survive && validate(shown, {}).empty());
        CHECK(set_victory(c, "escape", kept->target).empty() && !c.survive && c.reach->unit == c.lose_if_lost && validate(p, "../river-post-2").empty());
        CHECK(rd::stage(p, 0, shown, from).empty() && validate(shown, {}).empty());
        auto twin = c;
        twin.units.push_back(twin.units[2]);
        const auto before = twin.reach->kind;
        CHECK(!set_victory(twin, "boss", {0, 0}).empty() && twin.reach->kind == before);
    }

    // To play with F5: a campaign of one chapter. Everyone joins there; a line follows the flags of the chapters before.
    CHECK(rd::stage(doc.project, 1, shown, from, true).empty() && from == Places({0, 1, 2, 3}));
    auto played = [&]() -> auto& { return shown.chapters[0]; };
    CHECK(shown.format == 2 && shown.army == Names({"nell", "ivo"}) && validate(shown, "../river-post-2").empty() && fe10_limits(shown).empty());
    CHECK(played().id == "beacon" && played().reach->kind == "seize" && played().lose_if_lost == "courier" && played().sets.empty());
    CHECK(played().units[0].deploy == "join" && played().units[0].items == Names({"knife", "lamp"}) && played().units[1].character == "ivo");
    CHECK(played().units[1].deploy == "join" && played().units[2].deploy.empty());
    CHECK(played().events.size() == 2 && played().events[0].flag.empty());
    p = doc.project;
    p.chapters[0].sets.clear(); // nobody sets the flag any more: its line is not said
    { // with `unless` it is the other way round
        auto other = doc.project;
        std::swap(other.chapters[1].events[0].flag, other.chapters[1].events[0].unless);
        CHECK(rd::stage(other, 1, shown, from, true).empty() && played().events.size() == doc.project.chapters[1].events.size()-1);
        other.chapters[0].sets.clear();
        CHECK(rd::stage(other, 1, shown, from, true).empty() && played().events.size() == doc.project.chapters[1].events.size() && !played().events[0].sometimes());
    }
    p.chapters[1].events[1].speaker = "ivo";
    CHECK(rd::stage(p, 1, shown, from, true).empty() && played().events.size() == 1 && played().events[0].trigger == "defeat");
    p.chapters[1].units[1] = p.chapters[1].units[2]; // Ivo is not on the map, and still speaks
    p.chapters[1].units.erase(p.chapters[1].units.begin() + 2);
    CHECK(rd::stage(p, 1, shown, from, true).empty() && shown.army == Names{"nell"} && find_id(shown.characters, "ivo") >= 0);
    CHECK(rd::stage(doc.project, 0, shown, from, true).empty() && played().reach->kind == "arrive" && played().events.size() == 2);
    CHECK(validate(shown, "../river-post-2").empty());

    rd::Catalog catalog;
    catalog.jobs = {{"JID_BLADE", "Myrmidon", "IID_BRONZESWORD", 6, 18, 30}, {"JID_BANDIT", "Bandit", "", 5, 20, 40}};
    catalog.people = {{"PID_EDDIE", "Edward", "JID_BLADE", 2, false},
                      {"PID_A_VERY_LONG_NAME_OF_SOMEONE", "Myrmidon", "JID_BLADE", 0, true}};
    catalog.gear = {{"IID_BRONZESWORD", "Bronze Sword", "sword", "E", 50, 7}, {"IID_IRONSWORD", "Iron Sword", "sword", "D", 40, 8},
                    {"IID_BRONZEAXE", "Bronze Axe", "axe", "E", 50, 7}, {"IID_HEAL", "Heal", "rod", "E", 30, 9}, {"IID_HERB", "Herb", "item", "", 3, 1}};
    // A unit gets a weapon of the campaign that it can use, or none. The database stays as it is.
    p = doc.project;
    auto& edward = p.characters.emplace_back(Character{{"edward", "Edward"}, "runner", 20, "PID_EDDIE"});
    CHECK(rd::weapon_kind("rod") == "staff" && rd::weapon_kind("item").empty());
    CHECK(rd::in_triangle("axe") && rd::in_triangle("fire") && !rd::in_triangle("bow") && !rd::in_triangle("staff") && !rd::in_triangle(""));
    CHECK(weapon_for(p, catalog, edward).empty()); // the knife copies an Iron Sword, of rank D
    catalog.jobs[0].start = {{"sword", "D"}, {"staff", "E"}};
    CHECK(weapon_for(p, catalog, edward) == "knife");
    catalog.values["JID_BLADE"].ranks = {{"sword", "E"}, {"staff", "A"}}; // the best of the class
    CHECK(weapon_for(p, catalog, edward).empty());
    p.items.push_back({{"mend", "Mend"}, 30, {}, "IID_HEAL"});
    CHECK(weapon_for(p, catalog, edward) == "mend"); // nothing to attack with
    catalog.values.clear();
    CHECK(weapon_for(p, catalog, edward) == "knife");
    edward.own.ranks = {{"axe", "E"}}; // the campaign's own rank comes first
    CHECK(weapon_for(p, catalog, edward) == "knife");
    catalog.jobs[0].start.clear();
    CHECK(weapon_for(p, catalog, edward) == "hatchet");
    p.items[1].own.rank = "B";
    CHECK(weapon_for(p, catalog, edward) == "mend" || weapon_for(p, catalog, edward).empty());
    p.items[1].own.rank.clear();
    p.items[1].only = "nell";
    CHECK(weapon_for(p, catalog, edward) != "hatchet");
    p.items[1].only = "edward";
    CHECK(weapon_for(p, catalog, edward) == "hatchet");
    catalog.jobs[0].natural = true;
    CHECK(weapon_for(p, catalog, edward).empty());
    catalog.jobs[0].claws = catalog.jobs[0].weapon; // a beast
    CHECK(weapon_for(p, catalog, edward) == "hatchet");
    catalog.jobs[0].claws.clear();
    catalog.jobs[0].natural = false;

    // A copy stands next to its original, with an ID of the format and outside the army.
    p = doc.project;
    duplicate(p, Table::Characters, 0);
    CHECK(p.characters.size() == 4 && p.characters[1].id == "nell_1" && p.characters[1].name == "Nell (copy)" && p.characters[1].class_id == "runner");
    duplicate(p, Table::Characters, 1);
    CHECK(p.characters[2].id == "nell_2" && p.army == doc.project.army && p.characters[3].id == "ivo");
    p.classes[0].id = "a-class-of-15-c";
    rename_refs(p, Table::Classes, "runner", "a-class-of-15-c");
    duplicate(p, Table::Classes, 0);
    CHECK(p.classes[1].id == "a-class-of-1_1" && p.classes[1].move == p.classes[0].move);
    duplicate(p, Table::Items, 2);
    duplicate(p, Table::Terrain, 0);
    CHECK(p.items[3].id == "lamp_1" && p.items[3].uses == p.items[2].uses && p.terrain[1].radiant == p.terrain[0].radiant);
    CHECK(validate(p, "../river-post-2").empty());

    // Units are named by their character, and by their tile when several have the same name.
    p = doc.project;
    {
        auto& c = p.chapters[0];
        CHECK(unit_label(p, c, c.units[0]) == "Nell");
        auto twin = c.units[2];
        twin.id = "other", twin.position = {5, 0};
        c.units.push_back(twin);
        const auto name = unit_name(p, c.units[2]);
        CHECK(unit_label(p, c, c.units[3]) == name + " (5, 0)" && unit_label(p, c, c.units[2]) == name + " (" + std::to_string(c.units[2].position.x) + ", " + std::to_string(c.units[2].position.y) + ")");
    }

    p = doc.project;
    CHECK(adopt_item(p, catalog, "IID_BRONZESWORD") == "bronzesword");
    auto& ford = p.chapters[0];
    // Edward is not Nell, whose record is a copy of his. As a player unit he joins the army with his weapon.
    int unit = place_unit(p, 0, catalog, "PID_EDDIE", {1, 0}, "player");
    CHECK(unit == 3 && ford.units[3].character == "eddie" && ford.units[3].deploy == "join" && p.army == Names({"nell", "ivo", "eddie"}));
    CHECK(ford.units[3].items == Names{"bronzesword"} && validate(p, "../river-post-2").empty());
    // In the next chapter he has the items of the army; an enemy of a class has its own.
    unit = place_unit(p, 1, catalog, "PID_EDDIE", {2, 0}, "player");
    CHECK(unit >= 0 && p.chapters[1].units[size_t(unit)].deploy == "forced" && p.chapters[1].units[size_t(unit)].items.empty());
    unit = place_unit(p, 1, catalog, "JID_BLADE", {0, 0}, "enemy");
    CHECK(unit >= 0 && p.chapters[1].units[size_t(unit)].items == Names{"bronzesword"} && validate(p, "../river-post-2").empty());
    for (int i = 0; i < 12; ++i) CHECK(!adopt_person(p, catalog, "PID_A_VERY_LONG_NAME_OF_SOMEONE").empty() && !adopt_class(p, catalog, "JID_BLADE").empty());
    for (auto& c : p.characters) CHECK(c.id.size() <= 15);
    CHECK(validate(p, "../river-post-2").empty());
    // A member stays one person when its class changes, and a forced unit still brings nothing.
    const auto count = p.characters.size();
    CHECK(reclass(p, 1, 0, catalog, "JID_BANDIT") && p.characters.size() == count);
    CHECK(p.chapters[1].units[0].character == "nell" && p.chapters[1].units[0].items.empty() && p.chapters[0].units[0].character == "nell");
    // Free places: on the ground and instead of a member, never for the leader or an enemy.
    p = doc.project;
    CHECK(place_unit(p, 1, catalog, free_place, {1, 0}, "player") == 4 && p.chapters[1].units[4].deploy == "free");
    CHECK(place_unit(p, 1, catalog, free_place, {1, 3}, "player") < 0 && place_unit(p, 1, catalog, free_place, {2, 2}, "player") < 0);
    CHECK(place_unit(p, 1, catalog, free_place, {2, 0}, "enemy") < 0 && validate(p, "../river-post-2").empty());
    return 0;
}

int main() {
    auto root = fs::temp_directory_path() / ("fe10-editor-" +
        std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    CHECK(fs::create_directory(root));
    Scratch scratch{root};
    const auto copy = root / fs::u8path("River delta \xC3\xA9");
    Document doc;
    CHECK(doc.open(".", true).empty());
    CHECK(doc.example && !doc.dirty() && doc.problem.empty() && doc.limits.empty());
    CHECK(!doc.save().empty());
    if (check_army(root / "army")) return 1;
    if (check_stage()) return 1;
    CHECK(!check_disc_units(doc.project));
    if (check_rules_staged(doc.project)) return 1;
    if (check_terrain_bonuses()) return 1;
    auto original = encode(doc.project);
    for (const auto& [name, contents] : original) {
        auto source = read(name);
        source.erase(std::remove(source.begin(), source.end(), '\r'), source.end());
        CHECK(source == contents);
    }
    doc.before_change(5);
    doc.current().map[0][0] = "ford";
    doc.before_change(5);
    doc.current().map[0][1] = "ford";
    doc.end_group();
    CHECK(doc.dirty() && doc.can_undo());
    doc.undo();
    CHECK(!doc.dirty() && !doc.can_undo() && doc.can_redo() && encode(doc.project) == original);
    doc.redo();
    CHECK(doc.current().map[0][1] == "ford");
    CHECK(doc.current().map[0][0] == "ford");
    CHECK(doc.save(copy).empty());
    CHECK(!doc.dirty() && !doc.example);
    CHECK(read(copy / "files/river/sign.txt") == read("files/river/sign.txt"));
    CHECK(read(copy / "res/main.luau") == read("res/main.luau"));
    doc.undo();
    CHECK(doc.dirty());
    doc.redo();
    CHECK(!doc.dirty());
    doc.undo();
    doc.before_change();
    doc.current().events[0].text = "A quote \" and a line\nCaf\xC3\xA9";
    CHECK(!doc.can_redo() && doc.dirty());
    CHECK(!can_resize(doc.current(), 4, 3));
    CHECK(!move_unit(doc.current(), 0, {3, 0}));
    CHECK(!move_unit(doc.current(), 0, {-1, 0}));
    CHECK(move_unit(doc.current(), 0, {1, 0}));
    CHECK(doc.save().empty());
    Document reload;
    CHECK(reload.open(copy).empty() && encode(reload.project) == encode(doc.project));
    CHECK(!reload.open(root / "absent").empty() && reload.root() == copy);
    auto candidate = doc.project;
    candidate.characters[0].id = "messenger";
    CHECK(!doc.replace(candidate).empty());
    rename_refs(candidate, Table::Characters, "nell", "messenger");
    CHECK(doc.replace(candidate).empty());
    CHECK(doc.current().events.front().speaker == "messenger");
    CHECK(doc.project.chapters[1].units[0].character == "messenger");
    doc.before_change();
    doc.current().id = "../escape";
    CHECK(!doc.save().empty() && !fs::exists(copy / "escape.json"));
    doc.undo();
    doc.before_change();
    doc.project.chapters.push_back(blank_chapter(doc.project));
    CHECK(doc.save().empty() && fs::exists(copy / "chapters/chapter_1.json"));
    CHECK(!reload.save().empty()); // changed elsewhere
    doc.undo();
    CHECK(doc.save().empty() && !fs::exists(copy / "chapters/chapter_1.json"));
    std::ofstream(copy / "draft.txt") << "draft";
    CHECK(!doc.save(copy).empty());
    CHECK(doc.save().empty() && read(copy / "draft.txt") == "draft");
    fs::create_directory(copy / ".fe10-save");
    CHECK(!doc.save().empty());
    fs::remove(copy / ".fe10-save");
    std::ofstream(copy / "chapters/chapter_1.json") << "other";
    doc.before_change();
    doc.project.chapters.push_back(blank_chapter(doc.project));
    CHECK(!doc.save().empty() && read(copy / "chapters/chapter_1.json") == "other");
    doc.undo();
    CHECK(doc.save().empty() && doc.outside().empty());
    const auto stamp = doc.stamp();
    std::ofstream(copy / "database.json", std::ios::app) << " ";
    CHECK(!doc.save().empty() && doc.stamp() != stamp && doc.outside() == std::vector<string>{"database.json"});
    CHECK(doc.save(root / "rescue").empty());
    CHECK(!fs::exists(root / "rescue/draft.txt"));

    // Another program writes the project while it is open here: both sides are kept until somebody chooses.
    const auto shared = root / "rescue";
    const auto mine = encode(doc.project);
    {
        Document other;
        CHECK(other.open(shared).empty());
        other.before_change();
        other.current().name = "Written elsewhere";
        other.project.chapters.insert(other.project.chapters.begin(), blank_chapter(other.project));
        CHECK(other.save().empty() && fs::exists(shared / "chapters/chapter_1.json"));
    }
    const auto selected = doc.current().id;
    CHECK(!doc.dirty() && doc.outside().size() == 2 && doc.reload().empty());
    CHECK(!doc.dirty() && doc.outside().empty() && doc.chapter == 1 && doc.current().id == selected && doc.current().name == "Written elsewhere");
    doc.undo(); // the version of before is one step away
    CHECK(doc.dirty() && encode(doc.project) == mine);
    doc.redo();
    CHECK(!doc.dirty());
    doc.undo();
    { // Ours wins, and the chapter that was never opened here is not touched
        Document other;
        CHECK(other.open(shared).empty());
        other.before_change();
        other.current().id = "added"; // chapter_1 goes, added comes
        CHECK(other.save().empty() && !fs::exists(shared / "chapters/chapter_1.json"));
    }
    CHECK(!doc.save().empty());
    doc.overrule();
    CHECK(doc.dirty() && doc.save().empty() && !doc.dirty());
    CHECK(fs::exists(shared / "chapters/added.json"));
    Document check;
    CHECK(check.open(shared).empty() && encode(check.project) == mine);
    // A file that is half written: nothing to take, and ours can still replace it, or a deleted one.
    std::ofstream(shared / "campaign.json") << "{";
    fs::remove(shared / "database.json");
    CHECK(!doc.reload().empty() && encode(doc.project) == mine && doc.outside().size() == 2);
    doc.overrule();
    CHECK(doc.dirty() && doc.save().empty() && check.open(shared).empty() && encode(check.project) == mine);

    doc.create();
    CHECK(doc.dirty() && doc.problem.empty() && doc.unplayable.empty() && doc.save(root / "new").empty());
    { // The document says what the game cannot show, for the chapter that is selected.
        const auto fresh = encode(doc.project);
        doc.before_change();
        doc.project.terrain.push_back({{"lake", "Lake"}, "deep"});
        doc.project.chapters.push_back(blank_chapter(doc.project));
        doc.project.chapters[0].map[3][1] = "lake"; // under the leader
        doc.refresh();
        CHECK(doc.problem.empty() && doc.unplayable.find("Move the unit, goal or visit at 1, 3") == 0);
        doc.chapter = 1;
        doc.refresh();
        CHECK(doc.unplayable.empty());
        doc.undo();
        CHECK(doc.unplayable.empty() && encode(doc.project) == fresh);
        // Dialogue that RD cannot show stops the play, not the map.
        auto talk = doc.project;
        talk.chapters[0].events.push_back({"start", talk.characters[0].id, "bad#code"});
        rd::Plan played;
        CHECK(!rd::plan(talk, 0, played).empty() && scene_problem(talk, 0).empty());
    }
    CHECK(reload.open(root / "new").empty() && encode(reload.project) == encode(doc.project));

    CHECK(doc.open(".", true).empty());
    rd::Plan layout;
    CHECK(rd::plan(doc.project, 0, layout).empty());
    CHECK(layout.units.size() == 2 && layout.units[0].player && !layout.units[1].player);
    CHECK(same(layout.units[0].tile,{15,18}) && same(layout.units[1].tile,{18,17}));
    CHECK(layout.goal && same(*layout.goal,{19,18}));
    CHECK(layout.units[0].inventory.size() == 2 && layout.units[0].uses[0] == 3);
    CHECK(layout.dialogue.size() == 2 && layout.cues.at("start").size() == 1);
    auto files = rd::compile(layout);
    CHECK(files.size() == 3);
    const auto& cmb = files.at("Scripts/C0101.cmb");
    CHECK(cmb[0] == 'c' && cmb[1] == 'm' && cmb[2] == 'b' && cmb[24] == 0x24 && cmb[36] == 44);
    const string program(cmb.begin(),cmb.end());
    CHECK(program.find("UnitGetByPos") != string::npos && program.find("ForceGetCount") == string::npos);
    CHECK(program.find("TalkEvent") != string::npos && program.find("Nell") == string::npos);
    { // Edit mode: same placements, an opening that ends in a yield and a jump back to it
        auto edit = rd::compile(layout, true);
        CHECK(edit.size() == 3 && edit.at("zmap/bmap0101/dispos_n.bin") == files.at("zmap/bmap0101/dispos_n.bin"));
        const auto& still = edit.at("Scripts/C0101.cmb");
        const string text(still.begin(),still.end());
        CHECK(text.find("InstantDisposRank") != string::npos && text.find("MapInfoShow") == string::npos);
        CHECK(text.find("TalkEvent") == string::npos && text.find("UnitGetByPos") == string::npos);
        const uint8_t loop[] = {0x3f, 0x3a, 0xff, 0xfe, 0x45}; // yield; jmp, -2 from its operand: the yield; ret0
        CHECK(std::search(still.begin(),still.end(),std::begin(loop),std::end(loop)) != still.end());
    }
    const auto& n = files.at("zmap/bmap0101/dispos_n.bin");
    CHECK(n[32] == 1 && n[32+4+12] == 15 && n[32+4+13] == 18);
    CHECK(n[32+108] == 1 && n[32+108+4+12] == 18 && n[32+108+4+13] == 17);
    CHECK(rd::plan(doc.project, 1, layout).empty());
    CHECK(!layout.goal && layout.units.size() == 3 && layout.common.at("MPID_TUT_1") == "Nell");
    auto second = rd::compile(layout);
    CHECK(second.at("zmap/bmap0101/dispos_h.bin")[32+108] == 2);
    auto& rout = second.at("Scripts/C0101.cmb");
    CHECK(string(rout.begin(),rout.end()).find("ForceGetCount") != string::npos);
    CHECK(encode(doc.project) == original && !doc.dirty());

    auto changed = doc.project;
    changed.chapters[0].radiant->origin.x = 14;
    changed.characters[0].name = "Vale";
    CHECK(rd::plan(changed, 0, layout).empty());
    CHECK(layout.units[0].tile.x == 14 && layout.common.at("MPID_TUT_1") == "Vale");
    CHECK(rd::compile(layout) != files);
    changed.chapters[0].radiant->origin.x = 2147483647;
    CHECK(!rd::plan(changed, 0, layout).empty());
    changed = doc.project;
    changed.chapters[0].events[0].text = "bad#code";
    CHECK(!rd::plan(changed, 0, layout).empty());
    changed = doc.project;
    changed.chapters[0].events[0].text = string(200,'A');
    CHECK(rd::plan(changed, 0, layout).empty() && layout.cues.at("start").size() >= 3);
    changed.classes[0].radiant = "unknown";
    CHECK(!rd::plan(changed, 0, layout).empty());
    changed = doc.project;
    changed.chapters[0].radiant.reset();
    CHECK(validate(changed,".").empty() && !rd::plan(changed, 0, layout).empty());
    changed.chapters[0].radiant = Scene{"../outside",{0,0}};
    CHECK(!validate(changed,".").empty());

    // Terrain presets change the painted tiles only, on both layers.
    changed = doc.project;
    CHECK(rd::plan(changed, 0, layout).empty() && layout.terrain.empty());
    const auto disc = small_scene(layout.map);
    auto rebuilt = disc;
    CHECK(rd::scene(rebuilt, layout).empty() && rebuilt == disc);
    changed.terrain[1].radiant = "shallows";
    CHECK(rd::plan(changed, 0, layout).empty() && layout.terrain.size() == 3);
    CHECK(same(layout.terrain[0].tile,{17,17}) && same(layout.terrain[2].tile,{17,19}));
    CHECK(rd::scene(rebuilt, layout).empty() && rebuilt != disc);
    auto again = disc;
    CHECK(rd::scene(again, layout).empty() && again == rebuilt);
    const string shallows = "\x90\xf3\x90\xa3\x82\x50";
    for (int y = 0; y < rd::scene_height; ++y) {
        for (int x = 0; x < rd::scene_width; ++x) {
            const string want = x == 17 && y >= 17 && y <= 19 ? shallows : "old";
            auto main = panel_at(rebuilt, layout.map, x, y), roof = panel_at(rebuilt, layout.map, x, y, true);
            CHECK(main.terrain == want && main.height == 3 && roof.terrain == want && roof.height == 9);
        }
    }
    auto other = layout;
    // Another chapter slot gets the same scene under its own name.
    other.map = "bmap0102";
    again = disc;
    CHECK(rd::scene(again, other).empty() && again != rebuilt);
    {
        rd::Pack pack, same_pack;
        rd::Image image, same_image;
        CHECK(open_scene(again, pack, image) && open_scene(rebuilt, same_pack, same_image));
        CHECK(image.data == same_image.data && image.labels.size() == same_image.labels.size());
        for (auto& label : same_image.labels) {
            auto moved = image.find(other.map + label.name.substr(label.name.find(':')));
            CHECK(moved && moved->offset == label.offset && !image.find(label.name));
        }
    }
    // The archive of another scene is refused, with and without painted terrain.
    const auto foreign = small_scene("bmap0000");
    again = foreign;
    CHECK(!rd::scene(again, layout).empty() && again == foreign);
    other = layout;
    other.terrain.clear();
    CHECK(!rd::scene(again, other).empty() && again == foreign);
    again = disc;
    layout.terrain[0].tile.x = rd::scene_width;
    CHECK(!rd::scene(again, layout).empty() && again == disc);
    again = {1, 2, 3};
    CHECK(!rd::scene(again, layout).empty());
    changed.terrain[1].radiant = "lava";
    CHECK(!rd::plan(changed, 0, layout).empty());

    // A flat map: the chapter's grid inside a margin, over a ground of our own.
    changed = doc.project;
    changed.chapters[0].radiant = Scene{rd::flat_scene, {7, 6}};
    changed.terrain[1].radiant = "shallows";
    rd::Plan flat;
    CHECK(rd::plan(changed, 0, flat).empty() && flat.flat && flat.map == "bmap0101");
    CHECK(flat.width == 19 && flat.height == 15 && same(flat.margin, {7, 6}) && flat.terrain.size() == 15);
    CHECK(flat.units.size() == 2 && same(flat.units[0].tile, {7, 7}) && same(flat.units[1].tile, {10, 6}));
    CHECK(flat.goal && same(*flat.goal, {11, 7}));
    auto flat_disc = small_scene(flat.map);
    auto flat_made = flat_disc;
    CHECK(rd::scene(flat_made, flat, ground_disc).empty() && flat_made != flat_disc && flat_made != rebuilt);
    // Refused, archive unchanged: no disc, a map missing on it, ground sheets of another game.
    for (const rd::Disc& bad : {rd::Disc{}, rd::Disc([](const string& path, rd::Bytes& to) { return path != "zmap/bmap0203/map.cmp" && ground_disc(path, to); }),
                                rd::Disc([](const string& path, rd::Bytes& to) { return ground_disc(path == "zmap/bmap0203/map.cmp" ? "" : path, to) || (to = flat_sheets(), true); })}) {
        auto kept = flat_disc;
        CHECK(!rd::scene(kept, flat, bad).empty() && kept == flat_disc);
    }
    auto flat_again = flat_disc;
    CHECK(rd::scene(flat_again, flat, ground_disc).empty() && flat_again == flat_made);
    { // fog: one byte of the header of the map, and nothing else
        auto dark = changed;
        dark.chapters[0].fog = 3;
        rd::Plan foggy;
        auto made = flat_disc;
        rd::Pack one, two;
        rd::Image clear, shaded;
        CHECK(!flat.fog && rd::plan(dark, 0, foggy).empty() && foggy.fog && rd::scene(made, foggy, ground_disc).empty());
        CHECK(open_scene(flat_made, one, clear) && open_scene(made, two, shaded));
        const auto* head = clear.find("bmap0101:mapdata");
        CHECK(head && shaded.data[head->offset + 0x12] == rd::fog_shade);
        clear.data[head->offset + 0x12] = rd::fog_shade;
        CHECK(clear.data == shaded.data);
    }
    rd::Pack flat_pack, disc_pack;
    rd::Image out, in;
    CHECK(open_scene(flat_made, flat_pack, out) && open_scene(flat_disc, disc_pack, in));
    // Our own files, none of the scene's.
    const char* const kept[]{"ground.g", "ground.gs", "texpack.tpl", "map.bin"};
    CHECK(flat_pack.size() == 4);
    for (size_t i = 0; i < 4; ++i) {
        CHECK(flat_pack[i].name == kept[i] && !flat_pack[i].data.empty());
        for (auto& e : disc_pack) CHECK(e.data != flat_pack[i].data);
    }
    // The sections that remain, stored by name, 4-byte aligned. No roof, no base layer.
    std::vector<string> wanted;
    for (const char* name : {"mapdata", "mapdesc", "mapinst", "panelindex", "uniquepanel", "baseindex",
                             "basepanel", "maplight", "mapfog", "mapshader"}) wanted.push_back("bmap0101:" + string(name));
    std::sort(wanted.begin(), wanted.end());
    CHECK(out.labels.size() == wanted.size() && out.exports == 0);
    for (size_t i = 0; i < wanted.size(); ++i) CHECK(out.labels[i].name == wanted[i] && out.labels[i].offset % 4 == 0);
    CHECK(!out.find("bmap0101:roofindex") && !out.find("bmap0101:roofpanel"));
    auto at = [&](const char* name) { return size_t(out.find(string("bmap0101:") + name)->offset); };
    auto old = [&](const char* name) { return size_t(in.find(string("bmap0101:") + name)->offset); };
    const auto& d = out.data;
    const size_t head = at("mapdata");
    CHECK(d[head] == 4 && d[head+2] == 19 && d[head+3] == 15 && d[head+17] == 6);
    CHECK(d[head+4] == 0 && d[head+5] == 1 && d[head+6] == 0 && d[head+7] == 1);
    CHECK(d[head+8] == in.data[old("mapdata")+8] && rd::be(d, head+20) == 5);
    // The ground model is ours: "ground", flags 0x112, size + 2 aprons, bounds and one placement.
    const int apron = rd::apron, total_w = 19 + 2*apron, total_h = 15 + 2*apron;
    auto real = [&](size_t i) { uint32_t bits = rd::be(d, i); float f; std::memcpy(&f, &bits, 4); return f; };
    const size_t desc = at("mapdesc");
    CHECK(string(reinterpret_cast<const char*>(d.data() + rd::be(d, desc+28))) == "ground" && rd::be(d, desc+24) == 0x112);
    CHECK(d[desc+32] == total_w && d[desc+33] == total_h);
    CHECK(real(desc) == 0 && real(desc+4) == -1 && real(desc+8) == 0);
    CHECK(real(desc+12) == total_w*5.f && real(desc+16) == 1 && real(desc+20) == total_h*5.f);
    const size_t place = at("mapinst");
    CHECK(d[place+1] == uint8_t(-apron) && d[place+2] == uint8_t(-apron) && d[place+6] == 0 && d[place+7] == 0);
    CHECK(d[place+10] == 18 && d[place+11] == 14 && rd::be(d, place+12) == 0 && d[place+16] == 64);
    // Every grid cell and the margin.
    const string closed = "\x90\x69\x93\xfc\x8b\xd6\x8e\x7e", plain = "\x95\xbd\x92\x6e", shallows_name = "\x90\xf3\x90\xa3\x82\x50";
    const auto& grid = changed.chapters[0].map;
    CHECK(grid.size() == 3 && grid[0].size() == 5);
    auto name_at = [&](size_t field) { return string(reinterpret_cast<const char*>(d.data() + rd::be(d, field))); };
    for (int y = 0; y < 15; ++y) {
        for (int x = 0; x < 19; ++x) {
            const int gx = x - 7, gy = y - 6;
            string want = closed;
            if (gx >= 0 && gx < 5 && gy >= 0 && gy < 3) want = grid[gy][gx] == "ford" ? shallows_name : plain;
            const size_t cell = at("panelindex") + 2*(y*19 + x);
            const size_t panel = at("uniquepanel") + 12*(d[cell]*256 + d[cell+1]);
            CHECK(panel + 12 <= at("uniquepanel") + 12*3 && name_at(panel+8) == want);
            for (int i = 0; i < 8; ++i) CHECK(d[panel+i] == 0);
            const size_t base = at("baseindex") + 2*(y*19 + x);
            CHECK(d[base] == 0 && d[base+1] == 0);
        }
    }
    for (int i = 0; i < 8; ++i) CHECK(d[at("basepanel")+i] == 0);
    CHECK(name_at(at("basepanel")+8) == closed);
    // Fog comes from the scene, light and shader from the map that lends the grass. The shader loses its material override.
    rd::Bytes day_file;
    rd::Pack day_pack;
    rd::Image day;
    CHECK(ground_disc("zmap/bmap0202/map.cmp", day_file) && open_scene(day_file, day_pack, day));
    auto lent = [&](const char* name) { return size_t(day.find(string("bmap0202:") + name)->offset); };
    for (int i = 0; i < 32; ++i) CHECK(d[at("maplight")+i] == day.data[lent("maplight")+i]);
    for (int i = 0; i < 12; ++i) CHECK(d[at("mapfog")+i] == in.data[old("mapfog")+i]);
    for (int i = 0; i < 24; ++i) CHECK(d[at("mapshader")+i] == (i == 18 ? 0 : day.data[lent("mapshader")+i]));
    // The node file: one node, no relatives, identity matrices.
    const auto& node = flat_pack[0].data;
    CHECK(node.size() > 0x100 && rd::be(node, 8) == 1 && rd::be(node, 16) == ~0u && rd::be(node, 20) == ~0u && rd::be(node, 24) == ~0u);
    auto identity = [&](size_t at) {
        for (int i = 0; i < 12; ++i) {
            uint32_t bits = rd::be(node, at + 4*i);
            float f;
            std::memcpy(&f, &bits, 4);
            if (f != (i % 5 ? 0.f : 1.f)) return false;
        }
        return true;
    };
    CHECK(identity(32) && identity(32 + 48 + 124) && string(reinterpret_cast<const char*>(node.data() + node.size()) - 8) == "unknown");
    // The model: each tile of the area, apron included, drawn once with its terrain's texture.
    std::vector<int> want(size_t(total_w)*total_h, look("earth"));
    for (auto& p : flat.terrain)
        for (auto& g : rd::grounds)
            if (p.name == g.name) want[size_t(p.tile.y + apron)*total_w + p.tile.x + apron] = look(g.look);
    CHECK(check_ground(flat_pack[1].data, total_w, total_h, want, flat));
    CHECK(check_textures(flat_pack[2].data, want));
    { // Every other ground texture of the disc, some at a time. The rules and the rest of the map stay the same.
        for (size_t i = 0; i < std::size(rd::looks); ++i)
            CHECK(string(rd::looks[i].key) == terrain_looks[i] && look(terrain_looks[i]) == int(i));
        auto painted = flat;
        auto tiles = want;
        for (size_t next = 0; next < std::size(rd::looks);) {
            for (auto& p : painted.terrain) {
                p.look = &rd::looks[next++ % std::size(rd::looks)];
                tiles[size_t(p.tile.y + apron)*total_w + p.tile.x + apron] = int(p.look - rd::looks);
            }
            auto made = flat_disc;
            rd::Pack pack;
            rd::Image image;
            CHECK(rd::scene(made, painted, ground_disc).empty() && open_scene(made, pack, image) && image.data == d);
            CHECK(check_ground(pack[1].data, total_w, total_h, tiles, painted) && check_textures(pack[2].data, tiles));
        }
        // A project names one. It needs no record of its own, unlike bonuses.
        auto named = changed;
        named.terrain[1].look = "snow";
        rd::Plan snow;
        CHECK(!named.terrain[1].changed() && rd::plan(named, 0, snow).empty() && snow.terrain.size() == flat.terrain.size());
        for (size_t i = 0; i < flat.terrain.size(); ++i) {
            const auto& was = flat.terrain[i];
            CHECK(snow.terrain[i].rules() == was.rules());
            const auto& map = named.chapters[0].map;
            const bool there = map[size_t(was.tile.y - flat.margin.y)][size_t(was.tile.x - flat.margin.x)] == named.terrain[1].id;
            CHECK(snow.terrain[i].look == (there ? &rd::look_of("snow") : was.look));
        }
    }
    // Without a preset on any terrain, every tile inside the margin is plain.
    changed.terrain[1].radiant.clear();
    CHECK(rd::plan(changed, 0, flat).empty() && flat.terrain.size() == 15);
    auto plain_made = flat_disc;
    rd::Pack plain_pack;
    rd::Image plain_image;
    CHECK(rd::scene(plain_made, flat, ground_disc).empty() && open_scene(plain_made, plain_pack, plain_image));
    std::fill(want.begin(), want.end(), look("earth"));
    for (auto& p : flat.terrain) {
        CHECK(p.name == plain);
        want[size_t(p.tile.y + apron)*total_w + p.tile.x + apron] = look("grass");
    }
    CHECK(check_ground(plain_pack[1].data, total_w, total_h, want, flat));
    // Heights: a bank, a ditch and a step of 3 tiles. The same corners in the ground, the panels and the base.
    auto& hills = changed.chapters[0];
    hills.heights = {{10, 10, 4, 4, 10, 40}, {10, 12, 4, 4, 10, 40}, {10, 10, 4, 4, 10, 40}, {10, 10, 4, 4, 10, 10}};
    CHECK(rd::plan(changed, 0, flat).empty() && flat.heights.size() == 20*16);
    CHECK(flat.height_at(0, 0) == 10 && flat.height_at(19, 0) == 40 && flat.height_at(19, 15) == 10);
    CHECK(flat.height_at(8, 7) == 12 && flat.height_at(-5, 99) == 10);
    auto hills_made = flat_disc, hills_again = flat_disc;
    rd::Pack hills_pack;
    rd::Image hills_image;
    CHECK(rd::scene(hills_made, flat, ground_disc).empty() && rd::scene(hills_again, flat, ground_disc).empty() && hills_made == hills_again);
    CHECK(open_scene(hills_made, hills_pack, hills_image));
    CHECK(check_ground(hills_pack[1].data, total_w, total_h, want, flat));
    const auto& h = hills_image.data;
    auto spot = [&](const char* name) { return size_t(hills_image.find(string("bmap0101:") + name)->offset); };
    for (auto [index, panels] : {std::pair{"panelindex", "uniquepanel"}, {"baseindex", "basepanel"}})
        for (int y = 0; y < 15; ++y)
            for (int x = 0; x < 19; ++x) {
                const size_t panel = spot(panels) + 12*unsigned_at(h, spot(index) + 2*(y*19 + x));
                for (int i = 0; i < 4; ++i)
                    CHECK(half_at(h, panel + 2*i) == -200*flat.height_at(x + i%2, y + i/2));
            }
    {
        uint32_t bits = rd::be(h, spot("mapdesc") + 16);
        float top;
        std::memcpy(&top, &bits, 4);
        CHECK(top == 21);
    }
    // Scenery. The made-up disc has our own ground under the name of a fence, so no disc file is needed.
    {
        auto yard = changed;
        auto& c = yard.chapters[0];
        c.heights = {{10, 10, 10, 10, 10, 10}, {10, 10, 10, 10, 10, 10}, {10, 10, 10, 10, 14, 14}, {10, 10, 10, 10, 14, 14}};
        c.props = {{"fence-long", {0, 0}, 0}, {"fence-long", {4, 1}, 1}, {"fence", {1, 2}, 2}, {"fence-long", {2, 2}, 2}};
        c.reach->target = {2, 1};
        c.units[0].position = {1, 1};
        c.units[1].position = {3, 0};
        CHECK(rd::plan(yard, 0, flat).empty() && flat.props.size() == 4);
        CHECK(flat.props[1].width() == 1 && flat.props[1].depth() == 2 && same(flat.props[1].tile, {11, 7}));
        auto disc = [&](int width, bool picture) {
            return [&, width, picture](const string& path, rd::Bytes& to) {
                if (path != "zmap/bmap0101/map.cmp") return ground_disc(path, to);
                rd::Pack files = plain_pack;
                rd::Image map = plain_image;
                const size_t desc = map.find("bmap0101:mapdesc")->offset, head = map.find("bmap0101:mapdata")->offset;
                map.data[head + 5] = 2; // the list runs into the next section, as no length says otherwise
                rd::Bytes both(map.data.begin() + desc, map.data.begin() + desc + 0x24);
                map.insert(uint32_t(desc), both);
                for (int i = 0; i < 2; ++i) {
                    const size_t at = desc + 0x24*i;
                    map.data[at + 32] = uint8_t(i ? width : 1);
                    map.data[at + 33] = 1;
                    rd::set_be(map.data, at + 28, uint32_t(map.data.size()));
                    for (char ch : string(i ? "fnce_day02" : "fnce_day01", 11)) map.data.push_back(uint8_t(ch));
                }
                for (auto& label : map.labels) if (label.name == "bmap0101:mapdesc") label.offset = uint32_t(desc);
                const auto shape = files[1].data, node = files[0].data;
                files = {{"texpack.tpl", files[2].data}, {"map.bin", map.write()}, {"fnce_day01.g", node}, {"fnce_day01.gs", shape},
                         {"fnce_day02.g", node}, {"fnce_day02.gs", shape}};
                if (!picture) files[0].data.resize(40);
                to = rd::lz10_write(rd::pack_write(files));
                return true;
            };
        };
        auto made = flat_disc, again = flat_disc;
        CHECK(!rd::scene(made, flat).empty() && !rd::scene(made, flat, ground_disc).empty() && made == flat_disc); // nowhere to take the models from
        CHECK(!rd::scene(made, flat, disc(3, true)).empty() && !rd::scene(made, flat, disc(2, false)).empty());
        CHECK(made == flat_disc);
        const auto why = rd::scene(made, flat, disc(2, true));
        CHECK(why.empty() && rd::scene(again, flat, disc(2, true)).empty() && made == again);
        rd::Pack files;
        rd::Image map;
        CHECK(open_scene(made, files, map) && files.size() == 8 && files[4].name == "fnce_day02.gs");
        // Every texture index of the copy leads to the picture it had.
        const auto& m = map.data;
        auto picture = [](const rd::Bytes& t, size_t i) {
            const size_t head = rd::be(t, 12 + 8*i), data = rd::be(t, head + 8);
            size_t size = 0;
            for (size_t l = 0; l < t[head + 34] + 1u; ++l) size += (unsigned_at(t, head) >> l)*(unsigned_at(t, head) >> l)/2;
            return rd::Bytes(t.begin() + data, t.begin() + data + size);
        };
        rd::Image was, now;
        CHECK(was.read(plain_pack[1].data) && now.read(files[4].data) && was.data.size() == now.data.size());
        const size_t ours = rd::be(plain_pack[2].data, 4), count = unsigned_at(was.data, 0x54);
        CHECK(count && rd::be(files[2].data, 4) == ours + count + 1); // and the white one once more
        for (size_t i = 0; i < count; ++i) {
            const size_t layer = rd::be(was.data, rd::be(was.data, 0x34) + 0x20*i + 0x14);
            const size_t before = unsigned_at(was.data, layer + 4), after = unsigned_at(now.data, layer + 4);
            CHECK(after >= ours && after <= ours + count && picture(files[2].data, after) == picture(plain_pack[2].data, before));
        }
        for (size_t i = 0; i < ours; ++i) CHECK(picture(files[2].data, i) == picture(plain_pack[2].data, i));
        auto find = [&](const char* name) { return size_t(map.find(string("bmap0101:") + name)->offset); };
        CHECK(m[find("mapdata") + 5] == 3 && m[find("mapdata") + 7] == 5);
        // Place, rotation, model, footprint, height: the last one leans on a slope and stands at its foot.
        const int placed[4][8]{{7, 6, 0, 1, 7, 6, 8, 6}, {11, 8, 192, 1, 11, 7, 11, 8}, {8, 8, 128, 2, 8, 8, 8, 8}, {10, 8, 128, 1, 9, 8, 10, 8}};
        for (int i = 0; i < 4; ++i) {
            const size_t at = find("mapinst") + 20*(i + 1);
            const auto& p = placed[i];
            CHECK(m[at+1] == p[0] && m[at+2] == p[1] && m[at+3] == p[2] && m[at+7] == p[3] && m[at+16] == 64);
            for (int k = 0; k < 4; ++k) CHECK(m[at+8+k] == p[4+k]);
            CHECK(rd::be(m, at + 12) == 0xbf800000); // -1 tile, up
        }
        // The rules under it, and the ground a unit would stand on.
        for (auto [x, y, height] : {std::tuple{7, 6, 2900}, {8, 6, 2900}, {11, 7, 2900}, {11, 8, 2900}, {9, 8, 2900}}) {
            const size_t panel = find("uniquepanel") + 12*unsigned_at(m, find("panelindex") + 2*(y*19 + x));
            CHECK(string(reinterpret_cast<const char*>(m.data() + rd::be(m, panel + 8))) == "\x8f\xac\x95\xa8");
            for (int i = 0; i < 4; ++i) CHECK(half_at(m, panel + 2*i) == -height);
            const size_t base = find("basepanel") + 12*unsigned_at(m, find("baseindex") + 2*(y*19 + x));
            for (int i = 0; i < 4; ++i) CHECK(half_at(m, base + 2*i) == -200*flat.height_at(x + i%2, y + i/2));
        }
        // Refused: unknown, over the edge, on a unit, on the goal, on another piece, on a scene of the disc.
        const auto good = c.props;
        for (const Prop& bad : {Prop{"castle", {0, 2}, 0}, {"house", {0, 2}, 0}, {"fence-long", {4, 0}, 0}, {"fence", {1, 1}, 0},
                                {"fence", {2, 1}, 0}, {"fence", {1, 0}, 0}}) {
            c.props = good;
            c.props.push_back(bad);
            CHECK(!rd::plan(yard, 0, flat).empty() && (bad.model == "castle" || !fits(c, bad)));
        }
        c.props = good;
        CHECK(prop_at(c, {4, 2}) == 1 && prop_at(c, {0, 2}) == -1 && fits(c, {"fence", {0, 2}, 0}) && !can_resize(c, 4, 3));
        CHECK(!move_unit(c, 0, {0, 0}) && move_unit(c, 0, {0, 2}));
        c.heights.clear();
        c.radiant = Scene{rd::disc_scene, {15, 17}};
        CHECK(!rd::plan(yard, 0, flat).empty());
    }
    // A piece that units walk over takes nothing from them; `closed` overrides the disc either way.
    {
        rd::Piece thing;
        thing.key = "bmap0101/test_thing";
        thing.label = "Thing";
        thing.map = "bmap0101";
        thing.model = "test_thing";
        thing.width = 2;
        rd::learn(std::vector<rd::Piece>{thing});
        auto yard = changed;
        auto& c = yard.chapters[0];
        c.heights.clear();
        c.props.clear();
        c.reach->target = {2, 1};
        c.units[0].position = {1, 1};
        c.units[1].position = {3, 0};
        rd::Plan bare, under;
        CHECK(rd::plan(yard, 0, bare).empty());
        auto painted = [&] {
            for (size_t i = 0; i < bare.terrain.size(); ++i)
                if (!under.terrain[i].above.empty() || string(under.terrain[i].rules()) != bare.terrain[i].rules()) return false;
            return under.terrain.size() == bare.terrain.size();
        };
        for (Prop walked : {Prop{thing.key, {0, 1}, 0}, {thing.key, {2, 1}, 0}, {"fence", {1, 1}, 0, false}}) {
            c.props.clear();
            CHECK(fits(c, walked));
            c.props = {walked};
            CHECK(rd::plan(yard, 0, under).empty() && under.props.size() == 1 && painted() && !barred(c, walked.position));
            walked.closed = true;
            CHECK(!fits(c, walked, 0));
            c.props = {walked};
            CHECK(!rd::plan(yard, 0, under).empty());
        }
        CHECK(!fits(Chapter(c), {"fence", {1, 1}, 0}));
        c.props = {{thing.key, {0, 2}, 0, true}};
        CHECK(fits(c, c.props[0], 0) && rd::plan(yard, 0, under).empty());
        CHECK(!under.terrain[2*c.map[0].size()].above.empty() && !under.terrain[2*c.map[0].size() + 1].above.empty());
        // Stairs take the unit up whichever way they turn, a bridge lies on the higher bank.
        {
            rd::Piece climb = thing, span = thing;
            climb.key = "bmap0101/test_stairs";
            climb.width = 1;
            climb.depth = 2;
            climb.terrain = span.terrain = "walk";
            climb.deck = rd::Scenery::Stairs;
            span.key = "bmap0101/test_bridge";
            span.deck = rd::Scenery::Bridge;
            rd::learn(std::vector<rd::Piece>{climb, span});
            rd::Plan steps;
            const char* walk = rd::scenery(climb.key)->terrain;
            for (int turn = 0; turn < 4; ++turn) {
                steps.props = {{rd::scenery(climb.key), {3, 3}, turn, walk}};
                const bool across = turn%2;
                const int high = across ? steps.stand_at(turn == 1 ? 3 : 4, 3, turn == 3, 0) : steps.stand_at(3, turn ? 4 : 3, 0, turn == 2);
                const int low = across ? steps.stand_at(turn == 1 ? 4 : 3, 3, turn == 1, 1) : steps.stand_at(3, turn ? 3 : 4, 1, turn == 0);
                CHECK(high == 100 && low == 0 && steps.stand_at(2, 3, 0, 0) == 0);
            }
            steps.heights.assign(size_t(steps.width + 1)*(steps.height + 1), 4);
            steps.heights[size_t(3)*(steps.width + 1) + 5] = 9;
            steps.props = {{rd::scenery(span.key), {3, 3}, 0, rd::scenery(span.key)->terrain}};
            CHECK(steps.stand_at(3, 3, 0, 0) == 90 && steps.stand_at(4, 3, 1, 1) == 90 && steps.stand_at(5, 3, 1, 0) == 40);
            CHECK(!*rd::cover(*rd::scenery(thing.key), {}) && rd::cover(*rd::scenery(span.key), false) == rd::scenery(span.key)->terrain);
        }
        // Two pieces never share a tile, open or not.
        c.props = {{thing.key, {0, 1}, 0}};
        CHECK(!fits(c, {thing.key, {1, 1}, 0}) && !fits(c, {"fence", {0, 1}, 0, false}));
        c.props.push_back({thing.key, {1, 1}, 0});
        CHECK(!rd::plan(yard, 0, under).empty());
        c.props = {{thing.key, {3, 1}, 0}};
        CHECK(move_unit(c, 0, {3, 1}) && move_unit(c, 0, {1, 1}));
        c.props[0].closed = true;
        CHECK(!move_unit(c, 0, {3, 1}) && !move_unit(c, 0, {4, 1}));
        c.props = {{"bmap0101/no_such_thing", {0, 2}, 0}};
        CHECK(rd::plan(yard, 0, under).find("no_such_thing") != string::npos && !move_unit(c, 0, {0, 2}));
    }
    // The gallery without a disc, and with a folder that is none.
    {
        Gallery gallery;
        std::vector<rd::Piece> pieces;
        string error;
        CHECK(gallery.look({Gallery::Subject::Scenery, "bmap0101", "test_thing"}).state == Gallery::Missing);
        CHECK(!gallery.take_pieces(pieces, error));
        CHECK(fs::create_directory(root / "no disc"));
        gallery.open(root / "no disc");
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
        while (!gallery.take_pieces(pieces, error) && std::chrono::steady_clock::now() < until)
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        CHECK(pieces.empty() && !error.empty() && !gallery.take_pieces(pieces, error));
        gallery.close();
        gallery.open(root / "no disc");
        gallery.close();
    }
    // Nobody stands in deep water or on a cliff.
    for (auto key : {"deep", "cliff"}) {
        auto shut = changed;
        shut.chapters[0].heights.clear();
        shut.terrain[1].radiant = key;
        CHECK(shut.chapters[0].map[1][2] == "ford" && rd::plan(shut, 0, flat).empty());
        shut.chapters[0].units[0].position = {2, 1};
        CHECK(!rd::plan(shut, 0, flat).empty());
        shut.chapters[0].units[0].position = {0, 1};
        shut.chapters[0].reach->target = {2, 1};
        CHECK(!rd::plan(shut, 0, flat).empty());
    }
    // The brush: one tile at a height, its neighbours follow. The size of the map can change after it.
    auto dug = doc.project.chapters[0];
    CHECK(dug.heights.empty() && !set_height(dug, {5, 0}, 4) && !set_height(dug, {0, 0}, 101) && dug.heights.empty());
    CHECK(set_height(dug, {2, 1}, 4) && dug.heights.size() == 4 && dug.heights[0] == std::vector<int>(6, ground_level));
    CHECK(dug.heights[1] == std::vector<int>({10, 10, 4, 4, 10, 10}) && dug.heights[2] == dug.heights[1]);
    CHECK(set_height(dug, {4, 2}, 30));
    resize(dug, 7, 5, "bank");
    CHECK(dug.map.size() == 5 && dug.heights.size() == 6 && dug.heights[5] == std::vector<int>({10, 10, 10, 10, 30, 30, 30, 30}));
    resize(dug, 5, 2, "bank");
    CHECK(dug.heights.size() == 3 && dug.heights[2].size() == 6);
    // A scene of the disc keeps its own heights.
    hills.radiant = Scene{rd::disc_scene, {15, 17}};
    CHECK(!rd::plan(changed, 0, flat).empty());
    hills.heights.clear();
    // Refused: a margin of 0, a total that is too small or too large.
    for (auto margin : std::vector<rd::Tile>{{0, 6}, {7, 0}, {6, 5}, {1, 1}, {30, 6}, {7, 31}}) {
        changed.chapters[0].radiant = Scene{rd::flat_scene, margin};
        CHECK(!rd::plan(changed, 0, flat).empty());
    }
    changed.chapters[0].radiant = Scene{rd::flat_scene, {7, 6}};
    CHECK(rd::plan(changed, 0, flat).empty());
    // Refused, archive unchanged: a header of another version.
    for (auto bad : {small_scene(flat.map, 3), small_scene(flat.map, 5)}) {
        auto untouched = bad;
        CHECK(!rd::scene(bad, flat, ground_disc).empty() && bad == untouched);
    }

    // A tiny original fixture, no disc bytes. Unaligned text corrupts RD's
    // adjacent message lookups. Keep the 4-byte alignment under edits.
    rd::Bytes table(32);
    table[3] = 32;
    CHECK(rd::messages(table,{{"X","word"},{"Y","a"}},true));
    CHECK(table[7] == 12 && table[15] == 2 && table[55] == 8);
    CHECK(rd::messages(table,{{"X","Name"}},false));
    CHECK(table[7] == 20 && table[55] == 12 && table[44] == 'N');
    auto before = table;
    CHECK(!rd::messages(table,{{"missing","foo"}},false) && before == table);
    table[55] = 1;
    CHECK(!rd::messages(table,{},true));
    table = before;
    table[59] = 250;
    CHECK(!rd::messages(table,{},true));
    for (size_t i=0; i<before.size(); ++i) {
        rd::Bytes partial(before.begin(),before.begin()+i);
        if (i >= 4) partial[3] = uint8_t(i);
        CHECK(!rd::messages(partial,{},true));
    }
    // The builder without a disc. tools/port/script_checks/campaign checks it with one.
    {
        string error;
        rd::Built built;
        built.files["kept"] = {1};
        int reads = 0;
        const rd::Disc none = [&](const string&, rd::Bytes&) { ++reads; return false; };
        const rd::Disc junk = [](const string&, rd::Bytes& out) { out = {1, 2, 3}; return true; };
        CHECK(!rd::build(doc.project, none, none, built).empty() && reads == 0); // format 1
        auto story = fe10::campaign::load("../river-post-2", error);
        CHECK(story);
        CHECK(rd::build(*story, none, none, built).find("FE10Data.cms") != string::npos && reads == 1);
        CHECK(!rd::build(*story, junk, none, built).empty());
        CHECK(built.files.size() == 1 && built.files.at("kept") == rd::Bytes{1});

        // Overlays against a made-up disc.
        const auto disc_files = root / "disc";
        CHECK(fs::create_directories(disc_files / "Mess"));
        rd::Bytes theirs(4000);
        uint32_t bits = 7;
        for (auto& b : theirs) b = uint8_t((bits = bits*1664525u + 1013904223u) >> 24);
        std::fill(theirs.begin() + 1000, theirs.begin() + 1400, uint8_t(0));
        auto store = [&](const char* name, const rd::Bytes& bytes) {
            std::ofstream(disc_files / name, std::ios::binary).write(reinterpret_cast<const char*>(bytes.data()), std::streamsize(bytes.size()));
        };
        store("Mess/a.m", theirs);
        store("packed.cmp", rd::lz10_write(theirs));
        auto package = fe10::campaign::pack("../river-post-2", error);
        CHECK(package && rd::copied_from_disc(*package, root / "no disc").empty()); // no overlay, nothing to compare
        auto copied = [&](const char* name, const rd::Bytes& bytes) {
            package->project.overlays = {name};
            package->files["files/" + string(name)].assign(bytes.begin(), bytes.end());
            return rd::copied_from_disc(*package, disc_files);
        };
        rd::Bytes own(4000);
        for (auto& b : own) b = uint8_t((bits = bits*1664525u + 1013904223u) >> 24);
        CHECK(copied("Mess/a.m", own).empty() && copied("new/file.bin", own).empty());
        CHECK(copied("new/file.bin", theirs).find("this is Mess/a.m of the disc") != string::npos);
        auto mixed = own;
        std::copy_n(theirs.begin() + 333, 63, mixed.begin() + 901); // one byte short of a run
        CHECK(copied("Mess/a.m", mixed).empty());
        std::copy_n(theirs.begin() + 333, 64, mixed.begin() + 901);
        mixed[900] = uint8_t(theirs[332] + 1);
        CHECK(copied("mess/A.M", mixed).find("still holds parts") != string::npos); // the game ignores capitals
        CHECK(copied("packed.cmp", mixed).find("still holds parts") != string::npos);
        CHECK(copied("packed.cmp", rd::lz10_write(mixed)).find("still holds parts") != string::npos);
        CHECK(copied("other.bin", mixed).empty()); // replaces nothing: only whole copies are found
        mixed = own;
        std::fill_n(mixed.begin(), 400, uint8_t(0));
        CHECK(copied("Mess/a.m", mixed).empty() && copied("Mess/a.m", {}).empty() && copied("Mess/a.m", {1, 2}).empty());
        CHECK(rd::copied_from_disc(*package, root / "no disc") == "Cannot read the files of your disc.");
    }
    rd::Channel producer, consumer;
    CHECK(!consumer.open(root,false));
    CHECK(producer.open(root,true));
    CHECK(!consumer.open(root,true) && consumer.open(root,false));
    producer.get()->frame.turn = 17;
    producer.get()->ready.store(1);
    CHECK(consumer.get()->ready.load() && consumer.get()->frame.turn == 17);
    consumer.get()->buttons.store(rd::Confirm);
    CHECK(producer.get()->buttons.load() == rd::Confirm);
    producer.get()->version = 0;
    CHECK(!consumer.open(root,false));
    if (check_picking()) return 1;
    std::puts("Editing, persistence, native projection and framebuffer transport passed.");
}
