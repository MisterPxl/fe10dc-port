#include "project_io.hpp"
#include "fe10/json.hpp"
#include "fe10/vfs.hpp"
#include "../mods/service_util.hpp"

#include <algorithm>
#include <array>
#include <iterator>
#include <map>
#include <set>
#include <string_view>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace fe10::campaign {
namespace {
namespace fs = std::filesystem;
using json::Value;
using Ids = std::set<std::string>;
using Keys = std::vector<std::string_view>;

// A cursor into one JSON document. Preserve the first failure and never substitute
// a default for a missing required field in a successfully loaded project.
struct Field {
    const Value& value;
    std::string path;
    std::string& error;

    void fail(const std::string& reason) const {
        if (error.empty()) error = path + ": " + reason;
    }

    void object(const Keys& required, const Keys& optional = {}) const {
        if (!value.is_object()) return fail("expected an object");
        Ids seen;
        for (const auto& member : value.object) {
            const auto& key = member.first;
            if (std::find(required.begin(), required.end(), key) == required.end() &&
                std::find(optional.begin(), optional.end(), key) == optional.end())
                return fail("unknown field " + (key.size() > 64 || key.find('\0') != std::string::npos ||
                                               script::util::has_control(key.c_str()) ? "(invalid key)" : key));
            if (!seen.insert(key).second) return fail("duplicate field " + key);
        }
        for (auto key : required)
            if (!value.find(key)) return fail("missing field " + std::string(key));
    }

    Field operator[](const char* name) const {
        static const Value missing;
        const auto* child = value.find(name);
        return {child ? *child : missing, path + "/" + name, error};
    }

    template<class F>
    void each(F visit) const {
        if (!value.is_array()) return fail("expected an array");
        for (size_t i = 0; i < value.array.size() && error.empty(); ++i)
            visit(Field{value.array[i], path + "/" + std::to_string(i), error});
    }

    int number(int minimum = 0) const {
        const double n = value.number;
        if (!value.is_number() || n < minimum || n > 2147483647 || std::floor(n) != n) {
            fail("expected an integer in " + std::to_string(minimum) + "..2147483647");
            return 0;
        }
        return static_cast<int>(n);
    }

    std::string text() const {
        const auto& s = value.string;
        if (!value.is_string() || s.find_first_not_of(" \r\n\t") == std::string::npos ||
            s.find('\0') != std::string::npos) {
            fail("expected non-blank text without NUL");
            return {};
        }
        return s;
    }

    std::string choice(const Keys& allowed) const {
        auto s = text();
        if (std::find(allowed.begin(), allowed.end(), s) == allowed.end()) {
            std::string message = "expected one of";
            for (auto key : allowed) message += " " + std::string(key);
            fail(message);
        }
        return s;
    }

    bool boolean() const {
        if (!value.is_bool()) fail("expected true or false");
        return value.boolean;
    }

    std::string id() const {
        auto s = text();
        if (s.empty() || s[0] < 'a' || s[0] > 'z' ||
            s.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-") != std::string::npos ||
            !script::util::file_name(s.c_str()) || s == "lpt0" || s == "com0")
            fail("expected a portable lowercase ID, 1..64 characters");
        return s;
    }

    std::string define(Ids& ids) const {
        auto s = id();
        if (!ids.insert(s).second) fail("duplicate ID " + s);
        return s;
    }

    // The ID of a record on the player's disc. Its existence is checked when building.
    std::string disc(const char* prefix) const {
        auto s = text();
        if (s.size() > 64 || s.rfind(prefix, 0) != 0 || s.size() == std::string_view(prefix).size() ||
            s.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_/") != std::string::npos)
            fail("expected a disc record such as " + std::string(prefix) + "NAME");
        return s;
    }

    std::string ref(const Ids& ids, const char* kind) const {
        auto s = id();
        if (!ids.count(s)) fail(std::string("unknown ") + kind + " " + s);
        return s;
    }
};

} // namespace

std::vector<size_t> earlier(const Project& p, size_t chapter) {
    std::vector<bool> leads(p.chapters.size());
    std::vector<size_t> out;
    for (size_t i = chapter; i--;) {
        auto there = [&](size_t to) { return to == chapter || (to > i && to < chapter && leads[to]); };
        bool any = p.chapters[i].goes_on() && there(i + 1);
        for (auto& way : p.chapters[i].next)
            for (size_t to = i + 1; to <= chapter; ++to) any |= p.chapters[to].id == way.to && there(to);
        if ((leads[i] = any)) out.insert(out.begin(), i);
    }
    return out;
}

std::vector<int> shown_numbers(const Project& p) {
    std::vector<int> out(p.chapters.size(), 1);
    for (size_t i = 0; i < p.chapters.size(); ++i) {
        auto next = [&](size_t to) { out[to] = std::max(out[to], out[i] + 1); };
        if (p.chapters[i].goes_on() && i + 1 < p.chapters.size()) next(i + 1);
        for (auto& way : p.chapters[i].next)
            for (size_t to = i + 1; to < p.chapters.size(); ++to) if (p.chapters[to].id == way.to) next(to);
    }
    return out;
}

bool own_promotions(const Project& project) {
    return std::any_of(project.classes.begin(), project.classes.end(), [](auto& c) { return !c.promotes.empty(); });
}
bool promotes_units(const Item& item) {
    return std::find(std::begin(promotion_items), std::end(promotion_items), item.base) != std::end(promotion_items);
}

bool portable_path(const std::string& path) {
    if (path.empty() || path.size() > 240 || path.back() == '/') return false;
    size_t start = 0;
    while (start < path.size()) {
        const auto end = path.find('/', start);
        const auto part = path.substr(start, end - start);
        if (!script::util::file_name(part.c_str())) return false;
        const auto stem = vfs::key(part.substr(0, part.find('.')));
        if (stem == "com0" || stem == "lpt0") return false;
        if (end == std::string::npos) break;
        start = end + 1;
    }
    return true;
}

namespace {
struct Source {
    const fs::path& root;
    std::string& error;
    const Documents* edits;
    Documents* snapshot;
    size_t remaining = 32u << 20; // total JSON bytes
    std::map<fs::path, std::set<fs::path>> children{};

    // Resolve only fixed or checked relative names. Exact spelling also matters on
    // case-insensitive hosts, as the same project has to load on other filesystems.
    bool regular(const std::string& name) {
        fs::path path = root;
        std::error_code ec;
        for (const auto& part : fs::path(name)) {
            auto [dir, first] = children.try_emplace(path);
            if (first) {
                for (fs::directory_iterator it(path, ec), end; !ec && it != end; it.increment(ec))
                    dir->second.insert(it->path().filename());
                if (ec) return false;
            }
            if (!dir->second.count(part)) return false;
            path /= part;
            if (fs::is_symlink(fs::symlink_status(path, ec)) || ec) return false;
#ifdef _WIN32
            const auto attrs = GetFileAttributesW(path.c_str());
            if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & FILE_ATTRIBUTE_REPARSE_POINT)) return false;
#endif
        }
        return fs::is_regular_file(path, ec) && !ec;
    }

    template<class F>
    bool document(const std::string& name, F read) {
        const size_t limit = std::min<size_t>(remaining, 2u << 20);
        std::string bytes;
        if (edits) {
            auto it = edits->find(name);
            if (it == edits->end() || it->second.size() > limit) {
                error = name + ": missing or over the JSON size limit";
                return false;
            }
            bytes = it->second;
        } else {
            if (!regular(name)) {
                error = name + ": expected a regular file with exact spelling and no links";
                return false;
            }
            std::vector<uint8_t> data;
            if (!script::util::read_file(root / name, limit, data)) {
                error = name + ": unreadable or over the JSON size limit";
                return false;
            }
            bytes.assign(data.begin(), data.end());
        }
        remaining -= bytes.size();
        auto doc = json::parse(bytes, &error, json::NumberSyntax::IntegerOnly);
        if (snapshot) snapshot->emplace(name, std::move(bytes));
        if (!doc) {
            error = name + ": " + error;
            return false;
        }
        read(Field{*doc, name + "#", error});
        return error.empty();
    }

    void assets(Field list, const std::string& folder, std::vector<std::string>& paths, bool rules) {
        Ids seen;
        list.each([&](Field entry) {
            auto path = entry.text();
            if (!portable_path(path)) return entry.fail("expected a portable relative path");
            if (rules && (path.size() <= 5 || path.compare(path.size() - 5, 5, ".luau") != 0))
                return entry.fail("expected a .luau module");
            if (!seen.insert(vfs::key(path)).second) return entry.fail("duplicate path " + path);
            if (!regular(folder + path)) return entry.fail("missing, mis-cased or linked file " + folder + path);
            if (rules) {
                std::error_code ec;
                if (fs::file_size(root / (folder + path), ec) > (4u << 20) || ec)
                    return entry.fail("unreadable module or larger than the 4 MiB Luau limit");
            }
            paths.push_back(path);
        });
    }
};

struct Catalog {
    Ids classes, characters, items, terrain;
    // Format 2. The army is followed in play order: who joined so far, who may have died since, and who may have been left behind.
    int format = 1;
    struct Story { Ids joined, mortal, missable, left; };
    Ids army, flags, later; // `later`: the chapters after this one
    Ids joined, mortal, missable, left; // `left`: the army, for good

    Story story() const { return {joined, mortal, missable, left}; }
    void follow(const Story& from) { joined = from.joined, mortal = from.mortal, missable = from.missable, left = from.left; }
    // Another way leads to the same chapter. Whoever joins on one of them only may be missing.
    static void meet(std::optional<Story>& at, const Story& other) {
        if (!at) { at = other; return; }
        auto one_way = [&](const Ids& a, const Ids& b) {
            for (auto& who : a) if (!b.count(who)) at->missable.insert(who), at->mortal.insert(who);
        };
        const auto here = at->joined;
        one_way(here, other.joined);
        one_way(other.joined, here);
        at->joined.insert(other.joined.begin(), other.joined.end());
        at->mortal.insert(other.mortal.begin(), other.mortal.end());
        at->missable.insert(other.missable.begin(), other.missable.end());
        at->left.insert(other.left.begin(), other.left.end());
    }

    void ways(Field list, std::vector<Way>& out) {
        list.each([&](Field w) {
            const bool ends = w.value.find("end");
            w.object({ends ? "end" : "to"}, {"if", "unless", "flags", "turns", "levels", "gained", "ask"});
            if (!out.empty() && out.back().sure()) return w.fail("the way before it has no condition, so nobody would take this one");
            auto& way = out.emplace_back();
            if (!ends) way.to = w["to"].ref(later, "later chapter");
            else if (!w["end"].boolean()) w["end"].fail("expected true, or the field to");
            if (w.value.find("if")) way.flag = w["if"].ref(flags, "flag");
            if (w.value.find("unless")) way.unless = w["unless"].ref(flags, "flag");
            if (!way.unless.empty() && way.unless == way.flag) w["unless"].fail("the same flag as if: nobody would take this way");
            Ids seen;
            if (w.value.find("flags")) {
                auto count = w["flags"];
                count.object({"of", "most"});
                count["of"].each([&](Field f) {
                    way.flags.push_back(f.ref(flags, "flag"));
                    if (!seen.insert(way.flags.back()).second) f.fail("duplicate flag");
                });
                way.most = count["most"].number();
                if (size_t(way.most) >= way.flags.size()) count["most"].fail("expected less than the number of flags: otherwise the way has no condition here");
                seen.clear();
            }
            if (w.value.find("turns")) way.turns = w["turns"].number(1);
            auto people = [&](Field from, std::vector<std::string>& to) {
                from.each([&](Field who) {
                    to.push_back(who.ref(army, "character of the army"));
                    if (!seen.insert(to.back()).second) who.fail("duplicate character");
                });
                if (to.empty()) from.fail("expected at least one character");
            };
            if (w.value.find("levels")) {
                auto sum = w["levels"];
                sum.object({"of", "least"});
                people(sum["of"], way.levels);
                way.least = sum["least"].number(1);
            }
            seen.clear();
            if (w.value.find("gained")) {
                auto more = w["gained"];
                more.object({"of", "above"});
                people(more["of"], way.gained);
                people(more["above"], way.above);
            }
            if (w.value.find("ask")) {
                auto ask = w["ask"];
                ask.object({"text"}, {"yes", "no"});
                way.ask = ask["text"].text();
                way.yes = ask.value.find("yes") ? ask["yes"].text() : "Yes";
                way.no = ask.value.find("no") ? ask["no"].text() : "No";
            }
        });
        if (out.empty()) list.fail("expected at least one way");
    }

    // The fields that change something in the copied record. Which ones exist is up to the caller.
    static void values(Field record, Values& out) {
        auto numbers = [&](const char* name, Keys known, std::map<std::string, int>& to) {
            if (!record.value.find(name)) return;
            auto group = record[name];
            group.object({}, known);
            for (auto key : known)
                if (group.value.find(key)) to[std::string(key)] = group[std::string(key).c_str()].number();
        };
        const Keys grown(stat_names, stat_names + grown_stats), ranks(std::begin(weapon_ranks), std::end(weapon_ranks));
        if (record.value.find("level")) out.level = record["level"].number(1);
        numbers("stats", Keys(stat_names + 1, std::end(stat_names)), out.stats);
        numbers("growths", grown, out.growths);
        numbers("caps", grown, out.caps);
        numbers("gains", grown, out.gains);
        if (record.value.find("sight")) {
            out.sight = record["sight"].number();
            if (*out.sight > farthest_sight) record["sight"].fail("expected an integer in 0.." + std::to_string(farthest_sight));
        }
        if (record.value.find("ranks")) {
            auto group = record["ranks"];
            const Keys types(std::begin(weapon_types), std::end(weapon_types));
            group.object({}, types);
            if (group.value.object.empty()) group.fail("expected at least one weapon type");
            for (auto type : types)
                if (group.value.find(type)) out.ranks[std::string(type)] = group[std::string(type).c_str()].choice(ranks);
        }
        if (record.value.find("skills")) {
            out.skills.emplace();
            Ids seen;
            record["skills"].each([&](Field skill) {
                out.skills->push_back(skill.disc("SID_"));
                if (!seen.insert(out.skills->back()).second) skill.fail("duplicate skill");
            });
        }
        for (auto name : weapon_numbers)
            if (record.value.find(name)) out.weapon[name] = record[name].number();
        if (record.value.find("rank")) out.rank = record["rank"].choice(ranks);
    }

    void database(Field db, Project& project) {
        db.object({"classes", "characters", "items", "terrain"});
        const bool v2 = project.format == 2;
        auto fields = [&](Keys own, const Keys& old) { // optional ones, by format
            own.push_back("base");
            return v2 ? own : old;
        };
        auto base = [&](Field record, const char* prefix, std::string& out) {
            if (record.value.find("base")) out = record["base"].disc(prefix);
        };
        auto file = [&](Field field, std::string& out, const std::string& ending, const char* what) {
            out = field.text();
            if (!portable_path(out) || out.size() <= ending.size() || out.compare(out.size() - ending.size(), ending.size(), ending) != 0)
                field.fail("expected a portable relative path to a " + ending + " " + what);
        };
        auto stored = [&](Field record, const char* name, std::string& out, const std::string& ending, const char* what) {
            if (record.value.find(name)) file(record[name], out, ending, what);
        };
        auto picture = [&](Field record, const char* name, std::string& out) { stored(record, name, out, ".png", "picture"); };
        db["classes"].each([&](Field c) {
            c.object({"id", "name", "move"}, fields({"caps", "gains", "sight", "ranks", "skills", "looks", "promotes"}, {"radiant", "base"}));
            project.classes.push_back({{c["id"].define(classes), c["name"].text()}, c["move"].number()});
            if (c.value.find("radiant")) project.classes.back().radiant = c["radiant"].id();
            base(c, "JID_", project.classes.back().base);
            values(c, project.classes.back().own);
            if (c.value.find("promotes")) project.classes.back().promotes = c["promotes"].id();
            if (!c.value.find("looks")) return;
            auto looks = c["looks"];
            looks.object({}, Keys(std::begin(weapon_types), std::end(weapon_types)));
            if (looks.value.object.empty()) looks.fail("expected at least one weapon type");
            for (const std::string type : weapon_types) {
                if (!looks.value.find(type)) continue;
                project.classes.back().looks[type] = looks[type.c_str()].disc("JID_");
                if (!project.classes.back().own.ranks.count(type)) looks[type.c_str()].fail("needs a highest rank in ranks");
            }
        });
        size_t position = 0;
        db["classes"].each([&](Field c) { // any class can come after any other
            if (position >= project.classes.size() || project.classes[position++].promotes.empty()) return;
            if (c["promotes"].ref(classes, "class") == project.classes[position - 1].id) c["promotes"].fail("expected another class");
        });
        db["characters"].each([&](Field c) {
            c.object({"id", "name", "class", "hp"}, fields({"level", "stats", "growths", "ranks", "skills", "portrait", "mouth", "eyes", "model"}, {"base"}));
            project.characters.push_back({{c["id"].define(characters), c["name"].text()},
                                          c["class"].ref(classes, "class"), c["hp"].number(1)});
            base(c, "PID_", project.characters.back().base);
            values(c, project.characters.back().own);
            auto& last = project.characters.back();
            picture(c, "portrait", last.portrait);
            if (c.value.find("model")) { // one recipe, or a list of them
                auto model = c["model"];
                auto recipe = [&](Field one) {
                    last.models.emplace_back();
                    file(one, last.models.back(), ".model", "recipe");
                };
                if (!model.value.is_array()) recipe(model);
                else if (model.value.array.empty() || model.value.array.size() > 8) model.fail("expected 1..8 recipes");
                else model.each(recipe);
            }
            for (auto [name, frames] : {std::pair{"mouth", &last.mouth}, {"eyes", &last.eyes}}) {
                if (!c.value.find(name)) continue;
                auto part = c[name];
                part.object({"picture", "x", "y"});
                picture(part, "picture", frames->picture);
                frames->at = {part["x"].number(), part["y"].number()};
                if (last.portrait.empty()) part.fail("needs a portrait");
            }
        });
        db["items"].each([&](Field i) {
            i.object({"id", "name", "uses"}, fields({"might", "hit", "crit", "weight", "rank", "icon", "price", "only", "effective", "reaver", "magic", "effect", "classes"}, {"radiant", "base"}));
            project.items.push_back({{i["id"].define(items), i["name"].text()}, i["uses"].number(1)});
            if (i.value.find("radiant")) project.items.back().radiant = i["radiant"].id();
            base(i, "IID_", project.items.back().base);
            values(i, project.items.back().own);
            auto& last = project.items.back();
            picture(i, "icon", last.icon);
            if (i.value.find("price")) {
                last.price = i["price"].number();
                if (!last.uses) return; // refused already
                if (*last.price % last.uses) i["price"].fail("the game counts a price for each use: expected a multiple of " + std::to_string(last.uses));
                else if (*last.price / last.uses > highest_price) i["price"].fail("expected at most " + std::to_string(highest_price) + " for each use");
            }
            if (i.value.find("only")) last.only = i["only"].ref(characters, "character");
            if (i.value.find("effective")) {
                Ids seen;
                i["effective"].each([&](Field kind) {
                    last.effective.push_back(kind.choice(Keys(std::begin(effective_kinds), std::end(effective_kinds))));
                    if (!seen.insert(last.effective.back()).second) kind.fail("duplicate kind");
                });
                if (seen.empty()) i["effective"].fail("expected at least one kind");
            }
            if (i.value.find("reaver")) {
                last.reaver = i["reaver"].boolean();
                if (!last.reaver) i["reaver"].fail("expected true, or no such field");
            }
            if (i.value.find("magic")) {
                last.magic = i["magic"].boolean();
                if (!last.magic) i["magic"].fail("expected true, or no such field");
            }
            if (i.value.find("effect")) last.effect = i["effect"].choice(Keys(std::begin(weapon_effects), std::end(weapon_effects)));
            if (i.value.find("classes")) {
                Ids seen;
                i["classes"].each([&](Field role) {
                    last.classes.push_back(role.ref(classes, "class"));
                    if (!seen.insert(last.classes.back()).second) return role.fail("duplicate class");
                    const auto found = std::find_if(project.classes.begin(), project.classes.end(), [&](auto& c) { return c.id == last.classes.back(); });
                    if (found != project.classes.end() && found->promotes.empty()) role.fail(found->id + " needs the field promotes");
                });
                if (seen.empty()) i["classes"].fail("expected at least one class");
                if (!promotes_units(last)) i["classes"].fail("only an item that promotes has classes: its base is IID_MASTERPROOF, IID_MASTERCROWN or IID_HOLYCROWN");
            }
        });
        db["terrain"].each([&](Field t) {
            t.object({"id", "name"}, v2 ? Keys{"radiant", "avoid", "def", "res", "heal", "costs", "fight", "look"} : Keys{"radiant", "look"});
            project.terrain.push_back({{t["id"].define(terrain), t["name"].text()}});
            auto& last = project.terrain.back();
            if (t.value.find("radiant")) last.radiant = t["radiant"].id();
            for (auto name : terrain_numbers) {
                if (!t.value.find(name)) continue;
                last.own[name] = t[name].number();
                if (last.radiant.empty()) t[name].fail("needs a radiant terrain to change");
            }
            if (t.value.find("costs")) {
                auto costs = t["costs"];
                costs.object({}, Keys(std::begin(terrain_walkers), std::end(terrain_walkers)));
                for (auto name : terrain_walkers) if (costs.value.find(name)) last.costs[name] = costs[name].number();
                if (last.costs.empty()) costs.fail("expected at least one cost");
                if (last.radiant.empty()) costs.fail("needs a radiant terrain to change");
            }
            if (t.value.find("fight")) {
                last.fight = t["fight"].choice(Keys(std::begin(terrain_fights), std::end(terrain_fights)));
                if (last.radiant.empty()) t["fight"].fail("needs a radiant terrain to change");
            }
            if (t.value.find("look")) {
                last.look = t["look"].choice(Keys(std::begin(terrain_looks), std::end(terrain_looks)));
                if (last.radiant.empty()) t["look"].fail("needs a radiant terrain to change");
            }
        });
    }

    // One unit of format 2. Returns false for a free place, which names nobody.
    bool deployment(Field u, Unit& unit, Ids& placed) const {
        if (!u.value.is_object()) return u.fail("expected an object"), false;
        const auto side = u["side"].choice({"player", "enemy", "ally", "other"});
        if (u.value.find("phase")) {
            if (side == "player") u["phase"].fail("a player unit arrives in the player's phase");
            u["phase"].choice({"enemy"});
            if (!u.value.find("turn")) u.fail("missing field turn");
            unit.enemy_phase = true;
        }
        if (u.value.find("turn")) {
            unit.turn = u["turn"].number();
            const int first = unit.enemy_phase ? 1 : 2;
            if (unit.turn < first || unit.turn > 99) u["turn"].fail("expected an integer in " + std::to_string(first) + "..99");
        }
        const bool coming = side != "player" || (u.value.find("deploy") && u.value.find("deploy")->is_string() && u.value.find("deploy")->string == "join");
        if (coming) {
            if (u.value.find("if")) unit.flag = u["if"].ref(flags, "flag");
            if (u.value.find("unless")) unit.unless = u["unless"].ref(flags, "flag");
            if (u.value.find("flags")) {
                auto count = u["flags"];
                const bool most = count.value.is_object() && count.value.find("most");
                count.object({"of", most ? "most" : "least"});
                Ids seen;
                count["of"].each([&](Field f) {
                    unit.counted.of.push_back(f.ref(flags, "flag"));
                    if (!seen.insert(unit.counted.of.back()).second) f.fail("duplicate flag");
                });
                const int all = int(unit.counted.of.size());
                if (!all) count["of"].fail("expected at least one flag");
                if (most) {
                    unit.counted.most = count["most"].number();
                    if (unit.counted.most >= all) count["most"].fail("expected less than the number of flags: otherwise there is no condition");
                } else {
                    unit.counted.least = count["least"].number(1);
                    if (unit.counted.least > all) count["least"].fail("expected no more than the number of flags: this unit would never come");
                }
            }
            if (unit.sometimes() && !unit.turn) u.fail("missing field turn");
            if (!unit.unless.empty() && unit.unless == unit.flag) u["unless"].fail("the same flag as if: this unit would never come");
        }
        if (side != "player") {
            u.object({"id", "character", "side", "x", "y", "items"}, {"ai", "to", "turn", "phase", "if", "unless", "flags", "drop"});
            if (u.value.find("ai")) unit.ai = u["ai"].choice(Keys(std::begin(unit_ai), std::end(unit_ai)));
            if (unit.ai == "walk" && !u.value.find("to")) u.fail("missing field to");
            if (unit.ai != "walk" && u.value.find("to")) u["to"].fail("only the ai walk goes to a tile");
            u["character"].ref(characters, "character"); // one of the army must join in a talk: see turncoats
            return true;
        }
        if (u.value.find("ai")) u["ai"].fail("a player unit has none");
        u.object({"id", "side", "deploy", "x", "y"}, {"character", "items", "turn", "if", "unless", "flags"});
        unit.deploy = u["deploy"].choice({"join", "forced", "free"});
        if (unit.deploy == "free") {
            u.object({"id", "side", "deploy", "x", "y"}, {"turn"});
            return false;
        }
        const bool joins = unit.deploy == "join";
        if (joins) u.object({"id", "character", "side", "deploy", "x", "y", "items"}, {"turn", "if", "unless", "flags"});
        else u.object({"id", "character", "side", "deploy", "x", "y"}, {"turn"}); // keeps the items it has
        const auto who = u["character"].ref(army, "army character");
        if (left.count(who) && !joined.count(who)) u["character"].fail(who + " left the army in an earlier chapter");
        if (joins && joined.count(who)) u["deploy"].fail(who + " joined in an earlier chapter, use forced");
        if (!joins && !joined.count(who)) u["deploy"].fail(who + " has not joined in an earlier chapter, use join");
        if (!placed.insert(who).second) u["character"].fail("placed twice in this chapter");
        return true;
    }

    static std::string background(Field f) {
        const auto s = f.text();
        const bool disc = s.size() == 5 && s.rfind("s/", 0) == 0 && s.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789", 2) == std::string::npos;
        if (!disc && s != dark && !(portable_path(s) && s.size() > 4 && s.compare(s.size() - 4, 4, ".png") == 0))
            f.fail("expected a portable relative path to a .png file, s/NAME of the disc or " + std::string(dark));
        return s;
    }

    static std::string world(Field f) {
        const auto s = f.text();
        if (s != disc_map && !(portable_path(s) && s.size() > 4 && s.compare(s.size() - 4, 4, ".png") == 0))
            f.fail("expected a portable relative path to a .png file, or " + std::string(disc_map));
        return s;
    }

    // Who stands in front of the picture of a scene, line after line of one trigger.
    struct Stage { bool open = false, map = false, whole = false; size_t routes = 0; std::string flag, unless; std::map<std::string, std::string> places; }; // by character
    static void staged(Field e, const Dialogue& line, Stage& stage) {
        if (!line.walks.empty()) {
            if (scene_only(line.trigger)) return e["walk"].fail("the " + line.trigger + " has no map to walk on");
            if (stage.open) e["walk"].fail("nobody walks behind a background: put the walk before the scene");
            return;
        }
        if (!line.map.empty() && !line.background.empty()) return e["map"].fail("a line has a map or a background, not both");
        if (!line.illustration.empty() && !(line.map + line.background).empty()) return e["illustration"].fail("a line has an illustration, a map or a background, not two of them");
        if (!line.map.empty() && !scene_only(line.trigger)) return e["map"].fail("the world map shows in the intro and the outro only");
        if (line.opens()) stage = {true, !line.map.empty(), !line.illustration.empty(), 0, line.flag, line.unless, {}};
        if (!line.music.empty() && (!line.opens() || !scene_only(line.trigger)))
            e["music"].fail("needs a background, an illustration or a map, in the intro or the outro");
        if (line.on_map() && !stage.map) return e[line.view ? "view" : line.marks ? "marks" : "route"].fail("needs a map before it");
        if (line.route && ++stage.routes > most_routes) e["route"].fail("more than " + std::to_string(most_routes) + " routes on one map");
        if (!stage.open) {
            if (scene_only(line.trigger)) return e.fail("the " + line.trigger + " has no battle map: its first line needs a background, an illustration or a map");
            if (line.speaker.empty()) return e.fail("missing field speaker");
            if (line.text.empty()) return e.fail("missing field text");
            if (!line.side.empty() && line.side != "left" && line.side != "right") return e["side"].fail("without a background, expected one of left right");
            if (line.leave) return e["leave"].fail("needs a background");
            if (line.side.empty() && !(line.mood + line.eyes).empty()) e.fail("mood and eyes need a side");
            return;
        }
        if (line.flag != stage.flag) return e.fail("the lines of a scene have the same if as its first line");
        if (line.unless != stage.unless) return e.fail("the lines of a scene have the same unless as its first line");
        if (stage.whole && (!line.side.empty() || line.leave || !(line.mood + line.eyes).empty()))
            return e[!line.side.empty() ? "side" : line.leave ? "leave" : line.mood.empty() ? "eyes" : "mood"].fail("nobody stands in front of an illustration");
        if (stage.map && !(line.mood + line.eyes).empty()) return e[line.mood.empty() ? "eyes" : "mood"].fail("faces do not move on the world map");
        const bool there = stage.places.count(line.speaker) != 0;
        if (line.speaker.empty() && (!line.side.empty() || line.leave || !(line.mood + line.eyes).empty())) return e.fail("missing field speaker");
        if (line.leave) {
            if (!line.text.empty() || !line.side.empty()) return e["leave"].fail("goes without text and side");
            if (!there) return e["leave"].fail(line.speaker + " is not in the scene");
            stage.places.erase(line.speaker);
            return;
        }
        if (line.text.empty() && line.side.empty() && !line.opens() && !line.on_map()) return e.fail("missing field text");
        if (!line.side.empty()) {
            for (auto it = stage.places.begin(); it != stage.places.end();) it = it->second == line.side ? stage.places.erase(it) : std::next(it);
            stage.places[line.speaker] = line.side;
            if (stage.places.size() > most_on_stage) e["side"].fail("more than " + std::to_string(most_on_stage) + " portraits in the scene");
        } else if (!there && !(line.mood + line.eyes).empty()) e.fail("mood and eyes need somebody in the scene");
    }

    // Members of the army who start on another side. They join in a talk, which nobody has to choose.
    void turncoats(Field units, const Chapter& c, Ids& placed) {
        size_t i = 0;
        units.each([&](Field u) {
            const auto& unit = c.units[i++];
            if (unit.side == "player" || !army.count(unit.character)) return;
            if (!c.recruits(unit.id)) return u["character"].fail("a character of the army is a player unit, or joins in a talk of this chapter");
            if (!unit.drop.empty()) return u["drop"].fail(unit.id + " joins in a talk and keeps its items");
            placed.insert(unit.character);
            missable.insert(unit.character);
        });
    }

    // Whether the units that walk in the dialogue can be there, as far as a project tells. Where they stand is known at
    // the start only: later the player and the game move them.
    static void walking(Field events, const Chapter& c, const std::map<std::string, std::string>& who, const std::map<std::string, int>& uses) {
        struct Known { std::map<std::string, Tile> stands; std::map<std::string, std::string> gone; };
        std::map<std::string, Known> known; // by trigger
        auto unit_of = [&](const std::string& id) -> const Unit& {
            return *std::find_if(c.units.begin(), c.units.end(), [&](auto& u) { return u.id == id; });
        };
        auto& start = known["start"];
        for (auto& u : c.units) if (!c.late(u)) start.stands[u.id] = u.position;
        for (auto& u : c.units) if (c.late(u)) {
            const bool visit = c.bringer(u.id) >= 0; // which can be made in turn 1
            const std::string why = visit ? "comes with a visit, which nobody has made before this line" : "arrives " + std::string(u.enemy_phase ? "in the enemy phase of" : "at") + " turn " + std::to_string(u.turn) + ", after this line";
            start.gone[u.id] = why;
            for (auto& m : c.moments) {
                int turn = m.kind == "turn" ? m.turn : 99; // of the moment, where a project tells
                if (m.kind == "arrival" && c.bringer(m.unit) < 0) {
                    const auto& other = unit_of(m.unit);
                    turn = other.turn;
                    if (u.enemy_phase && !other.enemy_phase && turn == u.turn) turn = 0; // earlier in that turn
                }
                if (turn < (visit ? 2 : u.turn) || (u.enemy_phase && m.kind == "turn" && turn < u.seen())) known[m.id].gone[u.id] = why;
            }
        }
        for (auto& u : c.units) if (u.sometimes()) {
            const std::string why = "comes under a condition: nobody knows whether it is there";
            for (auto trigger : {"start", "victory", "defeat"}) known[trigger].gone[u.id] = why;
            for (auto& m : c.moments) if (m.unit != u.id && m.with != u.id) known[m.id].gone[u.id] = why;
        }
        if (!c.boss.empty()) known["victory"].gone[c.boss] = "is defeated in the victory";
        if (c.reach && c.reach->kind == "escape") known["victory"].gone[c.reach->unit] = "has left in the victory";
        if (c.rout()) for (auto& u : c.units) if (u.side == "enemy") known["victory"].gone[u.id] = "is defeated in the victory";
        if (c.also_lost.empty() && !c.limit) known["defeat"].gone[c.lose_if_lost] = "is lost in the defeat";
        for (auto& m : c.moments) if (m.kind == "battle")
            for (auto& id : {m.unit, m.with}) if (!id.empty()) known[m.id].gone[id] = "is about to fight in " + m.id;
        for (auto& m : c.moments) if (m.kind == "death") known[m.id].gone[m.unit] = "falls in " + m.id;
        size_t i = 0;
        events.each([&](Field e) {
            const auto& line = c.events[i++];
            if (line.walks.empty()) return;
            auto& now = known[line.trigger];
            Ids moved;
            std::set<std::pair<int, int>> goals;
            size_t n = 0;
            e["walk"].each([&](Field w) {
                const auto& walk = line.walks[n++];
                const auto& id = walk.unit;
                const auto& unit = unit_of(id);
                if (unit.character.empty()) return w["unit"].fail(id + " is a free place: nobody knows who stands there");
                // The game finds the unit by its character.
                if (uses.at(who.at(id)) > 1) return w["unit"].fail(who.at(id) + " is placed twice in this chapter, a walk needs a character of its own");
                if (auto gone = now.gone.find(id); gone != now.gone.end()) return w["unit"].fail(id + " " + gone->second);
                if (!moved.insert(id).second) return w["unit"].fail(id + " walks twice in this line, use another line");
                if (!goals.emplace(walk.to.x, walk.to.y).second) return w.fail("two units of this line walk to the same tile");
                for (auto& place : c.places)
                    if (place.closed() && place.position.x == walk.to.x && place.position.y == walk.to.y) return w.fail("a " + place.kind + " closes this tile");
                for (auto& [other, tile] : now.stands)
                    if (tile.x == walk.to.x && tile.y == walk.to.y)
                        return w.fail(other == id ? id + " stands on this tile already" : other + " stands on this tile: it can walk away first, before " + id + " in the list");
                if (walk.leave && c.names(id)) return w["leave"].fail(id + " is a unit of the victory or the defeat");
                now.stands.erase(id);
                if (line.sometimes()) return; // whether it walks is only known in the game
                if (walk.leave) now.gone[id] = "has left before";
                else if (line.trigger == "start") now.stands[id] = walk.to;
            });
        });
    }

    void chapter(Field doc, Chapter& out) {
        std::map<std::string, Stage> stages; // by trigger
        const bool v2 = format == 2;
        doc.object({"name", "map", "units", "victory", "defeat", "events"}, v2 ? Keys{"radiant", "heights", "props", "places", "moments", "music", "fog", "preparations", "next", "depart"} : Keys{"radiant", "heights", "props"});
        out.name = doc["name"].text();
        if (doc.value.find("radiant")) {
            auto scene = doc["radiant"];
            scene.object({"map", "x", "y"});
            out.radiant = Scene{scene["map"].id(), {scene["x"].number(), scene["y"].number()}};
        }
        if (doc.value.find("music")) {
            out.music = doc["music"].text();
            if (own_music(out.music) ? !portable_path(out.music) : (doc["music"].disc("BGM_"), false))
                doc["music"].fail("expected a portable relative path to a .wav file");
        }
        if (doc.value.find("fog")) {
            doc["fog"].object({"turn"});
            out.fog = doc["fog"]["turn"].number(1);
            if (out.fog > last_turn) doc["fog"]["turn"].fail("expected an integer in 1.." + std::to_string(last_turn));
        }
        if (doc.value.find("preparations")) {
            out.preparations = doc["preparations"].boolean();
            if (!out.preparations) doc["preparations"].fail("expected true, or no such field");
        }
        doc["map"].each([&](Field row) {
            if (row.value.array.empty() || (!out.map.empty() && row.value.array.size() != out.map.front().size()))
                return row.fail("expected a non-empty rectangular map");
            auto& line = out.map.emplace_back();
            row.each([&](Field tile) { line.push_back(tile.ref(terrain, "terrain")); });
        });
        if (out.map.empty()) return doc["map"].fail("expected at least one row");

        if (doc.value.find("heights")) {
            auto heights = doc["heights"];
            heights.each([&](Field row) {
                if (row.value.array.size() != out.map.front().size() + 1)
                    return row.fail("expected " + std::to_string(out.map.front().size() + 1) + " values, one more than map columns");
                auto& line = out.heights.emplace_back();
                row.each([&](Field h) {
                    line.push_back(h.number());
                    if (line.back() > 100) h.fail("expected an integer in 0..100");
                });
            });
            if (out.heights.size() != out.map.size() + 1 && heights.error.empty())
                heights.fail("expected " + std::to_string(out.map.size() + 1) + " rows, one more than map");
        }

        auto position = [&](Field f) {
            Tile p{f["x"].number(), f["y"].number()};
            if (size_t(p.x) >= out.map.front().size()) f["x"].fail("outside map width");
            if (size_t(p.y) >= out.map.size()) f["y"].fail("outside map height");
            return p;
        };
        if (doc.value.find("props")) doc["props"].each([&](Field p) {
            p.object({"model", "x", "y"}, {"turn", "closed"});
            auto& prop = out.props.emplace_back();
            prop.model = scenery_id(p["model"].text()) ? p["model"].text() : p["model"].id();
            prop.position = position(p);
            if (p.value.find("turn")) prop.turn = p["turn"].number();
            if (prop.turn > 3) p["turn"].fail("expected an integer in 0..3");
            if (p.value.find("closed")) prop.closed = p["closed"].boolean();
        });
        Ids units, players, enemies, friends, placed;
        std::map<std::string, int> late; // the units that arrive, and the first turn of the player with them
        std::map<std::string, int> uses; // of a character, in this chapter
        bool free_later = false; // a free place that opens at a turn
        std::map<std::string, std::string> who; // unit to character
        bool open = false; // a place that any living member of the army may take
        std::set<std::pair<int, int>> occupied;
        std::set<std::array<int, 3>> arrivals; // the same tile may take one unit after the other
        bool enemy = false;
        doc["units"].each([&](Field u) {
            auto& unit = out.units.emplace_back();
            const bool named = !v2 || deployment(u, unit, placed);
            if (!v2) u.object({"id", "character", "side", "x", "y", "items"});
            unit.id = u["id"].define(units);
            if (unit.ai == "walk") {
                u["to"].object({"x", "y"});
                unit.to = position(u["to"]);
            }
            if (named) who[unit.id] = unit.character = u["character"].ref(characters, "character");
            unit.side = u["side"].choice({"player", "enemy", "ally", "other"});
            if (unit.side == "player" && named) players.insert(unit.id);
            if (unit.side == "player" && unit.sometimes()) missable.insert(unit.character);
            if (unit.side == "enemy") enemies.insert(unit.id);
            else if (unit.side != "player") friends.insert(unit.id);
            if (unit.turn) late[unit.id] = unit.seen();
            if (named) ++uses[unit.character];
            free_later = free_later || (!named && unit.turn);
            // A forced unit that died leaves its place free.
            open = open || !named || (unit.deploy == "forced" && mortal.count(unit.character));
            if (unit.side == "enemy" && !unit.turn) enemy = true;
            unit.position = position(u);
            occupied.emplace(unit.position.x, unit.position.y);
            if (!arrivals.insert({unit.position.x, unit.position.y, unit.arrival()}).second)
                u.fail(unit.turn ? "tile already occupied by a unit that arrives at the same time" : "tile already occupied");
            if (u.value.find("items")) u["items"].each([&](Field item) { unit.items.push_back(item.ref(items, "item")); });
            if (u.value.find("drop")) unit.drop = u["drop"].ref(Ids(unit.items.begin(), unit.items.end()), "item of this unit");
        });
        if (players.empty()) return doc["units"].fail(v2 ? "expected at least one player unit that joins or is forced"
                                                         : "expected at least one player unit");
        auto needed = [&](Field unit) {
            auto id = unit.ref(players, "player unit");
            if (missable.count(who[id])) unit.fail(who[id] + " may never have joined: nobody has to make the visit or the talk that brings it, or it comes under a condition");
            else if (mortal.count(who[id]))
                unit.fail(who[id] + " may have died before, name it in the defeat of every earlier chapter it can fight in");
            return id;
        };

        auto turns = [](Field f) {
            const int n = f.number(1);
            if (n > last_turn) f.fail("expected an integer in 1.." + std::to_string(last_turn));
            return n;
        };
        auto win = doc["victory"];
        const auto kind = win["kind"].choice(v2 ? Keys{"rout", "boss", "survive", "seize", "arrive", "escape"} : Keys{"reach", "rout"});
        const Keys sets = v2 ? Keys{"set", "item"} : Keys{};
        if (kind == "rout") {
            win.object({"kind"}, sets);
            if (!enemy) win.fail(v2 ? "rout requires an enemy who is there from the start" : "rout requires an enemy");
        } else if (kind == "boss") {
            win.object({"kind", "unit"}, sets);
            out.boss = win["unit"].ref(enemies, "enemy unit");
            // The game says who fell by the name of the character.
            if (uses[who[out.boss]] > 1) win["unit"].fail(who[out.boss] + " is placed twice in this chapter, a boss needs a character of its own");
            if (std::any_of(out.units.begin(), out.units.end(), [&](auto& u) { return u.id == out.boss && u.sometimes(); }))
                win["unit"].fail(out.boss + " comes under a condition, and nobody could win without it");
        } else if (kind == "survive") {
            win.object({"kind", "turns"}, sets);
            out.survive = turns(win["turns"]);
        } else {
            win.object({"kind", "unit", "x", "y"}, sets);
            out.reach = Reach{needed(win["unit"]), position(win), kind};
        }
        auto sets_flags = [&](Field from, std::vector<std::string>& to) {
            Ids seen;
            from["set"].each([&](Field flag) {
                to.push_back(flag.ref(flags, "flag"));
                if (!seen.insert(to.back()).second) flag.fail("duplicate flag");
            });
        };
        if (win.value.find("set")) sets_flags(win, out.sets);
        if (win.value.find("item")) out.prize = win["item"].ref(items, "item");
        auto loss = doc["defeat"];
        loss.object({"kind", "unit"}, v2 ? Keys{"others", "turns"} : Keys{});
        loss["kind"].choice({"unit_lost"});
        out.lose_if_lost = needed(loss["unit"]);
        // So somebody of the player always stands on the map: the game goes on without anybody.
        if (late.count(out.lose_if_lost)) loss["unit"].fail(out.lose_if_lost + " arrives later, the defeat needs a unit who is there from the start");
        if (loss.value.find("others")) {
            Ids seen{out.lose_if_lost};
            loss["others"].each([&](Field f) {
                const bool friendly = f.value.is_string() && friends.count(f.value.string);
                out.also_lost.push_back(friendly ? f.value.string : needed(f));
                // The game says who fell by the name of the character.
                if (friendly && uses[who[out.also_lost.back()]] > 1) f.fail(who[out.also_lost.back()] + " is placed twice in this chapter, a defeat needs a character of its own");
                if (!seen.insert(out.also_lost.back()).second) f.fail("duplicate unit");
                if (out.also_lost.size() > most_also_lost) f.fail("expected up to " + std::to_string(most_also_lost) + " units");
            });
        }
        if (kind == "escape") {
            // Everybody else may leave first. Whoever must leave last stands on the map until then.
            const auto& last = out.reach->unit;
            if (late.count(last) || !out.keeps(last))
                win["unit"].fail("an escape needs a unit of the defeat who is there from the start");
            // The game would take somebody who has left.
            if (free_later) win.fail("a chapter with an escape has no free place with a turn");
        }
        if (loss.value.find("turns")) {
            out.limit = turns(loss["turns"]);
            const auto& goal = out.reach ? out.reach->unit : out.boss;
            if (out.survive >= out.limit) loss["turns"].fail("the turn limit must be longer than the " + std::to_string(out.survive) + " turns of the victory");
            else if (late.count(goal) && late[goal] > out.limit) loss["turns"].fail(goal + " arrives after the turn limit");
        }
        Ids known{"start", "victory", "defeat", "intro", "outro"};
        Ids talkers = players; // and those who join in a talk of the chapter
        if (v2 && doc.value.find("moments")) doc["moments"].each([&](Field m) {
            if (!m.value.is_object() || !m.value.find("joins")) return;
            const auto *with = m.value.find("with"), *also = m.value.find("also");
            if (with && with->is_string()) talkers.insert(with->string);
            if (also && also->is_array()) for (auto& id : also->array) if (id.is_string()) talkers.insert(id.string);
        });
        if (v2 && doc.value.find("moments")) doc["moments"].each([&](Field m) {
            auto& moment = out.moments.emplace_back();
            moment.id = m["id"].define(known);
            moment.kind = m["on"].choice({"turn", "area", "talk", "battle", "death", "arrival"});
            // The game knows the units by their characters.
            Ids named;
            for (auto& [id, character] : who) named.insert(id);
            auto party = [&](const char* field, const Ids& units, const char* kind) {
                auto id = m[field].ref(units, kind);
                if (uses[who[id]] > 1) m[field].fail(who[id] + " is placed twice in this chapter, a " + moment.kind + " needs a character of its own");
                return id;
            };
            if (moment.kind == "turn") {
                m.object({"id", "on", "turn"}, {"set", "opens"});
                moment.turn = turns(m["turn"]);
            } else if (moment.kind == "area") {
                m.object({"id", "on", "x", "y", "width", "height"}, {"set", "opens", "item", "chance"});
                if (m.value.find("item")) moment.item = m["item"].ref(items, "item");
                if (m.value.find("chance")) {
                    moment.chance = m["chance"].number(1);
                    if (moment.chance > 99) m["chance"].fail("expected an integer in 1..99");
                    if (moment.item.empty()) m["chance"].fail("there is no item to find");
                }
                moment.position = position(m);
                moment.width = m["width"].number(1);
                moment.height = m["height"].number(1);
                if (size_t(moment.width) > out.map.front().size() - size_t(moment.position.x)) m["width"].fail("outside map width");
                if (size_t(moment.height) > out.map.size() - size_t(moment.position.y)) m["height"].fail("outside map height");
            } else if (moment.kind == "talk") {
                m.object({"id", "on", "unit", "with"}, {"joins", "also", "set", "opens"});
                moment.unit = party("unit", talkers, "player unit");
                moment.with = party("with", named, "unit with a character");
                if (moment.with == moment.unit) m["with"].fail("a unit cannot talk to itself");
                auto enlist = [&](Field f, const std::string& id) {
                    if (players.count(id)) f.fail(id + " is a player unit already");
                    else if (!army.count(who[id])) f.fail(who[id] + " needs to be in the army of the campaign");
                    else if (joined.count(who[id])) f.fail(who[id] + " joined in an earlier chapter");
                    else if (left.count(who[id])) f.fail(who[id] + " left the army in an earlier chapter");
                    else if (id == out.boss) f.fail(id + " is the boss of the victory: nobody could defeat it any more");
                };
                if (m.value.find("joins")) {
                    moment.joins = m["joins"].boolean();
                    if (!moment.joins) m["joins"].fail("expected true, or no such field");
                    else enlist(m["joins"], moment.with);
                }
                if (m.value.find("also")) {
                    if (!moment.joins) m["also"].fail("only a talk with joins brings others");
                    auto arrival = [&](const std::string& id) { return std::find_if(out.units.begin(), out.units.end(), [&](auto& u) { return u.id == id; })->arrival(); };
                    m["also"].each([&](Field f) {
                        const auto id = f.ref(named, "unit with a character");
                        if (uses[who[id]] > 1) f.fail(who[id] + " is placed twice in this chapter, a talk needs a character of its own");
                        if (moment.recruits(id)) f.fail(id + " joins in this talk already");
                        enlist(f, id);
                        if (arrival(id) > arrival(moment.with)) f.fail(id + " arrives after " + moment.with + ", the talk may be over by then");
                        moment.also.push_back(id);
                    });
                    if (moment.also.empty()) m["also"].fail("expected at least one unit");
                }
            } else if (moment.kind == "arrival") {
                m.object({"id", "on", "unit"}, {"set", "opens"});
                moment.unit = m["unit"].ref(named, "unit with a character");
                const auto& unit = *std::find_if(out.units.begin(), out.units.end(), [&](auto& u) { return u.id == moment.unit; });
                if (unit.deploy == "forced" && mortal.count(unit.character)) m["unit"].fail(unit.character + " may have died before, so nobody knows whether it arrives");
            } else if (moment.kind == "death") {
                m.object({"id", "on", "unit"}, {"set", "opens"});
                moment.unit = party("unit", named, "unit with a character");
            } else {
                m.object({"id", "on", "unit"}, {"with", "set", "opens"});
                moment.unit = party("unit", enemies, "enemy unit");
                if (m.value.find("with")) moment.with = party("with", players, "player unit");
            }
            if (m.value.find("set")) sets_flags(m, moment.sets);
            if (m.value.find("opens")) {
                std::set<std::pair<int, int>> seen;
                m["opens"].each([&](Field door) {
                    door.object({"x", "y"});
                    const auto at = position(door);
                    moment.opens.push_back(at);
                    if (!seen.emplace(at.x, at.y).second) door.fail("the same door twice");
                });
                if (seen.empty()) m["opens"].fail("expected at least one door");
            }
        });
        Keys triggers{"start", "victory", "defeat"};
        if (v2) triggers.insert(triggers.end(), {"intro", "outro"});
        for (auto& m : out.moments) triggers.push_back(m.id);
        doc["events"].each([&](Field e) {
            if (v2) e.object({"on"}, {"speaker", "text", "if", "unless", "side", "background", "music", "mood", "eyes", "leave", "walk", "illustration", "map", "view", "marks", "route"});
            else e.object({"on", "speaker", "text"});
            auto& line = out.events.emplace_back();
            line.trigger = e["on"].choice(triggers);
            auto has = [&](const char* field) { return e.value.find(field) != nullptr; };
            if (!v2 || has("speaker")) line.speaker = e["speaker"].ref(characters, "character");
            if (!v2 || has("text")) line.text = e["text"].text();
            if (has("if")) line.flag = e["if"].ref(flags, "flag");
            if (has("unless")) line.unless = e["unless"].ref(flags, "flag");
            if (!line.unless.empty() && line.unless == line.flag) e["unless"].fail("the same flag as if: this line would never show");
            if (has("side")) line.side = e["side"].choice(Keys(std::begin(scene_places), std::end(scene_places)));
            if (has("background")) line.background = background(e["background"]);
            if (has("music")) line.music = e["music"].disc("BGM_");
            if (has("illustration")) line.illustration = background(e["illustration"]);
            if (has("map")) line.map = world(e["map"]);
            auto point = [](Field p) { return Tile{p["x"].number(), p["y"].number()}; };
            if (has("view")) {
                e["view"].object({"x", "y", "height"});
                line.view = View{point(e["view"]), e["view"]["height"].number(1)};
            }
            if (has("marks")) {
                line.marks.emplace();
                e["marks"].each([&](Field m) {
                    m.object({"x", "y", "color"});
                    line.marks->push_back({point(m), m["color"].choice(Keys(std::begin(map_colors), std::end(map_colors)))});
                });
                if (line.marks->size() > most_marks) e["marks"].fail("more than " + std::to_string(most_marks) + " marks");
            }
            if (has("route")) {
                e["route"].object({"points", "color"});
                line.route.emplace();
                line.route->color = e["route"]["color"].choice(Keys(map_colors, map_colors + route_colors));
                e["route"]["points"].each([&](Field p) {
                    p.object({"x", "y"});
                    line.route->points.push_back(point(p));
                });
                if (line.route->points.size() < 2 || line.route->points.size() > most_points) e["route"]["points"].fail("expected 2 to " + std::to_string(most_points) + " points");
            }
            if (has("mood")) line.mood = e["mood"].choice({"smile"});
            if (has("eyes")) line.eyes = e["eyes"].choice({"closed", "half"});
            if (has("leave")) line.leave = e["leave"].boolean();
            if (has("leave") && !line.leave) e["leave"].fail("expected true, or no such field");
            if (has("walk")) {
                e.object({"on", "walk"}, {"if", "unless"});
                e["walk"].each([&](Field w) {
                    w.object({"unit", "x", "y"}, {"leave"});
                    auto& walk = line.walks.emplace_back(Walk{w["unit"].ref(units, "unit"), position(w)});
                    if (!w.value.find("leave")) return;
                    walk.leave = w["leave"].boolean();
                    if (!walk.leave) w["leave"].fail("expected true, or no such field");
                    // The game gives a free place to the first member of the army who is not on the map.
                    if (out.recruits(walk.unit)) w["leave"].fail(walk.unit + " joins in a talk, it has to stay for it");
                    if (free_later && who.count(walk.unit) && army.count(who[walk.unit])) w["leave"].fail("a chapter with a free place that has a turn would call this unit back");
                });
                if (line.walks.empty()) e["walk"].fail("expected at least one unit");
            }
            if (v2) staged(e, line, stages[line.trigger]);
        });
        for (size_t i = 0; i < out.moments.size() && doc.error.empty(); ++i)
            if (out.moments[i].item.empty() && std::none_of(out.events.begin(), out.events.end(), [&](auto& e) { return e.trigger == out.moments[i].id; }))
                doc["moments"].fail("no line of the dialogue plays at " + out.moments[i].id);
        std::set<std::pair<int, int>> taken;
        if (out.reach) taken.emplace(out.reach->target.x, out.reach->target.y);
        if (v2 && doc.value.find("places")) doc["places"].each([&](Field p) {
            auto& place = out.places.emplace_back();
            place.kind = p["kind"].choice({"visit", "armory", "vendor", "secret", "arena", "chest", "door", "wall", "tree", "ballista"});
            if (place.kind == "chest") p.object({"kind", "x", "y", "item"});
            else if (place.kind == "door") p.object({"kind", "x", "y"}, {"turn", "sealed", "set"});
            else if (place.kind == "wall") p.object({"kind", "x", "y", "hp"}, {"turn"});
            else if (place.fells()) p.object({"kind", "x", "y", "hp", "to", "terrain"});
            else if (place.shop()) p.object({"kind", "x", "y", "items"}, {"needs"});
            else if (place.arena()) p.object({"kind", "x", "y", "items", "opponents"});
            else if (place.shoots()) p.object({"kind", "x", "y", "item"}, {"turn"});
            else p.object({"kind", "x", "y", "text"}, {"speaker", "item", "gold", "unit", "destroyable", "later", "set"});
            place.position = position(p);
            if (!taken.emplace(place.position.x, place.position.y).second) p.fail("tile already used by the objective or another place");
            if (place.closed() && occupied.count({place.position.x, place.position.y})) p.fail("a unit stands on the tile of the " + place.kind);
            if (place.kind == "visit") place.text = p["text"].text();
            if (p.value.find("set")) sets_flags(p, place.sets);
            if (place.shop() || place.arena()) {
                Ids sold;
                p["items"].each([&](Field item) {
                    place.stock.push_back(item.ref(items, "item"));
                    if (!sold.insert(place.stock.back()).second) item.fail(place.arena() ? "lent twice here" : "sold twice here");
                });
                if (sold.empty()) p["items"].fail("expected at least one item");
            }
            if (place.arena()) {
                Ids met;
                p["opponents"].each([&](Field who) {
                    place.opponents.push_back(who.ref(characters, "character"));
                    if (army.count(place.opponents.back())) who.fail(place.opponents.back() + " is in the army");
                    if (!met.insert(place.opponents.back()).second) who.fail("duplicate character");
                });
                if (met.empty()) p["opponents"].fail("expected at least one character");
            }
            if (p.value.find("needs")) place.needs = p["needs"].ref(items, "item");
            if (p.value.find("speaker")) place.speaker = p["speaker"].ref(characters, "character");
            if (p.value.find("item")) place.item = p["item"].ref(items, "item");
            if (p.value.find("gold")) {
                place.gold = p["gold"].number(1);
                if (place.gold > most_gold) p["gold"].fail("expected an integer in 1.." + std::to_string(most_gold));
            }
            if (p.value.find("later")) {
                place.later = p["later"].boolean();
                if (!place.later) p["later"].fail("expected true, or no such field");
                if (!p.value.find("unit")) p["later"].fail("the visit brings no unit that could join later");
            }
            if (p.value.find("unit")) {
                const auto id = p["unit"].ref(players, "player unit");
                const auto& unit = *std::find_if(out.units.begin(), out.units.end(), [&](auto& u) { return u.id == id; });
                if (unit.deploy != "join") p["unit"].fail(id + " is in the army already, a visit brings a unit that joins");
                if (out.bringer(id) >= 0) p["unit"].fail(id + " comes with another visit");
                if (id == out.lose_if_lost) p["unit"].fail(id + " arrives later, the defeat needs a unit who is there from the start");
                if (out.reach && out.reach->unit == id && !unit.turn) p["unit"].fail("nobody has to make this visit, the victory needs " + id + ": give it a turn too");
                if (!unit.turn && !place.later) missable.insert(unit.character);
                place.unit = id;
            }
            if (p.value.find("turn")) place.turn = p["turn"].number();
            if (p.value.find("sealed")) {
                place.sealed = p["sealed"].boolean();
                if (!place.sealed) p["sealed"].fail("expected true, or no such field");
                if (!place.sets.empty()) p["set"].fail("no unit opens this door: the moment that opens it can set flags");
            }
            if (p.value.find("destroyable")) {
                place.destroyable = p["destroyable"].boolean();
                if (!place.destroyable) p["destroyable"].fail("expected true, or no such field");
                // Others may count on a unit that comes by itself.
                if (std::any_of(out.units.begin(), out.units.end(), [&](auto& u) { return !place.unit.empty() && u.id == place.unit && u.turn; }))
                    p["destroyable"].fail(place.unit + " comes at its turn even without the visit: nothing would be lost");
            }
            if (place.breaks()) place.hp = p["hp"].number(1);
            if (place.hp > strongest_wall) p["hp"].fail("expected an integer in 1.." + std::to_string(strongest_wall));
            if (place.turn > 3) p["turn"].fail("expected an integer in 0..3");
            if (place.fells()) {
                p["to"].object({"x", "y"});
                place.to = position(p["to"]);
                place.terrain = p["terrain"].ref(terrain, "terrain");
                if (std::abs(place.to.x - place.position.x) + std::abs(place.to.y - place.position.y) != 1) p["to"].fail("expected a tile beside the tree");
                if (!taken.emplace(place.to.x, place.to.y).second) p["to"].fail("tile already used by the objective or another place");
            }
        });
        if (v2 && doc.error.empty() && doc.value.find("moments")) {
            size_t i = 0;
            doc["moments"].each([&](Field m) {
                const auto& moment = out.moments[i++];
                if (moment.kind == "arrival" && !late.count(moment.unit) && out.bringer(moment.unit) < 0) m["unit"].fail(moment.unit + " is there from the start");
                for (const auto at : moment.opens)
                    if (std::none_of(out.places.begin(), out.places.end(), [&](auto& p) { return p.kind == "door" && p.position.x == at.x && p.position.y == at.y; }))
                        m["opens"].fail("no door stands on " + std::to_string(at.x) + ", " + std::to_string(at.y));
            });
        }
        if (v2 && doc.value.find("next")) ways(doc["next"], out.next);
        if (v2 && doc.error.empty()) turncoats(doc["units"], out, placed);
        if (v2 && doc.error.empty()) walking(doc["events"], out, who, uses);
        // Everyone who can stand on this map can die in it, except the units of the defeat.
        joined.insert(placed.begin(), placed.end());
        Ids safe{who[out.lose_if_lost]};
        for (auto& id : out.also_lost) safe.insert(who[id]);
        for (const auto& c : open ? joined : placed)
            if (!safe.count(c)) mortal.insert(c);
        mortal.insert(missable.begin(), missable.end());
        if (!v2 || !doc.value.find("depart")) return;
        doc["depart"].each([&](Field f) {
            const auto id = f.ref(army, "character of the army");
            if (std::find(out.departs.begin(), out.departs.end(), id) != out.departs.end()) return f.fail("duplicate character");
            if (!joined.count(id)) return f.fail(id + " has not joined yet");
            out.departs.push_back(id);
        });
        if (out.departs.empty()) doc["depart"].fail("expected at least one character");
        for (auto& id : out.departs) joined.erase(id), mortal.erase(id), missable.erase(id), left.insert(id);
    }
};

std::optional<Project> read_project(const fs::path& root, std::string& error,
                                    const Documents* edits, Documents* snapshot) {
    error.clear();
    Source source{root, error, edits, snapshot};
    Project project{};
    Catalog catalog;
    if (!source.document("campaign.json", [&](Field manifest) {
        // Read the number first: an unknown format should not complain about its other fields.
        if (!manifest.value.is_object()) return manifest.fail("expected an object");
        if (!manifest.value.find("format")) return manifest.fail("missing field format");
        project.format = manifest["format"].number();
        if (project.format == 1)
            manifest.object({"format", "id", "name", "revision", "chapters"}, {"overlays", "rules"});
        else if (project.format == 2)
            manifest.object({"format", "id", "name", "revision", "chapters", "army"}, {"gold", "flags", "promotion", "overlays", "rules"});
        else return manifest["format"].fail("unsupported campaign format");
        project.id = manifest["id"].id();
        project.name = manifest["name"].text();
        project.revision = manifest["revision"].number(1);
        Ids chapters;
        manifest["chapters"].each([&](Field id) { project.chapters.emplace_back().id = id.define(chapters); });
        if (chapters.empty()) return manifest["chapters"].fail("expected at least one chapter");
        if (project.format == 2) {
            manifest["army"].each([&](Field id) { project.army.push_back(id.define(catalog.army)); });
            if (project.army.empty()) return manifest["army"].fail("expected at least one character");
            if (manifest.value.find("gold")) project.gold = manifest["gold"].number();
            if (project.gold > most_gold) manifest["gold"].fail("expected an integer in 0.." + std::to_string(most_gold));
            if (manifest.value.find("promotion")) project.promotion_by_item = manifest["promotion"].choice({"items"}) == "items";
            if (manifest.value.find("flags"))
                manifest["flags"].each([&](Field id) { project.flags.push_back(id.define(catalog.flags)); });
        }
        if (manifest.value.find("overlays"))
            source.assets(manifest["overlays"], "files/", project.overlays, false);
        if (manifest.value.find("rules")) {
            auto rules = manifest["rules"];
            rules.object({"runtime", "modules"});
            rules["runtime"].choice({"fe10.luau@1"});
            source.assets(rules["modules"], "res/", project.modules, true);
            if (std::find(project.modules.begin(), project.modules.end(), "main.luau") == project.modules.end())
                rules["modules"].fail("expected main.luau");
        }
    })) return std::nullopt;

    catalog.format = project.format;
    if (!source.document("database.json", [&](Field db) { catalog.database(db, project); })) return std::nullopt;
    auto stored = [&](const std::string& path, const std::string& where, unsigned most) { // in MiB
        if (path.empty()) return true;
        std::error_code ec;
        const bool there = source.regular("art/" + path);
        if (there && fs::file_size(root / fs::u8path("art/" + path), ec) <= (most << 20) && !ec) return true;
        error = where + ": " +
                (there ? "unreadable or larger than " + std::to_string(most) + " MiB: art/" : "missing, mis-cased or linked file art/") + path;
        return false;
    };
    for (size_t i = 0; i < project.characters.size(); ++i) {
        const auto& c = project.characters[i];
        const auto where = "database.json#/characters/" + std::to_string(i);
        for (auto [name, path] : {std::pair{"/portrait", &c.portrait}, {"/mouth/picture", &c.mouth.picture}, {"/eyes/picture", &c.eyes.picture}})
            if (!stored(*path, where + name, 4)) return std::nullopt;
        for (auto& path : c.models)
            if (!stored(path, where + "/model", 4)) return std::nullopt;
    }
    for (size_t i = 0; i < project.items.size(); ++i)
        if (!stored(project.items[i].icon, "database.json#/items/" + std::to_string(i) + "/icon", 4)) return std::nullopt;
    for (size_t i = 0; i < project.army.size(); ++i)
        if (!catalog.characters.count(project.army[i])) {
            error = "campaign.json#/army/" + std::to_string(i) + ": unknown character " + project.army[i];
            return std::nullopt;
        }
    std::vector<std::optional<Catalog::Story>> stories(project.chapters.size() + 1); // as each chapter starts
    stories[0].emplace();
    for (auto& chapter : project.chapters) catalog.later.insert(chapter.id);
    for (auto& chapter : project.chapters) {
        const size_t number = size_t(&chapter - project.chapters.data());
        if (!stories[number]) {
            error = "campaign.json#/chapters/" + std::to_string(number) + ": no way leads to " + chapter.id;
            return std::nullopt;
        }
        catalog.follow(*stories[number]);
        catalog.later.erase(chapter.id);
        if (!source.document("chapters/" + chapter.id + ".json", [&](Field doc) {
            catalog.chapter(doc, chapter);
        })) return std::nullopt;
        for (auto& way : chapter.next)
            for (size_t to = number + 1; to < project.chapters.size(); ++to)
                if (project.chapters[to].id == way.to) Catalog::meet(stories[to], catalog.story());
        if (chapter.goes_on()) Catalog::meet(stories[number + 1], catalog.story());
        for (size_t i = 0; i < chapter.events.size(); ++i)
            if (own_background(chapter.events[i].background) &&
                !stored(chapter.events[i].background, "chapters/" + chapter.id + ".json#/events/" + std::to_string(i) + "/background", 4)) return std::nullopt;
            else if (own_background(chapter.events[i].illustration) &&
                     !stored(chapter.events[i].illustration, "chapters/" + chapter.id + ".json#/events/" + std::to_string(i) + "/illustration", 4)) return std::nullopt;
            else if (own_map(chapter.events[i].map) &&
                     !stored(chapter.events[i].map, "chapters/" + chapter.id + ".json#/events/" + std::to_string(i) + "/map", 4)) return std::nullopt;
        if (own_music(chapter.music) && !stored(chapter.music, "chapters/" + chapter.id + ".json#/music", 64)) return std::nullopt;
    }
    return project;
}

} // namespace

bool scene_only(const std::string& trigger) { return trigger == "intro" || trigger == "outro"; }

bool scenery_id(const std::string& s) {
    const auto name = s.find('/');
    const auto lower = [](char c) { return c >= 'a' && c <= 'z'; };
    const auto digit = [](char c) { return c >= '0' && c <= '9'; };
    if (s.rfind("bmap", 0) != 0 || (name != 8 && name != 9) || (name == 9 && !lower(s[8])) ||
        !std::all_of(s.begin() + 4, s.begin() + 8, digit) || s.size() == name + 1 || s.size() > name + 41) return false;
    return std::all_of(s.begin() + long(name) + 1, s.end(), [&](char c) { return lower(c) || digit(c) || c == '_'; });
}

std::optional<Project> load(const fs::path& root, std::string& error) {
    return read_project(root, error, nullptr, nullptr);
}

std::optional<Project> load(const fs::path& root, std::string& error, Documents& documents) {
    documents.clear();
    return read_project(root, error, nullptr, &documents);
}

std::vector<std::string> art_files(const Project& project) {
    std::set<std::string> names;
    for (const auto& c : project.characters) {
        for (auto& path : {c.portrait, c.mouth.picture, c.eyes.picture}) if (!path.empty()) names.insert(path);
        names.insert(c.models.begin(), c.models.end());
    }
    for (const auto& c : project.chapters)
        for (const auto& e : c.events) {
            for (auto* picture : {&e.background, &e.illustration}) if (own_background(*picture)) names.insert(*picture);
            if (own_map(e.map)) names.insert(e.map);
        }
    for (const auto& i : project.items) if (!i.icon.empty()) names.insert(i.icon);
    for (const auto& c : project.chapters) if (own_music(c.music)) names.insert(c.music);
    return {names.begin(), names.end()};
}

std::string validate(const Project& project, const fs::path& root) {
    const auto docs = encode(project);
    std::string error;
    read_project(root, error, &docs, nullptr);
    return error;
}

std::optional<Project> ProjectFiles::open(const fs::path& path, std::string& error) {
    Documents input;
    auto project = read_project(path, error, nullptr, &input);
    if (project) {
        directory = path;
        originals = std::move(input);
    }
    return project;
}

} // namespace fe10::campaign
