// Scenery of a generated map: models copied from the packs of the player's own disc, at build time.
// Layouts: docs/formats/graphics.md 2 and 4, maps_events.md 2.4 and 2.5.
#include "radiant.hpp"
#include "bytes.hpp"
#include "formats.hpp"
#include "texture.hpp"

#include <algorithm>
#include <cstring>

namespace fe10::editor::rd {
static size_t half_at(const Bytes& b, size_t at) { return size_t(b[at]) << 8 | b[at+1]; }

const char* cover(const Scenery& kind, std::optional<bool> closed) {
    if (!closed || (!*closed && kind.deck)) return kind.terrain;
    return !*closed ? "" : *kind.terrain && !kind.deck ? kind.terrain : "\x8f\xac\x95\xa8"; // 小物, a small obstacle
}

// On a slope a piece stands in the ground, not over it. A bridge and a fallen tree lie on the higher bank.
int Plan::foot(const Placed& prop) const {
    int found = height_at(prop.tile.x, prop.tile.y);
    for (int y = 0; y <= prop.depth(); ++y)
        for (int x = 0; x <= prop.width(); ++x) {
            const int here = height_at(prop.tile.x + x, prop.tile.y + y);
            found = prop.deck() == Scenery::Bridge || prop.kind == &trunk ? std::max(found, here) : std::min(found, here);
        }
    return found;
}

int Plan::stand_at(int x, int y, int i, int j) const {
    for (auto& prop : props) {
        const int left = x - prop.tile.x, top = y - prop.tile.y;
        if (prop.deck() && left >= 0 && top >= 0 && left < prop.width() && top < prop.depth())
            return 10*foot(prop) + prop.step(left + i, top + j);
        // The tile that a tree falls on: this layer is the same before, when only fliers are there.
        if (prop.kind == &trunk && left >= 0 && top >= 0 && left < prop.width() && top < prop.depth() && (x != prop.root().x || y != prop.root().y))
            return 10*foot(prop) + trunk_top;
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
    struct Source { Pack pack; Image map; std::vector<PackedTexture> pictures; std::map<size_t, size_t> used; };
    std::map<string, Source> sources;
    std::vector<PackedTexture> pictures;
    if (!packed_read(*file(pack, "texpack.tpl"), pictures)) return "The ground has no textures.";
    for (auto* kind : models(plan)) {
        const string where = "zmap/" + string(kind->map) + "/map.cmp", name = kind->model;
        const string problem = "Cannot take " + name + " from " + where + ": ";
        auto [it, fresh] = sources.try_emplace(kind->map);
        auto& from = it->second;
        if (fresh) {
            Bytes archive, raw;
            if (!disc(where, archive) || !lz10_read(archive, raw) || !pack_read(raw, from.pack)) return problem + "no such archive.";
            auto *map = file(from.pack, "map.bin"), *textures = file(from.pack, "texpack.tpl");
            if (!map || !from.map.read(*map) || !textures || !packed_read(*textures, from.pictures))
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
        // The roof layer of a generated map only knows its doors, and the houses of a map where one can fall: any other
        // roof or door would be left undrawn or take its tiles.
        const bool roof = can_fall(*kind) && std::any_of(plan.props.begin(), plan.props.end(), [](auto& p) { return p.kind == &ruin; });
        set_be(found, 24, be(found, 24) & ~(opens(kind) ? 0x1000802u : roof ? 0x1001002u : 0x1001802u));
        if (kind == &snag) set_be(found, 24, be(found, 24) | 0x1000);   // a roof, as a door is
        if (kind == &trunk) set_be(found, 24, be(found, 24) | 0x80000); // BuildInstHide and BuildInstShow find it
        descriptors.push_back(std::move(found));
    }
    *file(pack, "texpack.tpl") = packed_write(pictures);
    return {};
}
} // namespace fe10::editor::rd
