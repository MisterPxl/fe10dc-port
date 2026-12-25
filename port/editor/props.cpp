// Scenery of a generated map: models copied from the packs of the player's own disc, at build time.
// Layouts: docs/formats/graphics.md 2 and 4, maps_events.md 2.4 and 2.5.
#include "radiant.hpp"
#include "bytes.hpp"
#include "formats.hpp"

#include <algorithm>
#include <cstring>

namespace fe10::editor::rd {
namespace {
size_t half_at(const Bytes& b, size_t at) { return size_t(b[at]) << 8 | b[at+1]; }

struct Picture { Bytes head, data; }; // the header's data offset is not valid

// Size of one level, or 0 for a format that map models do not use (palettes and 32-bit).
size_t level_size(uint32_t format, size_t w, size_t h) {
    auto blocks = [&](size_t bw, size_t bh) { return ((w + bw - 1)/bw)*((h + bh - 1)/bh)*32; };
    switch (format) {
    case 0: case 14: return blocks(8, 8);
    case 1: case 2: return blocks(8, 4);
    case 3: case 4: case 5: return blocks(4, 4);
    default: return 0;
    }
}

bool read_pictures(const Bytes& b, std::vector<Picture>& out) {
    if (b.size() < 12 || be(b, 0) != 0x0020af30) return false;
    const size_t count = be(b, 4), table = be(b, 8);
    if (count > 4096 || table > b.size() || (b.size() - table)/8 < count) return false;
    for (size_t i = 0; i < count; ++i) {
        const size_t head = be(b, table + 8*i);
        if (head > b.size() || b.size() - head < 0x24) return false;
        const size_t h = half_at(b, head), w = half_at(b, head+2), data = be(b, head+8), levels = b[head+34] + 1u;
        size_t size = 0;
        for (size_t l = 0; l < levels && l < 16; ++l)
            size += level_size(be(b, head+4), std::max<size_t>(1, w >> l), std::max<size_t>(1, h >> l));
        if (be(b, table + 8*i + 4)) size = 0;
        if (data > b.size() || b.size() - data < size) return false;
        out.push_back({Bytes(b.begin() + head, b.begin() + head + 0x24), Bytes(b.begin() + data, b.begin() + data + size)});
    }
    return true;
}

Bytes write_pictures(const std::vector<Picture>& pictures) {
    const auto count = uint32_t(pictures.size());
    Bytes b;
    for (uint32_t n : {0x0020af30u, count, 12u}) word(b, n);
    uint32_t at = 12 + 8*count;
    for (uint32_t i = 0; i < count; ++i, at += 0x24) {
        word(b, at);
        word(b, 0);
    }
    at = (at + 31)/32*32;
    for (auto& p : pictures) {
        const size_t head = b.size();
        b.insert(b.end(), p.head.begin(), p.head.end());
        set_be(b, head + 8, at);
        at += uint32_t(p.data.size());
    }
    while (b.size() % 32) b.push_back(0);
    for (auto& p : pictures) b.insert(b.end(), p.data.begin(), p.data.end());
    return b;
}
} // namespace

const char* cover(const Scenery& kind, std::optional<bool> closed) {
    if (!closed || (!*closed && kind.deck)) return kind.terrain;
    return !*closed ? "" : *kind.terrain && !kind.deck ? kind.terrain : "\x8f\xac\x95\xa8"; // 小物, a small obstacle
}

// On a slope a piece stands in the ground, not over it. A bridge lies on the higher bank.
int Plan::foot(const Placed& prop) const {
    int found = height_at(prop.tile.x, prop.tile.y);
    for (int y = 0; y <= prop.depth(); ++y)
        for (int x = 0; x <= prop.width(); ++x) {
            const int here = height_at(prop.tile.x + x, prop.tile.y + y);
            found = prop.deck() == Scenery::Bridge ? std::max(found, here) : std::min(found, here);
        }
    return found;
}

int Plan::stand_at(int x, int y, int i, int j) const {
    for (auto& prop : props) {
        const int left = x - prop.tile.x, top = y - prop.tile.y;
        if (prop.deck() && left >= 0 && top >= 0 && left < prop.width() && top < prop.depth())
            return 10*foot(prop) + prop.step(left + i, top + j);
    }
    return 10*height_at(x + i, y + j);
}

std::vector<const Scenery*> models(const Plan& plan) {
    std::vector<const Scenery*> out;
    for (auto& p : plan.props) if (std::find(out.begin(), out.end(), p.kind) == out.end()) out.push_back(p.kind);
    return out;
}

// Adds the models of the plan and their textures to the pack of ground(). `descriptors` gets their
// records of the disc, without the name.
string furnish(Pack& pack, const Plan& plan, const Disc& disc, std::vector<Bytes>& descriptors) {
    if (plan.props.empty()) return {};
    if (!disc) return "Scenery needs the files of the game.";
    auto file = [](Pack& from, const string& name) -> Bytes* {
        for (auto& e : from) if (e.name == name) return &e.data;
        return nullptr;
    };
    struct Source { Pack pack; Image map; std::vector<Picture> pictures; std::map<size_t, size_t> used; };
    std::map<string, Source> sources;
    std::vector<Picture> pictures;
    if (!read_pictures(*file(pack, "texpack.tpl"), pictures)) return "The ground has no textures.";
    for (auto* kind : models(plan)) {
        const string where = "zmap/" + string(kind->map) + "/map.cmp", name = kind->model;
        const string problem = "Cannot take " + name + " from " + where + ": ";
        auto [it, fresh] = sources.try_emplace(kind->map);
        auto& from = it->second;
        if (fresh) {
            Bytes archive, raw;
            if (!disc(where, archive) || !lz10_read(archive, raw) || !pack_read(raw, from.pack)) return problem + "no such archive.";
            auto *map = file(from.pack, "map.bin"), *textures = file(from.pack, "texpack.tpl");
            if (!map || !from.map.read(*map) || !textures || !read_pictures(*textures, from.pictures))
                return problem + "unknown layout.";
        }
        auto *node = file(from.pack, name + ".g"), *shape = file(from.pack, name + ".gs");
        Image model;
        if (!node || !shape || !model.read(*shape) || model.data.size() < 0x64) return problem + "no such model.";
        auto& d = model.data;
        // Textures go by their place in the pack.
        const size_t materials = be(d, 0x34), count = half_at(d, 0x54);
        if (materials > d.size() || (d.size() - materials)/0x20 < count) return problem + "unknown layout.";
        for (size_t i = 0; i < count; ++i) {
            const size_t m = materials + 0x20*i, layers = be(d, m + 0x14);
            for (size_t l = 0; l < d[m+6]; ++l) {
                const size_t at = layers + 0x1c*l + 4;
                if (at + 2 > d.size()) return problem + "unknown layout.";
                const size_t old = half_at(d, at);
                if (old >= from.pictures.size() || from.pictures[old].data.empty()) return problem + "unknown texture.";
                auto [spot, added] = from.used.try_emplace(old, pictures.size());
                if (added) pictures.push_back(from.pictures[old]);
                d[at] = uint8_t(spot->second >> 8);
                d[at+1] = uint8_t(spot->second);
            }
        }
        if (!file(pack, name + ".g")) { // a door and plain scenery can share a model
            pack.push_back({name + ".g", *node});
            pack.push_back({name + ".gs", model.write()});
            if (auto* motion = file(from.pack, name + ".ga")) pack.push_back({name + ".ga", *motion});
        }

        const auto& m = from.map;
        auto *head = m.find(string(kind->map) + ":mapdata"), *list = m.find(string(kind->map) + ":mapdesc");
        if (!head || !list || head->offset + 8 > m.data.size()) return problem + "unknown layout.";
        Bytes found;
        for (size_t i = 0; i < half_at(m.data, head->offset + 4) && found.empty(); ++i) {
            const size_t at = list->offset + 0x24*i;
            if (at + 0x24 > m.data.size()) break;
            const size_t text = be(m.data, at + 28);
            if (text < m.data.size() && name == reinterpret_cast<const char*>(m.data.data() + text))
                found.assign(m.data.begin() + at, m.data.begin() + at + 0x24);
        }
        if (found.empty() || found[32] != kind->width || found[33] != kind->depth) return problem + "another footprint.";
        set_be(found, 28, 0);
        // The roof layer of a generated map only knows its doors: any other roof or door would be left undrawn or take its tiles.
        set_be(found, 24, be(found, 24) & ~(kind == &door ? 0x1000802u : 0x1001802u));
        descriptors.push_back(std::move(found));
    }
    *file(pack, "texpack.tpl") = write_pictures(pictures);
    return {};
}
} // namespace fe10::editor::rd
