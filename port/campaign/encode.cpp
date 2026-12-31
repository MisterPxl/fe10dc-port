#include "project_io.hpp"
#include "fe10/json.hpp"

namespace fe10::campaign {
namespace {
using std::string;
using std::to_string;

// Keep one row per record, placement, dialogue or map row in source control.
// The shared JSON writer handles escaping, including multiline dialogue.
string quote(const string& s) {
    json::Value value;
    value.type = json::Value::Type::String;
    value.string = s;
    return json::dump(value);
}

template<class T, class F>
string list(const std::vector<T>& values, F render, bool lines = true) {
    if (values.empty()) return "[]";
    string result = lines ? "[\n    " : "[";
    for (size_t i = 0; i < values.size(); ++i) {
        if (i) result += lines ? ",\n    " : ", ";
        result += render(values[i]);
    }
    return result + (lines ? "\n  ]" : "]");
}

string ids(const std::vector<string>& values) {
    return list(values, quote, false);
}

string record(const Record& r) {
    return "{\"id\": " + quote(r.id) + ", \"name\": " + quote(r.name);
}

string position(Tile p) {
    return ", \"x\": " + to_string(p.x) + ", \"y\": " + to_string(p.y);
}

string optional(const char* field, const string& value) {
    return value.empty() ? "" : ", \"" + string(field) + "\": " + quote(value);
}

string one_or_list(const char* field, const std::vector<string>& values) {
    return values.size() < 2 ? optional(field, values.empty() ? "" : values[0]) : ", \"" + string(field) + "\": " + ids(values);
}

string frames(const char* field, const Frames& f) {
    return f.picture.empty() ? "" : ", \"" + string(field) + "\": {\"picture\": " + quote(f.picture) + ", \"x\": " + to_string(f.at.x) +
                                    ", \"y\": " + to_string(f.at.y) + "}";
}

string preset(const string& id) { return optional("radiant", id); }

// What a record changes in its copy, always in the same order.
string values(const Values& v) {
    string out;
    if (v.level) out += ", \"level\": " + to_string(v.level);
    auto group = [&](const char* field, const auto& known, const auto& from, auto render) {
        if (from.empty()) return;
        out += ", \"" + string(field) + "\": {";
        const char* separator = "";
        for (const char* name : known) {
            auto found = from.find(name);
            if (found == from.end()) continue;
            out += separator + quote(name) + ": " + render(found->second);
            separator = ", ";
        }
        out += "}";
    };
    auto number = [](int n) { return to_string(n); };
    group("stats", stat_names, v.stats, number);
    group("growths", stat_names, v.growths, number);
    group("caps", stat_names, v.caps, number);
    group("gains", stat_names, v.gains, number);
    if (v.sight) out += ", \"sight\": " + to_string(*v.sight);
    group("ranks", weapon_types, v.ranks, quote);
    if (v.skills) out += ", \"skills\": " + ids(*v.skills);
    for (const char* name : weapon_numbers)
        if (auto found = v.weapon.find(name); found != v.weapon.end())
            out += ", \"" + string(name) + "\": " + to_string(found->second);
    return out + optional("rank", v.rank);
}

string looks(const std::map<string, string>& by_type) {
    string out;
    for (const char* type : weapon_types)
        if (auto found = by_type.find(type); found != by_type.end())
            out += (out.empty() ? ", \"looks\": {" : ", ") + quote(type) + ": " + quote(found->second);
    return out.empty() ? out : out + "}";
}

string walks(const std::vector<Walk>& all) {
    string out;
    for (auto& w : all)
        out += (out.empty() ? ", \"walk\": [" : ", ") + string("{\"unit\": ") + quote(w.unit) + position(w.to) + (w.leave ? ", \"leave\": true" : "") + "}";
    return out.empty() ? out : out + "]";
}

string on_map(const Dialogue& e) {
    string out;
    if (e.view) out += ", \"view\": {\"x\": " + to_string(e.view->at.x) + ", \"y\": " + to_string(e.view->at.y) + ", \"height\": " + to_string(e.view->height) + "}";
    if (e.marks) out += ", \"marks\": " + list(*e.marks, [](const Mark& m) {
        return "{\"x\": " + to_string(m.at.x) + ", \"y\": " + to_string(m.at.y) + ", \"color\": " + quote(m.color) + "}";
    }, false);
    if (e.route) out += ", \"route\": {\"points\": " + list(e.route->points, [](const Tile& at) {
        return "{\"x\": " + to_string(at.x) + ", \"y\": " + to_string(at.y) + "}";
    }, false) + ", \"color\": " + quote(e.route->color) + "}";
    return out;
}

string chapter(const Chapter& c) {
    string win = "{\"kind\": \"rout\"";
    if (c.reach)
        win = "{\"kind\": " + quote(c.reach->kind) + ", \"unit\": " + quote(c.reach->unit) + position(c.reach->target);
    else if (!c.boss.empty()) win = "{\"kind\": \"boss\", \"unit\": " + quote(c.boss);
    else if (c.survive) win = "{\"kind\": \"survive\", \"turns\": " + to_string(c.survive);
    if (!c.sets.empty()) win += ", \"set\": " + ids(c.sets);
    win += optional("item", c.prize);
    win += "}";
    string scene;
    if (c.radiant)
        scene = ",\n  \"radiant\": {\"map\": " + quote(c.radiant->map) + position(c.radiant->origin) + "}";
    return "{\n  \"name\": " + quote(c.name) + scene +
           (c.music.empty() ? "" : ",\n  \"music\": " + quote(c.music)) +
           (c.fog ? ",\n  \"fog\": {\"turn\": " + to_string(c.fog) + "}" : "") +
           (c.preparations ? ",\n  \"preparations\": true" : "") +
           ",\n  \"map\": " + list(c.map, ids) +
           (c.heights.empty() ? "" : ",\n  \"heights\": " + list(c.heights, [](const std::vector<int>& row) {
               string out = "[";
               for (size_t i = 0; i < row.size(); ++i) out += (i ? ", " : "") + to_string(row[i]);
               return out + "]";
           })) +
           (c.props.empty() ? "" : ",\n  \"props\": " + list(c.props, [](const Prop& p) {
               return "{\"model\": " + quote(p.model) + position(p.position) +
                      (p.turn ? ", \"turn\": " + to_string(p.turn) : "") +
                      (p.closed ? *p.closed ? ", \"closed\": true" : ", \"closed\": false" : "") + "}";
           })) +
           ",\n  \"units\": " + list(c.units, [](const Unit& u) {
               // A free place has no character; only a unit that joins brings items (format 2).
               const bool items = u.deploy.empty() || u.deploy == "join" || !u.items.empty();
               return "{\"id\": " + quote(u.id) + optional("character", u.character) +
                      ", \"side\": " + quote(u.side) + optional("deploy", u.deploy) + position(u.position) +
                      (items ? ", \"items\": " + ids(u.items) : "") + optional("drop", u.drop) + optional("ai", u.ai) +
                      (u.to ? ", \"to\": {\"x\": " + to_string(u.to->x) + ", \"y\": " + to_string(u.to->y) + "}" : "") +
                      (u.turn ? ", \"turn\": " + to_string(u.turn) : "") + (u.enemy_phase ? ", \"phase\": \"enemy\"" : "") + optional("if", u.flag) + optional("unless", u.unless) +
                      (u.counted.of.empty() ? "" : ", \"flags\": {\"of\": " + ids(u.counted.of) + (u.counted.most >= 0 ? ", \"most\": " + to_string(u.counted.most) : ", \"least\": " + to_string(u.counted.least)) + "}") + "}";
           }) +
           ",\n  \"victory\": " + win +
           ",\n  \"defeat\": {\"kind\": \"unit_lost\", \"unit\": " + quote(c.lose_if_lost) +
           (c.also_lost.empty() ? "" : ", \"others\": " + ids(c.also_lost)) +
           (c.limit ? ", \"turns\": " + to_string(c.limit) : "") + "}" +
           ",\n  \"events\": " + list(c.events, [](const Dialogue& e) {
               return "{\"on\": " + quote(e.trigger) + optional("background", e.background) + optional("illustration", e.illustration) + optional("map", e.map) + optional("music", e.music) + optional("speaker", e.speaker) +
                      optional("text", e.text) + optional("if", e.flag) + optional("unless", e.unless) + optional("side", e.side) + optional("mood", e.mood) +
                      optional("eyes", e.eyes) + (e.leave ? ", \"leave\": true" : "") + walks(e.walks) + on_map(e) + "}";
           }) +
           (c.moments.empty() ? "" : ",\n  \"moments\": " + list(c.moments, [](const Moment& m) {
               return "{\"id\": " + quote(m.id) + ", \"on\": " + quote(m.kind) + (m.turn ? ", \"turn\": " + to_string(m.turn) : "") +
                      (m.kind == "area" ? position(m.position) + ", \"width\": " + to_string(m.width) + ", \"height\": " + to_string(m.height) : "") +
                      optional("unit", m.unit) + optional("with", m.with) + (m.joins ? ", \"joins\": true" : "") +
                      (m.also.empty() ? "" : ", \"also\": " + ids(m.also)) +
                      (m.sets.empty() ? "" : ", \"set\": " + ids(m.sets)) +
                      optional("item", m.item) + (m.chance ? ", \"chance\": " + to_string(m.chance) : "") +
                      (m.opens.empty() ? "" : ", \"opens\": " + list(m.opens, [](Tile t) { return "{\"x\": " + to_string(t.x) + ", \"y\": " + to_string(t.y) + "}"; }, false)) + "}";
           })) +
           (c.places.empty() ? "" : ",\n  \"places\": " + list(c.places, [](const Place& p) {
               return "{\"kind\": " + quote(p.kind) + position(p.position) + optional("speaker", p.speaker) +
                      optional("text", p.text) + optional("item", p.item) + (p.gold ? ", \"gold\": " + to_string(p.gold) : "") + optional("unit", p.unit) +
                      (p.stock.empty() ? "" : ", \"items\": " + ids(p.stock)) + (p.opponents.empty() ? "" : ", \"opponents\": " + ids(p.opponents)) + optional("needs", p.needs) + (p.hp ? ", \"hp\": " + to_string(p.hp) : "") +
                      (p.fells() ? ", \"to\": {\"x\": " + to_string(p.to.x) + ", \"y\": " + to_string(p.to.y) + "}" + optional("terrain", p.terrain) : "") +
                      (p.turn ? ", \"turn\": " + to_string(p.turn) : "") + (p.sealed ? ", \"sealed\": true" : "") +
                      (p.destroyable ? ", \"destroyable\": true" : "") +
                      (p.later && !p.unit.empty() ? ", \"later\": true" : "") +
                      (p.sets.empty() ? "" : ", \"set\": " + ids(p.sets)) + "}";
           })) +
           (c.next.empty() ? "" : ",\n  \"next\": " + list(c.next, [](const Way& w) {
               return (w.to.empty() ? "{\"end\": true" : "{\"to\": " + quote(w.to)) + optional("if", w.flag) + optional("unless", w.unless) +
                      (w.flags.empty() ? "" : ", \"flags\": {\"of\": " + ids(w.flags) + ", \"most\": " + to_string(w.most) + "}") +
                      (w.turns ? ", \"turns\": " + to_string(w.turns) : "") +
                      (w.levels.empty() ? "" : ", \"levels\": {\"of\": " + ids(w.levels) + ", \"least\": " + to_string(w.least) + "}") +
                      (w.gained.empty() ? "" : ", \"gained\": {\"of\": " + ids(w.gained) + ", \"above\": " + ids(w.above) + "}") +
                      (w.ask.empty() ? "" : ", \"ask\": {\"text\": " + quote(w.ask) + optional("yes", w.yes == "Yes" ? "" : w.yes) + optional("no", w.no == "No" ? "" : w.no) + "}") + "}";
           })) +
           (c.departs.empty() ? "" : ",\n  \"depart\": " + ids(c.departs)) + "\n}\n";
}
} // namespace

string rules_manifest(const Project& p) {
    return "{\"id\": " + quote(p.id) + ", \"name\": " + quote(p.name) + ", \"version\": \"" + to_string(p.revision) +
           "\", \"default\": true, \"runtime\": \"fe10.luau@1\"}\n";
}

Documents encode(const Project& p) {
    Documents docs;
    string manifest = "{\n  \"format\": " + to_string(p.format) + ",\n  \"id\": " + quote(p.id) +
                      ",\n  \"name\": " + quote(p.name) +
                      ",\n  \"revision\": " + to_string(p.revision) +
                      ",\n  \"chapters\": " + list(p.chapters, [](const Chapter& c) { return quote(c.id); }, false);
    if (!p.army.empty()) manifest += ",\n  \"army\": " + ids(p.army);
    if (p.gold) manifest += ",\n  \"gold\": " + to_string(p.gold);
    if (p.promotion_by_item) manifest += ",\n  \"promotion\": \"items\"";
    if (!p.flags.empty()) manifest += ",\n  \"flags\": " + ids(p.flags);
    if (!p.overlays.empty()) manifest += ",\n  \"overlays\": " + ids(p.overlays);
    if (!p.modules.empty())
        manifest += ",\n  \"rules\": {\n    \"runtime\": \"fe10.luau@1\",\n    \"modules\": " + ids(p.modules) + "\n  }";
    docs["campaign.json"] = manifest + "\n}\n";
    docs["database.json"] =
        "{\n  \"classes\": " + list(p.classes, [](const Class& c) {
            return record(c) + ", \"move\": " + to_string(c.move) + preset(c.radiant) + optional("base", c.base) + values(c.own) + looks(c.looks) + optional("promotes", c.promotes) + "}";
        }) +
        ",\n  \"characters\": " + list(p.characters, [](const Character& c) {
            return record(c) + ", \"class\": " + quote(c.class_id) + ", \"hp\": " + to_string(c.hp) +
                   optional("base", c.base) + optional("portrait", c.portrait) + one_or_list("model", c.models) + frames("mouth", c.mouth) + frames("eyes", c.eyes) + values(c.own) + "}";
        }) +
        ",\n  \"items\": " + list(p.items, [](const Item& i) {
            return record(i) + ", \"uses\": " + to_string(i.uses) + preset(i.radiant) +
                   optional("base", i.base) + optional("icon", i.icon) + (i.price ? ", \"price\": " + to_string(*i.price) : "") + values(i.own) + optional("only", i.only) +
                   (i.effective.empty() ? "" : ", \"effective\": " + ids(i.effective)) + (i.reaver ? ", \"reaver\": true" : "") + (i.magic ? ", \"magic\": true" : "") + optional("effect", i.effect) +
                   (i.classes.empty() ? "" : ", \"classes\": " + ids(i.classes)) + "}";
        }) +
        ",\n  \"terrain\": " + list(p.terrain, [](const Terrain& t) {
            string own;
            for (const char* name : terrain_numbers)
                if (auto found = t.own.find(name); found != t.own.end())
                    own += ", \"" + string(name) + "\": " + to_string(found->second);
            string costs;
            for (const char* name : terrain_walkers)
                if (auto found = t.costs.find(name); found != t.costs.end())
                    costs += (costs.empty() ? "" : ", ") + quote(name) + ": " + to_string(found->second);
            if (!costs.empty()) own += ", \"costs\": {" + costs + "}";
            return record(t) + preset(t.radiant) + own + optional("fight", t.fight) + optional("look", t.look) + "}";
        }) + "\n}\n";
    for (const auto& c : p.chapters) docs["chapters/" + c.id + ".json"] = chapter(c);
    return docs;
}
} // namespace fe10::campaign
