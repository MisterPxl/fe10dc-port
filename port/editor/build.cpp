// Chapters, messages and scripts of a format 2 campaign. How the game runs them:
// docs/formats/maps_events.md 3.2, 4.2 and 4.4. Independent check: tools/port/script_checks/campaign/.
#include "build.hpp"
#include "music.hpp"
#include "portrait.hpp"
#include "recipe.hpp"
#include "scenery.hpp"
#include "document.hpp"
#include "script.hpp"
#include "world.hpp"

#include <algorithm>
#include <set>

namespace fe10::editor::rd {
namespace {
const Unit& unit(const Chapter& c, const string& id) {
    return *std::find_if(c.units.begin(), c.units.end(), [&](auto& u) { return u.id == id; });
}

string file_name(string s) {
    for (char& ch : s) if (ch >= 'A' && ch <= 'Z') ch = char(ch - 'A' + 'a');
    return s;
}

struct Side { const char *side, *group; uint8_t army, param; };
constexpr Side sides[]{{"player", "_mikata", 0, 1}, {"enemy", "_teki", 1, 14}, {"ally", "_midori", 2, 7}, {"other", "_ki", 3, 6}};

// When a unit comes: at a turn, 0 for the start of the chapter, or with a visit: -1 for the first place, -2 for the second.
// In the enemies' phase of a turn: enemies_turn more. Under a condition: `condition` more for the first one of the chapter,
// twice that for the second.
constexpr int enemies_turn = 100, condition = 1000;
// The conditions of a chapter, each by the first unit that has it.
std::vector<const Unit*> conditions(const Chapter& c) {
    std::vector<const Unit*> out;
    for (auto& u : c.units)
        if (u.sometimes() && std::none_of(out.begin(), out.end(), [&](auto* o) { return o->same_condition(u); })) out.push_back(&u);
    return out;
}
int coming(const Chapter& c, const Unit& u) {
    const int visit = c.bringer(u.id);
    if (visit >= 0) return -1 - visit;
    const auto all = conditions(c);
    const auto own = std::find_if(all.begin(), all.end(), [&](auto* o) { return o->same_condition(u); }); // the end without one
    return u.turn + (u.enemy_phase ? enemies_turn : 0) + (u.sometimes() ? condition*int(own - all.begin() + 1) : 0);
}
std::set<int> arrivals_of(const Chapter& c, const Side& s) {
    std::set<int> out;
    for (auto& u : c.units) if (u.side == s.side) out.insert(coming(c, u));
    return out;
}
// A group of its own for each turn and each visit: maps_events.md, "Units that arrive".
string group_name(const Slot& slot, const Side& s, int when) {
    if (when > condition) return group_name(slot, s, when % condition) + "_c" + std::to_string(when / condition);
    return slot.map + s.group + (when > enemies_turn ? "_e" + std::to_string(when - enemies_turn) : when > 0 ? "_t" + std::to_string(when) : when < 0 ? "_v" + std::to_string(-1 - when) : "");
}

// The game walks to a tile by an order of Cp/cp_data.cms that holds the tile: maps_events.md, "What a unit does in its turn".
// Saves keep an order by its number in CP_MOVSEQ_LIST, so a new one takes over one that only a chapter of the disc's story uses.
using Walks = std::map<std::pair<int, int>, string>; // tile of the scene to order
bool on_ballista(const Chapter& c, const Unit& u) {
    return std::any_of(c.places.begin(), c.places.end(), [&](auto& p) { return p.shoots() && same(p.position, u.position); });
}
// To shoot with a ballista, or else attack without a step. The disc only has an order that walks to attack.
constexpr char shoot_still[] = "SEQ_0313_ATK100_EXCEPTFOR_SIGRUN&TANIS";
string add_walks(const Project& p, const Disc& disc, Files& files, Walks& out) {
    bool still = false;
    for (auto& c : p.chapters)
        for (auto& u : c.units) {
            if (u.to) out[{u.to->x + c.radiant->origin.x, u.to->y + c.radiant->origin.y}];
            still |= u.ai == "hold" && on_ballista(c, u);
        }
    if (out.empty() && !still) return {};
    const string path = "Cp/cp_data.cms", damaged = path + " has an unknown layout.";
    Bytes file, raw;
    Image image;
    if (!disc(path, file)) return "Cannot read " + path + " of your disc.";
    const auto* list = lz10_read(file, raw) && image.read(raw) ? image.find("CP_MOVSEQ_LIST") : nullptr;
    if (!list) return damaged;
    auto& b = image.data;
    const std::set<uint32_t> fields(image.pointers.begin(), image.pointers.end());
    auto text = [&](uint32_t field) {
        string s;
        if (fields.count(field)) for (uint32_t at = be(b, field); at < b.size() && b[at]; ++at) s += char(b[at]);
        return s;
    };
    std::map<string, int> named; // how many times
    for (auto field : fields) ++named[text(field)];
    // Commands of 0x28 bytes: the name of the order, its number in the list, what to do, the end.
    constexpr uint32_t command = 0x28, size = 4*command, point_move = 0xc8, done = 0x3e9;
    if (still) { // attack some, go on if nobody was there, attack anybody, a label, the end: the first becomes a shot, the second stands
        const auto* label = image.find(shoot_still);
        const uint32_t at = label ? label->offset : 0, want[]{0xfffffffe, 0xffffffff, 0x65, 6, 0x65, 0, done};
        if (!label || at + uint64_t(sizeof want/4*command) > b.size()) return damaged;
        for (uint32_t n = 0; n < std::size(want); ++n) if (be(b, at + n*command) != want[n]) return damaged;
        const uint32_t shoot = at + 2*command;
        image.pointers.erase(std::remove_if(image.pointers.begin(), image.pointers.end(), [&](auto f) { return f >= shoot && f < shoot + command; }), image.pointers.end());
        std::fill(b.begin() + shoot + 0xc, b.begin() + shoot + command, uint8_t(0)); // whom it spared
        set_be(b, shoot, 0x70);              // CP_ALLUNITSHOOT
        set_be(b, shoot + 2*command, 0x67);  // as SEQ_NOMOVEATTACK100
    }
    auto walk = out.begin();
    for (uint32_t i = 0; walk != out.end(); ++i) {
        const string order = text(list->offset + 4*i);
        if (order.empty()) return damaged;
        if (order.rfind("SEQ_0", 0) != 0 || named[order] != 2) continue; // the disc names a chapter so; in the list and in itself only
        const auto* label = image.find(order);
        if (!label) continue;
        const uint32_t at = label->offset;
        const bool room = at + uint64_t(size) <= b.size() &&
            std::none_of(image.labels.begin(), image.labels.end(), [&](auto& l) { return l.offset > at && l.offset < at + size; });
        if (!room) continue;
        if (be(b, at) != 0xfffffffe || text(at + 0x18) != order || be(b, at + command) != 0xffffffff || be(b, at + command + 4) != i) return damaged;
        const uint32_t act = at + 2*command, end = at + size;
        image.pointers.erase(std::remove_if(image.pointers.begin(), image.pointers.end(), [&](auto f) { return f >= act && f < end; }), image.pointers.end());
        std::fill(b.begin() + act, b.begin() + end, uint8_t(0));
        set_be(b, act, point_move);
        set_be(b, act + 8, 0xffff);
        set_be(b, act + 0xc, uint32_t(walk->first.first) << 16 | uint32_t(walk->first.second));
        set_be(b, act + command, done);
        walk++->second = order;
    }
    files[path] = lz10_write(image.write());
    return {};
}

// Who stands where. The flags decide who joins and who fills a place: maps_events.md 3.2.
Bytes placement(const Project& p, const Chapter& c, const Slot& slot, const char* rank, const std::map<string, int>& levels,
                const Walks& walks) {
    enum : uint32_t { Enemy = 0x48, Join = 0x1848, Forced = 0x1c40, Free = 0x440, Leader = 4, Stay = 2 };
    Bytes data, pointers, labels, names;
    std::map<uint32_t, string> refs;
    uint32_t serial = rank[0] == 'n' ? 4000 : 6000;
    const auto origin = c.radiant->origin;
    for (auto& s : sides) for (int when : arrivals_of(c, s)) {
        // Named units first: a free place takes whoever is left.
        std::vector<const Unit*> group;
        for (bool named : {true, false})
            for (auto& u : c.units)
                if (u.side == s.side && coming(c, u) == when && u.character.empty() != named) group.push_back(&u);
        word(labels, uint32_t(data.size()));
        word(labels, uint32_t(push(names, group_name(slot, s, when) + "_" + rank)));
        data.insert(data.end(), {uint8_t(group.size()), 7, 1, s.param});
        for (auto* u : group) {
            const auto at = uint32_t(data.size());
            data.resize(at + 104);
            uint32_t flags = Enemy;
            if (s.army == 0) flags = u->deploy == "join" ? Join : u->deploy == "forced" ? Forced : Free;
            if (u->id == c.lose_if_lost) flags |= Leader;
            if (u->ai == "hold") flags |= Stay; // or it walks to a healer when it is wounded
            set_be(data, at, serial++ << 16 | flags);
            // A free place needs a name too. The game looks at it only when that unit has SID_HERO: it would come here.
            const auto& who = p.characters[size_t(find_id(p.characters, u->character.empty() ? p.army.front() : u->character))];
            const bool hero = u->character.empty() && std::any_of(c.units.begin(), c.units.end(), [&](auto& other) {
                return other.character == who.id && ((other.deploy == "forced" && other.turn) ||
                                                     (u->turn && c.reach && c.reach->kind == "seize" && c.reach->unit == other.id));
            });
            refs[at + 4] = hero ? "PID_MICAIAH" : pid(who.id); // no campaign has her: its characters are copies
            refs[at + 8] = jid(who.class_id);
            data[at + 12] = data[at + 14] = uint8_t(u->position.x + origin.x);
            data[at + 13] = data[at + 15] = uint8_t(u->position.y + origin.y);
            data[at + 16] = uint8_t(levels.at(who.id));
            data[at + 17] = s.army;
            data[at + 19] = s.army ? 1 : 0;
            data[at + 29] = data[at + 30] = 1;
            for (size_t i = 0; i < u->items.size(); ++i) refs[at + 36 + uint32_t(4*i)] = iid(u->items[i]);
            if (!u->drop.empty()) // the last one of that kind
                refs[at + 36 + uint32_t(4*(u->items.rend() - std::find(u->items.rbegin(), u->items.rend(), u->drop) - 1))] += "/D";
            // The game tries to attack, and moves only when it could not. Its own sequences, from Cp/cp_data.cms.
            const bool idle = !s.army || u->ai == "idle";
            // An archer who can reach a ballista before an opponent goes there and shoots.
            const bool shoot = !idle && std::any_of(c.places.begin(), c.places.end(), [](auto& p) { return p.shoots(); }) && (u->ai != "hold" || on_ballista(c, *u));
            refs[at + 84] = shoot ? u->ai == "hold" ? shoot_still : "SEQ_ALLUNITATTACK100_SHOOT100" : idle ? "SEQ_NOATTACK" : u->ai == "hold" ? "SEQ_NOMOVEATTACK100" : "SEQ_ALLUNITATTACK100";
            refs[at + 88] = u->to ? walks.at({u->to->x + origin.x, u->to->y + origin.y}) : idle || u->ai == "hold" || u->ai == "wait" ? "SEQ_NOMOVE" :
                            u->ai == "near" ? "SEQ_ATTACK2RANGEMOVE" : u->ai == "raid" ? "SEQ_LOOTERMOVE" : "SEQ_NEARESTUNITMOVE";
            if (u->ai == "raid") refs[at + 64] = "SID_VILLAGEDESTROY"; // of the disc's Bandit. The order does nothing without it
            // NOACT: a healer comes to it when it is wounded, but it does nothing itself.
            refs[at + 92] = !s.army ? "SEQ_NOHEAL" : idle ? "SEQ_NORMALHEAL_NOACT" : "SEQ_NORMALHEAL";
            refs[at + 96] = "MTYPE_NORMAL";
            refs[at + 100] = "SEQ_NOMOVE";
        }
    }
    std::map<string, uint32_t> pool;
    for (auto& [field, text] : refs) {
        word(pointers, field);
        auto [it, fresh] = pool.try_emplace(text, uint32_t(data.size()));
        if (fresh) push(data, text);
        set_be(data, field, it->second);
    }
    align(data);
    return container(data, pointers, labels, names);
}

// Where a walk of the dialogue goes: nobody stops halfway because the ground is closed to them. Units and heights do not count.
// Behind a door or a dead tree the map is open once the chapter is under way, and the player can carry a unit anywhere.
string blocked_walk(const Project& p, const Chapter& c, const Plan& map, const Image& data) {
    const int columns = int(c.map.front().size()), lines = int(c.map.size());
    std::map<std::pair<int, int>, string> ground; // of the disc's own scene only the painted tiles are known
    for (auto& paint : map.terrain) ground[{paint.tile.x - c.radiant->origin.x, paint.tile.y - c.radiant->origin.y}] = paint.rules();
    for (auto& e : c.events) for (auto& walk : e.walks) {
        const auto& who = unit(c, walk.unit);
        const int movement = movement_of(data, jid(p.characters[size_t(find_id(p.characters, who.character))].class_id));
        std::map<string, bool> known;
        auto open = [&](Tile t) {
            const auto found = ground.find({t.x, t.y});
            if (found == ground.end() || ((shut_at(c, t) || falls_on(c, t)) && e.trigger != "start")) return true;
            auto [it, fresh] = known.try_emplace(found->second);
            if (fresh) it->second = enters(data, found->second, movement);
            return it->second;
        };
        const string where = who.id + " cannot walk to " + std::to_string(walk.to.x) + ", " + std::to_string(walk.to.y) + ": ";
        if (!open(walk.to)) return where + "its class cannot enter " + p.terrain[size_t(find_id(p.terrain, c.map[size_t(walk.to.y)][size_t(walk.to.x)]))].name + " or what stands there.";
        if (who.side == "player" && e.trigger != "start") continue;
        std::vector<Tile> reached{who.position};
        std::set<std::pair<int, int>> seen{{who.position.x, who.position.y}};
        for (size_t i = 0; i < reached.size(); ++i)
            for (auto [x, y] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
                const Tile next{reached[i].x + x, reached[i].y + y};
                if (next.x < 0 || next.y < 0 || next.x >= columns || next.y >= lines || !open(next)) continue;
                if (seen.emplace(next.x, next.y).second) reached.push_back(next);
            }
        if (!seen.count({walk.to.x, walk.to.y})) return where + "no way leads there.";
    }
    return {};
}

struct Step { string who; int x, y; bool leave; }; // on the map of the game
// What happens on the world map, and then the text, if there is one.
struct Shot { std::optional<Camera> camera{}; std::vector<campaign::Mark> marks{}; bool marked = false; std::optional<Curve> route{}; string come{}, side{}, leave{}, label{}; };
// What the script shows behind texts, black where there is no picture: its RID_ without the prefix, its place and its size in percent.
struct Frame { string picture{}; int x = 0, y = 0, scale = 100; std::vector<string> labels{}; };
struct Line { string label, flag, music{}; std::vector<Step> walks{}; string gid{}; std::vector<Shot> shots{}; std::optional<Frame> frame{}; string unless{}; };
using Cues = std::map<string, std::vector<Line>>;
struct Fork { const campaign::Way* way; int to; string levels{}, gained{}, above{}, ask{}, yes{}, no{}; }; // `to`: as `next` below. Then lists for CampaignLevels, and labels

// What a line of a map scene does there, for the script.
string add_shot(const Dialogue& e, const World& world, const string& route, std::vector<Shot>& shots) {
    const string size = " The map has " + std::to_string(world.width) + " x " + std::to_string(world.height) + " pixels.";
    auto outside = [&](const Tile& at) { return at.x >= world.width || at.y >= world.height; };
    auto place = [&](const Tile& at) { return std::to_string(at.x) + ", " + std::to_string(at.y); };
    auto& shot = shots.emplace_back();
    if (e.view || !e.map.empty()) {
        if (e.view && outside(e.view->at)) return "the view at " + place(e.view->at) + " is outside its map." + size;
        if (e.view && e.view->height > world.height) return "a view of " + std::to_string(e.view->height) + " pixels is higher than its map." + size;
        shot.camera = camera(world, e.view);
        if (shot.camera->scale > closest_view)
            return "a view of this map needs at least " + std::to_string(int(4480000.0/closest_view*world.height/world.down) + 1) + " pixels from top to bottom.";
    }
    if (e.marks) {
        shot.marked = true;
        for (auto& mark : *e.marks) {
            if (outside(mark.at)) return "the mark at " + place(mark.at) + " is outside its map." + size;
            shot.marks.push_back({{int(world.x(mark.at.x)), int(world.y(mark.at.y))}, mark.color});
        }
    }
    if (e.route) {
        for (auto& at : e.route->points) if (outside(at)) return "the route through " + place(at) + " is outside its map." + size;
        shot.route = route_curve(route, *e.route, world);
    }
    if (e.leave) shot.leave = e.speaker;
    else if (!e.side.empty()) shot.come = e.speaker, shot.side = e.side;
    return {};
}

bool in_scene(const Chapter& c, const string& who) { // campaign::staged knows that a background stays open
    std::set<string> open;
    for (auto& e : c.events) {
        if (e.opens()) open.insert(e.trigger);
        if (e.speaker == who && open.count(e.trigger)) return true;
    }
    return false;
}

// One flag for each place, for this chapter only. Set: nothing more to do there.
string place_flag(size_t i) { return "place_" + std::to_string(i); }
// The same for a moment. One of a turn needs none.
string moment_flag(size_t i) { return "moment_" + std::to_string(i); }

// As in the disc's English texts: "..." always with a closed mouth, and a rest after a sentence and, shorter, after a comma.
string said(const string& page) {
    string out;
    for (size_t i = 0; i < page.size(); ++i) {
        const bool dots = page.compare(i, 3, "...") == 0;
        if (dots) out += "\x02mc...\x02md", i += 2;
        else out += page[i];
        if (i + 1 == page.size() || (page[i + 1] != ' ' && page[i + 1] != '\n')) continue;
        if (page[i] == '.' || page[i] == '!' || page[i] == '?') out += "\x02w4";
        else if (page[i] == ',') out += "\x02w2";
    }
    return out;
}
// The face of the speaker while this line lasts.
string face_of(const Dialogue& e, bool begins) {
    string out;
    if (!e.mood.empty()) out += begins ? "\x01s" : "\x01" "a";
    if (!e.eyes.empty()) out += !begins ? "\x02" "eo" : e.eyes == "half" ? "\x02" "eh" : "\x02" "ec";
    return out;
}

// A page of a balloon or of the window ends with a sentence, unless a single one is longer.
std::vector<string> pages_of(const string& text, size_t width) {
    std::vector<string> out;
    string open;
    auto close = [&] { for (auto& page : rows(open, width)) out.push_back(page); open.clear(); };
    for (size_t from = 0; from < text.size();) {
        size_t to = from;
        while (to < text.size() && !(string(".!?").find(text[to]) != string::npos && (to + 1 == text.size() || text[to + 1] == ' ' || text[to + 1] == '\n'))) ++to;
        to = std::min(text.size(), to + 2); // with the space
        const string sentence = text.substr(from, to - from);
        if (!open.empty() && rows(open + sentence, width).size() > 1) close();
        open += sentence;
        from = to;
    }
    close();
    return out;
}
// Lines with portraits, as one conversation of the disc: docs/formats/text.md. A face has a number, its place in the
// list at the start, and stands on one of two sides until somebody else takes it.
constexpr size_t most_faces = 8; // the game draws eight
string conversation(const std::vector<const Dialogue*>& lines) {
    std::vector<string> faces;
    for (auto* e : lines) if (std::find(faces.begin(), faces.end(), e->speaker) == faces.end()) faces.push_back(e->speaker);
    string out = "\x05" "FL|";
    for (auto& id : faces) out += id + "|";
    out += "|\x04R\x8f\xe3\x89\xba\x89\xef\x98\x62|"; // RID_上下会話
    int on[2]{-1, -1}, now = -1; // the face of each side, and the side that speaks
    for (auto* e : lines) {
        const int side = e->side == "right", face = int(std::find(faces.begin(), faces.end(), e->speaker) - faces.begin());
        auto spot = [&](int s) { return std::to_string(on[s]) + std::to_string(s); };
        if (now == side && on[side] == face) out += '\x10'; // the next page of the same balloon
        else {
            if (now >= 0) out += '\n';
            for (int s : {0, 1}) // whoever stands here leaves, and so does this face on the other side
                if (on[s] >= 0 && (s == side) != (on[s] == face)) {
                    if (now != s) out += "\x0c" + spot(s);
                    out += '\x09';
                    on[s] = -1;
                }
            const bool enters = on[side] < 0;
            on[side] = face;
            out += "\x07" + spot(side);
            if (enters) out += "\x08" + std::to_string(side) + "D";
        }
        now = side;
        out += face_of(*e, true);
        const char* separator = "";
        for (auto& page : pages_of(e->text, 36)) {
            out += separator + said(page) + "\x11";
            separator = "\x10";
        }
        out += face_of(*e, false);
    }
    return out;
}

// A scene in front of a picture, as one conversation of the disc: the large portraits stand side by side over one window.
// The lines are those of campaign::staged: a background first, then who comes, speaks and goes.
constexpr size_t most_in_scene = 15;      // the list holds 16, one for a text that nobody says
constexpr const char* nobody = "0";       // no ID starts with a digit
constexpr int offstage = 7;               // the window whose portrait stands outside the screen
int window_of(const string& side) {       // the places of the game, by number: 0, 1, 2, 5 look to the right
    constexpr int windows[]{0, 5, 1, 2, 3, 6, 4};
    for (size_t i = 0; i < std::size(windows); ++i) if (side == campaign::scene_places[i]) return windows[i];
    return offstage;
}
std::vector<string> cast_of(const std::vector<const Dialogue*>& lines) {
    std::vector<string> out;
    for (auto* e : lines) {
        if (e->speaker.empty() && e->text.empty()) continue;
        const string who = e->speaker.empty() ? nobody : e->speaker;
        if (std::find(out.begin(), out.end(), who) == out.end()) out.push_back(who);
    }
    return out;
}
constexpr const char* over_picture = "\x94\x77\x8c\x69\x89\xef\x98\x62";                  // RID_背景会話
constexpr const char* over_black = "\x94\x77\x8c\x69\x82\xc8\x82\xb5\x89\xef\x98\x62"; // RID_背景なし会話
constexpr const char* text_only = "\x82\xcc\x82\xdd\x89\xef\x98\x62";                     // RID_のみ会話: no portraits
// Without a picture, the script shows what stands behind.
string scene_text(const std::vector<const Dialogue*>& lines, const string& picture, const string& window = over_picture) {
    const auto cast = cast_of(lines);
    string out = "\x05" "FL|";
    for (auto& id : cast) out += "L_" + id + "|";
    out += "|\x02" "BO\x04R" + window + "|";
    std::map<string, int> on; // who stands where
    constexpr char digits[] = "0123456789ABCDEF";
    auto spot = [&](const string& who) {
        const auto face = size_t(std::find(cast.begin(), cast.end(), who) - cast.begin());
        return string{digits[face], digits[on.at(who)]};
    };
    bool shown = false, spoke = false;
    auto show = [&] { if (!shown && !picture.empty()) out += "\x04" "B" + picture + "|"; shown = true; };
    auto go = [&](const string& who, bool wait) {
        out += "\x0c" + spot(who) + (wait ? "\x09" : "\x0f");
        on.erase(who);
    };
    auto come = [&](const string& who, int window) {
        if (auto it = on.find(who); it != on.end()) {
            if (it->second == window) return;
            go(who, true);
        }
        for (auto it = on.begin(); it != on.end(); ++it) if (it->second == window) { go(it->first, true); break; }
        on[who] = window;
        // Before the picture shows, everybody is put in place at once. Later each one appears.
        out += "\x0c" + spot(who) + (shown ? "\x08" : "\x0e") + std::to_string(window) + "D";
    };
    for (size_t i = 0; i < lines.size(); ++i) {
        const auto& e = *lines[i];
        const string who = e.speaker.empty() ? nobody : e.speaker;
        if (e.leave) {
            if (spoke) out += '\x10', spoke = false;
            show();
            go(who, true);
            continue;
        }
        if (e.text.empty()) {
            if (e.side.empty()) continue; // the background alone
            if (spoke) out += '\x10', spoke = false;
            come(who, window_of(e.side));
            continue;
        }
        if (spoke) out += '\x10';
        if (!e.side.empty()) come(who, window_of(e.side));
        else if (!on.count(who)) come(who, offstage);
        show();
        out += "\x07" + spot(who);
        out += face_of(e, true);
        const char* separator = "";
        for (auto& page : pages_of(e.text, 44)) {
            out += separator + said(page) + "\x11";
            separator = "\x10";
        }
        out += face_of(e, false);
        spoke = true;
    }
    show();
    return out;
}

// Texts that nobody says, over an illustration: without a list of faces the window has no plate for the name.
string narration(const std::vector<const Dialogue*>& lines) {
    string out = "\x02" "BO\x04R" + string(text_only) + "|";
    const char* separator = "";
    for (auto* e : lines) if (!e->text.empty()) for (auto& page : pages_of(e->text, 44)) {
        out += separator + said(page) + "\x11";
        separator = "\x10";
    }
    return out;
}

// One line on the world map, in the window of the disc's narration. It has no portraits: the script shows them.
string map_text(const Dialogue& e) {
    string out;
    if (!e.speaker.empty()) out += "\x05" "FL|L_" + e.speaker + "||";
    out += "\x02" "BO\x04RGMAP\x89\xef\x98\x62|"; // RID_GMAP会話
    if (!e.speaker.empty()) out += "\x0c" "07\x0e" "7D\x07" "07"; // off the screen, for the name
    const char* separator = "";
    for (auto& page : pages_of(e.text, 44)) {
        out += separator + said(page) + "\x11";
        separator = "\x10";
    }
    return out;
}

// Face/facedata.bin, uncompressed: a record for each of these characters, with its own picture or the portrait of the
// person it copies, and its own name. The balloons show the name of the portrait. docs/formats/containers.md.
struct Shown {
    string base{};                // FID of the disc, or empty for its own picture
    bool large = false;           // in a scene: one more record
    Face small[2]{}, scene[2]{};  // of its own picture: 4:3, 16:9
};
bool add_faces(Image& faces, const std::map<string, Shown>& wanted, bool wide) { // by character
    constexpr uint32_t size = 0x30;
    auto& b = faces.data;
    if (b.size() < 8) return false;
    const uint32_t count = be(b, 0), table = be(b, 4);
    if (table > b.size() || (b.size() - table)/size < count) return false;
    auto text = [&](uint32_t at) { return at < b.size() ? string(b.begin() + at, std::find(b.begin() + at, b.end(), uint8_t(0))) : string{}; };
    std::map<string, uint32_t> known;
    for (uint32_t i = 0; i < count; ++i) known[text(be(b, table + i*size))] = table + i*size;
    align(b);
    // The table moves to the end, with the new records behind it. The old bytes stay unused.
    const uint32_t to = uint32_t(b.size());
    const std::set<uint32_t> old(faces.pointers.begin(), faces.pointers.end());
    auto copy = [&](uint32_t from) {
        const uint32_t at = uint32_t(b.size());
        const Bytes record(b.begin() + from, b.begin() + from + size);
        b.insert(b.end(), record.begin(), record.end());
        for (uint32_t field = 0; field < size; field += 4) if (old.count(from + field)) faces.pointers.push_back(at + field);
        return at;
    };
    for (uint32_t i = 0; i < count; ++i) copy(table + i*size);
    std::vector<std::pair<uint32_t, string>> added;
    std::vector<std::pair<uint32_t, string>> large;
    for (bool scene : {false, true}) for (auto& [id, face] : wanted) {
        if (scene && !face.large) continue;
        auto found = known.find(face.base);
        if (found == known.end()) found = known.find("FID_DUMMY");
        if (found == known.end()) return false;
        (scene ? large : added).emplace_back(copy(found->second), id);
    }
    auto moving = [&](uint32_t at, const Face& face) {
        const bool mouth = face.mouth.x >= 0, eyes = face.eyes.x >= 0;
        if (!mouth && !eyes) return;
        // Eye A, eye B, mouth, then the corner of the balloon's picture in the large one: here each has its own record.
        const int numbers[]{face.eyes.x, face.eyes.y, face.eyes.x, face.eyes.y, face.mouth.x, face.mouth.y, 0, 0};
        for (size_t i = 0; i < std::size(numbers); ++i) b[at + 0x10 + 2*i] = uint8_t(numbers[i] >> 8), b[at + 0x11 + 2*i] = uint8_t(numbers[i]);
        b[at + 0x21] = uint8_t(b[at + 0x21] | (eyes ? 1 : 0) | (mouth ? 2 : 0));
        b[at + 0x23] = uint8_t(face.icon);
    };
    for (auto& [at, id] : added) {
        const auto& face = wanted.at(id);
        if (face.base.empty()) { // the record of FID_DUMMY: no eyes and no mouth over the picture
            set_be(b, at + 4, uint32_t(push(b, large_fid(id))));
            set_be(b, at + 12, uint32_t(push(b, face_name(id))));
            set_be(b, at + 0x20, 4u << 16 | 2); // it has a large variant, and image 2 is the icon
            b[at + 0x2c] = b[at + 0x2d] = 0xff; // not in minipack.cms
            if (face.large) b[at + 0x21] = 0; // that one follows
            moving(at, face.small[wide]);
        } else b[at + 0x21] &= uint8_t(~4); // its large variant keeps the disc's record
        set_be(b, at, uint32_t(push(b, fid(id))));
        set_be(b, at + 8, uint32_t(push(b, "M" + pid(id))));
    }
    for (auto& [at, id] : large) {
        const auto& face = wanted.at(id);
        if (face.base.empty()) {
            set_be(b, at + 12, uint32_t(push(b, large_face_name(id))));
            set_be(b, at + 0x20, uint32_t(face.scene[wide].icon));
            b[at + 0x2c] = b[at + 0x2d] = 0xff;
            moving(at, face.scene[wide]);
        }
        b[at + 0x21] &= uint8_t(~4); // it is the large one itself
        set_be(b, at, uint32_t(push(b, large_fid(id))));
        set_be(b, at + 8, uint32_t(push(b, "M" + pid(id))));
    }
    align(b);
    set_be(b, 0, count + uint32_t(added.size() + large.size()));
    set_be(b, 4, to);
    return true;
}

// s/rect.bin, uncompressed: a record for each picture of the project, by number, as the disc's own of one layer. And the names
// that the texts use for pictures of the disc. docs/formats/containers.md.
string own_background(size_t n) { return "own_" + std::to_string(n); } // RID_ and s/. No file of the disc starts so
struct Backdrop { string name; int width = background_width, height = background_height; }; // RID without its prefix
bool add_backgrounds(Image& rects, const std::vector<int>& heights, std::map<string, Backdrop>& disc) { // by s/NAME
    auto& b = rects.data;
    constexpr uint32_t head = 0x18, layer = 0x24;
    auto text = [&](uint32_t at) { return at < b.size() ? string(b.begin() + at, std::find(b.begin() + at, b.end(), uint8_t(0))) : string{}; };
    for (auto& [offset, name] : rects.labels) {
        if (offset + uint64_t(head) > b.size() || name.rfind("RID_", 0) != 0) continue;
        const uint32_t at = be(b, offset + 0x14);
        if (b[offset + 4] != 1 || at + uint64_t(layer) > b.size()) continue;
        if (auto found = disc.find(text(be(b, at + 8))); found != disc.end() && found->second.name.empty())
            found->second = {name.substr(4), int(be(b, at + 0x20) >> 16), int(be(b, at + 0x20) & 0xffff)};
    }
    for (size_t n = 0; n < heights.size(); ++n) {
        align(b);
        const uint32_t at = uint32_t(b.size());
        for (uint32_t v : {0u, 0x01000384u, 0x3f800000u, 0xffff0081u, 0u, at + head, 0x01000000u, 0u, 0u, 0u, 0x010000ffu, 0u, 0u, 0u,
                           uint32_t(background_width) << 16 | uint32_t(heights[n])}) word(b, v);
        const string name = own_background(n);
        set_be(b, at, uint32_t(push(b, "RID_" + name)));
        set_be(b, at + head + 8, uint32_t(push(b, "s/" + name)));
        for (uint32_t field : {at, at + 0x14, at + head + 8}) rects.pointers.push_back(field);
        // Sorted, as on the disc. The tables with exports keep theirs at the end.
        const auto end = rects.labels.end() - std::ptrdiff_t(rects.exports);
        rects.labels.insert(std::lower_bound(rects.labels.begin(), end, "RID_" + name, [](auto& l, const string& s) { return l.name < s; }), {at, "RID_" + name});
    }
    align(b);
    return !rects.labels.empty();
}

Bytes chapter_script(const Project& p, const Chapter& c, const Slot& slot, const Cues& cues, const std::vector<Fork>& forks, int next, int gold) { // next: 0 for none
    Script s;
    const string hero = pid(unit(c, c.lose_if_lost).character);
    const string target = c.reach ? pid(unit(c, c.reach->unit).character) : "";
    const bool seize = c.reach && c.reach->kind == "seize";
    // As the disc's scenes on the map do: everybody sets out, then the script waits. The functions ...ByPID of startup.cmb do
    // nothing for a unit that is not on the map. One that is carried has to stay: the game would move its carrier too.
    // When the player skips the event, the game puts each unit on its tile at once.
    enum : int { Carries = 2, Carried = 4 };
    auto unless = [&](int status, const string& who, auto act) {
        s.value("UnitGetByPID", who);
        s.arg(status);
        s.invoke("UnitTstStatus", 2);
        const auto skip = s.skip_if_true();
        act();
        s.here(skip);
    };
    auto walk = [&](const std::vector<Step>& steps) {
        s.call("UnitFocusByPID_Wait", steps.front().who);
        for (size_t i = 0; i < steps.size(); ++i) {
            const auto& step = steps[i];
            if (i == 1) s.call("UnitFocusOff"); // the camera goes with the first one
            unless(Carried, step.who, [&] { s.call("UnitMovePosByPID", step.who, step.x, step.y); });
        }
        if (steps.size() > 1) s.call("UnitFocusOn");
        s.call("UnitMoveWait");
        for (auto& step : steps) // whoever carries somebody stays, or both would go
            if (step.leave) unless(Carries | Carried, step.who, [&] { s.call("UnitEscapeByPID", step.who); });
    };
    // As the disc's: the map is built behind a black screen. The lights stand on the screen, not on the map: they go before
    // the camera does and come back after it. 0x100 and 0x1000 say that the places are pixels of the map, and
    // 0x100000 that a portrait has its place on the screen: scriptGMapMove, scriptGMapPointOn, scriptFaceCreate.
    auto world = [&](const Line& line) {
        constexpr int slow = 90, on_the_map = 0x100, light = 100 | 0x1000, on_the_screen = 0x100000;
        constexpr int colors[]{0x8c3120, 0x208c31, 0x20318c, 0x8c7a20}; // of map_colors, the first and the third are the disc's
        s.call("BlackOut");
        s.call("GMapBuild", line.gid);
        s.call("WaitF", 1);
        s.call("GMapSetCurrentGID", line.gid);
        s.call("GMapHazeOff", 0);
        for (auto& shot : line.shots) if (shot.route) s.call("GMapCurveEntry", shot.route->name);
        if (!line.music.empty()) s.call("BGM1Start", line.music);
        std::vector<campaign::Mark> lit;
        std::map<string, std::pair<string, int>> on; // who stands where, and the number of the face
        bool open = false;
        auto go = [&](std::map<string, std::pair<string, int>>::iterator who) {
            s.call("FaceDelete", who->second.second, 400);
            on.erase(who);
        };
        for (auto& shot : line.shots) {
            const bool moves = shot.camera && open;
            if ((shot.marked || moves) && !lit.empty()) s.call("GMapPointOffAll");
            if (shot.camera) s.call("GMapMove", shot.camera->x, shot.camera->y, shot.camera->scale, shot.camera->scale, open ? slow : 0, on_the_map | 2);
            if (moves) s.call("WaitF", slow);
            if (!open) s.call("FadeIn_Wait", 600);
            if (shot.marked) lit = shot.marks;
            if (shot.marked || moves) {
                if (open && !lit.empty()) s.call("WaitF", 30); // until those before are gone
                for (size_t i = 0; i < lit.size(); ++i) {
                    const auto color = std::find(std::begin(campaign::map_colors), std::end(campaign::map_colors), lit[i].color) - std::begin(campaign::map_colors);
                    s.call("GMapPointOn", int(i), lit[i].at.x, lit[i].at.y, light, colors[color]);
                }
            }
            if (shot.route) s.call("GMapCurveDraw", shot.route->name);
            if (auto who = on.find(shot.leave); who != on.end()) go(who);
            if (auto who = on.find(shot.come); !shot.come.empty() && (who == on.end() || who->second.first != shot.side)) {
                if (who != on.end()) go(who);
                for (auto it = on.begin(); it != on.end(); ++it) if (it->second.first == shot.side) { go(it); break; }
                const auto place = size_t(std::find(std::begin(campaign::scene_places), std::end(campaign::scene_places), shot.side) - std::begin(campaign::scene_places));
                constexpr int across[]{80, 150, 215, 304, 393, 458, 528}, down = 270; // on a screen of 608 x 448
                int free = 0;
                while (std::any_of(on.begin(), on.end(), [&](auto& f) { return f.second.second == free; })) ++free;
                s.call("FaceCreate", free, fid(shot.come), across[place], down, 400, on_the_screen | (place < 4 ? 0x680f : 0x680e)); // which way it looks
                on[shot.come] = {shot.side, free};
            }
            if (!shot.label.empty()) s.call("TalkEvent", shot.label);
            else {
                if (shot.route) s.call("WaitF", shot.route->frames);
                s.call("WaitM", 500);
            }
            open = true;
        }
        s.call("FadeOut_Wait", 600);
        s.call("FaceDeleteImmAll");
        s.call("GMapKill", line.gid);
        s.call("BlackOut");
    };
    // A picture for the whole screen, or none, over whatever is there. RID_MASK is the black one of the game.
    auto frame = [&](const Line& line, bool map) {
        const auto& shown = *line.frame;
        const string picture = "RID_" + shown.picture;
        if (map) s.call("FadeOut_Wait", 400);
        else s.call("BlackOut");
        s.call("EvRectSet", "RID_MASK", 1);
        if (!shown.picture.empty()) {
            s.call("EvRectSet", picture, 1);
            s.call("RectSetXYS", picture, shown.x, shown.y, shown.scale);
        }
        if (!line.music.empty()) s.call("BGM1Start", line.music);
        s.call("FadeIn_Wait", 600);
        for (auto& label : shown.labels) s.call("TalkEvent", label);
        if (shown.labels.empty()) s.call("WaitM", 3000);
        s.call("FadeOut_Wait", 600);
        if (!shown.picture.empty()) s.call("RectKill", picture);
        s.call("RectKill", "RID_MASK");
        if (map) s.call("FadeIn_Wait", 400);
        else s.call("BlackOut");
    };
    auto speak = [&](const string& trigger) {
        auto found = cues.find(trigger);
        if (found == cues.end()) return;
        for (auto& line : found->second) {
            size_t skip = 0, hide = 0;
            if (!line.flag.empty()) {
                s.value("get", flag_name(line.flag));
                skip = s.skip_if_false();
            }
            if (!line.unless.empty()) {
                s.value("get", flag_name(line.unless));
                hide = s.skip_if_true();
            }
            if (!line.gid.empty()) world(line);
            else if (line.frame) frame(line, !campaign::scene_only(trigger));
            else if (!line.music.empty()) s.call("BGM1Start", line.music);
            if (!line.gid.empty() || line.frame) {}
            else if (line.walks.empty()) s.call("TalkEvent", line.label);
            else walk(line.walks);
            if (!line.unless.empty()) s.here(hide);
            if (!line.flag.empty()) s.here(skip);
        }
    };
    auto quiet = [&](const string& trigger) { // the music of a scene ends with it
        auto found = cues.find(trigger);
        if (found != cues.end() && std::any_of(found->second.begin(), found->second.end(), [](auto& l) { return !l.music.empty(); }))
            s.call("BGM1FadeOut_Wait");
    };
    auto hero_skill = [&](const char* change, const string& who) {
        s.value("UnitGetByPID", who);
        s.arg("SID_HERO");
        s.invoke(change, 2);
        s.op(0x20);
    };
    // Members of the army who come later. A free place takes the first member who is not on the map, but nobody
    // with SID_HERO: they have it until they come. Whoever has the goal of a Seize keeps it.
    auto release = [&](int turn) { // 0: everybody
        for (auto& u : c.units)
            if (u.deploy == "forced" && u.turn && (!turn || u.turn == turn) && !(seize && pid(u.character) == target))
                hero_skill("UnitClrSkill", pid(u.character));
    };
    // The unit of the Seize joins only when it comes.
    const int target_joins = seize && unit(c, c.reach->unit).deploy == "join" && c.bringer(c.reach->unit) < 0 ? unit(c, c.reach->unit).turn : 0;
    // What is said once a unit has come, whichever way.
    auto said = [&](const Moment& m) {
        speak(m.id);
        for (auto& flag : m.sets) s.call("set", flag_name(flag));
        for (auto at : m.opens) {
            const auto door = size_t(place_at(c, at));
            s.value("get", place_flag(door));
            const auto open = s.skip_if_true(); // with a key, or in another moment
            s.call("Focus_Wait", at.x + c.radiant->origin.x, at.y + c.radiant->origin.y); // of startup.cmb: the camera
            s.call("DoorOpen", at.x + c.radiant->origin.x, at.y + c.radiant->origin.y);
            s.call("set", place_flag(door));
            s.here(open);
        }
    };
    auto count = [&](const std::vector<string>& flags) {
        for (size_t i = 0; i < flags.size(); ++i) {
            s.value("get", flag_name(flags[i]));
            if (i) s.op(0x22); // add
        }
    };
    // The skips of what waits for the condition of a unit.
    auto unless_met = [&](const Unit& u) {
        std::vector<size_t> skips;
        if (!u.flag.empty()) s.value("get", flag_name(u.flag)), skips.push_back(s.skip_if_false());
        if (!u.unless.empty()) s.value("get", flag_name(u.unless)), skips.push_back(s.skip_if_true());
        if (!u.counted.of.empty()) { // fewer than `least` are no more than one less
            const bool most = u.counted.most >= 0;
            count(u.counted.of);
            s.arg(most ? u.counted.most : u.counted.least - 1);
            s.op(0x32); // no more than that
            skips.push_back(most ? s.skip_if_false() : s.skip_if_true());
        }
        return skips;
    };
    auto greet = [&](const string& id) { for (auto& m : c.moments) if (m.kind == "arrival" && m.unit == id) said(m); };
    // Whoever a visit brings, in the visit or at its turn.
    auto brought = [&](size_t place) {
        s.call("DisposRank", group_name(slot, sides[0], -1 - int(place)));
        if (seize && c.places[place].unit == c.reach->unit) hero_skill("UnitAddSkill", target);
        greet(c.places[place].unit);
    };

    // The commands of port/editor/campaign_shop.cpp. The script stands still while the shop is open, and the screen
    // is black after it.
    auto shop = [&](const campaign::Place& place) {
        string stock;
        for (auto& item : place.stock) stock += (stock.empty() ? "" : " ") + iid(item);
        s.call("CampaignShopLoad");
        const auto wait = s.mark();
        s.value("CampaignShopReady");
        const auto loaded = s.skip_if_true();
        s.call("WaitF", 1);
        s.back(wait);
        s.here(loaded);
        s.call("CampaignShopOpen", place.kind == "secret" ? 2 : place.kind == "vendor" ? 1 : 0, stock);
        s.call("WaitF", 1);
        s.call("CampaignShopClose");
        s.call("FadeIn_Wait", 300);
    };

    // The commands of port/editor/campaign_arena.cpp, and the questions of the disc.
    auto arena = [&] {
        s.value("MindGetMe");
        s.invoke("CampaignArenaEnter", 1); // the stake, or 0
        s.arg(0);
        s.op(0x30); // not equal
        const auto open = s.skip_if_true();
        s.call("TalkEvent", "MS_ARENA_NOBODY");
        s.call("CampaignArenaLeave");
        s.op(0x45);
        s.here(open);
        s.arg(0);
        s.value("CampaignArenaStake");
        s.invoke("MessSetIntArg", 2);
        s.op(0x20);
        s.call("TalkEvent", "MS_ARENA_ASK");
        s.call("Dialog2Items", "MS_ARENA_YES", "MS_ARENA_NO");
        s.value("DialogGetRes");
        const auto refused = s.skip_if_true(); // 0: the first answer
        s.value("CampaignArenaPay");
        const auto paid = s.skip_if_true();
        s.call("TalkEvent", "MS_ARENA_POOR");
        s.call("CampaignArenaLeave");
        s.op(0x45);
        s.here(paid);
        const auto again = s.mark();
        s.call("CampaignArenaFight");
        s.call("WaitF", 1);
        s.value("CampaignArenaState"); // 0 while both stand
        const auto over = s.skip_if_true();
        s.call("Dialog2Items", "MS_ARENA_ON", "MS_ARENA_OFF");
        s.value("DialogGetRes");
        const auto gone = s.skip_if_true();
        s.back(again);
        s.here(gone);
        s.call("CampaignArenaLeave");
        s.call("TalkEvent", "MS_ARENA_LEFT");
        s.op(0x45);
        s.here(over);
        s.arg(1);
        s.value("CampaignArenaState");
        s.op(0x30);
        const auto lost = s.skip_if_true();
        s.call("TalkEvent", "MS_ARENA_WON");
        s.value("CampaignArenaPrize");
        s.invoke("MindGetMoney", 1);
        s.op(0x20);
        s.here(lost);
        s.here(refused);
        s.call("CampaignArenaLeave");
    };

    for (size_t i = 0; i < c.places.size(); ++i) s.call("regist", place_flag(i));
    std::vector<size_t> flagged; // the moments with a flag
    for (size_t i = 0; i < c.moments.size(); ++i) if (c.moments[i].flagged()) flagged.push_back(i);
    for (size_t i : flagged) s.call("regist", moment_flag(i));
    for (auto& place : c.places) if (place.breaks()) s.call("SetFragile", place.position.x + c.radiant->origin.x, place.position.y + c.radiant->origin.y, place.hp);
    // No direction: the disc's only shoot to one side of the map.
    for (auto& place : c.places)
        if (place.shoots()) s.call("SetShooter", place.position.x + c.radiant->origin.x, place.position.y + c.radiant->origin.y, 0, p.items[size_t(find_id(p.items, place.item))].base);
    s.finish("Startup");
    s.call("BlackOut");
    if (gold) s.call("BMSetMoney", gold);
    speak("intro");
    quiet("intro");
    s.call("MapLoad", slot.map);
    // Fog of war, as the disc's C0110: before anybody stands on the map. MapLoad has set what the scene says.
    if (c.fog == 1) s.call("SetSight", 1);
    for (auto& place : c.places) if (place.fells()) s.call("BuildInstHide", place.to.x + c.radiant->origin.x, place.to.y + c.radiant->origin.y);
    for (auto& u : c.units) if (u.deploy == "forced" && u.turn) hero_skill("UnitAddSkill", pid(u.character));
    // The tiles of the preparations: those of the army's group. The disc sets them before the group stands on the map.
    if (c.preparations) s.call("SallySetByGroupRank", group_name(slot, sides[0], 0));
    for (auto& side : sides)
        if (arrivals_of(c, side).count(0)) s.call("InstantDisposRank", group_name(slot, side, 0));
    if (c.preparations) for (auto& u : c.units) {
        if (u.side != "player" || u.character.empty() || c.bringer(u.id) >= 0) continue;
        if (!u.turn) s.call("UnitDontMoveSallyByPID", pid(u.character));                       // comes, and stays on its tile
        else if (u.deploy == "forced") s.call("UnitNeverSallyByPID", pid(u.character)); // comes later: nobody can choose it
    }
    if (seize && !unit(c, c.reach->unit).turn) hero_skill("UnitAddSkill", target);
    s.call("UnitFocusByPID_Wait", hero);
    s.call("FadeIn", 100);
    s.call("FadeWait");
    if (c.preparations) { // the game opens them before a function of this name
        s.call("MapInfoShow");
        s.finish("Opening0");
    }
    speak("start");
    s.call("MapInfoShow");
    s.finish(c.preparations ? "Opening2" : "Opening0");

    if (c.fog > 1) { // before whoever comes at this turn, and what is said then
        s.call("SetSight", 1);
        s.finish("", Turn, {uint16_t(c.fog), uint16_t(c.fog), 0});
    }

    // Arrivals, as the player's phase starts, or that of the enemies. DisposRank waits until they stand.
    std::set<int> arrivals;
    for (auto& side : sides) for (int turn : arrivals_of(c, side)) if (turn > 0) arrivals.insert(turn % condition);
    for (auto& place : c.places) if (!place.unit.empty() && unit(c, place.unit).turn) arrivals.insert(unit(c, place.unit).turn);
    for (int turn : arrivals) {
        for (auto& side : sides) if (arrivals_of(c, side).count(turn)) s.call("DisposRank", group_name(slot, side, turn));
        release(turn);
        if (turn == target_joins) hero_skill("UnitAddSkill", target);
        for (auto& u : c.units) if (coming(c, u) == turn) greet(u.id);
        // Nobody has made the visit: the unit comes by itself, and the visit is over.
        for (size_t i = 0; i < c.places.size(); ++i) {
            if (c.places[i].unit.empty() || unit(c, c.places[i].unit).turn != turn) continue;
            s.value("get", place_flag(i));
            const auto made = s.skip_if_true();
            s.call("set", place_flag(i));
            brought(i);
            s.here(made);
        }
        const auto sometimes = conditions(c);
        for (size_t i = 0; i < sometimes.size(); ++i) {
            const int when = turn + condition*int(i + 1);
            if (std::none_of(c.units.begin(), c.units.end(), [&](auto& u) { return coming(c, u) == when; })) continue;
            const auto skips = unless_met(*sometimes[i]);
            for (auto& side : sides) if (arrivals_of(c, side).count(when)) s.call("DisposRank", group_name(slot, side, when));
            for (auto& u : c.units) if (coming(c, u) == when) greet(u.id);
            for (auto skip : skips) s.here(skip);
        }
        const bool foes = turn > enemies_turn;
        const auto number = uint16_t(foes ? turn - enemies_turn : turn);
        s.finish("", Turn, {number, number, uint16_t(foes)});
    }

    // As the disc's villages, doors and chests do. MindGetItem is a function of startup.cmb: it shows the item and gives it.
    for (size_t i = 0; i < c.places.size(); ++i) {
        const auto& place = c.places[i];
        if (place.sealed || place.shoots()) continue; // nobody has Door in its menu, and Ballista needs no event
        const bool chest = place.kind == "chest", door = place.kind == "door", wall = place.breaks();
        const int x = place.position.x + c.radiant->origin.x, y = place.position.y + c.radiant->origin.y;
        if (chest) s.call("TBoxOpen", x, y);
        else if (door || wall) {
            if (place.fells()) { // DoorOpen reads the terrains again once the tree is gone
                const int to_x = place.to.x + c.radiant->origin.x, to_y = place.to.y + c.radiant->origin.y;
                s.call("SetTerrData", to_x, to_y, rules_of(p, place.terrain));
                s.call("BuildInstShow", to_x, to_y);
            }
            s.call("DoorOpen", x, y);
        }
        else if (place.shop()) shop(place);
        else if (place.arena()) arena();
        else speak(place_flag(i));
        if (!place.shop() && !place.arena()) s.call("set", place_flag(i)); // those stay open
        for (auto& flag : place.sets) s.call("set", flag_name(flag));
        if (!place.unit.empty()) brought(i);
        if (!place.item.empty()) s.call("MindGetItem", iid(place.item));
        if (place.gold) s.call("MindGetMoney", place.gold); // as the chest of C0105
        s.finish("", Location, {uint16_t(x), uint16_t(y), uint16_t(chest ? Chest : door ? Door : wall ? Break : Visit), uint16_t(s.text(place_flag(i)))});
        if (!place.destroyable) continue;
        // As C0202: the AI has this event run by whoever destroys the place. Its flag ends the visit.
        auto animate = [&](const char* command, const char* name) {
            s.value("MindGetMe");
            s.arg(name);
            s.invoke(command, 2);
            s.op(0x20);
        };
        animate("UnitSetAnim", "\x95\x80");                 // axe, in Shift JIS as on the disc
        animate("UnitAnim", "\x8d\x55\x8c\x82\x82\x50");    // attack 1
        s.call("UnitMoveWait");
        animate("UnitSetAnim", "");
        animate("UnitAnim", "\x91\xd2\x8b\x40");            // stand
        s.call("BuildDestruction", x, y);                   // a house on the tile or next to it that can fall, if there is one
        s.call("set", place_flag(i));
        s.finish("", Location, {uint16_t(x), uint16_t(y), uint16_t(Destroy), uint16_t(s.text(place_flag(i)))});
    }

    // Moments of the dialogue. Those of a turn come after its arrivals.
    auto who = [&](const string& id) { return id.empty() ? string{} : pid(unit(c, id).character); };
    for (size_t i = 0; i < c.moments.size(); ++i) {
        const auto& m = c.moments[i];
        if (m.kind == "arrival") continue; // said above
        if (m.kind == "turn") {
            said(m);
            s.finish("", Turn, {uint16_t(m.turn), uint16_t(m.turn), 0});
            continue;
        }
        // Before what the loss of this unit brings, so that a boss speaks before the chapter ends. As the disc, which has no flag here.
        if (m.kind == "death") {
            s.call("BGMQuietOn", 500);
            said(m);
            s.call("BGMQuietOff", 1000);
            s.finish("", UnitDefeat, {uint16_t(s.text(who(m.unit)))});
            continue;
        }
        // What an enemy says to anybody is not for those it has words of their own for. As the bosses of the disc.
        if (m.kind == "battle" && m.with.empty())
            for (auto& other : c.moments)
                if (other.kind == "battle" && other.unit == m.unit && !other.with.empty()) {
                    s.value("BossTalkExclusion", who(other.with)); // of startup.cmb: is this unit in the fight?
                    const auto free = s.skip_if_false();
                    s.op(0x45);
                    s.here(free);
                }
        if (m.chance) { // as the treasures in the desert of The Blazing Blade: a thief finds them, the others with luck
            s.value("MindGetMe");
            s.arg("SID_STEAL");
            s.invoke("UnitTstSkill", 2);
            const auto thief = s.skip_if_true();
            s.value("GetRnd", 100);
            s.arg(m.chance - 1);
            s.op(0x32); // no more than that
            const auto lucky = s.skip_if_true();
            s.op(0x45); // it stays there
            s.here(thief);
            s.here(lucky);
        }
        said(m);
        s.call("set", moment_flag(i));
        if (!m.item.empty()) s.call("MindGetItem", iid(m.item));
        if (m.joins) { // as the disc. Nobody else can win them over any more
            for (size_t k = 0; k < c.moments.size(); ++k) if (k != i && c.moments[k].joins && m.recruits(c.moments[k].with)) s.call("set", moment_flag(k));
            s.call("UnitTransferToForceByPID", who(m.with), 0); // of startup.cmb. It skips who is not there any more
            for (auto& id : m.also) s.call("UnitTransferToForceByPID", who(id), 0); // as Vika and Muarim, C0108
        }
        const auto flag = uint16_t(s.text(moment_flag(i)));
        if (m.kind == "area") {
            const int x = m.position.x + c.radiant->origin.x, y = m.position.y + c.radiant->origin.y;
            s.finish("", Area, {uint16_t(x), uint16_t(y), uint16_t(x + m.width - 1), uint16_t(y + m.height - 1), 0, flag});
        } else {
            // 1: whoever of the two starts. An enemy never starts a talk.
            const bool either = m.kind == "battle" || unit(c, m.with).side == "player";
            s.finish("", m.kind == "talk" ? Talk : BattleTalk,
                     {uint16_t(s.text(who(m.unit))), uint16_t(s.text(who(m.with))), uint16_t(either), flag});
        }
    }

    if (!c.boss.empty()) {
        s.call("set", "gf_complete");
        s.finish("", UnitDefeat, {uint16_t(s.text(pid(unit(c, c.boss).character)))});
    } else if (c.survive) { // as the player's phase after the last of them starts
        s.call("set", "gf_complete");
        s.finish("", Turn, {uint16_t(c.survive + 1), uint16_t(c.survive + 1), 0});
    } else if (c.reach && c.reach->kind == "escape") { // as C0102: anybody may leave, or be carried out
        auto leave = [&]() {
            s.call("UnitFocusOff");
            s.call("UnitFadeOut");
            s.call("WaitM", 500);
            s.call("UnitFadeOff");
            s.value("MindGetMe");
            s.invoke("UnitEscape", 1);
            s.op(0x20);
        };
        s.value("MindGetMe");
        s.value("UnitGetByPID", target);
        s.op(0x2f);
        const auto last = s.skip_if_true();
        s.value("MindGetMe");
        s.arg(4); // whom this unit carries
        s.invoke("UnitGet", 2);
        s.value("UnitGetByPID", target);
        s.op(0x2f);
        const auto other = s.skip_if_false();
        s.here(last);
        leave();
        s.call("set", "gf_complete");
        s.op(0x45);
        s.here(other);
        leave();
        s.finish("", Location, {uint16_t(c.reach->target.x + c.radiant->origin.x), uint16_t(c.reach->target.y + c.radiant->origin.y),
                                Escape, uint16_t(s.text(""))});
    } else if (c.reach) {
        const auto at = c.reach->target;
        const auto origin = c.radiant->origin;
        std::vector<uint16_t> tile{uint16_t(at.x + origin.x), uint16_t(at.y + origin.y), uint16_t(seize ? Seize : Arrive),
                                   uint16_t(s.text(""))};
        size_t ask = 0;
        if (!seize) { // the game first runs an Arrive with Check() true: may this unit?
            s.value("Check");
            ask = s.skip_if_true();
        }
        s.call("set", "gf_complete");
        if (!seize) {
            s.op(0x45);
            s.here(ask);
            s.value("MindGetMe");
            s.value("UnitGetByPID", target);
            s.op(0x2f);
            s.op(0x39);
        }
        s.finish("", Location, tile);
    } else {
        s.value("ForceGetCount", 1);
        const auto playing = s.skip_if_true();
        s.call("set", "gf_complete");
        s.here(playing);
        s.finish("", AfterAction);
    }

    auto lose = [&](const string& who) { // empty: at the turn limit
        speak("defeat");
        s.call("set", "gf_gameover");
        if (who.empty()) s.finish("", Turn, {uint16_t(c.limit + 1), uint16_t(c.limit + 1), 0});
        else s.finish("", UnitDefeat, {uint16_t(s.text(who))});
    };
    lose(hero);
    for (auto& id : c.also_lost) lose(pid(unit(c, id).character));
    if (c.limit) lose({});

    // As the disc's chapters end. The game adds one to the number of BMSetChapter.
    speak("victory");
    if (!c.prize.empty()) {
        s.value("UnitGetByPID", hero);
        s.arg(iid(c.prize));
        s.invoke("UnitGetItemShowing", 2); // of startup.cmb. A full pack asks what to send away
        s.op(0x20);
    }
    if (next) {
        for (auto& flag : c.sets) s.call("set", flag_name(flag));
        if (seize) hero_skill("UnitClrSkill", target);
        release(0);
        s.call("FadeOut", 500);
        s.call("WaitM", 500);
        // Whoever has not come yet joins now, behind the dark screen: the next chapters count on them. Those who
        // came only change tile, and nobody comes back to life.
        std::set<int> joins;
        for (auto& u : c.units) if (c.joins_later(u)) joins.insert(coming(c, u));
        for (int turn : joins) {
            const auto skips = turn > condition ? unless_met(*conditions(c)[size_t(turn/condition) - 1]) : std::vector<size_t>{};
            s.call("InstantDisposRank", group_name(slot, sides[0], turn));
            for (auto skip : skips) s.here(skip);
        }
        s.call("AllUnitEscape");
        s.call("UnitResetStatusWholeForce", 5);
        s.call("MapFree");
        speak("outro");
        quiet("outro");
        // As the disc does with whoever does not come back: the group 7. No later chapter takes anybody from it.
        for (auto& who : c.departs) s.call("UnitTransferToForceByPID", pid(who), 7);
        for (auto& fork : forks) {
            std::vector<size_t> skips;
            if (!fork.way->flag.empty()) s.value("get", flag_name(fork.way->flag)), skips.push_back(s.skip_if_false());
            if (!fork.way->unless.empty()) s.value("get", flag_name(fork.way->unless)), skips.push_back(s.skip_if_true());
            if (!fork.way->flags.empty()) {
                count(fork.way->flags);
                s.arg(fork.way->most);
                s.op(0x32); // no more than that
                skips.push_back(s.skip_if_false());
            }
            if (fork.way->turns) {
                s.value("BMGetTurn");
                s.arg(fork.way->turns);
                s.op(0x32);
                skips.push_back(s.skip_if_false());
            }
            if (!fork.levels.empty()) {
                s.value("CampaignLevels", fork.levels, fork.way->least, "", 0);
                skips.push_back(s.skip_if_false());
            }
            if (!fork.gained.empty()) {
                s.value("CampaignLevels", fork.gained, 1, fork.above, 1);
                skips.push_back(s.skip_if_false());
            }
            if (!fork.ask.empty()) { // as C0314: whoever skips the scene stops here
                s.call("Comeback");
                s.call("DisableSkip");
                s.call("BlackOut");
                s.call("EvRectSet", "RID_MASK", 1);
                s.call("FadeIn_Wait", 600);
                s.call("TalkEvent", fork.ask);
                s.call("Dialog2Items", fork.yes, fork.no);
                s.call("EnableSkip");
                s.call("WaitM", 250);
                s.call("FadeOut_Wait", 600);
                s.call("RectKill", "RID_MASK");
                s.call("BlackOut");
                s.value("DialogGetRes");
                skips.push_back(s.skip_if_true()); // 0: the first answer
            }
            s.call("BMSetChapter", fork.to - 1);
            s.op(0x45);
            for (auto skip : skips) s.here(skip);
        }
        s.call("BMSetChapter", next - 1);
    } else if (cues.count("outro")) { // tried alone: the map stays
        s.call("FadeOut", 500);
        s.call("WaitM", 500);
        speak("outro");
        quiet("outro");
    }
    s.finish("", FlagSet, {uint16_t(s.text("gf_complete"))});
    return s.assemble(slot.script + ".cmb");
}

Bytes ending_script() {
    Script s;
    for (auto name : {"Startup", "BeforeEpilogue", "AfterEpilogue", "GrandFinale"}) s.finish(name);
    return s.assemble("CFINAL.cmb");
}

// FE10Epilogue.bin: who the ending shows, in order, and with which texts. A count, then 11 words each:
// person, text if alive, if missing, if dead, two special pairs, a byte. The game reads on without a limit
// when nobody in the table exists (epilogueStep), so a campaign needs its own.
Bytes epilogue(const std::vector<string>& army) {
    Bytes data(8), pointers, labels, names; // the disc has a date and an author first
    word(data, uint32_t(army.size()));
    data.resize(data.size() + army.size()*0x2c);
    for (size_t i = 0; i < army.size(); ++i) {
        uint32_t field = uint32_t(12 + i*0x2c);
        for (auto& text : {pid(army[i]), "MEP_ALIVE_" + army[i], string("MEP_PARTY_COMMON"), string("MEP_DEAD_COMMON")}) {
            word(pointers, field);
            const auto at = uint32_t(push(data, text));
            set_be(data, field, at);
            field += 4;
        }
    }
    align(data);
    word(labels, 8);
    word(labels, uint32_t(push(names, "EPILOGUE_DATA")));
    return container(data, pointers, labels, names);
}

// Adds the campaign's flags after the game's own in RegistGlobalFlags of startup.cmb. A chapter script
// cannot do it: the game keeps a pointer to the name, and frees that script with its chapter.
bool add_flags(Bytes& b, const std::vector<string>& flags) {
    auto le = [&](size_t at) {
        return at + 4 <= b.size() ? uint32_t(b[at]) | uint32_t(b[at+1]) << 8 | uint32_t(b[at+2]) << 16 | uint32_t(b[at+3]) << 24
                                  : 0xffffffffu;
    };
    if (b.size() < 44 || b[0] != 'c' || b[1] != 'm' || b[2] != 'b') return false;
    const uint32_t texts = le(36);
    std::vector<uint32_t> table;
    for (uint32_t at = le(40); ; at += 4) {
        const uint32_t h = le(at);
        if (h > b.size()) return false;
        if (!h) break;
        table.push_back(h);
    }
    const string wanted = "RegistGlobalFlags";
    size_t index = 0;
    for (; index < table.size(); ++index) {
        const uint32_t name = le(table[index]);
        if (name && uint64_t(name) + wanted.size() < b.size() && !b[name + wanted.size()] &&
            std::equal(wanted.begin(), wanted.end(), b.begin() + name)) break;
    }
    if (index == table.size()) return false;
    // It is a plain list: pushs NAME, callname global 1, pop, ..., return 0. Anything else is unknown.
    const uint32_t header = table[index], begin = le(header + 4);
    uint32_t end = begin, width = 0, call = 0;
    while (end + 9 < b.size() && b[end] != 0x45) {
        width = b[end] == 0x1c ? 2 : b[end] == 0x1d ? 3 : b[end] == 0x1e ? 5 : 0;
        call = end + width;
        if (!width || call + 5 > b.size() || b[call] != 0x38 || b[call+3] != 1 || b[call+4] != 0x20) return false;
        end = call + 5;
    }
    if (!call || end >= b.size() || b[end] != 0x45) return false;
    const Bytes global(b.begin() + call, b.begin() + call + 5);
    Bytes body(b.begin() + begin, b.begin() + end);
    for (auto& flag : flags) {
        const size_t at = push(b, flag_name(flag)) - texts; // may be past what a 16-bit operand reaches
        body.push_back(0x1e);
        word(body, uint32_t(at));
        body.insert(body.end(), global.begin(), global.end());
    }
    body.push_back(0x45);
    align(b);
    // The same header, with a new body, in the same place of a new table.
    table[index] = uint32_t(b.size());
    const Bytes old(b.begin() + header, b.begin() + header + 20);
    b.insert(b.end(), old.begin(), old.end());
    set_le(b, table[index] + 4, uint32_t(b.size()));
    b.insert(b.end(), body.begin(), body.end());
    align(b);
    set_le(b, 40, uint32_t(b.size()));
    table.push_back(0);
    for (auto h : table) {
        b.resize(b.size() + 4);
        set_le(b, b.size() - 4, h);
    }
    return true;
}

Bytes message_file(const Messages& texts) {
    Bytes data, labels, names;
    for (auto& [label, text] : texts) {
        word(labels, uint32_t(push(data, text)));
        word(labels, uint32_t(push(names, label)));
        align(data);
    }
    return container(data, {}, labels, names);
}

// Where the pictures of items go, by path: in cells that no item of the disc uses, then in those of icons that nothing in
// this campaign shows. Empty when there are more of them than cells.
std::map<string, int> icon_cells(const Project& p, const std::map<string, int>& disc) {
    std::set<string> pictures;
    std::set<int> shown, known;
    for (auto& [id, icon] : disc) known.insert(icon);
    for (auto& i : p.items)
        if (!i.icon.empty()) pictures.insert(i.icon);
        else if (auto found = disc.find(i.base); found != disc.end()) shown.insert(found->second);
    std::vector<int> cells;
    for (bool used : {false, true}) for (int n = item_icons - 1; n >= 0; --n)
        if (bool(known.count(n)) == used && !shown.count(n)) cells.push_back(n);
    std::map<string, int> out;
    if (pictures.size() > cells.size()) return out;
    for (auto& path : pictures) {
        const int cell = cells[out.size()];
        out[path] = cell;
    }
    return out;
}
// The battle models of characters that have their own. The game keeps paths in 64 bytes: the folders have short names.
string add_models(const Project& p, const Disc& disc, const Disc& art, Built& out) {
    for (auto& c : p.characters) for (auto& path : c.models) {
        const string what = "Battle model of " + c.name + ", art/" + path + ": ";
        Bytes file;
        Recipe recipe;
        if (!art(path, file) || !recipe_read(file, recipe)) return what + "not a recipe of tools/mods/model_kit.py.";
        BattleModel model;
        bool other_disc = false;
        if (auto why = make_model(recipe, disc, model, other_disc); !why.empty()) {
            if (!other_disc) return what + why + ".";
            out.notes.push_back(what + why + ". " + c.name + " looks as without it.");
            continue;
        }
        const string folder = "own" + std::to_string(out.models.size());
        const string from = recipe.folder().substr(3);
        // A flier has a second folder for fights in the air, with the same skeleton and pictures.
        Bytes sky, body;
        if (disc("zu/" + from + "_sky/pack.cmp", file)) {
            Pack air, ground;
            if (!lz10_read(file, sky) || !pack_read(sky, air) || !lz10_read(model.pack, body) || !pack_read(body, ground))
                return what + "zu/" + from + "_sky/pack.cmp has an unknown layout.";
            for (auto& a : air) for (auto& g : ground) if (a.name == "body.gs" && g.name == a.name) a.data = g.data;
            out.files["zu/" + folder + "_sky/pack.cmp"] = lz10_write(pack_write(air));
            out.files["zu/" + folder + "_sky/" + folder + ".tpl"] = model.pictures;
        }
        out.files["zu/" + folder + "/pack.cmp"] = std::move(model.pack);
        out.files["zu/" + folder + "/" + folder + ".tpl"] = std::move(model.pictures);
        out.models.push_back({pid(c.id), folder, from});
    }
    return {};
}
} // namespace

string build(const Project& p, const Disc& disc, const Disc& art, Built& out, int alone) {
    if (p.format != 2) return "Only a format 2 campaign can be built.";
    if (auto issues = fe10_limits(p); !issues.empty()) return issues.front();
    if (auto why = learn(disc, p); !why.empty()) return why;
    Built result;
    auto read = [&](const string& path, Bytes& bytes) -> string {
        bytes.clear();
        return disc(path, bytes) ? "" : "Cannot read " + path + " of your disc.";
    };

    Bytes file, raw;
    Image data;
    if (auto why = read("FE10Data.cms", file); !why.empty()) return why;
    if (!lz10_read(file, raw) || !data.read(raw)) return "FE10Data.cms has an unknown layout.";
    const auto slots = chapter_slots(data);
    if (slots.size() < p.chapters.size()) return "FE10Data.cms has an unknown layout.";
    auto picture = [&](const string& what, const string& path, Picture& to) -> string {
        const string why = art(path, file) ? png_read(file, to) : "it cannot be read";
        return why.empty() ? why : what + ", art/" + path + ": " + why + ".";
    };
    std::map<string, int> icons; // by item
    if (std::any_of(p.items.begin(), p.items.end(), [](auto& i) { return !i.icon.empty(); })) {
        const auto cells = icon_cells(p, icon_numbers(data));
        if (cells.empty()) return "The items of a campaign can show " + std::to_string(item_icons) + " different icons at most.";
        std::map<int, Picture> drawn;
        for (auto& i : p.items) {
            if (i.icon.empty()) continue;
            const int cell = icons[i.id] = cells.at(i.icon);
            if (drawn.count(cell)) continue;
            if (auto why = picture("Icon of " + i.name, i.icon, drawn[cell]); !why.empty()) return why;
        }
        for (string path : {"window/icon.cms", "window/icon_wide.cms"}) { // 4:3 and 16:9
            if (auto why = read(path, file); !why.empty()) return why;
            if (!draw_icons(file, drawn)) return path + " has an unknown layout.";
            result.files[path] = file;
        }
    }
    if (auto why = add_records(data, p, icons); !why.empty()) return why;
    if (auto why = add_terrains(data, p); !why.empty()) return why;
    if (auto why = add_fights(data, p, slots); !why.empty()) return why;
    result.files["FE10Data.cms"] = lz10_write(data.write());
    Walks walks;
    if (auto why = add_walks(p, disc, result.files, walks); !why.empty()) return why;
    std::map<string, int> levels;
    for (auto& c : p.characters) levels[c.id] = person_level(data, pid(c.id));

    // Names the player reads. The windows of the game hold about this much.
    Messages common;
    string problem;
    auto name = [&](const string& label, string text, size_t limit) {
        if (!plain(text, false) || text.empty() || text.size() > limit) {
            if (problem.empty())
                problem = "\"" + text + "\" needs 1 to " + std::to_string(limit) + " plain ASCII characters, without # and |.";
        } else common[label] = text;
    };
    for (auto& c : p.characters) name("M" + pid(c.id), c.name, 18);
    for (auto& c : p.classes) name("M" + jid(c.id), c.name, 18);
    for (auto& i : p.items) name("M" + iid(i.id), i.name, 18);
    for (auto& t : p.terrain) if (t.changed()) name(terrain_label(t), t.name, 18);
    for (auto& c : p.chapters)
        for (auto& place : c.places)
            if (place.shoots()) {
                const auto& item = p.items[size_t(find_id(p.items, place.item))];
                name(arch(item.base)->message, item.name, 18);
            }

    Bytes scene_file;
    if (auto why = read("zmap/" + string(disc_scene) + "/map.cmp", scene_file); !why.empty()) return why;
    std::map<string, Shown> portraits; // who has a record of its own: with its picture, or to speak with the face of its base
    for (auto& c : p.characters) {
        if (c.portrait.empty()) continue;
        Picture still;
        if (auto why = picture("Portrait of " + c.name, c.portrait, still); !why.empty()) return why;
        auto moves = [&](const char* what, const campaign::Frames& part, int count, Moving& to) -> string {
            if (part.picture.empty()) return {};
            Picture sheet;
            if (auto why = picture(what + string(" of ") + c.name, part.picture, sheet); !why.empty()) return why;
            if (auto why = cut(sheet, count, still, {part.at.x, part.at.y}, to); !why.empty())
                return what + string(" of ") + c.name + ", art/" + part.picture + ": " + why + ".";
            return {};
        };
        Moving mouth, eyes;
        if (auto why = moves("Mouth", c.mouth, 6, mouth); !why.empty()) return why;
        if (auto why = moves("Eyes", c.eyes, 3, eyes); !why.empty()) return why;
        auto& shown = portraits[c.id];
        shown.large = std::any_of(p.chapters.begin(), p.chapters.end(), [&](auto& chapter) { return in_scene(chapter, c.id); });
        for (bool wide : {false, true}) {
            const string folder = wide ? "Face/wide/" : "Face/";
            shown.small[wide] = face(still, mouth, eyes, false, wide);
            result.files[folder + face_name(c.id)] = std::move(shown.small[wide].file);
            if (!shown.large) continue;
            shown.scene[wide] = face(still, mouth, eyes, true, wide);
            result.files[folder + large_face_name(c.id)] = std::move(shown.scene[wide].file);
        }
    }
    if (auto why = add_models(p, disc, art, result); !why.empty()) return why;
    std::map<string, World> worlds;
    for (auto& c : p.chapters) for (auto& e : c.events) {
        if (e.map.empty() || worlds.count(e.map)) continue;
        Picture view;
        const bool own = campaign::own_map(e.map);
        if (own) if (auto why = picture("Map", e.map, view); !why.empty()) return why;
        const size_t number = worlds.size() - worlds.count(campaign::disc_map);
        if (own && number >= own_worlds) return "A campaign has room for " + std::to_string(own_worlds) + " world maps of its own.";
        const auto& world = worlds[e.map] = world_of(e.map, number, view.width, view.height);
        if (own) for (bool wide : {false, true}) result.files["gmap/tpl/" + world.file + (wide ? "_w.cms" : ".cms")] = world_file(view, world, wide);
    }
    std::map<std::pair<string, bool>, size_t> own_scenery; // the picture, and whether it shows whole
    std::vector<int> heights;                              // by number
    std::map<string, Backdrop> disc_scenery;
    bool scenes = false;
    for (auto& c : p.chapters) for (auto& e : c.events) {
        const bool whole = !e.illustration.empty();
        const auto& path = whole ? e.illustration : e.background;
        if (path.empty()) continue;
        scenes = true;
        if (path == campaign::dark) continue;
        if (!campaign::own_background(path)) { disc_scenery[path]; continue; }
        if (!own_scenery.emplace(std::pair{path, whole}, heights.size()).second) continue;
        Picture view;
        if (auto why = picture(whole ? "Illustration" : "Background", path, view); !why.empty()) return why;
        result.files["s/" + own_background(heights.size())] = whole ? illustration_file(view) : background_file(view);
        heights.push_back(whole ? illustration_height : background_height);
    }
    auto scenery = [&](const string& path, bool whole) -> Backdrop {
        if (path == campaign::dark) return {"", background_width, illustration_height};
        if (!campaign::own_background(path)) return disc_scenery.at(path);
        const auto n = own_scenery.at({path, whole});
        return {own_background(n), background_width, heights[n]};
    };
    if (!worlds.empty()) {
        common["MPID_" + string(nobody)] = "";
        portraits[nobody] = {"FID_DUMMY", true};
    }
    if (!heights.empty() || !disc_scenery.empty()) {
        Image rects;
        if (auto why = read("s/rect.bin", file); !why.empty()) return why;
        if (!rects.read(file) || !add_backgrounds(rects, heights, disc_scenery)) return "s/rect.bin has an unknown layout.";
        for (auto& [path, found] : disc_scenery) if (found.name.empty()) return "Your disc has no background called " + path + ".";
        if (!heights.empty()) result.files["s/rect.bin"] = rects.write();
    }
    if (scenes) {
        common["MPID_" + string(nobody)] = "";
        portraits[nobody] = {"FID_DUMMY", true};
    }
    const auto numbers = campaign::shown_numbers(p);
    for (size_t n = 0; n < p.chapters.size(); ++n) {
        const auto& c = p.chapters[n];
        const auto& slot = slots[n];
        const string where = "Chapter " + c.id + ": ";
        auto called = [&](const string& id) { return p.characters[size_t(find_id(p.characters, unit(c, id).character))].name; };
        const string title = "MCT" + slot.script.substr(1), number = "Ch." + std::to_string(alone ? alone : numbers[n]);
        name(title, number + "-" + c.name, 32);
        common[title + "_0"] = ""; // "Part I" on the disc, too short a field for the campaign's name
        name(title + "_1", number, 8);
        name(title + "_2", c.name, 24);
        auto lasting = [](int turns) { return std::to_string(turns) + (turns == 1 ? " turn" : " turns"); };
        name(win_label(n), !c.boss.empty() ? "Defeat " + called(c.boss) : c.survive ? "Survive for " + lasting(c.survive) :
                           !c.reach ? "Rout enemy" : c.reach->kind == "seize" ? "Seize" :
                           called(c.reach->unit) + (c.reach->kind == "escape" ? " escapes" : " arrives"), 26);
        auto defeats = defeat_labels(c, n);
        name(defeats[0], called(c.lose_if_lost) + " dies", 26);
        for (size_t i = 0; i < c.also_lost.size(); ++i) name(defeats[i + 1], called(c.also_lost[i]) + " dies", 26);
        if (c.limit) name(defeats.back(), lasting(c.limit) + " complete", 26);
        if (!problem.empty()) return where + problem;

        Plan place;
        if (auto why = lay(p, c, place); !why.empty()) return where + why;
        if (auto why = blocked_walk(p, c, place, data); !why.empty()) return where + why;
        place.map = slot.map;
        auto& archive = result.files["zmap/" + slot.map + "/map.cmp"] = scene_file;
        if (auto why = scene(archive, place, disc); !why.empty()) return where + why;
        for (auto rank : {"n", "h"})
            result.files["zmap/" + slot.map + "/dispos_" + rank + ".bin"] = placement(p, c, slot, rank, levels, walks);

        Messages dialogue;
        Cues cues;
        auto said = c.events;
        for (size_t i = 0; i < c.places.size(); ++i) if (c.places[i].kind == "visit") said.push_back({place_flag(i), c.places[i].speaker, c.places[i].text});
        auto add = [&](const Dialogue& e, string text) {
            auto label = "MS_" + std::to_string(dialogue.size());
            cues[e.trigger].push_back({label, e.flag, e.music});
            cues[e.trigger].back().unless = e.unless;
            dialogue.emplace(std::move(label), std::move(text));
        };
        // Lines with portraits follow each other in one conversation, as long as the trigger and the condition stay the same.
        // Those of other triggers may stand between them in the file.
        std::map<string, std::vector<const Dialogue*>> talks;
        std::map<string, std::vector<Shot>> shots; // of the map that is open
        size_t routes = 0;
        auto close = [&](const string& trigger) {
            auto& lines = talks[trigger];
            if (!lines.empty() && !lines.front()->map.empty()) {
                const auto& first = *lines.front();
                cues[trigger].push_back({"", first.flag, first.music, {}, worlds.at(first.map).gid, std::move(shots[trigger])});
                cues[trigger].back().unless = first.unless;
                shots[trigger].clear();
            } else if (!lines.empty() && (!lines.front()->illustration.empty() || lines.front()->background == campaign::dark)) {
                const auto& first = *lines.front();
                const bool whole = !first.illustration.empty();
                Frame frame;
                if (whole) { // in the middle of the screen, which is as large as an illustration of the project
                    const auto shown = scenery(first.illustration, true);
                    frame.picture = shown.name;
                    frame.scale = std::max(1, int(100*std::min(double(background_width)/shown.width, double(illustration_height)/shown.height)));
                    frame.x = (background_width - shown.width)/2; // the game scales around the middle of the picture
                    frame.y = (illustration_height - shown.height)/2;
                }
                auto tell = [&](const std::vector<const Dialogue*>& part) {
                    if (std::none_of(part.begin(), part.end(), [](auto* l) { return !l->text.empty() || !l->side.empty(); })) return;
                    const bool told = std::all_of(part.begin(), part.end(), [](auto* l) { return l->speaker.empty(); });
                    frame.labels.push_back("MS_" + std::to_string(dialogue.size()));
                    dialogue.emplace(frame.labels.back(), told ? narration(part) : scene_text(part, "", whole ? text_only : over_black));
                };
                if (whole) { // without portraits, a text that nobody says can do without the plate for the name
                    std::vector<const Dialogue*> part;
                    for (auto* l : lines) {
                        if (l->text.empty()) continue;
                        if (!part.empty() && part.back()->speaker.empty() != l->speaker.empty()) { tell(part); part.clear(); }
                        part.push_back(l);
                    }
                    tell(part);
                } else tell(lines);
                cues[trigger].push_back({"", first.flag, first.music, {}, {}, {}, std::move(frame)});
                cues[trigger].back().unless = first.unless;
            } else if (!lines.empty()) {
                const auto& picture = lines.front()->background;
                add(*lines.front(), picture.empty() ? conversation(lines) : scene_text(lines, scenery(picture, false).name));
            }
            lines.clear();
        };
        auto shows = [&](const string& who) -> Shown& {
            auto [it, fresh] = portraits.try_emplace(who);
            if (fresh) {
                const string face = person_face(data, pid(who));
                it->second.base = face.empty() ? "FID_DUMMY" : face;
            }
            return it->second;
        };
        for (auto& e : said) {
            if (!e.walks.empty()) { // between two conversations
                close(e.trigger);
                Line line{"", e.flag};
                line.unless = e.unless;
                for (auto& w : e.walks) line.walks.push_back({pid(unit(c, w.unit).character), w.to.x + c.radiant->origin.x, w.to.y + c.radiant->origin.y, w.leave});
                cues[e.trigger].push_back(std::move(line));
                continue;
            }
            auto& open = talks[e.trigger];
            if (e.opens() || (!open.empty() && open.front()->opens())) { // a scene
                if (e.text.size() > 4096 || !plain(e.text, true))
                    return where + "dialogue needs plain English text without controls, # or | (up to 4096 bytes).";
                if (e.opens()) close(e.trigger);
                open.push_back(&e);
                if (!e.speaker.empty()) shows(e.speaker).large = true;
                if (const auto& picture = open.front()->map; !picture.empty()) {
                    const auto& world = worlds.at(picture);
                    auto& done = shots[e.trigger];
                    if (auto why = add_shot(e, world, "own_" + std::to_string(n) + "_" + std::to_string(routes), done); !why.empty()) return where + why;
                    if (!e.text.empty()) {
                        done.back().label = "MS_" + std::to_string(dialogue.size());
                        dialogue.emplace(done.back().label, map_text(e));
                    }
                    if (e.route) {
                        ++routes;
                        result.files["gmap/curve/" + done.back().route->name + ".bin"] = done.back().route->file;
                    }
                }
                if (cast_of(open).size() > most_in_scene) return where + "a scene has room for " + std::to_string(most_in_scene) + " characters.";
                continue;
            }
            if (!e.side.empty()) {
                if (e.text.size() > 4096 || !plain(e.text, true))
                    return where + "dialogue needs plain English text without controls, # or | (up to 4096 bytes).";
                auto& lines = talks[e.trigger];
                std::set<string> speakers{e.speaker};
                for (auto* line : lines) speakers.insert(line->speaker);
                if (!lines.empty() && (!lines.front()->same_condition(e) || speakers.size() > most_faces)) close(e.trigger);
                talks[e.trigger].push_back(&e);
                shows(e.speaker);
                continue;
            }
            close(e.trigger);
            auto text = (e.speaker.empty() ? "" : p.characters[size_t(find_id(p.characters, e.speaker))].name + ": ") + e.text;
            if (text.size() > 4096 || !plain(text, true))
                return where + "dialogue needs plain English text without controls, # or | (up to 4096 bytes).";
            for (auto& page : pages(text)) add(e, std::move(page));
        }
        for (auto& [trigger, lines] : talks) close(trigger);
        std::vector<Fork> forks;
        for (auto& way : c.next) {
            const string number = std::to_string(forks.size());
            auto& fork = forks.emplace_back(Fork{&way, way.to.empty() ? ending_slot : slot_number(size_t(find_id(p.chapters, way.to)))});
            auto list = [&](const std::vector<string>& people, bool start) { // with the class and the level that they start with
                string out;
                for (auto& who : people)
                    out += (out.empty() ? "" : " ") + pid(who) +
                           (start ? " " + std::to_string(levels.at(who)) + " " + jid(p.characters[size_t(find_id(p.characters, who))].class_id) : "");
                return out;
            };
            fork.levels = list(way.levels, false);
            fork.gained = list(way.gained, true);
            fork.above = list(way.above, true);
            if (way.ask.empty()) continue;
            auto asked = way.ask;
            if (asked.size() > 200 || !plain(asked, true)) return where + "the question of a way needs 1 to 200 plain ASCII characters, without # and |.";
            auto yes = way.yes, no = way.no;
            for (auto* answer : {&yes, &no})
                if (answer->empty() || answer->size() > 40 || !plain(*answer, false)) return where + "an answer needs 1 to 40 plain ASCII characters, without # and |.";
            Dialogue question{"", "", asked};
            fork.ask = "MS_WAY_" + number, fork.yes = fork.ask + "_YES", fork.no = fork.ask + "_NO";
            dialogue.emplace(fork.ask, narration({&question}));
            dialogue.emplace(fork.yes, yes);
            dialogue.emplace(fork.no, no);
        }
        dialogue.emplace("MS_END", ""); // never an empty table
        if (std::any_of(c.places.begin(), c.places.end(), [](auto& p) { return p.arena(); })) {
            for (auto [name, text] : {std::pair{"ASK", "This is the arena. Whoever wins gets twice the stake.\nWhoever falls here does not get up again."}, {"POOR", "You do not have enough gold. Come back later."},
                                      {"NOBODY", "Nobody here can fight you today."}, {"LEFT", "Giving up? Then the stake is mine."}, {"WON", "You have won! Here is twice your stake."}}) {
                Dialogue line{"", "", text};
                dialogue.emplace(string("MS_ARENA_") + name, narration({&line}));
            }
            for (auto [name, text] : {std::pair{"YES", "@Bet @{0} G"}, {"NO", "Leave"}, {"ON", "Fight on"}, {"OFF", "Give up"}}) dialogue.emplace(string("MS_ARENA_") + name, text);
        }
        result.files["Mess/e_" + file_name(slot.script) + ".m"] = message_file(dialogue);
        for (auto& place : c.places)
            if (!place.needs.empty()) result.members.push_back({slot.script, place.position.x + c.radiant->origin.x, place.position.y + c.radiant->origin.y, iid(place.needs)});
        for (auto& place : c.places) {
            if (!place.arena()) continue;
            Arena arena{slot.script, place.position.x + c.radiant->origin.x, place.position.y + c.radiant->origin.y, {}, {}, {}};
            for (auto& role : p.classes) if (!role.promotes.empty()) arena.higher.push_back(jid(role.promotes));
            for (auto& id : place.stock) arena.weapons.push_back(iid(id));
            for (auto& id : place.opponents) {
                const auto& who = p.characters[size_t(find_id(p.characters, id))];
                auto& one = arena.opponents.emplace_back(Arena::Opponent{pid(id), levels.at(id), std::count(arena.higher.begin(), arena.higher.end(), jid(who.class_id)) > 0, {}});
                for (size_t i = 0; i < one.growths.size(); ++i)
                    if (auto rate = who.own.growths.find(campaign::stat_names[i]); rate != who.own.growths.end()) one.growths[i] = rate->second;
            }
            result.arenas.push_back(std::move(arena));
        }
        const bool last = n + 1 == p.chapters.size();
        auto& script = result.files["Scripts/" + slot.script + ".cmb"] =
            chapter_script(p, c, slot, cues, forks, alone ? 0 : last ? ending_slot : slot_number(n + 1), n ? 0 : p.gold);
        if (script.empty()) return where + "too much dialogue for one chapter.";
    }
    if (!problem.empty()) return problem;

    if (auto why = read("Mess/e_common.m", file); !why.empty()) return why;
    for (auto& i : p.items)
        if (const int number = raises(i.effect))
            common["MH_" + iid(i.id)] = string("Raises the ") + std::array{"attack", "defense and resistance", "critical rate", "avoid"}[size_t(number - 1)] + " of an ally\nby 10 for one turn.";
    if (std::any_of(p.items.begin(), p.items.end(), [](auto& i) { return i.effect == "enrages"; })) common["MP_SHOCK"] = "Berserk"; // the status it borrows
    if (!messages(file, common, true)) return "Mess/e_common.m has an unknown layout.";
    result.files["Mess/e_common.m"] = file;
    result.files["Scripts/CFINAL.cmb"] = ending_script();
    // The ending shows each survivor with an epithet and a text. A campaign has no field for them yet:
    // both stay empty.
    if (auto why = read("Mess/e_epilogue.m", file); !why.empty()) return why;
    Messages epitaphs;
    for (auto& id : p.army) epitaphs["MEP_ALIVE_" + id] = epitaphs["MN" + pid(id)] = "";
    if (!messages(file, epitaphs, true)) return "Mess/e_epilogue.m has an unknown layout.";
    result.files["Mess/e_epilogue.m"] = file;
    result.files["FE10Epilogue.bin"] = epilogue(p.army);
    if (!portraits.empty()) {
        Image faces;
        for (string path : {"Face/facedata.bin", "Face/wide/facedata.bin"}) { // 4:3 and 16:9
            if (auto why = read(path, file); !why.empty()) return why;
            if (!faces.read(file) || !add_faces(faces, portraits, path.find("wide") != string::npos)) return path + " has an unknown layout.";
            result.files[path] = faces.write();
        }
    }
    if (auto why = add_music(p, slots, disc, art, result.files); !why.empty()) return why;
    if (!p.flags.empty()) {
        if (auto why = read("Scripts/startup.cmb", file); !why.empty()) return why;
        if (!add_flags(file, p.flags)) return "Scripts/startup.cmb has an unknown layout.";
        result.files["Scripts/startup.cmb"] = file;
    }
    for (auto& i : p.items) result.effects.push_back({iid(i.id), i.base, i.effect == "enrages" ? "IID_BERSERK" : i.effect == "warps" ? "IID_WARP" : i.base, raises(i.effect)});
    for (auto& i : p.items)
        if (i.magic || (!i.effect.empty() && i.effect != "drains" && !for_staff(i.effect))) result.weapons.push_back({iid(i.id), i.effect, i.magic});
    result.promotion.lines = campaign::own_promotions(p);
    result.promotion.by_item = p.promotion_by_item;
    for (auto& i : p.items) {
        if (i.classes.empty()) continue;
        result.promotion.items.emplace_back(iid(i.id), std::vector<string>{});
        for (auto& c : i.classes) result.promotion.items.back().second.push_back(jid(c));
    }
    for (auto& c : p.characters) if (!c.base.empty()) result.people.emplace_back(pid(c.id), c.base);
    for (auto& c : p.classes) {
        result.looks.push_back({jid(c.id), c.base});
        for (auto& [type, base] : c.looks) result.looks.push_back({jid(c.id), base, int(weapon_type(type))});
    }
    out = std::move(result);
    return {};
}
} // namespace fe10::editor::rd
