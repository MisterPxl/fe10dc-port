#include "scenery.hpp"
#include "formats.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <list>
#include <set>

namespace fe10::editor::rd {
namespace {
constexpr size_t panel_size = 12, desc_size = 0x24, inst_size = 0x14;
constexpr char small_thing[] = "\x8f\xac\x95\xa8"; // 小物, closed on foot
constexpr char bridge[] = "\x8b\xb4", stairs[] = "\x8a\x4b\x92\x69"; // 橋, 階段

size_t half_at(const Bytes& b, size_t at) { return size_t(b[at]) << 8 | b[at+1]; }
string text_at(const Bytes& b, size_t at) {
    if (at >= b.size()) return {};
    return {b.begin() + at, std::find(b.begin() + at, b.end(), uint8_t(0))};
}

// Terrains that nobody on foot enters.
bool closed_terrains(const Disc& disc, std::set<string>& out) {
    Bytes packed, plain;
    Image image;
    if (!disc("FE10Data.cms", packed) || !lz10_read(packed, plain) || !image.read(plain)) return false;
    const auto& b = image.data;
    const auto* table = image.find("TerrainData");
    if (!table || table->offset + 4 + 199*16 > b.size()) return false;
    for (size_t i = 0; i < 199; ++i) {
        const size_t at = table->offset + 4 + 16*i, rules = be(b, at + 8);
        if (rules + 0x2c <= b.size() && b[rules + 20] == 0xff) out.insert(text_at(b, be(b, at)));
    }
    return !out.empty();
}

const SceneryName* name_of(const string& model) {
    const auto* end = scenery_names + scenery_name_count;
    const auto* found = std::lower_bound(scenery_names, end, model,
                                         [](const SceneryName& a, const string& b) { return a.model < b; });
    return found != end && model == found->model ? found : nullptr;
}

string obstacle(const Piece& p) {
    if (!campaign::scenery_id(p.map + "/" + p.model)) return "Its name cannot be written in a project.";
    if (p.model.rfind("bmap", 0) == 0 || p.width > 16 || p.depth > 16) return "It is the ground of a whole map.";
    if (p.family == Family::Bridge && !p.deck) return "Units would walk under it: only some of its tiles carry them on the disc.";
    return {};
}

// Adds the models of one map. A model seen on an earlier map only counts its uses.
string read_map(const Disc& disc, const string& map, const std::set<string>& closed, std::map<string, Piece>& out,
                std::map<string, int>& most) {
    const string where = "zmap/" + map + "/map.cmp";
    Bytes archive, raw;
    Pack pack;
    Image image;
    if (!disc(where, archive) || !lz10_read(archive, raw) || !pack_read(raw, pack)) return "Cannot read " + where + " on your disc.";
    const auto file = std::find_if(pack.begin(), pack.end(), [](auto& e) { return e.name == "map.bin"; });
    if (file == pack.end() || !image.read(file->data)) return where + " has no map.bin.";
    const auto& b = image.data;
    auto part = [&](const char* name) { auto* l = image.find(map + ":" + name); return l ? size_t(l->offset) : b.size(); };
    const size_t head = part("mapdata"), kinds = part("mapdesc"), placed = part("mapinst"), index = part("panelindex"),
                 panels = part("uniquepanel");
    auto room = [&](size_t at, size_t n) { return at <= b.size() && n <= b.size() - at; };
    if (!room(head, 40)) return where + " has an unknown layout.";
    const size_t width = b[head+2], height = b[head+3], kind_count = half_at(b, head + 4), count = half_at(b, head + 6);
    if (!room(kinds, kind_count*desc_size) || !room(placed, count*inst_size) || !room(index, 2*width*height))
        return where + " has an unknown layout.";

    std::vector<int> uses(kind_count);
    std::vector<std::map<string, int>> under(kind_count);
    std::vector<int> rises(kind_count);
    const size_t base = part("baseindex"), base_panels = part("basepanel");
    for (size_t i = 0; i < count; ++i) {
        const size_t at = placed + i*inst_size, kind = half_at(b, at + 6);
        if (kind >= kind_count) continue;
        ++uses[kind];
        const int x0 = std::max(0, int(int8_t(b[at+8]))), y0 = std::max(0, int(int8_t(b[at+9])));
        if (const size_t tile = base + 2*(size_t(y0)*width + x0); room(tile, 2) && room(base_panels + panel_size*half_at(b, tile), 2)) {
            const uint32_t bits = be(b, at + 12); // down is positive, as in the panels
            float origin;
            std::memcpy(&origin, &bits, 4);
            const float deck = int16_t(half_at(b, base_panels + panel_size*half_at(b, tile)))/2000.f;
            if (std::isfinite(origin)) rises[kind] = std::clamp(int(std::lround((origin - deck)*100)), 0, 50);
        }
        const int x1 = std::min(int(width) - 1, int(int8_t(b[at+10]))), y1 = std::min(int(height) - 1, int(int8_t(b[at+11])));
        for (int y = y0; y <= y1; ++y)
            for (int x = x0; x <= x1; ++x) {
                const size_t panel = panels + panel_size*half_at(b, index + 2*(size_t(y)*width + x));
                if (room(panel, panel_size)) ++under[kind][text_at(b, be(b, panel + 8))];
            }
    }
    for (size_t i = 0; i < kind_count; ++i) {
        const size_t at = kinds + i*desc_size;
        const string model = text_at(b, be(b, at + 0x1c));
        if (model.empty()) continue;
        auto [entry, fresh] = out.try_emplace(model);
        Piece& p = entry->second;
        const int before = p.uses;
        p.uses += uses[i];
        if (!fresh && uses[i] <= most[model]) continue;
        most[model] = uses[i];
        p = {};
        p.uses = before + uses[i];
        p.map = map;
        p.model = model;
        p.key = map + "/" + model;
        p.flags = be(b, at + 0x18);
        p.width = std::max<int>(1, b[at+0x20]);
        p.depth = std::max<int>(1, b[at+0x21]);
        uint32_t bits = be(b, at + 16);
        float top;
        std::memcpy(&top, &bits, 4);
        p.top = std::isfinite(top) ? std::clamp(int(std::lround(top*20)), 5, 1000) : 100;
        // Closed when most of its tiles are, or when the disc says nothing: a wall is safer than a hole.
        int all = 0, shut = 0, best = 0;
        for (auto& [terrain, n] : under[i]) {
            all += n;
            if (!closed.count(terrain)) continue;
            shut += n;
            if (n > best) best = n, p.terrain = terrain;
        }
        if (!all) p.terrain = small_thing;
        else if (2*shut < all) p.terrain.clear();
        for (auto [name, kind] : {std::pair{bridge, Scenery::Bridge}, {stairs, Scenery::Stairs}})
            if (const auto found = under[i].find(name); found != under[i].end() && model.rfind(kind == Scenery::Bridge ? "brdg" : "strs", 0) == 0 &&
                                                        5*found->second >= 4*all) {
                p.deck = kind;
                p.terrain = name;
                p.rise = kind == Scenery::Bridge ? rises[i] : 0;
            }
        const auto* name = name_of(model);
        p.label = name ? name->label : model;
        p.family = name ? name->family : Family::Object;
        for (auto& preset : sceneries)
            if (model == preset.model) {
                p.key = preset.key;
                p.label = preset.label;
                p.map = preset.map;
                p.top = preset.top;
                p.terrain = preset.terrain;
            }
        p.why = obstacle(p);
    }
    return {};
}

struct Known { Piece piece; Scenery kind; };
std::list<Known>& known() {
    static std::list<Known> list;
    return list;
}
std::map<string, const Scenery*>& by_key() {
    static std::map<string, const Scenery*> map;
    return map;
}
} // namespace

const Scenery* scenery(const string& key) {
    for (auto& s : sceneries) if (key == s.key) return &s;
    for (auto* s : {&chest, &door, &cracked, &snag, &ballista}) if (key == s->key) return s;
    const auto found = by_key().find(key);
    return found == by_key().end() ? nullptr : found->second;
}

string read_pieces(const Disc& disc, std::vector<Piece>& out) {
    std::set<string> closed;
    if (!closed_terrains(disc, closed)) return "Cannot read the terrains of your disc.";
    std::map<string, Piece> found;
    std::map<string, int> most;
    std::vector<string> maps{"bmap0000"};
    for (auto [part, last] : {std::pair{1, 11}, {2, 5}, {3, 15}, {4, 6}})
        for (int i = 1; i <= last; ++i) maps.push_back("bmap0" + std::to_string(part) + (i < 10 ? "0" : "") + std::to_string(i));
    for (char c : {'a', 'b', 'c', 'd', 'e'}) maps.push_back(string("bmap0407") + c);
    for (auto& map : maps) if (auto why = read_map(disc, map, closed, found, most); !why.empty()) return why;
    std::vector<Piece> list;
    for (auto& [model, piece] : found) list.push_back(std::move(piece));
    std::sort(list.begin(), list.end(), [](auto& a, auto& b) { return std::tie(a.label, a.key) < std::tie(b.label, b.key); });
    out = std::move(list);
    return {};
}

void learn(const std::vector<Piece>& pieces) {
    for (auto& p : pieces) {
        if (!p.why.empty() || p.key.find('/') == string::npos || scenery(p.key)) continue;
        auto& k = known().emplace_back(Known{p, {}});
        k.kind = {k.piece.key.c_str(), k.piece.label.c_str(), k.piece.map.c_str(), k.piece.model.c_str(), p.width, p.depth,
                  k.piece.terrain.c_str(), p.top, p.deck, p.rise};
        by_key()[p.key] = &k.kind;
    }
}

string learn(const Disc& disc, const Project& project) {
    std::set<string> closed, missing;
    for (auto& c : project.chapters)
        for (auto& p : c.props) if (!scenery(p.model) && campaign::scenery_id(p.model)) missing.insert(p.model);
    if (missing.empty()) return {};
    if (!closed_terrains(disc, closed)) return "Cannot read the terrains of your disc.";
    std::map<string, std::map<string, Piece>> maps;
    std::vector<Piece> wanted;
    for (auto& key : missing) {
        const string map = key.substr(0, key.find('/')), model = key.substr(key.find('/') + 1);
        auto [found, fresh] = maps.try_emplace(map);
        if (fresh) {
            std::map<string, int> most;
            if (auto why = read_map(disc, map, closed, found->second, most); !why.empty()) return why;
        }
        const auto piece = found->second.find(model);
        if (piece == found->second.end()) return "Your disc has no scenery " + key + ".";
        if (!piece->second.why.empty()) return key + ": " + piece->second.why;
        piece->second.key = key;
        wanted.push_back(piece->second);
    }
    learn(wanted);
    return {};
}
} // namespace fe10::editor::rd
