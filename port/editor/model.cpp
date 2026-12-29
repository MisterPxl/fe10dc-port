#include "model.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>

namespace fe10::editor::rd {
namespace {
constexpr size_t most_nodes = 1024, most_vertices = 600000, most_meshes = 8192;

// Reads zero past the end and remembers it.
struct In {
    const uint8_t* bytes;
    size_t size;
    bool ok = true;

    bool has(size_t at, size_t n) {
        if (at <= size && n <= size - at) return true;
        return ok = false;
    }
    uint32_t u8(size_t at) { return has(at, 1) ? bytes[at] : 0; }
    uint32_t u16(size_t at) { return has(at, 2) ? uint32_t(bytes[at]) << 8 | bytes[at+1] : 0; }
    uint32_t u32(size_t at) { return u16(at) << 16 | u16(at + 2); }
    int s8(size_t at) { return int8_t(u8(at)); }
    int s16(size_t at) { return int16_t(u16(at)); }
    float f32(size_t at) {
        const uint32_t bits = u32(at);
        float f;
        std::memcpy(&f, &bits, 4);
        if (!std::isfinite(f)) ok = false;
        return ok ? f : 0;
    }
    std::string text(size_t at) {
        std::string s;
        for (; at < size && bytes[at] && s.size() < 64; ++at) s += char(bytes[at]);
        return s;
    }
};
float scale_of(uint32_t fraction) { return std::ldexp(1.f, -int(fraction & 63)); }

struct Matrix {
    float m[3][4]{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}};
    Matrix operator*(const Matrix& b) const {
        Matrix r;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 4; ++j)
                r.m[i][j] = m[i][0]*b.m[0][j] + m[i][1]*b.m[1][j] + m[i][2]*b.m[2][j] + (j == 3 ? m[i][3] : 0);
        return r;
    }
    std::array<float, 3> apply(const std::array<float, 3>& v, float w) const {
        std::array<float, 3> r;
        for (int i = 0; i < 3; ++i) r[i] = m[i][0]*v[0] + m[i][1]*v[1] + m[i][2]*v[2] + m[i][3]*w;
        return r;
    }
    static Matrix move(const float* v, float sign = 1) {
        Matrix r;
        for (int i = 0; i < 3; ++i) r.m[i][3] = sign*v[i];
        return r;
    }
    static Matrix turn(int axis, float degrees) {
        const float c = std::cos(degrees*0.017453292f), s = std::sin(degrees*0.017453292f);
        const int a = (axis + 1) % 3, b = (axis + 2) % 3;
        Matrix r;
        r.m[a][a] = r.m[b][b] = c;
        r.m[a][b] = -s;
        r.m[b][a] = s;
        return r;
    }
    static Matrix turns(const float* v, uint32_t order) { // the first axis is applied first
        static const char* const orders[]{"xyz", "xyz", "yzx", "zxy", "xzy", "yxz", "zyx"};
        Matrix r;
        for (const char* axis = orders[order >= 1 && order <= 12 ? (order - 1)%6 + 1 : 0]; *axis; ++axis)
            r = turn(*axis - 'x', v[*axis - 'x']) * r;
        return r;
    }
};

struct Node {
    int parent = -1;
    uint32_t flags = 0, order = 0;
    Matrix bind;
    std::array<float, 31> values{};

    Matrix local() const { // as gAnimNodeMatrixBuild
        const float* v = values.data();
        Matrix r;
        if (flags & 0x10) {
            r = Matrix::turns(v + 3, order);
            if (flags & 0x40) r = Matrix::turns(v + 9, order) * r;
            if (flags & 0x800) r = r * Matrix::turns(v + 24, order);
            if (flags & 0x80) {
                r = Matrix::move(v + 12) * r * Matrix::move(v + 12, -1);
                if (flags & 0x200) r = Matrix::move(v + 18) * r;
            }
        }
        if (flags & 8) {
            Matrix s;
            for (int i = 0; i < 3; ++i) s.m[i][i] = v[i];
            if (flags & 0x100) {
                s = Matrix::move(v + 15) * s * Matrix::move(v + 15, -1);
                if (flags & 0x400) s = Matrix::move(v + 21) * s;
            }
            r = r * s;
        }
        return flags & 0x20 ? Matrix::move(v + 6) * r : r;
    }
};

bool read_nodes(const Bytes& file, std::vector<Node>& out) {
    In in{file.data(), file.size()};
    const uint32_t count = in.u32(8);
    if (count > most_nodes || in.u32(12) != 0x10 || !in.has(0x10, count*0xf4)) return false;
    for (uint32_t i = 0; i < count; ++i) {
        const size_t at = 0x10 + i*0xf4;
        Node n;
        n.parent = int32_t(in.u32(at));
        n.flags = in.u32(at + 12);
        if (n.flags & 0x40) n.flags |= 0x10;
        for (int k = 0; k < 12; ++k) n.bind.m[k/4][k%4] = in.f32(at + 0x10 + 4*k);
        for (int k = 0; k < 31; ++k) n.values[k] = in.f32(at + 0x40 + 4*k);
        n.order = in.u32(at + 0xec) & 15;
        if (n.parent < -1 || n.parent >= int(count)) return false;
        out.push_back(n);
    }
    return in.ok;
}

// The first frame of a motion, on top of the rest values.
bool pose(const Bytes& file, std::vector<Node>& nodes) {
    In in{file.data(), file.size()};
    const uint32_t flags = in.u32(12), tracks = in.u32(0x1c), from = in.u32(0x20), curves = in.u32(0x24), keys = in.u32(0x2c);
    if (from != 0x30 || !in.has(from, size_t(tracks)*16)) return false;
    const bool halves = flags & 0x10, words = !halves && flags & 0x20;
    for (uint32_t t = 0; t < tracks; ++t) {
        const size_t at = from + size_t(t)*16;
        const uint32_t node = in.u32(at), first = in.u32(at + 8), count = in.u32(at + 12);
        if (count > 64) return false;
        if (node >= nodes.size()) continue; // a motion shared with a fuller skeleton
        nodes[node].flags |= in.u32(at + 4);
        for (uint32_t c = 0; c < count; ++c) {
            const size_t curve = curves + (size_t(first) + c)*(halves || words ? 12 : 0x14);
            const uint32_t channel = halves || words ? in.u16(curve) : in.u32(curve);
            const uint32_t total = halves || words ? in.u16(curve + 6) : in.u32(curve + 4);
            const size_t base = halves || words ? in.u32(curve + 8) : in.u32(curve + 12);
            if (channel >= 31) continue;
            float& value = nodes[node].values[channel];
            if (!total) {
                value = halves || words ? 0 : in.f32(curve + 16);
                continue;
            }
            auto key = [&](size_t k) -> std::pair<float, float> {
                if (halves) return {float(in.s16(keys + 4*(base + k))), in.s16(keys + 4*(base + k) + 2)*scale_of(in.u8(curve + 2))};
                if (words) {
                    const uint32_t w = in.u32(keys + 4*(base + k));
                    return {float(w >> 20), float(int32_t(w & 0x7ffff) - int32_t(w & 0x80000))*scale_of(in.u8(curve + 2))};
                }
                return {float(int32_t(in.u32(keys + 16*(base + k)))), in.f32(keys + 16*(base + k) + 4)};
            };
            auto last = key(0);
            value = last.second;
            for (size_t k = 1; k < total && last.first < 0 && in.ok; ++k) { // keys before the start
                const auto next = key(k);
                value = next.first <= 0 ? next.second
                                        : last.second - (next.second - last.second)*last.first/(next.first - last.first);
                last = next;
            }
        }
        if (!in.ok) return false;
    }
    return in.ok;
}

// Bind pose to posed model: world times the inverse bind matrix, for a joint.
bool skin(const std::vector<Node>& nodes, std::vector<Matrix>& out) {
    std::vector<Matrix> world(nodes.size());
    std::vector<uint8_t> done(nodes.size());
    std::vector<int> chain;
    for (int i = 0; i < int(nodes.size()); ++i) {
        chain.clear();
        for (int n = i; n >= 0 && !done[n]; n = nodes[n].parent) {
            if (chain.size() > nodes.size()) return false; // a loop
            chain.push_back(n);
        }
        for (auto n = chain.rbegin(); n != chain.rend(); ++n) {
            const int up = nodes[*n].parent;
            world[*n] = up < 0 ? nodes[*n].local() : world[up] * nodes[*n].local();
            done[*n] = 1;
        }
    }
    for (size_t i = 0; i < nodes.size(); ++i) out.push_back(nodes[i].flags & 2 ? world[i] * nodes[i].bind : world[i]);
    return true;
}

struct Material {
    Model::Batch look;
    struct Coordinates { int set; float m[2][3]; };
    std::vector<Coordinates> uv;
    bool shown = true;
};

Material read_material(In& in, size_t at) {
    Material out;
    const uint32_t flags = in.u16(at + 4), layers = in.u32(at + 0x14);
    if (in.text(in.u32(at)) == "kage") out.shown = false; // a blob for a shadow
    for (int i = 0; i < 3; ++i) out.look.colour[i] = uint8_t(std::min(255u, in.u8(at + 8 + i)*5/4));
    out.look.colour[3] = uint8_t(in.u8(at + 11));
    out.look.lit = (flags & 0x1800) != 0x1000;
    out.look.added = (flags & 0xe000) == 0x2000;
    if (const uint32_t blend = flags & 0xe000; blend > 0x2000) out.shown = false; // darkens what is behind it
    for (uint32_t i = 0; i < std::min<uint32_t>(in.u8(at + 6), Model::most_layers); ++i) {
        const size_t l = layers + i*0x1c;
        const uint32_t how = in.u16(l);
        Model::Layer layer{int(in.u16(l + 4)), int(in.u8(l + 3)), (how & 0x20) != 0};
        Material::Coordinates c{how & 0x80 ? int(in.u8(l + 2)) - 4 : int(i), {{1, 0, 0}, {0, 1, 0}}};
        if (!(how & 1)) { // gMaterialTexEntryStageEmit: turn about the middle, scale from the bottom, move
            const float mu = in.f32(l + 8), mv = in.f32(l + 12), su = in.f32(l + 16), sv = in.f32(l + 20);
            const float r = -in.f32(l + 24)*0.017453292f, cr = std::cos(r), sr = std::sin(r);
            const float turned[2][3]{{cr, -sr, .5f - .5f*cr + .5f*sr}, {sr, cr, .5f - .5f*sr - .5f*cr}};
            for (int k = 0; k < 3; ++k) {
                c.m[0][k] = turned[0][k]*su + (k == 2 ? mu : 0);
                c.m[1][k] = turned[1][k]*sv + (k == 2 ? 1 - sv - mv : 0);
            }
        }
        out.look.layers.push_back(layer);
        out.uv.push_back(c);
        if (layer.blend == 0) break; // the game stops here too
    }
    return out;
}
} // namespace

size_t Model::vertices() const {
    size_t n = 0;
    for (auto& b : batches) n += b.triangles.size();
    return n;
}

bool model_read(const Bytes& file, const Bytes* skeleton, const Bytes* motion, Model& out) {
    if (file.size() < 0x84) return false;
    In in{file.data() + 0x20, std::min<size_t>(be(file, 4), file.size() - 0x20)};
    if (in.u32(4) != 0x20040723) return false;

    std::vector<Node> nodes;
    std::vector<Matrix> skins;
    if (skeleton && (!read_nodes(*skeleton, nodes) || (motion && !pose(*motion, nodes)) || !skin(nodes, skins))) return false;

    const size_t points = in.u32(0x24), normals = in.u32(0x28), coordinates = in.u32(0x2c), colours = in.u32(0x30),
                 materials = in.u32(0x34);
    const uint32_t kinds = in.u16(0x54);
    const float at_scale = scale_of(in.u8(0x5c)), normal_scale = scale_of(in.u8(0x5d)), uv_scale = scale_of(in.u8(0x5e));
    if (!in.has(materials, size_t(kinds)*0x20)) return false;
    std::vector<Material> looks;
    for (uint32_t i = 0; i < kinds; ++i) looks.push_back(read_material(in, materials + i*0x20));
    if (!in.ok) return false;

    Model made;
    size_t meshes = 0, total = 0;
    for (int list = 0; list < 3; ++list)
        for (size_t mesh = in.u32(0x3c + 4*list); mesh; mesh = in.u32(mesh + 4)) {
            if (++meshes > most_meshes || !in.has(mesh, 0x20)) return false;
            const int material = in.s16(mesh + 10), node = in.s16(mesh + 12);
            const uint32_t has = in.u32(mesh + 16);
            if (in.u16(mesh + 8) & 1 || material < 0 || material >= int(kinds) || !looks[material].shown) continue;
            const auto& look = looks[material];
            auto batch = look.look;
            batch.pass = Model::Batch::Pass(list);
            if (!normals || !(has & 0x400)) batch.lit = false;
            const size_t palette = in.u32(mesh + 28);
            const uint32_t slots = palette ? in.u8(palette + 1) : 0;

            // Size of a vertex in the display list, and where its parts are.
            size_t size = 0, position = 0, normal = 0, colour = 0;
            std::array<int, 8> uv;
            uv.fill(-1);
            if (has & 1) ++size;
            if (!(has & 0x200)) continue;
            position = size, size += 2;
            if (has & 0x400) normal = size, size += 2;
            if (has & 0x800) size += 6;
            if (has & 0x1000) colour = size, size += 2;
            for (int i = 0; i < 8; ++i) if (has & 0x4000u << i) uv[i] = int(size), size += 2;

            auto vertex = [&](size_t v) {
                Model::Vertex r;
                const size_t p = points + size_t(6)*in.u16(v + position);
                for (int i = 0; i < 3; ++i) r.at[i] = float(in.s16(p + 2*i))*at_scale;
                if (batch.lit) {
                    const size_t n = normals + size_t(3)*in.u16(v + normal);
                    for (int i = 0; i < 3; ++i) r.normal[i] = float(in.s8(n + i))*normal_scale;
                }
                if (colour && colours) {
                    const size_t c = colours + size_t(4)*in.u16(v + colour);
                    for (int i = 0; i < (has & 0x400000 ? 4 : 3); ++i) r.colour[i] = uint8_t(in.u8(c + i));
                }
                for (size_t l = 0; l < look.uv.size(); ++l) {
                    const int set = look.uv[l].set;
                    const int from = set >= 0 && set < 8 && uv[set] >= 0 ? uv[set] : uv[0];
                    if (from < 0 || !coordinates) continue;
                    const size_t c = coordinates + size_t(4)*in.u16(v + size_t(from));
                    const float s = float(in.s16(c))*uv_scale, t = float(in.s16(c + 2))*uv_scale;
                    for (int i = 0; i < 2; ++i) r.uv[l][i] = look.uv[l].m[i][0]*s + look.uv[l].m[i][1]*t + look.uv[l].m[i][2];
                }
                if (!skins.empty()) {
                    const uint32_t slot = has & 1 ? in.u8(v)/3 : 0;
                    const int joint = slots ? (slot < slots ? int(in.u8(palette + 2 + slot)) : -1) : node;
                    if (joint >= 0 && joint < int(skins.size())) {
                        r.at = skins[joint].apply(r.at, 1);
                        r.normal = skins[joint].apply(r.normal, 0);
                    }
                }
                return r;
            };
            const size_t begin = in.u32(mesh + 20), length = in.u32(mesh + 24);
            if (!in.has(begin, length)) return false;
            for (size_t p = begin, end = begin + length; p < end;) {
                const uint32_t op = in.u8(p), kind = op & 0xf8;
                if (kind < 0x80) { // state, not geometry
                    if (op == 0 || op == 0x48) p += 1;
                    else if (op == 8) p += 6;
                    else if (op == 0x10) p += 5 + 4*((in.u16(p + 1) & 15) + 1);
                    else if (op == 0x20 || op == 0x28 || op == 0x30 || op == 0x38 || op == 0x61) p += 5;
                    else return false;
                    continue;
                }
                const size_t count = in.u16(p + 1);
                p += 3;
                if (!in.ok || kind > 0xb8 || count*size > end - p || (total += count*3) > most_vertices) return false;
                std::vector<Model::Vertex> v;
                for (size_t i = 0; i < count; ++i, p += size) v.push_back(vertex(p));
                auto add = [&](size_t a, size_t b, size_t c) { for (auto i : {a, b, c}) batch.triangles.push_back(v[i]); };
                if (kind == 0x90) for (size_t i = 2; i < count; i += 3) add(i - 2, i - 1, i);
                else if (kind == 0x98) for (size_t i = 2; i < count; ++i) i & 1 ? add(i - 1, i - 2, i) : add(i - 2, i - 1, i);
                else if (kind == 0xa0) for (size_t i = 2; i < count; ++i) add(0, i - 1, i);
                else if (kind <= 0x88) for (size_t i = 3; i < count; i += 4) add(i - 3, i - 2, i - 1), add(i - 3, i - 1, i);
            }
            if (!in.ok) return false;
            if (!batch.triangles.empty()) made.batches.push_back(std::move(batch));
        }
    if (!in.ok) return false;
    out = std::move(made);
    return true;
}
} // namespace fe10::editor::rd
