#include "radiant.hpp"
#include "document.hpp"

#include <utility>
#include <algorithm>
#include <set>
#include <string_view>

namespace fe10::editor::rd {
namespace {
struct Model {
    const char* key;
    const char* pid;
    const char* jid;
    const char* equipment;
    const char* person_label;
    const char* job_label;
};

constexpr Model models[]{
    {"myrmidon", "PID_TUT_SW_B", "JID_BLADE", "IID_IRONSWORD", "MPID_TUT_1", "MJID_BLADE"},
    {"bandit", "PID_GOON", "JID_BANDIT", "IID_BRONZEAXE", "MPID_SCOUNDREL", "MJID_BANDIT"},
};

} // namespace

string preset_job(const string& key) {
    for (auto& m : models) if (key == m.key) return m.jid;
    return {};
}

// Text is data, never an escape into the message interpreter. The US font
// supports ASCII. Fold common smart punctuation but refuse markup and controls.
bool plain(string& s, bool multiline) {
    for (const auto& pair : {std::pair{"’", "'"}, {"‘", "'"}, {"“", "\""}, {"”", "\""},
                             {"—", "-"}, {"–", "-"}, {"…", "..."}}) {
        size_t pos = 0;
        while ((pos = s.find(pair.first, pos)) != string::npos)
            s.replace(pos++, std::char_traits<char>::length(pair.first), pair.second);
    }
    for (unsigned char ch : s)
        if (!(multiline && ch == '\n') && (ch < 32 || ch > 126 || ch == '#' || ch == '|')) return false;
    return true;
}

std::vector<string> rows(const string& line, size_t width) {
    std::vector<string> result;
    size_t pos = 0;
    while (pos < line.size()) {
        string page;
        for (int row = 0; row < 3 && pos < line.size(); ++row) {
            if (row) page += '\n';
            auto end = std::min(line.find('\n', pos), line.size());
            if (end - pos > width) {
                end = pos + width;
                auto space = line.rfind(' ', end);
                if (space != string::npos && space > pos) end = space;
            }
            page.append(line, pos, end - pos);
            pos = end;
            if (pos < line.size() && (line[pos] == ' ' || line[pos] == '\n')) ++pos;
        }
        result.push_back(std::move(page));
    }
    return result;
}

std::vector<string> pages(string line) {
    auto result = rows(line, 29);
    // RID_ダイアログ会話. Three short rows per native parchment window.
    for (auto& page : result) page = "\x04R\x83_\x83\x43\x83\x41\x83\x8d\x83\x4f\x89\xef\x98\x62|\x02sd" + page + "\x11";
    return result;
}

const char* own_terrain(const Project& p, size_t index) {
    if (!p.terrain[index].changed()) return nullptr;
    const auto n = std::count_if(p.terrain.begin(), p.terrain.begin() + std::ptrdiff_t(index), [](auto& t) { return t.changed(); });
    return size_t(n) < std::size(own_terrains) ? own_terrains[n] : nullptr;
}

const Look& look_of(const string& key) {
    return *std::find_if(std::begin(looks), std::end(looks) - 1, [&](auto& l) { return key == l.key; });
}

const char* fight_scene(const Terrain& t) {
    string key = t.fight;
    if (key.empty())
        for (auto& g : grounds) if (*g.key && t.radiant == g.key) key = g.fight;
    for (auto& f : fights) if (key == f.key) return f.scene;
    return nullptr;
}

// Nobody but fliers enters. The costs of a project can open a closed preset, or close another one.
static bool shut(const Terrain& t, const Ground& preset) {
    return std::all_of(std::begin(terrain_walkers), std::end(terrain_walkers), [&](const string& who) {
        const auto own = t.costs.find(who);
        return who == "flier" || (own == t.costs.end() ? preset.closed : own->second == 0);
    });
}

static const Ground* preset_of(const Terrain& t) {
    const auto found = std::find_if(std::begin(grounds), std::end(grounds), [&](auto& e) { return (t.radiant.empty() ? "plain" : t.radiant) == e.key; });
    return found == std::end(grounds) ? nullptr : found;
}

const char* rules_of(const Project& p, const string& terrain) {
    const auto kind = size_t(find_id(p.terrain, terrain));
    const char* own = own_terrain(p, kind);
    return own ? own : preset_of(p.terrain[kind])->name;
}

string lay(const Project& p, const Chapter& c, Plan& out, bool standing) {
    if (!c.radiant || (c.radiant->map != disc_scene && c.radiant->map != flat_scene))
        return "Choose the bmap0101 scene or a flat map in Chapter settings.";
    out.map = disc_scene; // the slot of the prologue, also for a flat map
    out.flat = c.radiant->map == flat_scene;
    out.fog = c.fog;
    auto origin = c.radiant->origin;
    if (out.flat) {
        // The border keeps units off the edge. The disc's smallest chapter maps are about this large.
        const int64_t w = c.map.empty() ? 0 : int64_t(c.map.front().size()) + 2*int64_t(origin.x);
        const int64_t h = int64_t(c.map.size()) + 2*int64_t(origin.y);
        if (c.map.empty() || origin.x < 1 || origin.y < 1 || w < 18 || h < 14 || w > 64 || h > 64)
            return "A flat map with its margins needs 18 x 14 to 64 x 64 tiles. Check the margins.";
        out.margin = origin;
        out.width = int(w);
        out.height = int(h);
    } else if (origin.x < 0 || origin.y < 0 || c.map.empty() ||
        size_t(origin.x) + c.map.front().size() > scene_width || size_t(origin.y) + c.map.size() > scene_height)
        return "The chapter footprint must fit in the 32 x 30 scene. Check its origin.";
    if (!c.heights.empty()) {
        if (!out.flat) return "Only a map of our own has heights. Choose a flat map in Chapter settings.";
        const int rows = int(c.map.size()), columns = int(c.map.front().size());
        for (int y = 0; y <= out.height; ++y) // the margin goes on as the edge
            for (int x = 0; x <= out.width; ++x)
                out.heights.push_back(c.heights[std::clamp(y - origin.y, 0, rows)][std::clamp(x - origin.x, 0, columns)]);
    }
    auto absolute = [&](Tile pos) { return Tile{pos.x + origin.x, pos.y + origin.y}; };
    for (size_t y = 0; y < c.map.size(); ++y) {
        for (size_t x = 0; x < c.map[y].size(); ++x) {
            auto kind = find_id(p.terrain, c.map[y][x]);
            if (kind < 0) return "Choose a terrain for every tile.";
            const auto& t = p.terrain[kind];
            if (t.radiant.empty() && !out.flat) continue; // keep the scene's own
            const auto* preset = preset_of(t);
            if (!preset) return "Choose an RD preset for " + t.name + " in Terrain.";
            if (standing && shut(t, *preset) && needed(c, {int(x), int(y)}))
                return "Move the unit, goal or visit at " + std::to_string(x) + ", " + std::to_string(y) +
                       ": nobody can stand on " + t.name + ".";
            const char* own = own_terrain(p, size_t(kind));
            if (!own && t.changed()) return "A campaign can have " + std::to_string(std::size(own_terrains)) + " terrains with bonuses, costs or fights of their own.";
            out.terrain.push_back({absolute({int(x), int(y)}), preset->name, {}, own ? own : "",
                                   out.flat ? &look_of(t.look.empty() ? preset->look : t.look) : nullptr});
        }
    }
    if (!c.props.empty() && !out.flat) return "Only a map of our own takes scenery. Choose a flat map in Chapter settings.";
    std::set<std::pair<int, int>> taken;
    for (auto& prop : c.props) {
        auto* kind = scenery(prop.model);
        const string spot = " at " + std::to_string(prop.position.x) + ", " + std::to_string(prop.position.y);
        if (!kind) return "The model " + prop.model + spot + " is not on the chosen disc.";
        Placed put{kind, absolute(prop.position), prop.turn, cover(*kind, prop.closed)};
        const int columns = int(c.map.front().size());
        if (prop.position.x + put.width() > columns || prop.position.y + put.depth() > int(c.map.size()))
            return string(kind->label) + spot + " goes over the edge of the chapter.";
        for (int y = prop.position.y; y < prop.position.y + put.depth(); ++y)
            for (int x = prop.position.x; x < prop.position.x + put.width(); ++x) {
                if (!taken.insert({x, y}).second) return string(kind->label) + spot + " stands on another piece of scenery.";
                if (!*put.terrain) continue;
                if (!put.deck() && needed(c, {x, y}))
                    return string(kind->label) + spot + " stands on a unit, the goal, a visit or a shop.";
                out.terrain[size_t(y)*columns + x].above = put.terrain;
            }
        // On the tile of a visit that can be destroyed, or next to it: where BuildDestruction looks for a house.
        const auto over = [&](Tile t) { return t.x >= prop.position.x && t.y >= prop.position.y && t.x < prop.position.x + put.width() && t.y < prop.position.y + put.depth(); };
        if (can_fall(*kind) && std::any_of(c.places.begin(), c.places.end(), [&](auto& p) {
                const auto [x, y] = p.position;
                return p.destroyable && (over({x, y}) || over({x - 1, y}) || over({x + 1, y}) || over({x, y - 1}) || over({x, y + 1}));
            })) out.props.push_back({&ruin, put.tile, put.turn});
        out.props.push_back(put);
    }
    for (auto& place : c.places) {
        if (!place.closed() && !place.shoots()) continue;
        const auto& kind = piece(place);
        const auto [x, y] = place.position;
        const string spot = "The " + place.kind + " at " + std::to_string(x) + ", " + std::to_string(y);
        if (!out.flat) return spot + " needs a map of our own. Choose a flat map in Chapter settings.";
        if (place.closed() && needed(c, place.position)) return spot + " stands on a unit or the goal.";
        if (!taken.insert({x, y}).second) return spot + " stands on another piece of scenery.";
        out.terrain[size_t(y)*c.map.front().size() + size_t(x)].above = place.shoots() ? ballista_ground : kind.terrain;
        out.props.push_back({&kind, absolute(place.position), place.turn});
        if (!place.fells()) continue;
        const auto [w, z] = place.to;
        const string land = std::to_string(w) + ", " + std::to_string(z);
        if (!taken.insert({w, z}).second) return spot + " falls on a piece of scenery at " + land + ".";
        const int left = find_id(p.terrain, place.terrain);
        if (left < 0 || !preset_of(p.terrain[size_t(left)])) return spot + " needs a terrain for the tile it falls on.";
        if (shut(p.terrain[size_t(left)], *preset_of(p.terrain[size_t(left)])))
            return spot + " leaves " + p.terrain[size_t(left)].name + " at " + land + ": nobody can stand on it.";
        // Its foot is on its own tile.
        out.props.push_back({&trunk, absolute({std::min(x, w), std::min(y, z)}), w > x ? 0 : z < y ? 1 : w < x ? 2 : 3});
    }
    return {};
}

string stage(const Project& p, int index, Project& out, std::vector<int>& from, bool play) {
    if (index < 0 || size_t(index) >= p.chapters.size()) return "Choose a chapter.";
    const auto& c = p.chapters[size_t(index)];
    from.clear();
    if (p.format != 2) {
        out = Project{{p.id, p.name}, p.revision, p.classes, p.characters, p.items, p.terrain, {c}, {}, {}};
        out.chapters[0].events.clear();
        for (size_t i = 0; i < c.units.size(); ++i) from.push_back(int(i));
        return {};
    }
    // Names and records that the map does not show stay out: a change to them needs no new session.
    out = Project{{"scene", "Scene"}, 1, {}, {}, {}, p.terrain, {c}, {}, {}};
    auto& map = out.chapters[0];
    map.id = "scene";
    map.name = "Scene";
    map.events.clear();
    map.sets.clear();
    map.next.clear();
    if (!play) map.prize.clear();
    map.units.clear();
    map.lose_if_lost.clear();
    if (play) out.modules = p.modules; // the rules act on fights and turns
    if (!play) { // the scene has no fight and no turn
        for (auto& t : out.terrain) t.own.clear(), t.costs.clear(), t.fight.clear();
        map.boss.clear();
        map.survive = map.limit = 0;
        map.also_lost.clear();
        map.moments.clear();
        map.music.clear();
    }
    if (!play) { // the scene is a format 1 project, without costs and places: check the tiles here
        Plan tiles;
        if (auto why = lay(p, c, tiles); !why.empty()) return why;
        for (auto& place : map.places) if (place.closed() || place.shoots())
            map.props.push_back({piece(place).key, place.position, place.turn});
        map.places.clear();
    }
    std::vector<const Unit*> army; // in the order they joined
    const auto earlier = campaign::earlier(p, size_t(index));
    for (size_t i : earlier) {
        const auto first = army.size();
        auto joined = [&](const string& who) { return std::any_of(army.begin(), army.end(), [&](auto* u) { return u->character == who; }); };
        for (auto& u : p.chapters[i].units) // two ways may bring the same person
            if ((u.deploy == "join" || p.chapters[i].recruits(u.id)) && !joined(u.character)) army.push_back(&u);
        std::stable_sort(army.begin() + std::ptrdiff_t(first), army.end(), [](auto* a, auto* b) { return a->turn < b->turn; });
        const auto& gone = p.chapters[i].departs;
        army.erase(std::remove_if(army.begin(), army.end(), [&](auto* u) { return std::find(gone.begin(), gone.end(), u->character) != gone.end(); }), army.end());
    }
    auto stands = [&](const string& who) {
        auto here = [&](auto& u) { return u.side == "player" && u.character == who; };
        return std::any_of(c.units.begin(), c.units.end(), here) || std::any_of(map.units.begin(), map.units.end(), here);
    };
    const string needs = " needs a record of the disc to copy. Choose it in Database.";
    // Adds a character with its class.
    auto cast = [&](const string& id, const string& user) -> string {
        const int person = find_id(p.characters, id);
        if (person < 0) return user + " needs a character.";
        const auto& who = p.characters[size_t(person)];
        const int job = find_id(p.classes, who.class_id);
        if (job < 0) return who.name + " needs a class.";
        const auto& role = p.classes[size_t(job)];
        if (who.base.empty()) return who.name + needs;
        if (role.base.empty()) return role.name + needs;
        // The scene has no fight, so it does not need the numbers of the records.
        if (find_id(out.characters, who.id) < 0) {
            out.characters.push_back(who);
            if (!play) out.characters.back() = {{who.id, who.name}, who.class_id, who.hp, who.base};
        }
        if (find_id(out.classes, role.id) < 0) {
            out.classes.push_back(role);
            if (!play) out.classes.back().own = {}, out.classes.back().looks.clear(), out.classes.back().promotes.clear();
        }
        return {};
    };
    auto equip = [&](const string& id) -> string {
        const int item = find_id(p.items, id);
        if (id.empty()) return {};
        if (item < 0 || p.items[size_t(item)].base.empty())
            return (item < 0 ? id : p.items[size_t(item)].name) + needs;
        if (const auto& only = p.items[size_t(item)].only; play && !only.empty())
            if (auto why = cast(only, p.items[size_t(item)].name); !why.empty()) return why;
        if (find_id(out.items, id) < 0) {
            out.items.push_back(p.items[size_t(item)]);
            if (!play) out.items.back() = {{out.items.back().id, out.items.back().name}, out.items.back().uses, {}, out.items.back().base};
        }
        return {};
    };
    for (size_t i = 0; i < c.units.size(); ++i) {
        if (!play && occupant(c, c.units[i].position) != int(i)) continue; // the scene has everybody at once: the first of a tile
        auto u = c.units[i];
        if (u.deploy == "forced" || u.deploy == "free") {
            auto member = std::find_if(army.begin(), army.end(), [&](auto* m) {
                return u.deploy == "free" ? !stands(m->character) : m->character == u.character;
            });
            if (member != army.end()) {
                u.character = (*member)->character;
                u.items = (*member)->items;
            }
            if (u.character.empty()) continue; // nobody is left for this place
        }
        u.deploy = play && u.side == "player" ? "join" : "";
        if (!play) u.ai.clear(), u.to.reset(), u.drop.clear(), u.players(), u.turn = 0; // nobody acts in the scene, and everybody is there
        if (auto why = cast(u.character, u.id); !why.empty()) return why;
        for (auto& id : u.items) if (auto why = equip(id); !why.empty()) return why;
        if (map.lose_if_lost.empty() && u.side == "player") map.lose_if_lost = u.id;
        if (play && u.side == "player") out.army.push_back(u.character);
        map.units.push_back(std::move(u));
        from.push_back(int(i));
    }
    if (map.lose_if_lost.empty()) return "Place a player unit that joins or must stand here.";
    if (play) {
        // The classes that a unit can be promoted to, and those of the items that promote.
        auto bring = [&](const string& id) -> string {
            const int role = find_id(p.classes, id);
            if (role < 0 || find_id(out.classes, id) >= 0) return {};
            if (p.classes[size_t(role)].base.empty()) return p.classes[size_t(role)].name + needs;
            out.classes.push_back(p.classes[size_t(role)]);
            return {};
        };
        for (auto& i : out.items) for (auto& id : i.classes) if (auto why = bring(id); !why.empty()) return why;
        for (size_t i = 0; i < out.classes.size(); ++i) {
            if (auto why = bring(string(out.classes[i].promotes)); !why.empty()) return why;
            if (i + 1 < out.classes.size() || !campaign::own_promotions(p) || campaign::own_promotions(out)) continue;
            // Every class here is the last of its line. One that is not says so to the builder.
            for (auto& c : p.classes) if (!c.promotes.empty()) {
                if (auto why = bring(c.id); !why.empty()) return why;
                break;
            }
        }
        out.promotion_by_item = p.promotion_by_item;
        out.id = p.id;
        out.name = p.name;
        out.revision = p.revision;
        out.gold = p.gold;
        out.format = 2;
        map.id = c.id;
        map.name = c.name;
        map.lose_if_lost = c.lose_if_lost;
        enum Known { Unset, Set, Asked };
        // Of the chapters before it is known what they set. What this one sets is only known while it is played.
        auto before = [&](const string& flag) {
            auto sets = [&](auto& from) { return std::find(from.sets.begin(), from.sets.end(), flag) != from.sets.end(); };
            if (!flag.empty() && (std::any_of(map.moments.begin(), map.moments.end(), sets) || std::any_of(map.places.begin(), map.places.end(), sets))) {
                if (std::find(out.flags.begin(), out.flags.end(), flag) == out.flags.end()) out.flags.push_back(flag);
                return Asked;
            }
            return !flag.empty() && std::any_of(earlier.begin(), earlier.end(), [&](size_t i) {
                auto& c = p.chapters[i];
                return sets(c) || std::any_of(c.moments.begin(), c.moments.end(), sets) || std::any_of(c.places.begin(), c.places.end(), sets);
            }) ? Set : Unset;
        };
        for (auto e : c.events) {
            if (const auto shown = before(e.flag); shown == Unset && !e.flag.empty()) continue;
            else if (shown != Asked) e.flag.clear();
            if (const auto hidden = before(e.unless); hidden == Set) continue;
            else if (hidden != Asked) e.unless.clear();
            if (!e.walks.empty()) { // whoever is not on this map does not walk
                e.walks.erase(std::remove_if(e.walks.begin(), e.walks.end(), [&](auto& w) { return find_id(map.units, w.unit) < 0; }), e.walks.end());
                if (e.walks.empty()) continue;
            }
            if (!e.speaker.empty())
                if (auto why = cast(e.speaker, "A line of the dialogue"); !why.empty()) return why;
            map.events.push_back(std::move(e));
        }
        for (auto& u : map.units) { // one that cannot come any more waits for a flag that nothing sets
            if (before(u.flag) == Set) u.flag.clear();
            if (before(u.unless) == Unset) u.unless.clear();
            else if (before(u.unless) == Set) u.flag = std::exchange(u.unless, {});
            if (!u.flag.empty() && std::find(out.flags.begin(), out.flags.end(), u.flag) == out.flags.end()) out.flags.push_back(u.flag);
            if (auto& tally = u.counted; !tally.of.empty()) {
                int set = 0;
                std::vector<string> open;
                for (auto& flag : tally.of)
                    if (const auto known = before(flag); known == Set) ++set;
                    else if (known == Asked) open.push_back(flag);
                const bool most = tally.most >= 0;
                const int left = (most ? tally.most : tally.least) - set; // so many of the open ones may be set, or have to be
                if (most ? left >= int(open.size()) : left <= 0) tally = {}; // in any case
                else if (most ? left < 0 : left > int(open.size())) { // in no case: it waits for a flag that nothing sets
                    tally = {};
                    u.flag = "never_set";
                    if (std::find(out.flags.begin(), out.flags.end(), u.flag) == out.flags.end()) out.flags.push_back(u.flag);
                } else {
                    tally.of = std::move(open);
                    (most ? tally.most : tally.least) = left;
                }
            }
        }
        for (auto& m : map.moments) // the others matter to other chapters only
            m.sets.erase(std::remove_if(m.sets.begin(), m.sets.end(), [&](auto& flag) {
                return std::find(out.flags.begin(), out.flags.end(), flag) == out.flags.end();
            }), m.sets.end());
        for (auto& place : map.places)
            place.sets.erase(std::remove_if(place.sets.begin(), place.sets.end(), [&](auto& flag) {
                return std::find(out.flags.begin(), out.flags.end(), flag) == out.flags.end();
            }), place.sets.end());
        // One whose lines all wait for a flag has nothing to say.
        map.moments.erase(std::remove_if(map.moments.begin(), map.moments.end(), [&](auto& m) {
            return m.item.empty() && std::none_of(map.events.begin(), map.events.end(), [&](auto& e) { return e.trigger == m.id; });
        }), map.moments.end());
        for (auto& m : map.moments) if (auto why = equip(m.item); !why.empty()) return why;
        for (auto& u : map.units) if (map.recruits(u.id)) out.army.push_back(u.character);
        for (auto& place : map.places) {
            if (!place.speaker.empty())
                if (auto why = cast(place.speaker, "A visit"); !why.empty()) return why;
            if (auto why = equip(place.item); !why.empty()) return why;
            for (auto& id : place.stock) if (auto why = equip(id); !why.empty()) return why;
            for (auto& id : place.opponents) if (auto why = cast(id, "An arena"); !why.empty()) return why;
            if (auto why = equip(place.needs); !why.empty()) return why;
        }
        if (auto why = equip(map.prize); !why.empty()) return why;
        return {};
    }
    // The scene draws the goal itself. A flag on the map needs a kind that format 1 has.
    if (!map.reach) map.reach = Reach{map.lose_if_lost, map.units.front().position};
    map.reach->unit = map.lose_if_lost;
    map.reach->kind = "reach";
    return {};
}

string plan(const Project& p, int index, Plan& out, bool edit) {
    out = {};
    if (index < 0 || size_t(index) >= p.chapters.size()) return "Select a chapter.";
    const auto& c = p.chapters[index];
    if (auto why = lay(p, c, out, !edit); !why.empty()) return why; // stage() has looked at who stands where
    const auto origin = c.radiant->origin;
    auto absolute = [&](Tile pos) { return Tile{pos.x + origin.x, pos.y + origin.y}; };
    if (c.units.size() > 32) return "The RD preview supports up to 32 deployments.";
    int players = 0;
    std::map<string, string> owners;
    std::map<string, const Class*> jobs; // the class of the project behind each class of the game
    string item_id;
    for (const auto& u : c.units) {
        bool player = u.side == "player";
        const int side = player ? 0 : u.side == "enemy" ? 1 : u.side == "ally" ? 2 : 3;
        if (!edit && side > 1) return u.id + " needs a player or enemy side for RD.";
        players += player;
        if (!inside(c, u.position)) return u.id + " is outside the chapter.";
        auto person = find_id(p.characters, u.character);
        if (person < 0) return u.id + " needs a character.";
        const auto& who = p.characters[person];
        auto job = find_id(p.classes, who.class_id);
        if (job < 0) return who.name + " needs a class.";
        const auto& role = p.classes[job];
        if (role.move < 1 || role.move > 15) return role.name + " needs 1 to 15 movement for this scene.";
        Deployment d{u.id, {}, {}, absolute(u.position), player, who.hp, role.move, {}, {}};
        d.side = side;
        d.guest = side > 1;
        if (!who.base.empty()) { // a person of the disc, as it is
            if (role.base.empty()) return role.name + " needs a class of the disc for " + who.name + ".";
            if (who.hp < 1 || who.hp > 127) return who.name + " needs 1 to 127 HP.";
            d.pid = who.base;
            d.jid = role.base;
            d.disc = true;
        } else {
            const Model* model = nullptr;
            for (auto& m : models) if (role.radiant == m.key) model = &m;
            if (!model) return "Choose an RD preset for " + role.name + " in Classes.";
            auto& owner = owners[model->key];
            if (!owner.empty() && owner != who.id)
                return "Each RD preset has one name slot. Choose distinct presets for different characters.";
            owner = who.id;
            if (who.hp < 1 || who.hp > 60) return who.name + " needs 1 to 60 HP for this preset.";
            out.common[model->person_label] = who.name;
            out.common[model->job_label] = role.name;
            d.pid = model->pid;
            d.jid = model->jid;
            d.inventory = {model->equipment};
        }
        // The game keeps one movement per class: the last unit would set it for all. A package has its own classes.
        if (const auto* other = jobs.emplace(d.jid, &role).first->second; !edit && other->move != role.move)
            return other->name + " and " + role.name + " are the same class in the game. Give both the same movement.";
        if (d.inventory.size() + u.items.size() > 7) return u.id + " carries too many items.";
        for (const auto& id : u.items) {
            auto slot = find_id(p.items, id);
            if (slot < 0 || (p.items[slot].base.empty() && p.items[slot].radiant != "herb"))
                return "Choose an RD preset for " + id + " in Items.";
            const auto& item = p.items[slot];
            if (item.uses < 1 || item.uses > 255) return item.name + " needs 1 to 255 uses.";
            if (item.base.empty()) { // the preset renames the game's herb
                if (!item_id.empty() && item_id != id) return "Only one Herb item definition fits this RD preset.";
                item_id = id;
                out.common["MIID_HERB"] = item.name;
            }
            d.inventory.push_back(item.base.empty() ? "IID_HERB" : item.base);
            d.uses.push_back(item.uses);
        }
        out.units.push_back(std::move(d));
    }
    // The game refuses a second player unit of a person who already stands on the map.
    for (auto& d : out.units)
        for (auto& other : out.units)
            if (d.player && &d != &other && d.pid == other.pid) {
                if (!edit) return other.id + " uses the same person of the game as the player unit.";
                d.guest = true;
            }
    if (edit ? players < 1 : players != 1) return "Deploy one player unit for the RD preview.";
    if (c.reach) {
        if (!inside(c, c.reach->target)) return "The objective is outside the chapter.";
        auto t = absolute(c.reach->target);
        out.goal = t;
        // MW_全滅, the objective text used by the prologue HUD.
        out.common["MW_\x91S\x96\xc5"] = "Reach " + std::to_string(t.x) + "," + std::to_string(t.y);
    }
    for (auto& entry : out.common)
        if (entry.second.size() > 18 || !plain(entry.second, false))
            return "Use up to 18 plain ASCII characters per RD name, excluding # and |.";
    for (const auto& e : c.events) {
        auto speaker = find_id(p.characters, e.speaker);
        if (speaker < 0) return "Choose a dialogue speaker.";
        auto text = p.characters[speaker].name + ": " + e.text;
        if (text.size() > 4096 || !plain(text, true))
            return "RD dialogue needs plain English text without controls, # or | (up to 4096 bytes).";
        for (auto& page : pages(text)) {
            if (out.dialogue.size() >= 64) return "The RD preview can show up to 64 dialogue pages.";
            auto label = "MS_STUDIO_" + std::to_string(out.dialogue.size());
            out.cues[e.trigger].push_back(label);
            out.dialogue.emplace(std::move(label), std::move(page));
        }
    }
    return {};
}
} // namespace fe10::editor::rd
