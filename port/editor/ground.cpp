// The ground of a map of our own, written from nothing: a model with one mesh per look, its one-node
// scene and its textures, which come from the maps of the player's own disc, at build time.
// Layouts: docs/formats/graphics.md 2 to 4. Independent checks: tools/formats/{gmodel,tpl}.py.
#include "radiant.hpp"
#include "bytes.hpp"
#include "formats.hpp"
#include "texture.hpp"

#include <algorithm>
#include <array>
#include <cstring>

namespace fe10::editor::rd {
namespace {
constexpr int side = 256;     // a texture covers 4 x 4 tiles
constexpr int levels = 3;     // mip levels, as on the disc
constexpr int tile_units = 5; // model units
constexpr int pos_bits = 5;   // see vertex(): up to 1024 units, about 204 tiles

void half(Bytes& b, int n) {
    b.push_back(uint8_t(n >> 8));
    b.push_back(uint8_t(n));
}
void real(Bytes& b, float f) {
    uint32_t bits;
    std::memcpy(&bits, &f, 4);
    word(b, bits);
}
void pad32(Bytes& b) { while (b.size() % 32) b.push_back(0); }

// The textures of the looks in `used`, in this order, and a white one. The disc's grounds are sheets of squares in 8 x 8 pixel
// blocks (CMPR), so a square is cut out of each mip level without decoding it. `light` gets the map.bin of light_scene.
string textures(const Disc& disc, const std::vector<size_t>& used, Bytes& out, Image& light) {
    if (!disc) return "The ground of a flat map needs the files of the game.";
    std::map<string, std::vector<PackedTexture>> sheets;
    auto open = [&](const string& map) -> string {
        auto [sheet, fresh] = sheets.try_emplace(map);
        if (!fresh) return {};
        const string where = "zmap/" + map + "/map.cmp";
        Bytes archive, raw;
        Pack pack;
        if (!disc(where, archive) || !lz10_read(archive, raw) || !pack_read(raw, pack)) return "Cannot read " + where + " of your disc.";
        for (auto& e : pack) {
            if (e.name == "texpack.tpl") packed_read(e.data, sheet->second);
            if (e.name == "map.bin" && map == light_scene) light.read(e.data);
        }
        return {};
    };
    if (auto why = open(light_scene); !why.empty()) return why;
    std::vector<PackedTexture> made;
    for (const size_t index : used) {
        const auto& from = looks[index];
        if (auto why = open(from.map); !why.empty()) return why;
        const auto& all = sheets[from.map];
        const auto number = [&](size_t at) { return int(be(all[from.picture].head, at) >> 16); };
        if (all.size() <= size_t(from.picture) || all[from.picture].data.empty() || be(all[from.picture].head, 4) != 14 /* CMPR */ ||
            number(0) % side || number(2) % side || number(0) < from.y + from.side || number(2) < from.x + from.side ||
            all[from.picture].head[34] < levels - 1)
            return "The ground textures of zmap/" + string(from.map) + "/map.cmp are not those of the game.";
        const auto& sheet_data = all[from.picture].data;
        const int skip = from.side > side; // a square of 512 pixels gives its smaller levels only
        PackedTexture square;
        half(square.head, side);
        half(square.head, side);
        for (uint32_t n : {14u, 0u, 1u, 1u /* repeat */, 5u, 1u /* trilinear */, 0u}) word(square.head, n);
        square.head.insert(square.head.end(), {0, 0, uint8_t(levels - 1 - skip), 0});
        size_t level = 0;
        for (int l = 0; l < levels; ++l) {
            const int row = (number(2) >> l)/8, size = side >> l << skip, wide = from.side >> l; // rows of blocks of 32 bytes
            for (int y = 0; l >= skip && y < size; y += 8)
                for (int x = 0; x < size; x += 8) {
                    const int u = ((from.x >> l) + x % wide)/8, v = ((from.y >> l) + y % wide)/8;
                    const auto block = sheet_data.begin() + std::ptrdiff_t(level + 32*(size_t(v)*row + u));
                    square.data.insert(square.data.end(), block, block + 32);
                }
            level += size_t(row)*(number(0) >> l)/8*32;
        }
        made.push_back(std::move(square));
    }
    PackedTexture white; // 8 x 8, see model()
    half(white.head, 8);
    half(white.head, 8);
    for (uint32_t n : {0u /* I4 */, 0u, 1u, 1u, 0u, 0u, 0u, 0u}) word(white.head, n);
    white.data.assign(32, 0xff);
    made.push_back(std::move(white));
    out = packed_write(made);
    return {};
}

// A .g file with one node at the origin.
Bytes node() {
    Bytes b;
    for (uint32_t n : {0u, 0x104u, 1u, 0x10u, ~0u, ~0u, ~0u, 0u}) word(b, n);
    auto identity = [&] { for (int i = 0; i < 12; ++i) real(b, i%5 ? 0.f : 1.f); };
    identity();
    for (int i = 0; i < 31; ++i) real(b, i < 3 || i == 30 ? 1.f : 0.f); // scale, the unused rest, quaternion
    identity();
    word(b, 1); // rotation order xyz
    word(b, 0);
    push(b, "unknown");
    return b;
}

struct Normal { int64_t x, y, z; };
int64_t dot(const Normal& a, const Normal& b) { return a.x*b.x + a.y*b.y + a.z*b.z; }

class Mesh {
    const Plan& plan;
    std::map<std::pair<int, int>, int> points;
    std::map<std::array<int, 3>, int> facing{{{0, 64, 0}, 0}};
    Bytes positions, normals{0, 64, 0}; // the first one is straight up

    int at(int x, int y) const { return plan.height_at(x - apron, y - apron); } // tenths of a tile
    // The mean slope of a tile.
    Normal slope(int x, int y) const {
        const int a = at(x, y), b = at(x+1, y), c = at(x, y+1), d = at(x+1, y+1);
        return {a + c - b - d, 20, a + b - c - d};
    }
    // Light runs smoothly over a hill and breaks at an edge: a corner only counts the tiles around it
    // that lean less than about 40 degrees from this one. Integers only, as for the pictures.
    int lean(int x, int y, int i, int j) {
        const Normal own = slope(x, y);
        Normal sum{};
        for (int v = y + j - 1; v <= y + j; ++v)
            for (int u = x + i - 1; u <= x + i; ++u) {
                const Normal n = slope(u, v);
                const int64_t d = dot(own, n);
                if (d > 0 && d*d*10 >= dot(own, own)*dot(n, n)*6) sum = {sum.x + n.x, sum.y + n.y, sum.z + n.z};
            }
        return facing_index(sum);
    }
    int facing_index(const Normal& sum) {
        int64_t length = 1;
        while (length*length < dot(sum, sum)) ++length;
        auto part = [&](int64_t n) { return int((n*64 + (n < 0 ? -length : length)/2)/length); };
        const std::array unit{part(sum.x), part(sum.y), part(sum.z)};
        auto [it, fresh] = facing.try_emplace(unit, int(facing.size()));
        if (fresh) for (int n : unit) normals.push_back(uint8_t(n));
        return it->second;
    }
    // At a half tile, at a height in fortieths of a tile.
    void vertex(Bytes& b, std::pair<int, int> spot, int height, int normal, int coord) {
        auto [it, fresh] = points.try_emplace(spot, int(points.size()));
        if (fresh) for (int n : {spot.first*tile_units*16, height*tile_units*32/40, spot.second*tile_units*16}) half(positions, n);
        half(b, it->second);
        half(b, normal);
        half(b, coord);
    }
public:
    explicit Mesh(const Plan& plan) : plan(plan) {}
    std::vector<Bytes> lists = std::vector<Bytes>(std::size(looks)); // display list of each look

    // Rectangle in tiles, up to 4 x 4 so that the texture coordinates stay in -1 to 0.75.
    void add(size_t kind, int x, int y, int w, int h) {
        bool level = true;
        for (int j = -1; j <= h + 1; ++j) // with the corners around it, for the light
            for (int i = -1; i <= w + 1; ++i) level &= at(x + i, y + j) == at(x, y);
        if (!level && (w > 1 || h > 1)) {
            for (int j = 0; j < h; ++j)
                for (int i = 0; i < w; ++i) add(kind, x + i, y + j, 1, 1);
            return;
        }
        auto& b = lists[kind];
        auto corner = [&](int i, int j) {
            const int px = x + i*w, py = y + j*h;
            vertex(b, {2*px, 2*py}, at(px, py)*4, level ? 0 : lean(x, y, i, j), ((y&3) + j*h)*8 + (x&3) + i*w);
        };
        const int sum = at(x, y) + at(x + w, y) + at(x, y + h) + at(x + w, y + h);
        if (at(x, y) + at(x + w, y + h) == at(x + w, y) + at(x, y + h)) { // a plane
            b.push_back(0x98); // triangle strip
            half(b, 4);
            for (auto [i, j] : {std::pair{0, 0}, {0, 1}, {1, 0}, {1, 1}}) corner(i, j);
        } else { // four triangles around the centre, as the game does for units and tile marks
            b.push_back(0xa0); // triangle fan
            half(b, 6);
            vertex(b, {2*x + 1, 2*y + 1}, sum, facing_index(slope(x, y)), 64 + (y&3)*4 + (x&3));
            for (auto [i, j] : {std::pair{0, 0}, {0, 1}, {1, 1}, {1, 0}, {0, 0}}) corner(i, j);
        }
    }
    size_t size() const { return points.size(); }
    const Bytes& data() const { return positions; }
    const Bytes& directions() const { return normals; }
};

Bytes model(Mesh& mesh, const std::vector<size_t>& used, int width, int height, int top) {
    const auto count = uint32_t(used.size());
    Image image;
    Bytes& b = image.data;
    auto point = [&](size_t field, size_t target) {
        set_be(b, field, uint32_t(target));
        image.pointers.push_back(uint32_t(field));
    };
    Bytes bounds;
    for (float f : {0.f, 0.f, 0.f, float(width*tile_units), top*tile_units/10.f, float(height*tile_units)}) real(bounds, f);
    for (uint32_t n : {0u, 0x20040723u, 0u}) word(b, n);
    b.insert(b.end(), bounds.begin(), bounds.end());
    b.resize(0x4c);
    for (size_t n : {mesh.size(), mesh.directions().size()/3, size_t(80), size_t(0), used.size(), size_t(1), used.size(), size_t(0)})
        half(b, int(n));
    b.insert(b.end(), {pos_bits, 6, 14, 0, 0, 0, 0, 0});

    point(0x24, b.size());
    b.insert(b.end(), mesh.data().begin(), mesh.data().end());
    align(b);
    point(0x28, b.size());
    b.insert(b.end(), mesh.directions().begin(), mesh.directions().end());
    align(b);
    point(0x2c, b.size());
    for (int t = -4; t < 4; ++t)
        for (int s = -4; s < 4; ++s) {
            half(b, s*4096); // a quarter of a texture per tile, 14 fraction bits
            half(b, t*4096);
        }
    for (int t = -7; t < 0; t += 2) // tile centres
        for (int s = -7; s < 0; s += 2) {
            half(b, s*2048);
            half(b, t*2048);
        }
    const size_t materials = b.size(), layers = materials + 0x20*count, group = layers + 2*0x1c*count;
    const size_t meshes = group + 0x24;
    b.resize(meshes + 0x20*count);
    point(0x34, materials);
    point(0x38, group);
    point(0x3c, meshes); // opaque list
    for (uint32_t i = 0; i < count; ++i) {
        const size_t m = materials + 0x20*i, l = layers + 2*0x1c*i, d = meshes + 0x20*i;
        set_be(b, m + 4, 0x0200);      // lit, two layers
        set_be(b, m + 8, 0xccccccff);  // the loader makes this white
        set_be(b, m + 12, 0x000000ff);
        point(m + 20, l);
        // The game multiplies a ground by the texture of its last layer, laid over the whole map: the shadows of
        // the scenery on the disc's maps (mapOverheadTextureStageSetup, mapFieldProjectedTextureSetup). Ours is white. Without it the terrain would darken itself.
        for (int k = 0; k < 2; ++k) {
            const size_t at = l + 0x1c*k;
            set_be(b, at, k ? 0x00010001 : 0x00010000); // no transform; texture x light, which ends the usual chain
            set_be(b, at + 4, (k ? count : i) << 16 | 0x0101);
            set_be(b, at + 16, 0x3f800000); // scale 1, 1
            set_be(b, at + 20, 0x3f800000);
        }
        point(d, group);
        if (i + 1 < count) point(d + 4, d + 0x20);
        set_be(b, d + 8, 0x38000000 | i); // opaque, both sides
        set_be(b, d + 16, 0x4600);     // position, normal and texture indices
        pad32(b);
        point(d + 20, b.size());
        auto& list = mesh.lists[used[i]];
        pad32(list);
        set_be(b, d + 24, uint32_t(list.size()));
        b.insert(b.end(), list.begin(), list.end());
    }
    const size_t none = push(b, "none"), name = push(b, "unknown");
    point(0, name);
    point(group, none);
    for (uint32_t i = 0; i < count; ++i) point(materials + 0x20*i, push(b, "lambert" + std::to_string(i + 2)));
    std::copy(bounds.begin(), bounds.end(), b.begin() + group + 4);
    return image.write();
}
} // namespace

string ground(Pack& out, Image& light, const Plan& plan, const Disc& disc) {
    const auto number = [](const Look& look) { return size_t(&look - looks); };
    const size_t outside = number(look_of(std::end(grounds)[-1].look));
    const int width = plan.width + 2*apron, height = plan.height + 2*apron;
    Mesh mesh(plan);
    auto fill = [&](int x0, int y0, int x1, int y1) {
        for (int y = y0; y < y1; y += 4)
            for (int x = x0; x < x1; x += 4) mesh.add(outside, x, y, std::min(4, x1-x), std::min(4, y1-y));
    };
    // The apron and the margin around the chapter's grid.
    const int left = apron + plan.margin.x, top = apron + plan.margin.y;
    fill(0, 0, width, top);
    fill(0, height - top, width, height);
    fill(0, top, left, height - top);
    fill(width - left, top, width, height - top);
    for (auto& paint : plan.terrain)
        mesh.add(number(*paint.look), paint.tile.x + apron, paint.tile.y + apron, 1, 1);
    const int top_height = plan.heights.empty() ? 0 : *std::max_element(plan.heights.begin(), plan.heights.end());
    std::vector<size_t> used;
    for (size_t i = 0; i < mesh.lists.size(); ++i) if (!mesh.lists[i].empty()) used.push_back(i);
    Bytes pictures;
    if (auto why = textures(disc, used, pictures, light); !why.empty()) return why;
    out = {{"ground.g", node()}, {"ground.gs", model(mesh, used, width, height, top_height)}, {"texpack.tpl", std::move(pictures)}};
    return {};
}
} // namespace fe10::editor::rd
