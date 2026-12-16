#include "project_io.hpp"
#include "fe10/json.hpp"
#include "fe10/vfs.hpp"
#include "../mods/service_util.hpp"

#include <algorithm>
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
using Keys = std::initializer_list<std::string_view>;

// A cursor into one JSON document. Preserve the first failure and never substitute
// a default for a missing required field in a successfully loaded project.
struct Field {
    const Value& value;
    std::string path;
    std::string& error;

    void fail(const std::string& reason) const {
        if (error.empty()) error = path + ": " + reason;
    }

    void object(Keys required, Keys optional = {}) const {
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

    std::string choice(Keys allowed) const {
        auto s = text();
        if (std::find(allowed.begin(), allowed.end(), s) == allowed.end()) {
            std::string message = "expected one of";
            for (auto key : allowed) message += " " + std::string(key);
            fail(message);
        }
        return s;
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

    std::string ref(const Ids& ids, const char* kind) const {
        auto s = id();
        if (!ids.count(s)) fail(std::string("unknown ") + kind + " " + s);
        return s;
    }
};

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

    void database(Field db, Project& project) {
        db.object({"classes", "characters", "items", "terrain"});
        db["classes"].each([&](Field c) {
            c.object({"id", "name", "move"}, {"radiant"});
            project.classes.push_back({{c["id"].define(classes), c["name"].text()}, c["move"].number()});
            if (c.value.find("radiant")) project.classes.back().radiant = c["radiant"].id();
        });
        db["characters"].each([&](Field c) {
            c.object({"id", "name", "class", "hp"});
            project.characters.push_back({{c["id"].define(characters), c["name"].text()},
                                          c["class"].ref(classes, "class"), c["hp"].number(1)});
        });
        db["items"].each([&](Field i) {
            i.object({"id", "name", "uses"}, {"radiant"});
            project.items.push_back({{i["id"].define(items), i["name"].text()}, i["uses"].number(1)});
            if (i.value.find("radiant")) project.items.back().radiant = i["radiant"].id();
        });
        db["terrain"].each([&](Field t) {
            t.object({"id", "name"});
            project.terrain.push_back({t["id"].define(terrain), t["name"].text()});
        });
    }

    void chapter(Field doc, Chapter& out) const {
        doc.object({"name", "map", "units", "victory", "defeat", "events"}, {"radiant"});
        out.name = doc["name"].text();
        if (doc.value.find("radiant")) {
            auto scene = doc["radiant"];
            scene.object({"map", "x", "y"});
            out.radiant = Scene{scene["map"].id(), {scene["x"].number(), scene["y"].number()}};
        }
        doc["map"].each([&](Field row) {
            if (row.value.array.empty() || (!out.map.empty() && row.value.array.size() != out.map.front().size()))
                return row.fail("expected a non-empty rectangular map");
            auto& line = out.map.emplace_back();
            row.each([&](Field tile) { line.push_back(tile.ref(terrain, "terrain")); });
        });
        if (out.map.empty()) return doc["map"].fail("expected at least one row");

        auto position = [&](Field f) {
            Tile p{f["x"].number(), f["y"].number()};
            if (size_t(p.x) >= out.map.front().size()) f["x"].fail("outside map width");
            if (size_t(p.y) >= out.map.size()) f["y"].fail("outside map height");
            return p;
        };
        Ids units, players;
        std::set<std::pair<int, int>> occupied;
        bool enemy = false;
        doc["units"].each([&](Field u) {
            u.object({"id", "character", "side", "x", "y", "items"});
            auto& unit = out.units.emplace_back();
            unit.id = u["id"].define(units);
            unit.character = u["character"].ref(characters, "character");
            unit.side = u["side"].choice({"player", "enemy", "ally", "other"});
            if (unit.side == "player") players.insert(unit.id);
            if (unit.side == "enemy") enemy = true;
            unit.position = position(u);
            if (!occupied.emplace(unit.position.x, unit.position.y).second) u.fail("tile already occupied");
            u["items"].each([&](Field item) { unit.items.push_back(item.ref(items, "item")); });
        });
        if (players.empty()) return doc["units"].fail("expected at least one player unit");

        auto win = doc["victory"];
        if (win["kind"].choice({"reach", "rout"}) == "reach") {
            win.object({"kind", "unit", "x", "y"});
            out.reach = Reach{win["unit"].ref(players, "player unit"), position(win)};
        } else {
            win.object({"kind"});
            if (!enemy) win.fail("rout requires an enemy");
        }
        auto loss = doc["defeat"];
        loss.object({"kind", "unit"});
        loss["kind"].choice({"unit_lost"});
        out.lose_if_lost = loss["unit"].ref(players, "player unit");
        doc["events"].each([&](Field e) {
            e.object({"on", "speaker", "text"});
            out.events.push_back({e["on"].choice({"start", "victory", "defeat"}),
                                  e["speaker"].ref(characters, "character"), e["text"].text()});
        });
    }
};

std::optional<Project> read_project(const fs::path& root, std::string& error,
                                    const Documents* edits, Documents* snapshot) {
    error.clear();
    Source source{root, error, edits, snapshot};
    Project project{};
    if (!source.document("campaign.json", [&](Field manifest) {
        manifest.object({"format", "id", "name", "revision", "chapters"}, {"overlays", "rules"});
        if (manifest["format"].number() != 1) return manifest["format"].fail("unsupported campaign format");
        project.id = manifest["id"].id();
        project.name = manifest["name"].text();
        project.revision = manifest["revision"].number(1);
        Ids chapters;
        manifest["chapters"].each([&](Field id) { project.chapters.emplace_back().id = id.define(chapters); });
        if (chapters.empty()) return manifest["chapters"].fail("expected at least one chapter");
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

    Catalog catalog;
    if (!source.document("database.json", [&](Field db) { catalog.database(db, project); })) return std::nullopt;
    for (auto& chapter : project.chapters) {
        if (!source.document("chapters/" + chapter.id + ".json", [&](Field doc) {
            catalog.chapter(doc, chapter);
        })) return std::nullopt;
    }
    return project;
}

} // namespace

std::optional<Project> load(const fs::path& root, std::string& error) {
    return read_project(root, error, nullptr, nullptr);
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
