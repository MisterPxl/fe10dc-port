// The ground of a map of our own, written from nothing: a model with one mesh per terrain, its one-node
// scene and its textures. All pictures are computed here, none comes from the disc.
// Layouts: docs/formats/graphics.md 2 to 4. Independent checks: tools/formats/{gmodel,tpl}.py.
#include "radiant.hpp"
#include "bytes.hpp"
#include "formats.hpp"

#include <algorithm>
#include <array>
#include <cstring>

namespace fe10::editor::rd {
namespace {
constexpr int side = 128;     // a texture covers 2 x 2 tiles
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

// Integer arithmetic only: every platform builds the same bytes.
int hash(int x, int y, int seed) {
    uint32_t h = uint32_t(x)*0x9e3779b1u ^ uint32_t(y)*0x85ebca77u ^ uint32_t(seed)*0xc2b2ae3du;
    h = (h ^ h >> 15)*0x2c1b3c6du;
    h = (h ^ h >> 12)*0x297a2d39u;
    return int((h ^ h >> 15) & 255);
}
// Smooth noise 0..255 that repeats with the texture. `cell` divides `side`.
int noise(int x, int y, int cell, int seed) {
    const int n = side/cell, gx = x/cell, gy = y/cell;
    auto ease = [&](int v) { const int t = v%cell*256/cell; return t*t*(768 - 2*t) >> 16; };
    auto at = [&](int i, int j) { return hash((gx+i)%n, (gy+j)%n, seed); };
    const int u = ease(x), v = ease(y);
    const int top = at(0,0)*(256-u) + at(1,0)*u, bottom = at(0,1)*(256-u) + at(1,1)*u;
    return (top*(256-v) + bottom*v) >> 16;
}

// How much of the second colour a pixel has, 0..255.
int shade(Ground::Pattern pattern, int x, int y) {
    const int rough = (noise(x,y,32,1)*2 + noise(x,y,8,2) + hash(x,y,3))/4;
    switch (pattern) {
    case Ground::Grass: return rough;
    case Ground::Sand: return (noise(x,y,32,4) + noise(x,y,16,5) + hash(x,y,6))/3;
    case Ground::Stone: {
        const int row = y/32, px = (x + (row%2)*16)%side, edge = std::min({px%32, 31-px%32, y%32, 31-y%32});
        if (edge < 2) return 0;
        return 80 + (hash(px/32,row,7) + noise(x,y,8,8)/2 + hash(x,y,9)/4)*175/446;
    }
    case Ground::Water: {
        const int ridge = 255 - 2*std::abs((noise(x,y,16,10)*2 + noise(x,y,8,11))/3 - 128);
        return std::clamp(ridge*ridge/255*ridge/255, 0, 255);
    }
    case Ground::Leaves: {
        int best = 0; // round clumps, lit from the top left
        for (int j = -1; j <= 1; ++j) {
            for (int i = -1; i <= 1; ++i) {
                const int n = side/16, cx = (x/16+i+n)%n, cy = (y/16+j+n)%n;
                const int dx = x%16 - i*16 - 3 - hash(cx,cy,12)%10, dy = y%16 - j*16 - 3 - hash(cx,cy,13)%10;
                if (const int d = dx*dx + dy*dy; d < 100) best = std::max(best, 255 - 2*d - 5*std::max(0, dx+dy));
            }
        }
        return (best*3 + rough)/4;
    }
    case Ground::Rock: { // uneven layers, across the slope or along it
        const int layer = (y*8 + noise(x,y,32,17)/2 + noise(x,y,16,18)/4)%256;
        return (std::abs(layer - 128) + noise(x,y,8,19) + hash(x,y,20)/3)*255/468;
    }
    case Ground::Pools: {
        const int wet = (noise(x,y,32,14)*2 + noise(x,y,16,15))/3;
        return std::clamp((wet - 110)*8, 0, 255)*3/4 + hash(x,y,16)/8;
    }
    }
    return 0;
}

Bytes textures() {
    constexpr int levels = 6; // 128 down to 4
    constexpr uint32_t count = std::size(grounds);
    Bytes b;
    for (uint32_t n : {0x0020af30u, count, 12u}) word(b, n);
    const uint32_t heads = 12 + 8*count;
    uint32_t size = 0;
    for (int l = 0; l < levels; ++l) size += uint32_t(side >> l)*(side >> l)*2;
    const uint32_t first = (heads + 36*count + 31)/32*32;
    for (uint32_t i = 0; i < count; ++i) {
        word(b, heads + 36*i);
        word(b, 0);
    }
    for (uint32_t i = 0; i < count; ++i) {
        half(b, side);
        half(b, side);
        for (uint32_t n : {4u /* RGB565 */, first + i*size, 1u, 1u /* repeat */, 5u, 1u /* trilinear */, 0u}) word(b, n);
        b.insert(b.end(), {0, 0, levels - 1, 0});
    }
    pad32(b);
    for (auto& ground : grounds) {
        std::vector<int> rgb(side*side*3);
        for (int y = 0; y < side; ++y)
            for (int x = 0; x < side; ++x)
                for (int c = 0, t = shade(ground.pattern, x, y); c < 3; ++c)
                    rgb[(y*side + x)*3 + c] = (ground.low[c]*(255-t) + ground.high[c]*t)/255;
        for (int w = side; w >= 4; w /= 2) {
            for (int by = 0; by < w; by += 4) // 4 x 4 pixel blocks
                for (int bx = 0; bx < w; bx += 4)
                    for (int i = 0; i < 16; ++i) {
                        const int* p = &rgb[((by + i/4)*w + bx + i%4)*3];
                        half(b, (p[0] >> 3) << 11 | (p[1] >> 2) << 5 | p[2] >> 3);
                    }
            std::vector<int> next(w*w*3/4);
            for (int y = 0; y < w/2; ++y)
                for (int x = 0; x < w/2; ++x)
                    for (int c = 0; c < 3; ++c) {
                        const int at = (2*y*w + 2*x)*3 + c;
                        next[(y*w/2 + x)*3 + c] = (rgb[at] + rgb[at+3] + rgb[at+w*3] + rgb[at+w*3+3] + 2)/4;
                    }
            rgb.swap(next);
        }
    }
    return b;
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
    std::vector<Bytes> lists = std::vector<Bytes>(std::size(grounds)); // display list of each terrain

    // Rectangle in tiles, up to 4 x 4 so that the texture coordinates stay in -1 to 1.5.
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
            vertex(b, {2*px, 2*py}, at(px, py)*4, level ? 0 : lean(x, y, i, j), ((y&1) + j*h)*6 + (x&1) + i*w);
        };
        const int sum = at(x, y) + at(x + w, y) + at(x, y + h) + at(x + w, y + h);
        if (at(x, y) + at(x + w, y + h) == at(x + w, y) + at(x, y + h)) { // a plane
            b.push_back(0x98); // triangle strip
            half(b, 4);
            for (auto [i, j] : {std::pair{0, 0}, {0, 1}, {1, 0}, {1, 1}}) corner(i, j);
        } else { // four triangles around the centre, as the game does for units and tile marks
            b.push_back(0xa0); // triangle fan
            half(b, 6);
            vertex(b, {2*x + 1, 2*y + 1}, sum, facing_index(slope(x, y)), 36 + (y&1)*2 + (x&1));
            for (auto [i, j] : {std::pair{0, 0}, {0, 1}, {1, 1}, {1, 0}, {0, 0}}) corner(i, j);
        }
    }
    size_t size() const { return points.size(); }
    const Bytes& data() const { return positions; }
    const Bytes& directions() const { return normals; }
};

Bytes model(Mesh& mesh, int width, int height, int top) {
    std::vector<size_t> used;
    for (size_t i = 0; i < mesh.lists.size(); ++i) if (!mesh.lists[i].empty()) used.push_back(i);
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
    for (size_t n : {mesh.size(), mesh.directions().size()/3, size_t(40), size_t(0), used.size(), size_t(1), used.size(), size_t(0)})
        half(b, int(n));
    b.insert(b.end(), {pos_bits, 6, 14, 0, 0, 0, 0, 0});

    point(0x24, b.size());
    b.insert(b.end(), mesh.data().begin(), mesh.data().end());
    align(b);
    point(0x28, b.size());
    b.insert(b.end(), mesh.directions().begin(), mesh.directions().end());
    align(b);
    point(0x2c, b.size());
    for (int t = 0; t < 6; ++t)
        for (int s = 0; s < 6; ++s) {
            half(b, (s - 2)*8192); // half a texture per tile, 14 fraction bits
            half(b, (t - 2)*8192);
        }
    for (int t : {-3, -1}) // tile centres
        for (int s : {-3, -1}) {
            half(b, s*4096);
            half(b, t*4096);
        }
    const size_t materials = b.size(), layers = materials + 0x20*count, group = layers + 0x1c*count;
    const size_t meshes = group + 0x24;
    b.resize(meshes + 0x20*count);
    point(0x34, materials);
    point(0x38, group);
    point(0x3c, meshes); // opaque list
    for (uint32_t i = 0; i < count; ++i) {
        const size_t m = materials + 0x20*i, l = layers + 0x1c*i, d = meshes + 0x20*i;
        set_be(b, m + 4, 0x0100);      // lit, one layer
        set_be(b, m + 8, 0xccccccff);  // the loader makes this white
        set_be(b, m + 12, 0x000000ff);
        point(m + 20, l);
        set_be(b, l, 0x00010000);      // no transform, texture x light
        set_be(b, l + 4, uint32_t(used[i]) << 16 | 0x0101);
        set_be(b, l + 16, 0x3f800000); // scale 1, 1
        set_be(b, l + 20, 0x3f800000);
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

Pack ground(const Plan& plan) {
    constexpr size_t outside = std::size(grounds) - 1;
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
        for (size_t i = 0; i < outside; ++i)
            if (paint.name == grounds[i].name) mesh.add(i, paint.tile.x + apron, paint.tile.y + apron, 1, 1);
    const int top_height = plan.heights.empty() ? 0 : *std::max_element(plan.heights.begin(), plan.heights.end());
    return {{"ground.g", node()}, {"ground.gs", model(mesh, width, height, top_height)}, {"texpack.tpl", textures()}};
}
} // namespace fe10::editor::rd
