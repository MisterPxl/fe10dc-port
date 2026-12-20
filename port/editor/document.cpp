#include "document.hpp"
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
    return c;
}

Project blank() {
    Project p{};
    p.id = "new-campaign";
    p.name = "Untitled campaign";
    p.revision = 1;
    p.classes = {{{"scout", "Scout"}, 4, "myrmidon"}};
    p.characters = {{{"guide", "Guide"}, "scout", 20}};
    p.terrain = {{{"bank", "Meadow"}, "plain"}, {{"path", "Road"}, "paved"}, {{"ford", "Ford"}, "shallows"}};
    p.chapters.push_back(blank_chapter(p));
    return p;
}

bool can_resize(const Chapter& c, int w, int h) {
    auto fits = [=](Tile p) { return p.x < w && p.y < h; };
    if (w < 1 || h < 1 || (c.reach && !fits(c.reach->target))) return false;
    for (const auto& u : c.units)
        if (!fits(u.position)) return false;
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

bool move_unit(Chapter& c, int index, Tile dest) {
    if (index < 0 || size_t(index) >= c.units.size() || !inside(c, dest) || occupant(c, dest) >= 0)
        return false;
    c.units[index].position = dest;
    return true;
}

void rename_refs(Project& p, Table table, const string& from, const string& to) {
    auto rename = [&](string& ref) { if (ref == from) ref = to; };
    if (table == Table::Classes)
        for (auto& ch : p.characters) rename(ch.class_id);
    for (auto& c : p.chapters) {
        if (table == Table::Characters) {
            for (auto& u : c.units) rename(u.character);
            for (auto& e : c.events) rename(e.speaker);
        } else if (table == Table::Terrain) {
            for (auto& row : c.map) for (auto& t : row) rename(t);
        } else if (table == Table::Items) {
            for (auto& u : c.units) for (auto& i : u.items) rename(i);
        }
    }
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
    if (read->format != 1) // its panels would drop or break the fields of format 2
        return "Campaign Studio edits format 1 projects only. Use a text editor and fe10_campaign_check for this one.";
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

void Document::refresh() {
    if (!changed) return;
    problem = validate(project, files.root());
    limits = fe10_limits(project);
    cost = 0;
    for (const auto& file : encode(project)) cost += file.second.size();
    for (const auto& c : project.chapters)
        for (const auto& row : c.map) cost += row.size() * sizeof(string);
    changed = false;
}

string Document::replace(Project candidate) {
    if (auto error = validate(candidate, files.root()); !error.empty()) return error;
    before_change();
    project = std::move(candidate);
    chapter = std::min(chapter, int(project.chapters.size()) - 1);
    refresh();
    return {};
}
} // namespace fe10::editor
