#pragma once

#include "art.hpp"
#include "preview.hpp"

namespace fe10::editor {
enum class Picker { None, Open, SaveAs, Disc };

// Keep filesystem pickers and window management in main.cpp. The same UI can
// run against an ImGui context with synthetic inputs and no GPU or game data.
class Studio {
public:
    Studio(fs::path example, Preview& game);
    static void configure(float density);
    void draw();
    void choose(const string& model) { piece.model = model; } // the scenery to place
    void open(fs::path path);
    void close();
    void picked(Picker type, const fs::path& path, const string& error);
    Picker requested = Picker::None;
    bool exiting = false;
    const Document& document() const { return doc; }
    bool playing() const { return test; }

private:
    enum class Page { Scene, Map, Dialogue, Database, Project };
    enum class Tool { Select, Paint, Place, Goal, Height, Scenery };
    static constexpr int tool_count = int(Tool::Scenery)+1; // every table indexed by Tool asserts it
    enum class Action { New, Example, Open, Exit };
    enum class Dialog { None, Discard, Rename, Remove, Error, Checks, Help };
    enum class Id { Chapter, Unit, Database, Project };

    fs::path sample, pending_path;
    Document doc;
    Preview& preview;
    bool test = false;
    uint32_t held = 0, taps = 0;
    Page page = Page::Map;
    Tool tool = Tool::Select;
    Table table = Table::Characters;
    Action pending{};
    Dialog dialog = Dialog::None;
    Id id_kind{};
    string draft, error, replacement, notice, filter;
    double notice_until = 0;
    int record = 0, line = 0, width = 0, height = 0, level = 5;
    string brush, actor, side = "enemy";
    Prop piece{"house",{}}; // to place
    int held_prop = -1;
    Tile selected{}, hover_tile{-1,-1}, stroke{-1,-1}, cursor{-1,-1}, grip{};
    int dragged = -1;
    ImVec2 pan{};
    float zoom = 1;
    bool grid = true;
    bool reveal = false;
    rd::Camera view{}, home{}; // edit mode: the camera asked of the game, and the one it started with
    bool steered = false;

    void request(Action action);
    void apply();
    void save(bool copy);
    void fail(string why);
    void tell(string what);
    void select_chapter(int index);
    void history(bool redo);
    void toggle_test();
    void next_test();
    void scene();
    void scene_controls();
    void steer(ImVec2 origin, ImVec2 size);
    void point_at(ImVec2 origin, ImVec2 size, ImVec2 readout);
    void game_keys();
    void sync_scene();
    void shortcuts();
    void map_keys();
    void header(float w);
    void sidebar(float h);
    void workspace();
    void inspector();
    void footer(float w);
    void popup();
    void chapter_tabs(float w);
    void toolbar(float w);
    void canvas();
    void edit_tile(const Chapter& c, Tile tile, bool down);
    void map_properties();
    void chapter_properties();
    void unit_properties(int index);
    void scenery_properties();
    void event_list();
    void event_properties();
    void database_list();
    void database_properties();
    void project_properties();
    void play_controls();
    void id_button(Id kind, const string& current);
    void rename();
    void remove_record();
    void jump(const string& path);
    void database(Table target, int index = 0);
    void edit(const char* label, string& field, float multiline = 0);
    void number(const char* label, int& field, int minimum = 1);
    void reference(const char* label, string& id, const std::vector<Record>& choices);
    void change_tool(Tool to);
};
} // namespace fe10::editor
