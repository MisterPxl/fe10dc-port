// Rules of a battle map in zmap/<map>/map.cmp: the terrain of the disc's scene, or a flat map of our own.
// Layout: docs/formats/maps_events.md 2.2 and 2.3. Independent check: tools/formats/mapdata.py.
#include "radiant.hpp"
#include "bytes.hpp"
#include "formats.hpp"

#include <algorithm>
#include <cstring>

namespace fe10::editor::rd {
// ground.cpp: model, scene and textures. `light` gets the map.bin of light_scene.
string ground(Pack& out, Image& light, const Plan& plan, const Disc& disc);
std::vector<const Scenery*> models(const Plan& plan); // props.cpp, as furnish()
string furnish(Pack& pack, const Plan& plan, const Disc& disc, std::vector<Bytes>& descriptors);

namespace {
constexpr uint32_t panel_size = 12; // s16 corner height[4], terrain name

struct Section { uint32_t begin, end; };

// Sections have no length. Each one runs to the next label.
std::optional<Section> section(const Image& image, const string& name) {
    auto label = image.find(name);
    if (!label) return {};
    Section s{label->offset, uint32_t(image.data.size())};
    for (auto& other : image.labels)
        if (other.offset > s.begin) s.end = std::min(s.end, other.offset);
    return s;
}

// Tiles share panels, so a changed tile gets a copy of its own with the same heights.
// New panels close the section: its length is the only panel count there is.
string repaint(Image& image, const Plan& plan, const char* layer) {
    const string prefix = string(disc_scene) + ":";
    const auto head = section(image, prefix + "mapdata");
    const auto index = section(image, prefix + layer + "index");
    const auto panels = section(image, prefix + (string(layer) == "panel" ? "uniquepanel" : "roofpanel"));
    if (!head || !index || !panels || head->end - head->begin < 32)
        return "The scene has no " + string(layer) + " layer.";
    const uint32_t width = image.data[head->begin+2], height = image.data[head->begin+3];
    const uint32_t count = (panels->end - panels->begin) / panel_size;
    if (index->end - index->begin < 2*width*height || (panels->end - panels->begin) % panel_size || !count)
        return "The scene has an unknown " + string(layer) + " layout.";

    std::map<std::pair<uint32_t, string>, uint32_t> added; // old panel and terrain, new panel
    std::vector<std::pair<uint32_t, string>> order;
    for (auto& cell : plan.terrain) {
        if (cell.tile.x < 0 || cell.tile.y < 0 || uint32_t(cell.tile.x) >= width || uint32_t(cell.tile.y) >= height)
            return "A painted tile is outside the scene.";
        const uint32_t at = index->begin + 2*(uint32_t(cell.tile.y)*width + uint32_t(cell.tile.x));
        const uint32_t old = uint32_t(image.data[at]) << 8 | image.data[at+1];
        if (old >= count) return "The scene has an unknown " + string(layer) + " layout.";
        auto [it, fresh] = added.try_emplace({old, cell.rules()}, count + uint32_t(order.size()));
        if (fresh) order.push_back(it->first);
        if (it->second > 0xffff) return "The scene has too many terrain panels.";
        image.data[at] = uint8_t(it->second >> 8);
        image.data[at+1] = uint8_t(it->second);
    }
    Bytes extra;
    for (auto& panel : order) {
        auto from = image.data.begin() + panels->begin + panel.first*panel_size;
        extra.insert(extra.end(), from, from + panel_size);
    }
    image.insert(panels->end, extra);
    std::map<string, uint32_t> names;
    for (uint32_t i = 0; i < order.size(); ++i) {
        auto [name, fresh] = names.try_emplace(order[i].second, uint32_t(image.data.size()));
        if (fresh) push(image.data, name->first);
        const uint32_t field = panels->end + i*panel_size + 8;
        set_be(image.data, field, name->second);
        image.pointers.push_back(field);
    }
    std::sort(image.pointers.begin(), image.pointers.end());
    return {};
}

void half(Bytes& b, uint32_t n) {
    b.push_back(uint8_t(n >> 8));
    b.push_back(uint8_t(n));
}
// A map.bin of our own, with the plan's size, heights and terrain, and the model of ground().
// The disc's scene only lends its header flags and its fog, which fades to black; `light` its light and shader settings.
string flat(Image& out, const Image& disc, const Image& light, const Plan& plan, const std::vector<Bytes>& descriptors) {
    const string prefix = plan.map + ":";
    std::map<string, Bytes> old;
    for (auto [name, size] : {std::pair{"mapdata", 40}, {"maplight", 32}, {"mapfog", 12}, {"mapshader", 24}}) {
        const bool ours = name[3] == 'd' || name[3] == 'f';
        auto& from = ours ? disc : light;
        auto s = section(from, string(ours ? disc_scene : light_scene) + ":" + name);
        if (!s || s->end - s->begin < uint32_t(size)) return "The scene has no usable " + string(name) + ".";
        old[name] = Bytes(from.data.begin() + s->begin, from.data.begin() + s->begin + size);
    }
    Bytes head = old["mapdata"], shader = old["mapshader"];
    if (head[0] != 4) return "The scene has an unknown header.";
    const int width = plan.width + 2*apron, depth = plan.height + 2*apron;
    Bytes model;
    const int top = plan.heights.empty() ? 0 : *std::max_element(plan.heights.begin(), plan.heights.end());
    for (float f : {0.f, -1.f, 0.f, width*5.f, 1.f + top*.5f, depth*5.f}) { // bounds for culling
        uint32_t bits;
        std::memcpy(&bits, &f, 4);
        word(model, bits);
    }
    word(model, 0x112); // as the disc's grounds
    word(model, 0);     // name
    model.insert(model.end(), {uint8_t(width), uint8_t(depth), 0, 0});
    Bytes place(20);
    place[1] = place[2] = uint8_t(-apron);
    place[10] = uint8_t(plan.width - 1);
    place[11] = uint8_t(plan.height - 1);
    place[16] = 64; // scale 1
    const auto kinds = models(plan);
    for (auto& prop : plan.props) {
        const int w = prop.kind->width, d = prop.kind->depth;
        // The game turns a model about its first tile. This brings the footprint back to its place.
        const int x = prop.tile.x + (prop.turn == 2 ? w - 1 : prop.turn == 3 ? d - 1 : 0);
        const int y = prop.tile.y + (prop.turn == 1 ? w - 1 : prop.turn == 2 ? d - 1 : 0);
        Bytes one(20);
        one[1] = uint8_t(x);
        one[2] = uint8_t(y);
        one[3] = uint8_t(256 - 64*prop.turn); // its degrees go down
        if (prop.kind == &ballista) { // half a tile, in 64ths
            one[4] = uint8_t(prop.turn == 1 ? 32 : prop.turn == 3 ? -32 : 0);
            one[5] = uint8_t(prop.turn == 0 ? 32 : prop.turn == 2 ? -32 : 0);
        }
        const auto kind = 1 + (std::find(kinds.begin(), kinds.end(), prop.kind) - kinds.begin());
        one[6] = uint8_t(kind >> 8);
        one[7] = uint8_t(kind);
        one[8] = uint8_t(prop.tile.x);
        one[9] = uint8_t(prop.tile.y);
        one[10] = uint8_t(prop.tile.x + prop.width() - 1);
        one[11] = uint8_t(prop.tile.y + prop.depth() - 1);
        const float height = -plan.foot(prop)/10.f + (prop.deck() ? prop.kind->rise/100.f : 0.f) - (prop.kind == &trunk ? trunk_sinks/100.f : 0.f);
        uint32_t bits;
        std::memcpy(&bits, &height, 4);
        set_be(one, 12, height ? bits : 0);
        one[16] = 64;
        place.insert(place.end(), one.begin(), one.end());
    }
    for (auto& d : descriptors) model.insert(model.end(), d.begin(), d.end());

    head[2] = uint8_t(plan.width);
    head[3] = uint8_t(plan.height);
    head[4] = uint8_t((1 + kinds.size()) >> 8);
    head[5] = uint8_t(1 + kinds.size());
    head[6] = uint8_t((1 + plan.props.size()) >> 8);
    head[7] = uint8_t(1 + plan.props.size());
    head[12] = head[13] = apron;
    head[14] = uint8_t(plan.width/2);
    head[15] = uint8_t(plan.height/2);
    head[17] = uint8_t(std::min(plan.margin.x, plan.margin.y)); // units cannot enter this border
    const bool doors = std::any_of(kinds.begin(), kinds.end(), [](auto* k) { return opens(k) || k == &ruin; });
    set_be(head, 20, doors ? be(head, 20) | 0x10000000u : be(head, 20) & ~0x10000000u); // the roof layer
    shader[18] = 0; // no material override

    Image image;
    std::vector<std::pair<uint32_t, string>> texts; // field, text
    auto add = [&](const char* name, const Bytes& bytes) {
        align(image.data);
        image.labels.push_back({uint32_t(image.data.size()), prefix + name});
        image.data.insert(image.data.end(), bytes.begin(), bytes.end());
        return image.labels.back().offset;
    };
    texts.push_back({add("mapdata", head) + 32, "invalid"}); // no affinity
    const uint32_t described = add("mapdesc", model);
    texts.push_back({described + 28, "ground"});
    for (size_t i = 0; i < kinds.size(); ++i) texts.push_back({described + uint32_t(0x24*(i + 1)) + 28, kinds[i]->model});
    add("mapinst", place);

    const string margin = grounds[std::size(grounds) - 1].name;
    std::vector<string> grid(size_t(plan.width)*plan.height, margin);
    for (auto& paint : plan.terrain) grid[size_t(paint.tile.y)*plan.width + paint.tile.x] = paint.rules();
    auto opened = grid; // with every door open and every cracked wall and dead tree down
    std::vector<bool> doorway(grid.size());
    for (auto& prop : plan.props) if (opens(prop.kind)) doorway[size_t(prop.tile.y)*plan.width + prop.tile.x] = true;
    for (auto& paint : plan.terrain)
        if (const size_t at = size_t(paint.tile.y)*plan.width + paint.tile.x; doorway[at]) opened[at] = paint.own.empty() ? paint.name : paint.own;
    auto low = doorway; // no scenery stands here on the main layer
    for (auto& prop : plan.props)
        for (int y = 0; prop.kind == &ruin && y < prop.depth(); ++y)
            for (int x = 0; x < prop.width(); ++x) low[size_t(prop.tile.y + y)*plan.width + prop.tile.x + x] = true;
    std::vector<int> tops(grid.size(), -1); // of the scenery, in raw units
    for (auto& prop : plan.props)
        for (int y = 0; *prop.terrain && !prop.deck() && y < prop.depth(); ++y)
            for (int x = 0; x < prop.width(); ++x)
                tops[size_t(prop.tile.y + y)*plan.width + prop.tile.x + x] = 200*plan.foot(prop) + 20*prop.kind->top;
    // Units and cursor stand on the base layer, terrain comes from the main one, or from the roof one under a
    // closed door or a house that has not fallen. Tiles share equal panels.
    struct Layer { const char *index, *panels; const std::vector<string>* names; };
    std::vector<Layer> layers{{"panelindex", "uniquepanel", &opened}, {"baseindex", "basepanel", nullptr}};
    if (doors) layers.push_back({"roofindex", "roofpanel", &grid});
    for (auto& layer : layers) {
        std::map<std::pair<string, Bytes>, uint32_t> known;
        std::vector<string> names;
        Bytes tiles, panels;
        for (int y = 0; y < plan.height; ++y)
            for (int x = 0; x < plan.width; ++x) {
                Bytes corner;
                const size_t at = size_t(y)*plan.width + x;
                const int top = !layer.names || (layer.names == &opened && low[at]) ? -1 : tops[at];
                for (auto [i, j] : {std::pair{0, 0}, {1, 0}, {0, 1}, {1, 1}}) // 2000 a tile, up is negative
                    half(corner, uint32_t(top < 0 ? -20*plan.stand_at(x, y, i, j) : -top));
                const string& name = layer.names ? (*layer.names)[at] : margin;
                auto [it, fresh] = known.try_emplace({name, corner}, uint32_t(known.size()));
                half(tiles, it->second);
                if (!fresh) continue;
                panels.insert(panels.end(), corner.begin(), corner.end());
                panels.resize(panels.size() + 4);
                names.push_back(name);
            }
        add(layer.index, tiles);
        uint32_t at = add(layer.panels, panels);
        for (auto& name : names) {
            texts.push_back({at + 8, name});
            at += panel_size;
        }
    }
    add("maplight", old["maplight"]);
    add("mapfog", old["mapfog"]);
    add("mapshader", shader);

    std::map<string, uint32_t> pool;
    for (auto& [field, text] : texts) {
        auto [it, fresh] = pool.try_emplace(text, uint32_t(image.data.size()));
        if (fresh) push(image.data, text);
        set_be(image.data, field, it->second);
        image.pointers.push_back(field);
    }
    // The disc stores labels by name.
    std::sort(image.labels.begin(), image.labels.end(), [](auto& a, auto& b) { return a.name < b.name; });
    out = std::move(image);
    return {};
}
} // namespace

string scene(Bytes& archive, const Plan& plan, const Disc& disc) {
    Bytes raw;
    Pack pack;
    if (!lz10_read(archive, raw) || !pack_read(raw, pack)) return "The scene archive is damaged.";
    auto file = std::find_if(pack.begin(), pack.end(), [](auto& e) { return e.name == "map.bin"; });
    Image image;
    if (file == pack.end() || !image.read(file->data)) return "The scene has no map.bin.";
    if (!image.find(string(disc_scene) + ":mapdata")) return "The archive is not the scene " + string(disc_scene) + ".";
    if (plan.flat) {
        Image made;
        Pack dressed;
        Image light;
        if (auto why = ground(dressed, light, plan, disc); !why.empty()) return why;
        std::vector<Bytes> descriptors;
        if (auto why = furnish(dressed, plan, disc, descriptors); !why.empty()) return why;
        if (auto why = flat(made, image, light, plan, descriptors); !why.empty()) return why;
        image = std::move(made);
        pack = std::move(dressed);
        pack.push_back({"map.bin", {}});
        file = pack.end() - 1;
    } else if (!plan.terrain.empty()) {
        // Roof panels replace the main ones under a roof object until it is removed. Write both.
        for (const char* layer : {"panel", "roof"}) {
            if (layer[0] == 'r' && !image.find(string(disc_scene) + ":roofindex")) continue;
            if (auto why = repaint(image, plan, layer); !why.empty()) return why;
        }
    }
    if (plan.fog) for (auto& label : image.labels)
        if (const string end = ":mapdata"; label.name.size() > end.size() && label.name.compare(label.name.size() - end.size(), end.size(), end) == 0 && label.offset + 0x12 < image.data.size())
            image.data[label.offset + 0x12] = fog_shade;
    // The game finds the layers of a map by the map's name.
    const string old = string(disc_scene) + ":";
    if (!plan.flat) for (auto& label : image.labels)
        if (label.name.rfind(old, 0) == 0) label.name = plan.map + ":" + label.name.substr(old.size());
    file->data = image.write();
    archive = lz10_write(pack_write(pack));
    return {};
}
} // namespace fe10::editor::rd
