#pragma once

#include "art.hpp"
#include "preview.hpp"
#include "pick.hpp"
#include "pack.hpp"
#include "gallery.hpp"
#include "portrait.hpp"

#include <climits>
#include <set>

namespace fe10::editor {
enum class Picker { None, Open, SaveAs, Disc, Package, Picture, Music };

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
    static void keep_layout(const fs::path& file); // where the places of the panels are kept between runs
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
    enum class Dialog { None, Discard, Rename, Remove, Error, Help, Packed, Outside };
    // What the asset browser lists.
    enum class Source { People, Classes, Own, Scenery };
    // A document of the strip above the tool bar. `kind` is never Scene: that is a view of the map.
    struct Tab { Page kind; string chapter; Table table; int record; };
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
    string seen, fresh;            // stamps of the project on disk: the last one dealt with, and the one of the last look
    double next_look = 0;
    bool saving = false;           // the question about the files came up at a save, which goes on after the answer
    bool vacant = false;           // format 2: the Place tool puts down free places
    struct Proposal { Project project; Tile tile; };
    std::optional<Proposal> proposed; // a unit or a goal put on a tile, committed after the map is drawn
    uint64_t added = 0;            // the edition of the document with a line that nobody has written yet, or 0
    int added_line = 0;
    int writing = 0;               // the text of the line takes the caret: 1 at its end, 2 with all of it selected
    int record = 0, line = 0, flag_row = 0, width = 0, height = 0, level = 5;
    string brush, actor, side = "enemy";
    Prop piece{"house",{}}; // to place
    int held_prop = -1;
    string foremost;               // the unit of the selected tile, where several arrive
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
    std::vector<Tab> tabs;
    int tab = 0;                   // the one on the screen
    Page view_of_map = Page::Scene; // Scene or Map: the view to return to from another document
    Source source = Source::People;
    std::set<string> folded;       // rows of the outliner that are not as they start
    string outline_search;
    bool outliner_shown = true, details_shown = true, assets_shown = true, checks_shown = false;
    bool relayout = false, raise_checks = false;
    string pointed;                // what is under the pointer, for the foot of the window

    void request(Action action);
    void apply();
    void save(bool copy);
    void look_outside();
    string reload(); // the project as it is on disk. Why it cannot be read, or nothing
    template<class F> void stay(F change); // the same view after a change that may replace the whole project
    void package();
    void write_parcel(fs::path out);
    void fail(string why);
    void tell(string what);
    void select_chapter(int index, bool keep_session = false);
    void history(bool redo);
    void toggle_test();
    void next_test();
    void scene();
    void steer(ImVec2 size);
    void point_at(ImVec2 origin, ImVec2 size, bool elsewhere);
    void game_keys();
    void sync_scene();
    void shortcuts();
    void map_keys();
    void menus(float w);
    void sync_tabs();
    void go(const Tab& to);
    void tab_strip(float w);
    void toolbar(float w);
    void lay_out(ImGuiID dock, ImVec2 size);
    void outliner();
    void workspace();
    void overlay(ImVec2 top, ImVec2 area); // the buttons over the scene or the grid
    void inspector();
    void assets();
    void checks();
    void show_checks();
    void add_menu();
    void add_chapter();
    void add_record(Table to);
    void view_map(); // the map of the chapter, in the view last used
    void footer(float w);
    void popup();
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
    void unit_details(int index);
    // Format 2: side, deployment and character of a unit. True after a change, which moves every record.
    bool deployment(int index, bool lead, bool locked);
    void behaviour(Unit& unit);
    void arrival(Unit& unit, bool locked);
    bool place_properties(int index); // true after a change that moves every record
    bool stock(Place& place); // what a shop sells. True after a change that moves every record
    bool suits(const Item& item, const string& shop) const; // whether this kind of shop can sell it. True without the disc
    // A list to add an item from. `shop`: only what this kind of place sells, and none of `there`. One of the two is set by a choice.
    void item_list(const char* name, const char* hint, const string& shop, const std::vector<string>& there, string& own, string& added);
    bool add_place(); // the buttons, where a visit, a chest or a door can be. True after a change, which moves every record
    void portrait_field(Character&);
    bool part_field(Character&, campaign::Frames Character::*part); // its mouth or eyes. True while there are some
    void face_view(Character&); // the portrait as it moves, where a drag places them
    struct Sitting {             // what face_view shows, read again when a file changes
        string key, wrong;       // wrong: why something does not move
        rd::Picture still;
        rd::Moving mouth, eyes;
        std::map<std::pair<int,int>,rd::Picture> drawn; // by frame of the mouth and the eyes
        std::optional<rd::Pose> shown;
        ImVec2 size{};           // in pixels, of the picture
    } sitting;
    rd::Acting acting;
    rd::Pose pose{};
    int64_t acted = 0;           // the last step
    bool speaks = true, smiles = false;
    campaign::Frames Character::*held_part = nullptr; // dragged, and where in it the pointer is
    ImVec2 held_at{};
    void icon_field(Item&);
    void price_field(Item&);
    bool picture_field(Table, const string& id, string& path, const char* name, const char* without, int scene = -1);
    string import_picture(const fs::path& picture); // for `sitter`. Why it cannot, or nothing
    std::pair<Table,string> sitter; // the character or item whose picture is being chosen
    campaign::Frames Character::*limb = nullptr; // or, when set, the character whose mouth or eyes it is
    int backed = -1;                // or, when not negative, the line whose picture it is, in the chapter of this ID
    string Dialogue::*backing = &Dialogue::background; // and which one: background, illustration or map
    void world_fields(Dialogue&, bool mapped); // the world map of a line, and what it does there
    void music_field(Chapter&);
    string import_music(const fs::path& sound); // for `scored`, the chapter whose music is being chosen
    string scored;
    string keep(const fs::path& from, const rd::Bytes& bytes, const string& stem, const string& ending, string& name); // a copy in art/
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
    // Controls on one line, or more when the panel is narrow.
    struct Flow {
        float used = 0;
        void next(float width);
    };
    void shelf_controls(Flow& flow);
    void size_control(Flow& flow);
    bool marked(const string& id) const; // on the chosen shelf
    void remember(const string& id);
    void keep_marks() const;
    // What a card of a panel holds over the last item: the ID of a unit, or `scenery` with the piece to place.
    string carried_unit(bool& let_go, bool& scenery);
    void put_piece(const Chapter& c, Tile tile);
    bool commit(Project next); // one undo step, refused if it would stop a scene that works
    void scenery_properties();
    void event_list();
    bool line_text(Dialogue&);    // true after a change that moves every line
    void add_line(ImGuiID group); // after the selected one, ready to write. In one step with what `group` types there
    bool unwritten() const;       // there is such a line, still empty
    void settle(bool here);       // an added line without a text goes away, once somebody leaves it or, with `here`, now
    void event_properties();
    void walk_fields();
    void moment_fields(int index); // when the lines of a moment play
    void flag_boxes(const char* title, std::vector<string>& sets, const string& prefix = "flag");
    void member_boxes(const char* title, const string& prefix, std::vector<string>& people); // of the army
    void ways_on();
    void door_boxes(std::vector<Tile>& opens); // that a moment opens
    void also_boxes(int moment);
    void database_list();
    void database_properties();
    void project_properties();
    void base_record(string& base, const char* prefix); // format 2: the disc record that a new one copies
    // Format 2: what a record changes in its copy. An empty field keeps the value of the copy, shown in grey.
    void character_values(Character& who);
    void class_values(Class& role);
    void item_values(Item& item);
    void terrain_values(Terrain& t);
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
