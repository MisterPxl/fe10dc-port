#include "document.hpp"
#include "build.hpp"
#include "radiant.hpp"

namespace fe10::editor {

Chapter blank_chapter(const Project& p) {
    Chapter c{};
    c.id = unique_id(p.chapters, "chapter");
    c.name = "New chapter";
    c.map.assign(6, std::vector<string>(8, p.terrain.front().id));
    c.units.push_back({"leader", p.characters.front().id, "player", {1, 3}, {}});
    c.reach = Reach{"leader", {6, 3}};
    c.lose_if_lost = "leader";
    c.radiant = Scene{rd::flat_scene, {5, 4}}; // 18 x 14 tiles in all
    if (p.format != 2) return c;
    // The leader must be alive here, whatever happened before: the reader knows who is.
    c.reach->kind = "arrive";
    Project next = p;
    next.overlays.clear();
    next.modules.clear();
    next.chapters.push_back(c);
    const int at = int(p.chapters.size());
    auto lead = [&](const string& who) {
        next.chapters.back().units.front().character = who;
        deploy_unit(next, at, 0, "player");
        return validate(next, {}).empty();
    };
    for (auto& who : p.army) if (lead(who)) return next.chapters.back();
    lead(p.army.front()); // nobody is: the reader says what to change
    return next.chapters.back();
}

Project blank() {
    Project p{};
    p.format = 2;
    p.id = "new-campaign";
    p.name = "Untitled campaign";
    p.revision = 1;
    p.classes = {{{"scout", "Scout"}, 4, {}, "JID_BLADE"}, {{"brigand", "Brigand"}, 4, {}, "JID_BANDIT"}};
    // The second one is the first enemy: nobody of the army stands on the other side.
    p.characters = {{{"guide", "Guide"}, "scout", 20, "PID_EDDIE"}, {{"raider", "Raider"}, "brigand", 18, "PID_GOON"}};
    p.items = {{{"bronzesword", "Bronze Sword"}, 50, {}, "IID_BRONZESWORD"}};
    p.army = {"guide"};
    p.terrain = {{{"bank", "Meadow"}, "plain"}, {{"path", "Road"}, "paved"}, {{"ford", "Ford"}, "shallows"}};
    p.chapters.push_back(blank_chapter(p));
    p.chapters.front().units.front().items = {"bronzesword"};
    return p;
}

string victory_kind(const Chapter& c) {
    return c.reach ? c.reach->kind : !c.boss.empty() ? "boss" : c.survive ? "survive" : "rout";
}

string set_victory(Chapter& c, const string& kind, Tile tile) {
    auto next = c;
    next.boss.clear();
    next.survive = 0;
    if (kind == "rout" || kind == "boss" || kind == "survive") next.reach.reset();
    if (kind == "rout") {
        if (std::none_of(c.units.begin(), c.units.end(), [](auto& u) { return u.side == "enemy" && !u.turn; }))
            return "Rout needs an enemy who is there from the start.";
    } else if (kind == "boss") {
        for (auto& u : c.units)
            if (u.side == "enemy" && !u.sometimes() && !c.recruits(u.id) && std::count_if(c.units.begin(), c.units.end(), [&](auto& o) { return o.character == u.character; }) == 1) {
                next.boss = u.id;
                break;
            }
        if (next.boss.empty()) return "A boss needs an enemy whose character nobody else has in this chapter.";
    } else if (kind == "survive") next.survive = std::max(1, std::min(8, c.limit ? c.limit - 1 : 8));
    else {
        if (!next.reach) next.reach = Reach{c.lose_if_lost, tile};
        next.reach->kind = kind;
        if (kind == "escape") next.reach->unit = c.lose_if_lost;
    }
    c = std::move(next);
    return {};
}

int moment_of(const Chapter& c, const string& trigger) { return find_id(c.moments, trigger); }

string moment_name(const Moment& m) {
    return m.kind == "turn" ? "Turn " + std::to_string(m.turn) : m.kind == "area" ? "Area" : m.kind == "talk" ? "Talk" : m.kind == "death" ? "Last words" : m.kind == "arrival" ? "Arrival" : "Battle";
}

void add_moment(Chapter& c, int line) {
    Moment m;
    m.id = unique_id(c.moments, "moment");
    m.kind = "turn";
    m.turn = 2;
    c.events[size_t(line)].trigger = m.id;
    c.moments.push_back(std::move(m));
    drop_silent_moments(c);
}

void drop_silent_moments(Chapter& c) {
    c.moments.erase(std::remove_if(c.moments.begin(), c.moments.end(), [&](auto& m) {
        return std::none_of(c.events.begin(), c.events.end(), [&](auto& e) { return e.trigger == m.id; });
    }), c.moments.end());
}

bool singular(const Chapter& c, const Unit& unit) {
    return !unit.character.empty() &&
           std::count_if(c.units.begin(), c.units.end(), [&](auto& o) { return o.character == unit.character; }) == 1;
}

string add_walk(Chapter& c, int line, Tile tile) {
    auto& event = c.events[size_t(line)];
    auto taken = [&](Tile t) {
        return occupant(c, t) >= 0 || barred(c, t) || std::any_of(event.walks.begin(), event.walks.end(), [&](auto& w) { return same(w.to, t); });
    };
    const int at = moment_of(c, event.trigger);
    const auto* moment = at < 0 ? nullptr : &c.moments[size_t(at)];
    for (auto& u : c.units) {
        if (!singular(c, u) || std::any_of(event.walks.begin(), event.walks.end(), [&](auto& w) { return w.unit == u.id; })) continue;
        const int first = c.bringer(u.id) >= 0 ? 2 : u.seen(); // a visit can be made in turn 1
        if (c.late(u) && (event.trigger == "start" || (moment && moment->kind == "turn" && moment->turn < first))) continue; // not there yet
        if (moment && (moment->kind == "battle" || moment->kind == "death") && (u.id == moment->unit || u.id == moment->with)) continue;
        std::optional<Tile> to;
        auto far = [&](Tile t) { return std::abs(t.x - u.position.x) + std::abs(t.y - u.position.y); };
        if (inside(c, tile) && !taken(tile)) to = tile;
        else for (int y = 0; y < int(c.map.size()); ++y)
            for (int x = 0; x < int(c.map.front().size()); ++x)
                if (!taken({x, y}) && (!to || far({x, y}) < far(*to))) to = Tile{x, y};
        if (!to) return "Every tile is taken.";
        event.walks.push_back({u.id, *to});
        return {};
    }
    return event.walks.empty() ? "A walk needs a unit with a character of its own, who is there then." : "Everybody who can walks already.";
}

string unit_name(const Project& p, const Unit& u) {
    if (u.character.empty()) return "Free place";
    const int who = find_id(p.characters, u.character);
    return who < 0 ? u.character : p.characters[size_t(who)].name;
}

string unit_label(const Project& p, const Chapter& c, const Unit& u) {
    const auto name = unit_name(p, u);
    const auto others = std::count_if(c.units.begin(), c.units.end(), [&](auto& other) { return unit_name(p, other) == name; });
    if (others < 2) return name;
    const bool stacked = std::any_of(c.units.begin(), c.units.end(), [&](auto& other) { return &other != &u && same(other.position, u.position); });
    return name + " (" + std::to_string(u.position.x) + ", " + std::to_string(u.position.y) + ")" + (stacked ? "  ·  " + arrival_name(u) : "");
}

string walk_text(const Project& p, const Chapter& c, const Dialogue& line) {
    string out;
    auto label = [&](const string& id) {
        const int unit = find_id(c.units, id);
        return unit < 0 ? id : unit_label(p, c, c.units[size_t(unit)]);
    };
    for (auto& w : line.walks)
        out += (out.empty() ? "" : ", ") + label(w.unit) + (w.leave ? " leaves by " : " to ") + std::to_string(w.to.x) + "," + std::to_string(w.to.y);
    return out;
}

namespace {
struct Setting {
    bool scene = false, whole = false;    // in front of a picture; one that nobody stands in front of
    std::map<string, string> places{};    // by character. Of a scene as campaign::staged keeps them, or the last sides on the map
};
Setting setting(const Chapter& c, int line) { // before what this line does itself, but with the picture it brings
    Setting out;
    const auto& trigger = c.events[size_t(line)].trigger;
    for (int i = 0; i <= line; ++i) {
        const auto& e = c.events[size_t(i)];
        if (e.trigger != trigger) continue;
        if (e.opens()) out = {true, !e.illustration.empty(), {}};
        if (i == line) break;
        if (e.leave) out.places.erase(e.speaker);
        else if (!e.side.empty()) {
            if (out.scene) for (auto it = out.places.begin(); it != out.places.end();) it = it->second == e.side ? out.places.erase(it) : std::next(it);
            out.places[e.speaker] = e.side;
        }
    }
    return out;
}
} // namespace

void recast(Chapter& c, int line, const string& speaker) {
    auto& e = c.events[size_t(line)];
    const auto at = setting(c, line);
    const auto place = at.places.find(speaker);
    e.speaker = speaker;
    e.side.clear();
    if (speaker.empty() || at.whole) {
    } else if (at.scene) {
        if (place == at.places.end() && at.places.size() < most_on_stage)
            for (const char* side : {"left", "right", "center", "far-left", "far-right", "mid-left", "mid-right"})
                if (std::none_of(at.places.begin(), at.places.end(), [&](auto& other) { return other.second == side; })) { e.side = side; break; }
    } else if (place != at.places.end()) e.side = place->second;
    else if (line > 0 && c.events[size_t(line - 1)].trigger == e.trigger && !c.events[size_t(line - 1)].side.empty())
        e.side = c.events[size_t(line - 1)].side == "left" ? "right" : "left";
    if (at.whole || (e.side.empty() && place == at.places.end())) e.mood.clear(), e.eyes.clear();
}

Dialogue reply(const Project& p, const Chapter& c, int line) {
    const auto& before = c.events[size_t(line)];
    auto next = c;
    Dialogue made;
    made.trigger = before.trigger;
    made.flag = before.flag;
    made.unless = before.unless;
    next.events.insert(next.events.begin() + line + 1, made);
    const auto at = setting(next, line + 1);
    // Whoever left the scene does not answer.
    auto gone = [&](const string& who) {
        for (int i = line; at.scene && i >= 0; --i) {
            const auto& e = c.events[size_t(i)];
            if (e.trigger == made.trigger && e.speaker == who) return e.leave;
        }
        return false;
    };
    std::vector<string> spoke; // the last two, the last one first
    for (int i = line; i >= 0 && spoke.size() < 2; --i) {
        const auto& e = c.events[size_t(i)];
        if (e.trigger != made.trigger || e.text.empty() || gone(e.speaker)) continue;
        if (std::find(spoke.begin(), spoke.end(), e.speaker) == spoke.end()) spoke.push_back(e.speaker);
        else if (e.speaker.empty()) break;
        if (spoke.front().empty()) break; // a text without a name goes on
    }
    recast(next, line + 1, spoke.empty() ? p.characters.front().id : spoke.back());
    if (!at.scene && next.events[size_t(line + 1)].speaker.empty()) recast(next, line + 1, p.characters.front().id);
    return next.events[size_t(line + 1)];
}

std::vector<string> voices(const Chapter& c, int line) {
    std::vector<string> out;
    auto add = [&](const string& who) {
        if (!who.empty() && std::find(out.begin(), out.end(), who) == out.end()) out.push_back(who);
    };
    for (auto& e : c.events) if (e.trigger == c.events[size_t(line)].trigger) add(e.speaker);
    for (auto& e : c.events) add(e.speaker);
    for (auto& u : c.units) add(u.character);
    return out;
}

string set_moment(Chapter& c, int index, const string& kind, Tile tile) {
    Moment next;
    next.id = c.moments[size_t(index)].id;
    next.kind = kind;
    next.sets = c.moments[size_t(index)].sets;
    next.opens = c.moments[size_t(index)].opens;
    auto first = [&](auto wanted) {
        for (auto& u : c.units) if (singular(c, u) && wanted(u)) return u.id;
        return string{};
    };
    if (kind == "turn") next.turn = 2;
    else if (kind == "area") next.position = tile;
    else if (kind == "talk") {
        next.unit = first([](auto& u) { return u.side == "player"; });
        next.with = first([&](auto& u) { return u.id != next.unit; });
        if (next.unit.empty() || next.with.empty()) return "A talk needs a player unit and another one, each with a character of its own.";
    } else if (kind == "arrival") {
        for (auto& u : c.units) if (next.unit.empty() && !u.character.empty() && c.late(u)) next.unit = u.id;
        if (next.unit.empty()) return "An arrival needs a unit that comes at a later turn or with a visit.";
    } else if (kind == "death") {
        next.unit = first([](auto& u) { return u.side == "enemy"; });
        if (next.unit.empty()) next.unit = first([](auto&) { return true; });
        if (next.unit.empty()) return "Last words need a unit whose character nobody else has in this chapter.";
    } else {
        next.unit = first([](auto& u) { return u.side == "enemy"; });
        if (next.unit.empty()) return "A battle needs an enemy whose character nobody else has in this chapter.";
    }
    c.moments[size_t(index)] = std::move(next);
    return {};
}

static Tile far_end(const Prop& prop);
bool can_resize(const Chapter& c, int w, int h) {
    auto fits = [=](Tile p) { return p.x < w && p.y < h; };
    if (w < 1 || h < 1 || (c.reach && !fits(c.reach->target))) return false;
    for (const auto& u : c.units)
        if (!fits(u.position) || (u.to && !fits(*u.to))) return false;
    for (const auto& p : c.props)
        if (!fits(far_end(p))) return false;
    for (const auto& p : c.places)
        if (!fits(p.position) || (p.fells() && !fits(p.to))) return false;
    for (const auto& e : c.events)
        for (const auto& w : e.walks) if (!fits(w.to)) return false;
    for (const auto& m : c.moments)
        if (m.kind == "area" && !fits({m.position.x + m.width - 1, m.position.y + m.height - 1})) return false;
    return true;
}

void resize(Chapter& c, int w, int h, const string& terrain) {
    c.map.resize(h);
    for (auto& row : c.map) row.resize(w, terrain);
    if (c.heights.empty()) return;
    c.heights.resize(h + 1, std::vector<int>(c.heights.back()));
    for (auto& row : c.heights) row.resize(w + 1, int(row.back()));
}

int height_at(const Chapter& c, int x, int y) { return c.heights.empty() ? ground_level : c.heights[y][x]; }

bool set_height(Chapter& c, Tile tile, int height) {
    if (!inside(c, tile) || height < 0 || height > highest) return false;
    if (c.heights.empty()) c.heights.assign(c.map.size() + 1, std::vector<int>(c.map.front().size() + 1, ground_level));
    for (int y = tile.y; y <= tile.y + 1; ++y)
        for (int x = tile.x; x <= tile.x + 1; ++x) c.heights[y][x] = height;
    return true;
}

// The last tile of a prop's footprint.
static Tile far_end(const Prop& prop) {
    const auto* kind = rd::scenery(prop.model);
    if (!kind) return prop.position;
    const rd::Placed put{kind, prop.position, prop.turn};
    return {prop.position.x + put.width() - 1, prop.position.y + put.depth() - 1};
}

bool closed(const Prop& prop) {
    const auto* kind = rd::scenery(prop.model);
    if (!kind) return true;
    const rd::Placed put{kind, prop.position, prop.turn, rd::cover(*kind, prop.closed)};
    return *put.terrain && !put.deck();
}

bool barred(const Chapter& c, Tile t) {
    const int i = prop_at(c, t);
    if (shut_at(c, t)) return true;
    return i >= 0 && closed(c.props[size_t(i)]);
}

int prop_at(const Chapter& c, Tile t) {
    for (size_t i = 0; i < c.props.size(); ++i) {
        const auto from = c.props[i].position, to = far_end(c.props[i]);
        if (t.x >= from.x && t.y >= from.y && t.x <= to.x && t.y <= to.y) return int(i);
    }
    return -1;
}

bool turn_tree(const Chapter& c, Place& tree) {
    constexpr Tile sides[]{{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    const auto [x, y] = tree.position;
    int now = 3; // a new tree looks to the right first
    for (int i = 0; i < 4; ++i) if (same(tree.to, {x + sides[i].x, y + sides[i].y})) now = i;
    for (int i = now + 1; i < now + 4; ++i) {
        const Tile to{x + sides[i%4].x, y + sides[i%4].y};
        if (!inside(c, to) || place_at(c, to) >= 0 || falls_on(c, to) || prop_at(c, to) >= 0 || (c.reach && same(c.reach->target, to))) continue;
        tree.to = to;
        return true;
    }
    return false;
}

string crossing(const Project& p) {
    for (auto wanted : {+[](const Terrain& t) { return t.fight == "bridge"; }, +[](const Terrain& t) { return t.radiant == "paved"; },
                        +[](const Terrain& t) { return t.radiant.empty() || t.radiant == "plain"; }})
        for (auto& t : p.terrain) if (wanted(t)) return t.id;
    return p.terrain.front().id;
}

bool fits(const Chapter& c, const Prop& prop, int except) {
    const auto to = far_end(prop);
    if (!inside(c, prop.position) || !inside(c, to)) return false;
    for (int y = prop.position.y; y <= to.y; ++y)
        for (int x = prop.position.x; x <= to.x; ++x) {
            const int other = prop_at(c, {x, y});
            if (other >= 0 && other != except) return false;
            if (shut_at(c, {x, y}) || falls_on(c, {x, y}) || (closed(prop) && needed(c, {x, y}))) return false;
        }
    return true;
}

bool can_move(const Chapter& c, int index, Tile dest) {
    if (index < 0 || size_t(index) >= c.units.size() || !inside(c, dest)) return false;
    const auto& u = c.units[size_t(index)];
    return !same(u.position, dest) && std::none_of(c.units.begin(), c.units.end(), [&](auto& other) { return same(other.position, dest) && other.arrival() == u.arrival(); });
}

string arrival_name(const Unit& u) {
    return !u.turn ? "From the start" : "Turn " + std::to_string(u.turn) + (u.enemy_phase ? ", enemies' phase" : "") +
           (u.flag.empty() ? "" : ", if " + u.flag) + (u.unless.empty() ? "" : ", unless " + u.unless) + (u.counted.of.empty() ? "" : ", by flags counted");
}

bool move_unit(Chapter& c, int index, Tile dest) {
    if (!can_move(c, index, dest) || barred(c, dest)) return false;
    c.units[index].position = dest;
    return true;
}

void rename_refs(Project& p, Table table, const string& from, const string& to) {
    auto rename = [&](string& ref) { if (ref == from) ref = to; };
    if (table == Table::Characters) {
        // A replacement may be in the army already.
        if (std::find(p.army.begin(), p.army.end(), to) == p.army.end())
            for (auto& who : p.army) rename(who);
        else p.army.erase(std::remove(p.army.begin(), p.army.end(), from), p.army.end());
    }
    if (table == Table::Classes)
    {
        for (auto& ch : p.characters) rename(ch.class_id);
        for (auto& c : p.classes) {
            rename(c.promotes);
            if (c.promotes == c.id) c.promotes.clear(); // the replacement of a deleted class came before it
        }
        for (auto& i : p.items) {
            if (std::find(i.classes.begin(), i.classes.end(), to) != i.classes.end())
                i.classes.erase(std::remove(i.classes.begin(), i.classes.end(), from), i.classes.end());
            else for (auto& c : i.classes) rename(c);
        }
    }
    if (table == Table::Characters)
        for (auto& i : p.items) rename(i.only);
    for (auto& c : p.chapters) {
        if (table == Table::Characters) {
            for (auto& u : c.units) rename(u.character);
            for (auto& w : c.next) for (auto* list : {&w.levels, &w.gained, &w.above}) for (auto& who : *list) rename(who);
            if (std::find(c.departs.begin(), c.departs.end(), to) == c.departs.end()) for (auto& who : c.departs) rename(who);
            else c.departs.erase(std::remove(c.departs.begin(), c.departs.end(), from), c.departs.end());
            for (auto& e : c.events) rename(e.speaker);
            for (auto& p : c.places) {
                rename(p.speaker);
                if (std::find(p.opponents.begin(), p.opponents.end(), to) != p.opponents.end()) // nobody twice
                    p.opponents.erase(std::remove(p.opponents.begin(), p.opponents.end(), from), p.opponents.end());
                else for (auto& who : p.opponents) rename(who);
            }
        } else if (table == Table::Terrain) {
            for (auto& row : c.map) for (auto& t : row) rename(t);
            for (auto& p : c.places) rename(p.terrain);
        } else if (table == Table::Items) {
            for (auto& u : c.units) {
                for (auto& i : u.items) rename(i);
                rename(u.drop);
            }
            for (auto& p : c.places) {
                rename(p.item);
                rename(p.needs);
                // A shop sells nothing twice.
                if (std::find(p.stock.begin(), p.stock.end(), to) != p.stock.end())
                    p.stock.erase(std::remove(p.stock.begin(), p.stock.end(), from), p.stock.end());
                else for (auto& i : p.stock) rename(i);
            }
            for (auto& m : c.moments) rename(m.item);
            rename(c.prize);
        }
    }
}

bool deployed(const Project& p, const string& who, bool player) {
    for (auto& c : p.chapters)
        for (auto& u : c.units)
            if (u.character == who && (u.side == "player" || c.recruits(u.id)) == player) return true;
    return false;
}

bool joined_before(const Project& p, int chapter, const string& who) {
    for (size_t i : campaign::earlier(p, size_t(chapter)))
        for (auto& u : p.chapters[i].units)
            if (u.character == who && (u.side == "player" || p.chapters[i].recruits(u.id))) return true;
    return false;
}

static void dismiss(Project& p, const string& who) {
    auto drop = [&](std::vector<string>& people) { people.erase(std::remove(people.begin(), people.end(), who), people.end()); };
    drop(p.army);
    for (auto& c : p.chapters) drop(c.departs);
}

// Characters of the army who are only on other sides, and join in no talk any more, leave it.
static void discharge(Project& p) {
    for (auto& c : p.chapters)
        for (auto& u : c.units)
            if (u.side != "player" && !deployed(p, u.character, true) && p.army.size() > 1) dismiss(p, u.character);
}

string deploy_unit(Project& p, int chapter, int unit, const string& side, const string& deploy) {
    auto& c = p.chapters[size_t(chapter)];
    auto& u = c.units[size_t(unit)];
    u.side = side;
    if (p.format != 2) return {};
    auto stays = [&] { for (auto& place : c.places) if (place.unit == u.id) place.unit.clear(); }; // a visit brings only who joins
    auto enlisted = [&](const string& who) { return std::find(p.army.begin(), p.army.end(), who) != p.army.end(); };
    if (side != "player") {
        u.deploy.clear();
        stays();
        for (auto& who : p.characters)
            if (u.character.empty() && !enlisted(who.id)) u.character = who.id;
        if (u.character.empty()) return "Add a character outside the army first.";
        if (c.recruits(u.id)) { // in a talk
            if (joined_before(p, chapter, u.character)) return "This character joined in an earlier chapter.";
            if (!enlisted(u.character)) p.army.push_back(u.character);
            return {};
        }
        if (!deployed(p, u.character, true)) dismiss(p, u.character);
        return {};
    }
    u.deploy = deploy;
    u.players();
    for (auto& m : c.moments) { // a player unit joins in no talk
        if (m.with == u.id) m.joins = false, m.also.clear();
        m.also.erase(std::remove(m.also.begin(), m.also.end(), u.id), m.also.end());
    }
    discharge(p);
    u.ai.clear();
    u.to.reset();
    if (deploy == "free") {
        stays();
        u.character.clear();
        u.items.clear();
        return {};
    }
    if (u.character.empty())
        for (auto& who : p.army)
            if (std::none_of(c.units.begin(), c.units.end(), [&](auto& other) { return other.character == who; })) {
                u.character = who;
                break;
            }
    if (u.character.empty()) return "Everyone in the army already stands in this chapter.";
    if (!enlisted(u.character)) p.army.push_back(u.character);
    if (deploy.empty()) u.deploy = joined_before(p, chapter, u.character) ? "forced" : "join";
    if (u.deploy == "forced") u.items.clear(), stays();
    return {};
}

// Why this unit of another side cannot join in a talk, or nothing: then its character is in the army.
static string enlist(Project& p, int chapter, const string& id) {
    auto& c = p.chapters[size_t(chapter)];
    auto& u = c.units[size_t(find_id(c.units, id))];
    if (u.id == c.boss) return "The victory needs this enemy defeated.";
    if (joined_before(p, chapter, u.character)) return "This character joined in an earlier chapter.";
    for (auto& e : c.events)
        for (auto& w : e.walks) if (w.unit == u.id && w.leave) return "This unit leaves the map in a line of the dialogue.";
    if (deployed(p, u.character, false)) return "Another chapter has this character on another side.";
    if (std::find(p.army.begin(), p.army.end(), u.character) == p.army.end()) p.army.push_back(u.character);
    u.drop.clear(); // it keeps its items
    return {};
}

// After some units join in no talk any more.
static string dismiss(Project& p, int chapter) {
    auto& c = p.chapters[size_t(chapter)];
    discharge(p);
    for (auto& u : c.units)
        if (u.side != "player" && !c.recruits(u.id) && std::any_of(c.moments.begin(), c.moments.end(), [&](auto& m) { return m.kind == "talk" && m.unit == u.id; })) return "This unit starts another talk, which needs it in the army.";
    return {};
}

string set_joins(Project& p, int chapter, int moment, bool joins) {
    auto& m = p.chapters[size_t(chapter)].moments[size_t(moment)];
    m.joins = joins;
    m.also.clear();
    return joins ? enlist(p, chapter, m.with) : dismiss(p, chapter);
}

string set_also(Project& p, int chapter, int moment, const string& unit, bool joins) {
    auto& c = p.chapters[size_t(chapter)];
    auto& m = c.moments[size_t(moment)];
    if (!joins) {
        m.also.erase(std::remove(m.also.begin(), m.also.end(), unit), m.also.end());
        return dismiss(p, chapter);
    }
    if (c.units[size_t(find_id(c.units, unit))].arrival() > c.units[size_t(find_id(c.units, m.with))].arrival()) return "This unit arrives later than the one of the talk.";
    m.also.push_back(unit);
    return enlist(p, chapter, unit);
}

void drop_silent_moments(Project& p, int chapter) {
    auto& c = p.chapters[size_t(chapter)];
    const auto before = c.moments.size();
    drop_silent_moments(c);
    if (c.moments.size() != before) discharge(p);
}

void remove_chapter(Project& p, int chapter) {
    const string id = p.chapters[size_t(chapter)].id;
    p.chapters.erase(p.chapters.begin() + chapter);
    for (auto& c : p.chapters)
        c.next.erase(std::remove_if(c.next.begin(), c.next.end(), [&](auto& w) { return w.to == id; }), c.next.end());
}

void rename_flag(Project& p, const string& from, const string& to) {
    auto rename = [&](string& ref) { if (ref == from) ref = to; };
    for (auto& flag : p.flags) rename(flag);
    for (auto& c : p.chapters) {
        for (auto& flag : c.sets) rename(flag);
        for (auto& m : c.moments) for (auto& flag : m.sets) rename(flag);
        for (auto& e : c.events) rename(e.flag), rename(e.unless);
        for (auto& u : c.units) {
            rename(u.flag), rename(u.unless);
            for (auto& flag : u.counted.of) rename(flag);
        }
        for (auto& w : c.next) {
            rename(w.flag), rename(w.unless);
            for (auto& flag : w.flags) rename(flag);
        }
        for (auto& place : c.places) for (auto& flag : place.sets) rename(flag);
    }
}

bool flag_used(const Project& p, const string& flag) {
    auto in = [&](const std::vector<string>& flags) { return std::find(flags.begin(), flags.end(), flag) != flags.end(); };
    for (auto& c : p.chapters) {
        if (in(c.sets)) return true;
        for (auto& e : c.events) if (e.flag == flag || e.unless == flag) return true;
        for (auto& u : c.units) if (u.flag == flag || u.unless == flag || in(u.counted.of)) return true;
        for (auto& w : c.next) if (w.flag == flag || w.unless == flag || in(w.flags)) return true;
        for (auto& place : c.places) if (in(place.sets)) return true;
        for (auto& m : c.moments) if (in(m.sets)) return true;
    }
    return false;
}

void Document::create() {
    *this = Document{};
    project = blank();
    saved = 0;
    refresh();
}

string Document::open(const fs::path& path, bool is_example) {
    string error;
    ProjectFiles input;
    auto read = input.open(path, error);
    if (!read) return error;
    *this = Document{};
    project = std::move(*read);
    files = std::move(input);
    example = is_example;
    refresh();
    return {};
}

string Document::save(const fs::path& destination) {
    refresh();
    if (!problem.empty()) return problem;
    if (example && destination.empty()) return "Save a copy of the bundled example.";
    auto error = destination.empty() ? files.save(project) : files.save_as(project, destination);
    if (error.empty()) {
        saved = version;
        example = false;
        end_group();
    }
    return error;
}

string Document::reload() {
    string error;
    ProjectFiles input;
    auto read = input.open(files.root(), error);
    if (!read) return error;
    const auto id = current().id;
    before_change();
    end_group();
    project = std::move(*read);
    files = std::move(input);
    const int same_one = find_id(project.chapters, id);
    chapter = same_one >= 0 ? same_one : std::min(chapter, int(project.chapters.size()) - 1);
    saved = version;
    refresh();
    return {};
}

void Document::overrule() {
    files.overrule();
    saved = 0; // no version is on disk
}

void Document::before_change(uint64_t group) {
    changed = true;
    if (group && active == group) return;
    active = group;
    future.clear();
    past.push_back({project, chapter, version, cost});
    past_bytes += cost;
    while (past.size() > 1 && (past.size() > 64 || past_bytes > (48u << 20))) {
        past_bytes -= past.front().cost;
        past.pop_front();
    }
    version = ++next;
}

void Document::travel(std::deque<State>& from, std::deque<State>& to) {
    if (from.empty()) return;
    end_group();
    to.push_back({std::move(project), chapter, version, cost});
    auto& old = from.back();
    project = std::move(old.project);
    chapter = old.chapter;
    version = old.version;
    cost = old.cost;
    from.pop_back();
    changed = true;
    refresh();
}

void Document::undo() {
    if (can_undo()) {
        past_bytes -= past.back().cost;
        travel(past, future);
    }
}
void Document::redo() {
    if (can_redo()) {
        past_bytes += cost;
        travel(future, past);
    }
}

string scene_problem(const Project& p, int chapter) {
    Project shown;
    std::vector<int> from;
    rd::Plan plan;
    if (auto why = rd::stage(p, chapter, shown, from); !why.empty()) return why;
    return rd::plan(shown, 0, plan, p.format == 2);
}

void Document::refresh() {
    if (changed || planned != chapter) {
        unplayable = scene_problem(project, chapter);
        planned = chapter;
    }
    if (!changed) return;
    problem = validate(project, files.root());
    limits = fe10_limits(project);
    cost = 0;
    for (const auto& file : encode(project)) cost += file.second.size();
    for (const auto& c : project.chapters)
        for (const auto& row : c.map) cost += row.size() * sizeof(string);
    changed = false;
}

namespace {
// A project ID for a record of the disc: JID_BEASTTRIBE_C/F is jid_beasttribe_c-f.
string local_id(string record) {
    for (auto& c : record) c = c == '/' ? '-' : c >= 'A' && c <= 'Z' ? char(c - 'A' + 'a') : c;
    return record.substr(0, 56);
}
// Another ID after `base`. In format 2 it is the name of a record in the game: 15 characters at most.
template<class T>
string next_id(const Project& p, const std::vector<T>& records, const string& base) {
    return unique_id(records, p.format == 2 ? base.substr(0, 12) : base);
}
template<class T>
string free_id(const Project& p, const std::vector<T>& records, const string& record) {
    auto id = local_id(record);
    if (p.format == 2) { // without PID_, which the game's name gets anyway
        id = id.substr(4, 15);
        if (id.empty() || id[0] < 'a' || id[0] > 'z') id = ("x" + id).substr(0, 15);
    }
    return find_id(records, id) < 0 ? id : next_id(p, records, id);
}
// A record that stands for one of the disc. In format 2 a copy with another name is someone else.
template<class T, class D>
bool stands_for(const Project& p, const T& record, const D& disc) {
    return record.base == disc.id && (p.format != 2 || record.name == disc.name);
}
string adopt_job(Project& p, const rd::Catalog::Job& job) {
    for (auto& c : p.classes) if (stands_for(p, c, job)) return c.id;
    // The game has one movement per class: a preset of the same class has set it already.
    int move = job.move;
    for (auto& c : p.classes) if (rd::preset_job(c.radiant) == job.id) move = c.move;
    const auto id = free_id(p, p.classes, job.id);
    p.classes.push_back({{id, job.name}, std::clamp(move, 1, 15), {}, job.id});
    return id;
}
int full_hp(const rd::Catalog::Job& job, const rd::Catalog::Person& who) {
    return std::clamp(job.hp + who.hp, 1, std::clamp(job.cap, 1, 127));
}
} // namespace

string adopt_person(Project& p, const rd::Catalog& catalog, const string& pid) {
    const auto* who = catalog.person(pid);
    const auto* job = who ? catalog.job(who->job) : nullptr;
    if (!job) return {};
    for (auto& c : p.characters) {
        const int role = find_id(p.classes, c.class_id);
        if (stands_for(p, c, *who) && role >= 0 && !p.classes[size_t(role)].base.empty()) return c.id;
    }
    const auto role = adopt_job(p, *job);
    const auto id = free_id(p, p.characters, pid);
    p.characters.push_back({{id, who->name}, role, full_hp(*job, *who), pid});
    return id;
}

string adopt_class(Project& p, const rd::Catalog& catalog, const string& jid) {
    const auto* job = catalog.job(jid);
    if (!job) return {};
    // A nameless person of the disc carries the class: one made for it if there is one.
    const rd::Catalog::Person* who = nullptr;
    for (auto& person : catalog.people)
        if (person.generic && (!who || (person.job == jid && who->job != jid))) who = &person;
    if (!who) return {};
    const auto role = adopt_job(p, *job);
    const auto id = p.format == 2 ? free_id(p, p.characters, jid) : unique_id(p.characters, local_id(jid));
    p.characters.push_back({{id, job->name}, role, full_hp(*job, *who), who->id});
    return id;
}

string adopt_item(Project& p, const rd::Catalog& catalog, const string& iid) {
    const auto* item = catalog.item(iid);
    if (!item) return {};
    for (auto& i : p.items) if (stands_for(p, i, *item)) return i.id;
    const auto id = free_id(p, p.items, iid);
    p.items.push_back({{id, item->name}, std::clamp(item->uses, 1, 255), {}, iid});
    return id;
}

string weapon_for(const Project& p, const rd::Catalog& catalog, const Character& who) {
    const int at = find_id(p.classes, who.class_id);
    const auto* job = at < 0 || who.base.empty() ? nullptr : catalog.job(p.classes[size_t(at)].base);
    const bool beast = job && p.format == 2 && !job->claws.empty(); // a copy has to carry them
    if (!job || (job->natural && !beast)) return {};
    const auto& role = p.classes[size_t(at)];
    auto order = [](const string& rank) {
        return std::find(std::begin(weapon_ranks), std::end(weapon_ranks), rank) - std::begin(weapon_ranks);
    };
    auto known = [&](const string& record) {
        const auto found = catalog.values.find(record);
        return found == catalog.values.end() ? std::map<string, string>{} : found->second.ranks;
    };
    // The ranks of the character, and those the class begins with for the other types. None above the best of the class.
    auto ranks = who.own.ranks.empty() ? known(who.base) : who.own.ranks;
    ranks.insert(job->start.begin(), job->start.end());
    string usual;
    if (const auto* gear = catalog.item(beast ? job->claws : job->weapon)) {
        usual = rd::weapon_kind(gear->type);
        if (!usual.empty()) ranks.emplace(usual, gear->rank);
    }
    if (const auto best = role.own.ranks.empty() ? known(job->id) : role.own.ranks; !best.empty())
        for (auto it = ranks.begin(); it != ranks.end();) {
            const auto top = best.find(it->first);
            if (top == best.end()) { it = ranks.erase(it); continue; }
            if (order(it->second) > order(top->second)) it->second = top->second;
            ++it;
        }
    const Item* chosen = nullptr;
    std::pair<int, std::ptrdiff_t> least;
    for (auto& item : p.items) {
        const auto* gear = catalog.item(item.base);
        const auto kind = gear ? rd::weapon_kind(gear->type) : string{};
        const auto mine = ranks.find(kind);
        if (mine == ranks.end() || (!item.only.empty() && item.only != who.id)) continue;
        const auto rank = order(item.own.rank.empty() ? gear->rank : item.own.rank);
        if (rank > order(mine->second) || size_t(rank) >= std::size(weapon_ranks)) continue;
        const std::pair<int, std::ptrdiff_t> cost{kind == usual ? 0 : kind == "staff" ? 2 : 1, rank};
        if (!chosen || cost < least) chosen = &item, least = cost;
    }
    return chosen ? chosen->id : string{};
}

void duplicate(Project& p, Table table, int record) {
    auto copy = [&](auto& list) {
        auto one = list.at(size_t(record));
        // The copy of bandit_2 is bandit_3, not bandit_2_1.
        auto stem = one.id;
        const auto digits = stem.find_last_not_of("0123456789");
        if (digits != string::npos && digits > 0 && digits + 1 < stem.size() && stem[digits] == '_') stem.resize(digits);
        one.id = next_id(p, list, stem);
        one.name += " (copy)";
        list.insert(list.begin() + record + 1, std::move(one));
    };
    switch (table) {
    case Table::Characters: copy(p.characters); break;
    case Table::Classes: copy(p.classes); break;
    case Table::Items: copy(p.items); break;
    case Table::Terrain: copy(p.terrain); break;
    }
}

int place_unit(Project& p, int index, const rd::Catalog& catalog, const string& record, Tile tile, const string& side, const string& picked) {
    if (index < 0 || size_t(index) >= p.chapters.size() || !inside(p.chapters[size_t(index)], tile)) return -1;
    if (record == free_place) {
        auto& c = p.chapters[size_t(index)];
        int unit = occupant(c, tile, picked);
        if (p.format != 2 || (unit < 0 ? side : c.units[size_t(unit)].side) != "player") return -1;
        if (unit < 0) {
            unit = int(c.units.size());
            c.units.push_back({unique_id(c.units, "unit"), {}, side, tile, {}});
        } else if (c.names(c.units[size_t(unit)].id)) return -1;
        deploy_unit(p, index, unit, side, "free");
        return unit;
    }
    string who = record;
    if (record.rfind("PID_", 0) == 0) who = adopt_person(p, catalog, record);
    else if (record.rfind("JID_", 0) == 0) who = adopt_class(p, catalog, record);
    const int person = find_id(p.characters, who);
    if (person < 0) return -1;
    std::vector<string> items;
    auto& c = p.chapters[size_t(index)];
    int unit = occupant(c, tile, picked);
    const string to = unit < 0 ? side : c.units[size_t(unit)].side;
    const bool armed = p.format == 2 && to == "player" && joined_before(p, index, who); // the army's own items
    if (!armed)
        if (auto weapon = weapon_for(p, catalog, p.characters[size_t(person)]); !weapon.empty()) items.push_back(weapon);
    if (unit < 0) {
        unit = int(c.units.size());
        c.units.push_back({unique_id(c.units, "unit"), who, side, tile, items});
    } else {
        c.units[size_t(unit)].character = who;
        c.units[size_t(unit)].items = items;
    }
    if (!deploy_unit(p, index, unit, to).empty()) return -1;
    return unit;
}

Character& own_character(Project& p, int chapter, int unit) {
    auto& u = p.chapters[size_t(chapter)].units[size_t(unit)];
    const int at = find_id(p.characters, u.character);
    // A member of the army is one person in every chapter.
    if (std::find(p.army.begin(), p.army.end(), u.character) != p.army.end()) return p.characters[size_t(at)];
    int uses = 0;
    for (auto& c : p.chapters)
        for (auto& other : c.units) uses += other.character == u.character;
    if (uses < 2) return p.characters[size_t(at)];
    auto copy = p.characters[size_t(at)];
    copy.id = next_id(p, p.characters, copy.id);
    u.character = copy.id;
    p.characters.push_back(copy);
    return p.characters.back();
}

bool reclass(Project& p, int chapter, int unit, const rd::Catalog& catalog, const string& jid) {
    const auto* job = catalog.job(jid);
    if (!job) return false;
    auto& who = own_character(p, chapter, unit);
    const auto* person = catalog.person(who.base);
    if (!person) return false;
    who.class_id = adopt_job(p, *job);
    who.hp = full_hp(*job, *person);
    std::vector<string> items;
    if (p.chapters[size_t(chapter)].units[size_t(unit)].deploy == "forced") return true;
    if (auto weapon = weapon_for(p, catalog, who); !weapon.empty()) items.push_back(weapon);
    p.chapters[size_t(chapter)].units[size_t(unit)].items = items;
    return true;
}

string Document::replace(Project candidate) {
    if (auto error = validate(candidate, files.root()); !error.empty()) return error;
    force(std::move(candidate));
    return {};
}

void Document::force(Project candidate) {
    before_change();
    project = std::move(candidate);
    chapter = std::min(chapter, int(project.chapters.size()) - 1);
    refresh();
}
} // namespace fe10::editor
