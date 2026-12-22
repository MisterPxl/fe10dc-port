#pragma once

#include "art.hpp"
#include "preview.hpp"
#include "pick.hpp"
#include "pack.hpp"
#include "gallery.hpp"

#include <climits>
#include <set>

namespace fe10::editor {
enum class Picker { None, Open, SaveAs, Disc, Package };

// Keep filesystem pickers and window management in main.cpp. The same UI can
// run against an ImGui context with synthetic inputs and no GPU or game data.
class Studio {
public:
    Studio(fs::path example, Preview& game);
    static void configure(float density);
    void draw();
    void use(rd::Catalog units) { catalog = std::move(units); } // for a run without a disc
    void choose(const string& model) { piece.model = model; piece.closed.reset(); } // the scenery to place
    void use_marks(fs::path file); // where favourites and recent assets are kept between runs
    Gallery::Upload upload;        // puts a picture of an asset on the graphics device; none without one
    Gallery gallery;
    void open(fs::path path);
    void close();
    void picked(Picker type, const fs::path& path, const string& error);
    Picker requested = Picker::None;
    bool exiting = false;
    const Document& document() const { return doc; }
    bool playing() const { return test; }
    fs::path package_place() const; // the name to offer for a package

private:
    enum class Page { Scene, Map, Dialogue, Database, Project };
    enum class Tool { Select, Paint, Place, Goal, Height, Scenery };
    static constexpr int tool_count = int(Tool::Scenery)+1; // every table indexed by Tool asserts it
    enum class Action { New, Example, Open, Exit };
    enum class Dialog { None, Discard, Rename, Remove, Error, Checks, Help, Packed };
    enum class Id { Chapter, Unit, Database, Project, Flag };

    fs::path sample, pending_path;
    std::optional<campaign::Package> parcel; // checked, waiting for a file name; then the last one written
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
    bool vacant = false;           // format 2: the Place tool puts down free places
    struct Proposal { Project project; Tile tile; };
    std::optional<Proposal> proposed; // a unit or a goal put on a tile, committed after the map is drawn
    int record = 0, line = 0, flag_row = 0, width = 0, height = 0, level = 5;
    string brush, actor, side = "enemy";
    Prop piece{"house",{}}; // to place
    int held_prop = -1;
    Tile selected{}, hover_tile{-1,-1}, stroke{-1,-1}, cursor{-1,-1}, grip{};
    int dragged = -1;
    ImVec2 pan{};
    float zoom = 1;
    bool grid = true;
    bool beside = false;       // the grid under the picture of the scene
    Tile scene_tile{-1,-1};    // the tile last pointed at in that picture, outlined on the grid
    bool reveal = false;
    rd::Camera view{}, home{}; // edit mode: the camera asked of the game, and the one it started with
    bool steered = false, reframe = false;
    string blocked;            // what was wrong with the project when the last session started
    decltype(rd::Frame::ground) pressed{}; // the ground of the scene when the left button went down
    struct Grab { rd::Hit hit; Tile tile; }; // a model held by the pointer: where, and its tile then
    std::optional<Grab> grab;
    rd::Catalog catalog; // the characters, classes and items of the disc
    fs::path catalog_from;
    string catalog_error, unit_search, item_search;
    std::vector<rd::Piece> pieces; // the scenery of the disc, once the gallery has read it
    string pieces_error, scenery_search, scenery_family, scenery_rule, scenery_order;
    string unit_filter, unit_order;
    string shelf;                  // which assets: all, favourites or recent
    int card_size = 2;
    fs::path marks;
    std::set<string> favourites;
    std::vector<string> recent;
    string carried_record;         // a unit of the disc chosen by a click, for the Place tool of the scene
    std::optional<std::pair<string,Tile>> dropped; // a unit let go over the scene, placed after it is drawn
    bool inspecting = false;                       // the window of the selected unit

    void request(Action action);
    void apply();
    void save(bool copy);
    void package();
    void write_parcel(fs::path out);
    void fail(string why);
    void tell(string what);
    void select_chapter(int index, bool keep_session = false);
    void history(bool redo);
    void toggle_test();
    void next_test();
    void scene();
    void scene_controls();
    void steer(ImVec2 size);
    void point_at(ImVec2 origin, ImVec2 size, ImVec2 readout, bool elsewhere);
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
    bool canvas(float height); // true while it holds the pointer, the release included
    void edit_tile(const Chapter& c, Tile tile, bool down);
    // One pointer, two views: the grid and the scene both go through these.
    void press(const Chapter& c, Tile tile, bool active);
    void take(const Chapter& c, Tile tile);
    void release(const Chapter& c);
    std::optional<Prop> ghost(const Chapter& c) const;
    void turn_prop(int index);
    void carry_unit(int index, Tile to);
    // Why the game does not show the chapter as it is now. Empty without a scene: there is nothing to show.
    string unshown() const { return doc.current().radiant ? doc.unplayable : string{}; }
    void map_properties();
    void chapter_properties();
    void unit_properties(int index);
    // Format 2: side, deployment and character of a unit. True after a change, which moves every record.
    bool deployment(int index, bool lead, bool locked);
    void behaviour(Unit& unit);
    void arrival(Unit& unit, bool locked);
    void place_properties(int index);
    bool add_visit(float width = -1, float height = 34); // the button, where a visit can be. True after a change, which moves every record
    void take_disc(); // a new disc, and what the gallery has read of it
    void unit_palette();
    void scenery_palette();
    struct Card {
        string id, name, detail, about; // about: the tooltip
        Gallery::Subject look;
        art::Icon symbol = art::Icon::User; // without a picture
        string why{};             // it cannot be placed, or empty
    };
    string cards(const char* kind, const std::vector<Card>& all, const string& chosen, const string& nothing);
    void shelf_controls();
    void size_control();
    bool marked(const string& id) const; // on the chosen shelf
    void remember(const string& id);
    void keep_marks() const;
    // What a card of a panel holds over the last item: the ID of a unit, or `scenery` with the piece to place.
    string carried_unit(bool& let_go, bool& scenery);
    void put_piece(const Chapter& c, Tile tile);
    void unit_window();
    bool commit(Project next); // one undo step, refused if it would stop a scene that works
    void scenery_properties();
    void event_list();
    void event_properties();
    void database_list();
    void database_properties();
    void project_properties();
    void base_record(string& base, const char* prefix); // format 2: the disc record that a new one copies
    // Format 2: what a record changes in its copy. An empty field keeps the value of the copy, shown in grey.
    void character_values(Character& who);
    void class_values(Class& role);
    void item_values(Item& item);
    void value_grid(const char* title, std::map<string,int>& own, const std::vector<string>& names,
                    const std::map<string,int>& copied, int limit);
    bool value_field(const char* label, std::optional<int>& value, const string& copied, int minimum, int limit);
    void skill_list(Values& own, const Values* copied);
    void play_controls();
    void id_button(Id kind, const string& current);
    void rename();
    void remove_record();
    void jump(const string& path);
    void database(Table target, int index = 0);
    void edit(const char* label, string& field, float multiline = 0);
    void number(const char* label, int& field, int minimum = 1, int maximum = INT_MAX);
    void reference(const char* label, string& id, const std::vector<Record>& choices);
    void change_tool(Tool to);
};
} // namespace fe10::editor
