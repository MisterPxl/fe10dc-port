// Exercise our actual ImGui widgets. No SDL window, clipboard, GPU or game.
#include "ui.hpp"
#include <imgui_internal.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>

using namespace fe10::editor;
using namespace ImGui;

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr, "Editor UI check failed on line %d: %s\n", __LINE__, #test); \
    return 1; \
} } while (false)

struct Scratch {
    fs::path path;
    ~Scratch() { std::error_code ec; fs::remove_all(path, ec); }
};

// The pointer and the keys on one Studio. It finds a widget by the name that ui.hpp notes, wherever the panels are.
struct Hands {
    static inline std::map<string,ui::Spot> places; // of the last frame
    static inline string last;                      // clicked by name
    Studio& studio;

    void frame() {
        places.clear();
        ui::spots = &places;
        NewFrame();
        studio.draw();
        Render();
    }
    static bool sees(const string& name) { return places.count(name) != 0; }
    static ui::Spot spot(const string& name) {
        const auto found = places.find(name);
        if (found != places.end()) return found->second;
        std::fprintf(stderr,"The editor does not show \"%s\", after a click on \"%s\".\n",name.c_str(),last.c_str());
        std::exit(1);
    }
    // In the middle of the widget, after its panel has scrolled to it.
    ImVec2 at(const string& name) {
        auto middle = [&] { const auto s = spot(name); return (s.low+s.high)*.5f; };
        // A panel that has just become shorter loses its scrollbar one frame later. The text then wraps at another
        // place and moves what is below it, or not: that depends on the fonts of the system.
        for (int i = 0; i < 4; ++i) {
            const auto before = middle();
            frame();
            const auto now = middle();
            if (now.x == before.x && now.y == before.y) break;
        }
        for (auto* window : GetCurrentContext()->Windows) {
            const auto* parent = window->ParentWindow;
            if (!window->Active || !parent || window->ScrollMax.y <= 0) continue;
            if (string(parent->Name) != (name.rfind("tree/",0) == 0 ? "Outliner" : "Details")) continue;
            const auto rect = window->InnerRect;
            const auto now = middle();
            if (now.x < rect.Min.x || now.x > rect.Max.x || (now.y > rect.Min.y+12 && now.y < rect.Max.y-12)) continue;
            SetScrollY(window,std::clamp(window->Scroll.y+now.y-rect.GetCenter().y,0.f,window->ScrollMax.y));
            frame(); frame();
        }
        return middle();
    }
    // Tile (2,1) is in the middle of the picture, see Capture::shape.
    static ImVec2 tile(int x, int y) {
        const auto s = spot("picture");
        return (s.low+s.high)*.5f+ImVec2(float(x-2),float(y-1))*side();
    }
    static float side() { const auto s = spot("picture"); return (s.high.x-s.low.x)/8; }
    ImVec2 cell(int x, int y) const { // of the grid
        const auto s = spot("cells");
        const auto& map = studio.document().current().map;
        const ImVec2 one{(s.high.x-s.low.x)/float(map.front().size()),(s.high.y-s.low.y)/float(map.size())};
        return s.low+ImVec2((x+.5f)*one.x,(y+.5f)*one.y);
    }
    void move(ImVec2 to) { GetIO().AddMousePosEvent(to.x,to.y); frame(); }
    void hold(bool down, int button = 0) { GetIO().AddMouseButtonEvent(button,down); frame(); }
    void click(ImVec2 where, int button = 0) { move(where); hold(true,button); hold(false,button); frame(); }
    void click(const string& name) { click(at(name)); last = name; }
    void choose(const string& list, const string& option) { click(list); click(list+"/"+option); }
    void sweep(ImVec2 from, ImVec2 to) { move(from); hold(true); move(to); frame(); frame(); hold(false); frame(); }
    void carry(const string& name, ImVec2 to) { // a card
        const auto from = at(name);
        move(from); hold(true); move(from-ImVec2(30,0)); move(to); frame(); hold(false); frame(); frame();
    }
    void key(ImGuiKey code) { GetIO().AddKeyEvent(code,true); frame(); GetIO().AddKeyEvent(code,false); frame(); }
    void write(const string& text) { GetIO().AddInputCharactersUTF8(text.c_str()); frame(); frame(); }
    void fill(const string& name, const char* typed) {
        click(name);
        key(ImGuiKey_End);
        for (int i=0; i<4; ++i) key(ImGuiKey_Backspace);
        write(typed);
        const auto* view = FindWindowByName("Viewport"); // elsewhere, to leave the field
        click(ImVec2(view->Pos.x+30,view->Pos.y+view->Size.y-20));
    }
};

static int run() {
    auto root = fs::temp_directory_path() / ("fe10-studio-" +
        std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    CHECK(fs::create_directory(root));
    Scratch scratch{root};
    struct Capture : Preview {
        int chapter = -1, launches = 0, reloads = 0;
        uint32_t buttons = 0;
        bool playing = false, editing = false;
        decltype(Chapter::map) shown; // the terrain last sent to the game
        void start(const Project& p, int index, bool run) override {
            ++launches;
            chapter = index;
            playing = run;
            editing = false;
            state = Live;
            frame.x = 16;
            frame.y = 18;
            frame.width = 1280;
            frame.height = 733;
            frame.camera = {{7.5f,6.5f,-1},0,40,16};
            image = 1;
            shape(p,index);
        }
        // Straight above the chapter, tile (2,1) in the middle, 8 tiles across. It leans enough for a
        // height to move the ground on the picture, as under the game's camera.
        void shape(const Project& p, int index) {
            const auto& c = p.chapters[index];
            shown = c.map;
            if (!c.radiant) return;
            const Tile at = c.radiant->origin;
            frame.map_width = frame.map_height = 32;
            const float view[3][4] = {{1,0,0,-(at.x+2.5f)},{0,-1,0,at.y+1.5f},{0,0,-1,-10}};
            std::memcpy(frame.view,view,sizeof view);
            const float across = 2.f/8, down = across*1280/733;
            const float projection[4][4] = {{across,0,0,0},{0,down,down,9*down},{0,0,1,0},{0,0,0,1}};
            std::memcpy(frame.projection,projection,sizeof projection);
            for (int y = 0; y < 32; ++y)
                for (int x = 0; x < 32; ++x)
                    for (int i = 0; i < 4; ++i) {
                        const Tile t{x-at.x,y-at.y};
                        frame.ground[x+64*y][i] = inside(c,t) ? -height_at(c,t.x+i%2,t.y+i/2)/10.f : -1.f;
                    }
        }
        void edit(const Project& p, int index) override {
            start(p,index,false);
            editing = true;
        }
        bool reload(const Project& p, int index) override {
            ++reloads;
            shape(p,index);
            return editing && index == chapter; // another chapter needs a new session
        }
        void look(const rd::Camera& c) override { frame.camera = c; }
        void stop() override { state = Idle; }
        void input(uint32_t held, uint32_t taps) override { buttons |= held | taps; }
        void select_disc(const fs::path&) override {}
    } capture;
    Studio studio(".",capture);
    const auto& doc = studio.document();
    auto& io = GetIO();
    Hands hands{studio};
    auto frame = [&] { hands.frame(); };
    auto click = [&](const string& name) { hands.click(name); };
    auto key = [&](ImGuiKey code) { hands.key(code); };
    auto tile = Hands::tile;

    frame(); frame();
    CHECK(GetDrawData()->TotalVtxCount > 500 && doc.example && !doc.dirty());
    auto original = encode(doc.project);
    auto& p = doc.project;
    CHECK(capture.state == Preview::Live && !capture.playing && capture.editing && capture.chapter == 0);
    // The Scene view steers the game's camera: right drag turns, middle drag moves, the wheel zooms.
    auto drag = [&](int button, float dx, float dy) {
        const auto from = tile(2,1);
        hands.move(from);
        hands.hold(true,button);
        hands.move(from+ImVec2(dx,dy));
        hands.hold(false,button);
    };
    const auto& seen = capture.frame.camera;
    drag(1,40,-20);
    CHECK(std::abs(seen.yaw-12) < 1e-3f && std::abs(seen.pitch-46) < 1e-3f && seen.distance == 16);
    drag(2,0,0);
    CHECK(seen.target[0] == 7.5f && seen.target[1] == 6.5f);
    drag(2,-30,0); // the ground follows the pointer to the left, so the target goes right of the view
    CHECK(seen.target[0] > 7.5f && seen.target[2] == -1 && std::abs(seen.yaw-12) < 1e-3f);
    io.AddMouseWheelEvent(0,1); frame();
    CHECK(std::abs(seen.distance-14.4f) < 1e-3f && capture.launches == 1);
    // The tools act on the picture as on the grid.
    auto stroke = [&](Tile from, Tile to) { hands.sweep(tile(from.x,from.y),tile(to.x,to.y)); };
    auto pick_up = [&](Tile at) { hands.click(tile(at.x,at.y),1); };
    auto undo = [&] { click("undo"); return encode(p) == original && capture.launches == 1; };
    key(ImGuiKey_2); // Paint
    stroke({1,1},{3,1});
    for (int x=1; x<=3; ++x) CHECK(p.chapters[0].map[1][x] == "bank");
    CHECK(undo());
    pick_up({2,0}); // a right click that does not drag takes the terrain
    stroke({0,0},{0,0});
    CHECK(p.chapters[0].map[0][0] == "ford" && std::abs(seen.yaw-12) < 1e-3f);
    CHECK(undo());
    pick_up({0,0});
    key(ImGuiKey_1); // Select: drag a unit
    stroke({0,1},{1,1});
    CHECK(same(p.chapters[0].units[0].position,{1,1}));
    CHECK(undo());
    key(ImGuiKey_3); // Place
    stroke({1,1},{1,1});
    CHECK(p.chapters[0].units.size() == 3 && doc.problem.empty());
    CHECK(undo());
    key(ImGuiKey_4); // Goal
    stroke({1,1},{1,1});
    CHECK(same(p.chapters[0].reach->target,{1,1}));
    CHECK(undo());
    key(ImGuiKey_5); // Height: the lowered ground must not slide the next tile under a still pointer
    stroke({2,1},{2,1});
    int changed = 0;
    for (auto& row : p.chapters[0].heights) changed += int(std::count_if(row.begin(),row.end(),[](int h) { return h != 10; }));
    CHECK(changed == 4 && p.chapters[0].heights[1][2] == 5 && p.chapters[0].heights[2][3] == 5);
    CHECK(undo());
    key(ImGuiKey_6); // Scenery: place, turn with the handle, drag
    studio.choose("fence-long");
    stroke({1,0},{1,0});
    CHECK(p.chapters[0].props.size() == 1 && p.chapters[0].props[0].turn == 0);
    hands.click((tile(1,0)+tile(2,0))*.5f-ImVec2(0,.95f*Hands::side()+18)); // above the fence
    CHECK(p.chapters[0].props.size() == 1 && p.chapters[0].props[0].turn == 1);
    stroke({1,0},{2,0});
    CHECK(same(p.chapters[0].props[0].position,{2,0}) && doc.problem.empty());
    click("undo"); click("undo");
    CHECK(undo());
    key(ImGuiKey_1);
    studio.choose("house"); // as the grid checks below expect
    // A model is taken where it is seen: a unit by the body, a tree by the crown, a tile above its own.
    auto above = [&](int x, int y) { return tile(x,y)-ImVec2(0,Hands::side()); };
    auto drag_model = [&](ImVec2 from, ImVec2 to) { hands.sweep(from,to); };
    drag_model(above(0,1),above(1,1));
    CHECK(same(p.chapters[0].units[0].position,{1,1}));
    CHECK(undo());
    key(ImGuiKey_6);
    studio.choose("tree");
    stroke({1,1},{1,1});
    key(ImGuiKey_1); // Select takes scenery by its model too
    drag_model(above(1,1),above(2,1));
    CHECK(p.chapters[0].props.size() == 1 && same(p.chapters[0].props[0].position,{2,1}));
    click("undo");
    CHECK(undo());
    studio.choose("house");
    key(ImGuiKey_1);
    // The grid under the picture: one document and one gesture for both, without a new session.
    key(ImGuiKey_G); frame();
    auto low = [&](int x, int y) { return hands.cell(x,y); };
    auto high = tile; // in the picture, now smaller
    int sent = capture.reloads;
    key(ImGuiKey_2); // Paint, still with bank
    drag_model(low(1,1),low(3,1));
    for (int x=1; x<=3; ++x) CHECK(p.chapters[0].map[1][x] == "bank");
    CHECK(capture.shown[1][3] == "bank" && capture.reloads > sent); // the game has it in the same frame
    CHECK(undo());
    drag_model(high(1,1),high(1,1));
    CHECK(p.chapters[0].map[1][1] == "bank" && p.chapters[0].map[1][2] == "ford");
    CHECK(undo());
    key(ImGuiKey_1);
    drag_model(low(0,1),low(1,1));
    CHECK(same(p.chapters[0].units[0].position,{1,1}));
    CHECK(undo());
    drag_model(low(0,1),high(1,1)); // a gesture ends in the view where it began
    CHECK(encode(p) == original);
    drag_model(high(0,1),low(1,1));
    CHECK(encode(p) == original);
    key(ImGuiKey_G); frame();
    stroke({0,1},{1,1}); // the picture has its place back
    CHECK(same(p.chapters[0].units[0].position,{1,1}));
    CHECK(undo());
    // A new session of the same chapter takes the designer's camera.
    capture.state = Preview::Idle;
    frame(); frame();
    CHECK(capture.launches == 2 && std::abs(seen.yaw-12) < 1e-3f && std::abs(seen.distance-14.4f) < 1e-3f);
    // The grid, in the place of the picture.
    click("map");
    auto cell = [&](int x, int y) { return hands.cell(x,y); };
    click("Paint"); // still with bank
    hands.sweep(cell(1,1),cell(3,1));
    CHECK(doc.dirty() && doc.problem.empty());
    for (int x=1; x<=3; ++x) CHECK(p.chapters[0].map[1][x] == "bank");
    CHECK(capture.launches == 2 && capture.reloads > 0 && capture.state == Preview::Live); // the edit session stays up
    click("undo");
    CHECK(encode(p) == original && !doc.dirty());
    click("redo");
    CHECK(doc.dirty() && p.chapters[0].map[1][2] == "bank");
    click("undo");
    key(ImGuiKey_1);
    hands.sweep(cell(0,1),cell(1,1));
    CHECK(same(p.chapters[0].units[0].position,{1,1}));
    click("undo");
    click("Place");
    hands.click(cell(1,1));
    CHECK(p.chapters[0].units.size() == 3 && doc.problem.empty());
    click("undo");
    click("Goal");
    hands.click(cell(1,1));
    CHECK(same(p.chapters[0].reach->target,{1,1}));
    click("undo");
    // The footer has a line for every tool, hidden while a notice shows.
    io.DeltaTime = 5; frame();
    io.DeltaTime = 1.f/60;
    for (auto code : {ImGuiKey_1,ImGuiKey_2,ImGuiKey_3,ImGuiKey_4,ImGuiKey_5,ImGuiKey_6}) { key(code); frame(); }
    click("Height");
    hands.sweep(cell(1,1),cell(3,1));
    CHECK(p.chapters[0].heights.size() == 4 && p.chapters[0].heights[1] == std::vector<int>({10,5,5,5,5,10}));
    CHECK(p.chapters[0].heights[0] == std::vector<int>(6,10));
    click("undo"); // the whole stroke
    CHECK(encode(p) == original && !doc.dirty());
    // Scenery: a fence on free ground, moved, turned by the model, removed with undo.
    click("Scenery");
    hands.click(cell(1,0)); // a house does not fit at (1,0): the enemy stands in its way
    CHECK(p.chapters[0].props.empty());
    studio.choose("fence");
    hands.click(cell(1,0));
    CHECK(p.chapters[0].props.size() == 1 && p.chapters[0].props[0].model == "fence" && same(p.chapters[0].props[0].position,{1,0}));
    hands.sweep(cell(1,0),cell(2,0));
    CHECK(p.chapters[0].props.size() == 1 && same(p.chapters[0].props[0].position,{2,0}) && doc.problem.empty());
    click("undo"); click("undo");
    CHECK(encode(p) == original && !doc.dirty());
    key(ImGuiKey_1);

    // The outliner leads everywhere, and what it opens becomes a tab.
    const string ford = "tree/chapter/"+p.chapters[0].id, beacon = "tree/chapter/"+p.chapters[1].id;
    const string enemy = p.chapters[0].units[1].id;
    click(ford+"/unit/"+enemy);
    CHECK(Hands::sees("rename/"+enemy) && Hands::sees("cells")); // its details, and the view stays the grid
    click("scene");
    CHECK(Hands::sees("picture") && Hands::sees("rename/"+enemy));
    click(beacon);
    frame();
    CHECK(doc.chapter == 1 && capture.chapter == 1 && capture.editing);
    CHECK(Hands::sees("tab/"+p.chapters[0].name) && Hands::sees("tab/"+p.chapters[1].name));
    click(beacon+"/dialogue");
    click("add line");
    CHECK(p.chapters[1].events.size() == 2);
    click("undo");
    CHECK(encode(p) == original);
    click("tree/database/Characters");
    click("add entry");
    CHECK(p.characters.size() == 3 && doc.problem.empty());
    click("undo");
    click("entry/"+p.characters[0].id);
    click("duplicate");
    CHECK(p.characters.size() == 3 && p.characters[1].id == p.characters[0].id+"_1" && p.characters[1].class_id == p.characters[0].class_id && doc.problem.empty());
    CHECK(Hands::sees("entry/"+p.characters[1].id));
    click("undo");
    CHECK(encode(p) == original && doc.chapter == 1);
    click("tab/"+p.chapters[0].name); // each chapter keeps its tab
    CHECK(doc.chapter == 0 && Hands::sees("picture"));
    click("close/"+p.chapters[0].name);
    CHECK(!Hands::sees("tab/"+p.chapters[0].name) && doc.chapter == 1 && encode(p) == original);
    click("tab/Characters");
    CHECK(Hands::sees("entry/"+p.characters[0].id));
    click("close/Characters");
    CHECK(!Hands::sees("entry/"+p.characters[0].id) && !Hands::sees("tab/Characters"));
    // A panel closes and comes back from the Window menu.
    click(beacon);
    click("menu/Window"); click("menu/Outliner");
    frame();
    CHECK(!Hands::sees("outline"));
    click("menu/Window"); click("menu/Reset layout");
    frame(); frame();
    CHECK(Hands::sees("outline") && Hands::sees("source/people"));
    click("add menu"); click("menu/New chapter");
    CHECK(doc.chapter == 2 && p.chapters.size() == 3 && doc.problem.empty());
    click("undo");
    CHECK(p.chapters.size() == 2 && encode(p) == original);

    click(ford);
    click("test");
    CHECK(studio.playing() && capture.playing && capture.chapter == 0);
    frame();
    CHECK(!Hands::sees("outline") && !Hands::sees("source/people")); // the picture has their room
    key(ImGuiKey_Space);
    key(ImGuiKey_RightArrow);
    key(ImGuiKey_X);
    CHECK((capture.buttons & rd::Right) && (capture.buttons & rd::Confirm) && (capture.buttons & rd::Cancel));
    int runs = capture.launches;
    key(ImGuiKey_R);
    CHECK(capture.launches == runs+1);
    capture.state = Preview::Victory;
    key(ImGuiKey_Enter);
    CHECK(capture.chapter == 1 && studio.playing());
    key(ImGuiKey_Escape);
    CHECK(!studio.playing() && !capture.playing && encode(p) == original);
    key(ImGuiKey_F5);
    CHECK(studio.playing() && capture.playing);
    key(ImGuiKey_F5);
    CHECK(!studio.playing() && encode(p) == original);

    click("settings");
    click("field/Display name");
    io.AddInputCharactersUTF8("ABC"); frame();
    io.AddInputCharactersUTF8("D"); frame();
    CHECK(p.name.find("ABCD") != string::npos && doc.dirty());
    click("undo");
    CHECK(!doc.dirty() && encode(p) == original);
    click("redo");
    click("save"); // the example is never written: a copy
    CHECK(studio.requested == Picker::SaveAs);
    studio.picked(Picker::SaveAs,root,{});
    frame();
    CHECK(!doc.example && !doc.dirty() && doc.root() == root);
    auto saved = encode(p);
    studio.open(root / "campaign.json");
    frame();
    CHECK(encode(p) == saved && doc.problem.empty());
    frame();
    {
        // Another program writes the project. Without changes here it is read again, in the same view.
        auto look = [&] { io.DeltaTime = 1.1f; for (int i = 0; i < 4; ++i) frame(); io.DeltaTime = 1.f/60; frame(); };
        auto elsewhere = [&](const string& name) {
            Document other;
            if (!other.open(root).empty()) return false;
            other.before_change();
            other.current().name = name;
            return other.save().empty();
        };
        look();
        click(beacon);
        CHECK(doc.chapter == 1 && elsewhere("First"));
        look();
        CHECK(p.chapters[0].name == "First" && !doc.dirty() && doc.chapter == 1 && !Hands::sees("reload"));
        // With changes here, it is a question. Later leaves both, and the save asks again.
        click("add chapter");
        CHECK(doc.dirty() && elsewhere("Second"));
        look();
        CHECK(Hands::sees("reload") && Hands::sees("keep mine") && Hands::sees("copy mine") && p.chapters[0].name == "First");
        click("cancel");
        look();
        CHECK(!Hands::sees("reload") && doc.dirty());
        click("save");
        CHECK(Hands::sees("reload"));
        click("reload");
        CHECK(!Hands::sees("reload") && !doc.dirty() && p.chapters.size() == 2 && p.chapters[0].name == "Second");
        click("undo");
        CHECK(doc.dirty() && p.chapters.size() == 3 && p.chapters[0].name == "First");
        CHECK(elsewhere("Third"));
        click("save");
        click("keep mine"); // and the save goes on
        CHECK(!doc.dirty() && p.chapters[0].name == "First");
        Document other;
        CHECK(other.open(root).empty() && other.project.chapters.size() == 3 && other.current().name == "First");
        // Unreadable: the reason, and what is here stays.
        const auto kept = encode(p);
        std::ofstream(root / "campaign.json") << "{";
        look();
        CHECK(Hands::sees("reload") && encode(p) == kept);
        click("reload");
        CHECK(Hands::sees("reload") && encode(p) == kept);
        click("keep mine");
        CHECK(doc.dirty());
        click("save");
        CHECK(!doc.dirty() && other.open(root).empty() && encode(other.project) == kept);
    }
    frame();
    click("add chapter");
    CHECK(doc.dirty());
    studio.close();
    frame(); frame();
    CHECK(!studio.exiting);
    key(ImGuiKey_Escape);
    CHECK(!studio.exiting && doc.dirty());
    click("undo");
    CHECK(!doc.dirty());
    // The smallest window: every tool is there, and none covers another.
    io.DisplaySize = {1000,640};
    frame(); frame();
    float reached = 0;
    for (auto* name : {"save","undo","redo","Select","Paint","Place","Goal","Height","Scenery","add menu","test","package","settings"}) {
        const auto s = Hands::spot(name);
        CHECK(s.low.x >= reached && s.high.x <= 1000);
        reached = s.high.x;
    }
    for (auto k : {ImGuiKey_1,ImGuiKey_2,ImGuiKey_3,ImGuiKey_4,ImGuiKey_F5,ImGuiKey_Escape}) key(k);
    studio.close();
    CHECK(studio.exiting);

    // The asset browser: drag a unit of the disc onto the scene. A hand-made catalogue.
    io.DisplaySize = {1280,800};
    Capture placed;
    Studio desk(".",placed);
    rd::Catalog catalog;
    catalog.jobs = {{"JID_BLADE","Myrmidon","IID_BRONZESWORD",6,18,30}};
    catalog.people = {{"PID_EDDIE","Edward","JID_BLADE",2,false,true},{"PID_NOBODY","Myrmidon","JID_BLADE",0,true}};
    catalog.gear = {{"IID_BRONZESWORD","Bronze Sword","sword","E",50,7}};
    desk.use(catalog);
    Hands user{desk};
    user.frame(); user.frame(); user.frame();
    // A drop replaces the project: read it again each time.
    auto units = [&]() -> const auto& { return desk.document().project.chapters[0].units; };
    const auto before = encode(desk.document().project);
    user.click("source/people");
    user.carry("card/PID_EDDIE",tile(2,1));
    CHECK(units().size() == 3 && units()[2].character == "pid_eddie" && units()[2].side == "enemy");
    CHECK(units()[2].items.empty() && desk.document().problem.empty());
    CHECK(Hands::sees("rename/"+units()[2].id) && Hands::sees("class")); // the details are the new unit's
    user.click("undo");
    CHECK(encode(desk.document().project) == before); // one drop is one step
    user.click("source/classes");
    user.carry("card/JID_BLADE",tile(0,1)); // onto the player: same unit and side, another class
    CHECK(units().size() == 2 && units()[0].id == "courier" && units()[0].side == "player");
    CHECK(units()[0].character == "jid_blade_1" && desk.document().problem.empty());
    // The same on the grid under the scene.
    user.click("undo"); // a person stands once beside the player
    CHECK(encode(desk.document().project) == before);
    user.key(ImGuiKey_G);
    user.click("source/people");
    user.carry("card/PID_EDDIE",user.cell(2,1));
    CHECK(units().size() == 3 && same(units()[2].position,{2,1}));
    const auto newcomer = "rename/"+units()[2].id;
    user.click(user.cell(4,2));
    CHECK(!Hands::sees(newcomer));
    user.click(user.cell(2,1));
    CHECK(Hands::sees(newcomer));

    // Cards: a click takes a unit to a tile, a right click marks a favourite; marks last between two runs.
    const auto marks = root / "marks";
    auto kept = [&] {
        std::ifstream in(marks);
        return std::string(std::istreambuf_iterator<char>(in),{});
    };
    for (int run_again = 0; run_again < 2; ++run_again) {
        Capture seen_by;
        Studio shelf(".",seen_by);
        shelf.use(catalog);
        shelf.use_marks(marks);
        const auto& mine = shelf.document();
        Hands hand{shelf};
        hand.frame(); hand.frame(); hand.frame();
        const auto clean = encode(mine.project);
        const string eddie = "card/PID_EDDIE";
        auto place = [&] {
            hand.click(eddie);
            hand.click(tile(2,1));
            return mine.project.chapters[0].units.size() == 3 &&
                   mine.project.chapters[0].units[2].character == "pid_eddie";
        };
        auto mark = [&] { hand.click(hand.at(eddie),1); };
        auto take_back = [&] { hand.click("undo"); return encode(mine.project) == clean && !mine.can_undo(); };
        if (!run_again) {
            CHECK(place() && take_back()); // one step
            mark();
            CHECK(kept().find("* PID_EDDIE\n") != std::string::npos);
            hand.choose("shelf","favourites");
            CHECK(place() && take_back());
            mark(); // no favourite any more: the card leaves the shelf
            CHECK(kept().find("* PID_EDDIE") == std::string::npos);
            CHECK(!Hands::sees(eddie) && encode(mine.project) == clean);
            hand.choose("shelf","");
            CHECK(place());
            hand.choose("shelf","chapter");
            mark();
            CHECK(kept().find("* PID_EDDIE\n") != std::string::npos);
            mark();
            CHECK(kept().find("* PID_EDDIE") == std::string::npos && take_back());
            CHECK(!Hands::sees(eddie)); // nobody of the disc stands there any more
            hand.choose("shelf","");
            mark();
            const auto slider = Hands::spot("card size");
            hand.click(ImVec2(slider.low.x+5,(slider.low.y+slider.high.y)*.5f)); // the smallest size: a list
            CHECK(kept().find("# 0\n") == 0 && kept().find("* PID_EDDIE\n") != std::string::npos);
        } else {
            hand.choose("shelf","favourites");
            CHECK(place() && take_back());
        }
    }

    // What the game cannot show is refused, or said on the picture, and never freezes the scene in silence.
    Document made;
    made.create();
    made.project.terrain.push_back({{"lake","Lake"},"deep"});
    made.project.chapters[0].map[0][0] = "lake";
    made.project.chapters[0].map[0][1] = "path";
    CHECK(made.save(root / "blank").empty());
    Capture field;
    Studio bench(root / "blank",field);
    const auto& work = bench.document();
    const auto& land = work.project;
    Hands worker{bench};
    auto step = [&] { worker.frame(); };
    auto press = [&](ImGuiKey code) { worker.key(code); };
    auto sweep = [&](ImVec2 from, ImVec2 to) { worker.sweep(from,to); };
    auto tap = [&](ImVec2 where) { worker.click(where); };
    auto shown = [&] { return Hands::sees("remove unit"); };
    auto drawn = [&](ImU32 color) {
        for (const auto* list : GetDrawData()->CmdLists)
            for (const auto& v : list->VtxBuffer) if (v.col == color) return true;
        return false;
    };
    const ImU32 warning = IM_COL32(24,24,24,235);
    step(); step();
    const auto empty_field = encode(land);
    CHECK(field.editing && work.unplayable.empty());
    press(ImGuiKey_3); // the first click of a new project places an enemy that the game takes
    tap(tile(2,2));
    CHECK(land.chapters[0].units.size() == 2 && land.chapters[0].units[1].character == "raider");
    CHECK(work.problem.empty() && work.unplayable.empty());
    worker.click("undo");
    CHECK(encode(land) == empty_field);
    press(ImGuiKey_6);
    bench.choose("fence");
    tap(tile(3,1));
    CHECK(land.chapters[0].props.size() == 1);
    const auto fenced = encode(land);
    press(ImGuiKey_1);
    sweep(tile(1,3),tile(3,1)); // a unit let go on scenery stays, without a step to undo
    CHECK(encode(land) == fenced);
    worker.click("undo");
    CHECK(encode(land) == empty_field && !work.can_undo() && work.can_redo());
    worker.click("redo"); // Redo
    CHECK(encode(land) == fenced);
    for (auto tool : {ImGuiKey_3,ImGuiKey_4}) { // nor a new unit, nor the goal: a message says why
        press(tool);
        tap(tile(3,1));
        CHECK(encode(land) == fenced && work.unplayable.empty());
        press(ImGuiKey_Escape);
    }
    // The details stay those of a unit through the undo of another change.
    press(ImGuiKey_1);
    tap(tile(1,3));
    CHECK(shown());
    worker.click("undo");
    CHECK(encode(land) == empty_field && shown());
    worker.click("redo"); // Redo
    CHECK(encode(land) == fenced && shown());
    tap(tile(4,2)); // an empty tile has its own
    CHECK(!shown());
    // The paint shows its colour under the pointer: a Meadow is the preset "plain".
    press(ImGuiKey_2);
    io.AddMousePosEvent(tile(2,2).x,tile(2,2).y); step(); step();
    const auto& meadow = rd::look_of("grass").color;
    CHECK(drawn(IM_COL32(meadow[0],meadow[1],meadow[2],110)));
    // Deep water under the leader: the picture says that it is out of date.
    auto take_from = [&](Tile at) { worker.click(tile(at.x,at.y),1); };
    take_from({0,0});
    CHECK(!drawn(warning));
    tap(tile(1,3));
    CHECK(land.chapters[0].map[3][1] == "lake" && work.problem.empty() && !work.unplayable.empty() && drawn(warning));
    // A session that could not start on it tries again by itself, once, when it is mended.
    field.state = Preview::Idle;
    step();
    field.state = Preview::Error;
    const int tries = field.launches;
    step(); step();
    CHECK(field.launches == tries && field.state == Preview::Error);
    worker.click("undo");
    CHECK(encode(land) == fenced && field.launches == tries+1 && field.state == Preview::Live && !drawn(warning));
    field.state = Preview::Error; // another failure waits for Retry
    worker.click("redo"); worker.click("undo");
    CHECK(field.launches == tries+1);
    field.state = Preview::Live;
    step();
    take_from({1,0}); // Road
    // The same view after an undo: a second click on the same pixel paints the same tile.
    worker.click("map");
    press(ImGuiKey_1);
    tap(worker.cell(2,2));
    io.AddMouseWheelEvent(0,6); step(); step();
    press(ImGuiKey_2);
    const auto unpainted = encode(land);
    const auto* bench_view = FindWindowByName("Viewport");
    const ImVec2 pixel = bench_view->Pos+bench_view->Size*ImVec2(.7f,.3f);
    auto painted = [&] {
        tap(pixel);
        return encode(land);
    };
    const auto once = painted();
    CHECK(once != unpainted);
    worker.click("undo");
    CHECK(encode(land) == unpainted && painted() == once);
    worker.click("undo");
    // A card of scenery dragged onto the map places its piece. Without a disc the presets are the cards.
    {
        Capture garden;
        Studio yard(root / "blank",garden);
        const auto& grown = yard.document();
        Hands gardener{yard};
        gardener.frame(); gardener.frame();
        gardener.key(ImGuiKey_6); gardener.frame();
        const auto clean = encode(grown.project);
        const string first_card = string("card/")+rd::sceneries[0].key;
        gardener.carry(first_card,tile(0,1));
        const auto& placed_props = grown.project.chapters[0].props;
        CHECK(placed_props.size() == 1 && placed_props[0].model == rd::sceneries[0].key);
        CHECK(same(grown.project.chapters[0].props[0].position,{0,1}) && grown.problem.empty());
        gardener.click("undo");
        CHECK(encode(grown.project) == clean && !grown.can_undo());

        // Q and E turn the next piece, also while its card is carried.
        for (int i = 0; i < 3; ++i) gardener.key(ImGuiKey_E);
        const auto from = gardener.at(first_card);
        gardener.move(from); gardener.hold(true); gardener.move(from-ImVec2(30,0));
        gardener.key(ImGuiKey_Q);
        gardener.move(tile(0,1)); gardener.frame();
        gardener.hold(false); gardener.frame();
        CHECK(grown.project.chapters[0].props.size() == 1 && grown.project.chapters[0].props[0].turn == 2);
    }

    // Format 2: the army, free places, flags and disc records. Scene and Layout show a chapter, F5 plays it.
    Capture story;
    Studio saga(".",story);
    Hands writer{saga};
    auto turn = [&] { writer.frame(); };
    auto hit = [&](const string& name) { writer.click(name); };
    auto pick = [&](const string& list, const string& option) { writer.choose(list,option); };
    auto type = [&](ImGuiKey code) { writer.key(code); };
    turn(); turn();
    saga.open("../river-post-2");
    turn(); turn();
    const auto& tale = saga.document();
    const auto& q = tale.project;
    CHECK(tale.army() && !tale.dirty() && story.state == Preview::Live && story.editing && story.chapter == 0);
    const auto whole = encode(q);
    auto back = [&] { hit("undo"); return encode(q) == whole && !tale.dirty(); };
    type(ImGuiKey_F5);
    turn();
    CHECK(saga.playing() && story.playing && story.chapter == 0);
    type(ImGuiKey_Escape);
    turn();
    CHECK(!saga.playing() && !story.playing && story.editing);
    auto open_chapter = [&](const string& id) { hit("tree/chapter/"+id); if (Hands::sees("map")) hit("map"); }; // in Layout
    auto square = [&](Tile at) { writer.click(writer.cell(at.x,at.y)); };
    open_chapter("beacon");
    CHECK(story.editing && story.chapter == 1);
    square(q.chapters[1].units[1].position); // the free place
    pick("deployment",""); // someone in particular
    CHECK(q.chapters[1].units[1].character == "ivo" && q.chapters[1].units[1].deploy == "forced" && tale.problem.empty());
    pick("deployment","free"); // and free again
    CHECK(encode(q) == whole);
    hit("undo");
    CHECK(q.chapters[1].units[1].character == "ivo");
    CHECK(back());
    square(q.chapters[1].units[3].position); // a Night Watch: the other one keeps this character out of the army
    pick("behaviour","wait");
    CHECK(q.chapters[1].units[3].ai == "wait" && tale.problem.empty());
    pick("behaviour","advance"); // and the first one again
    CHECK(encode(q) == whole);
    hit("undo");
    CHECK(q.chapters[1].units[3].ai == "wait" && back());
    pick("behaviour","walk"); // to the tile it stands on, until the fields say another
    const auto from = q.chapters[1].units[3].position;
    CHECK(q.chapters[1].units[3].to && same(*q.chapters[1].units[3].to,from) && tale.problem.empty());
    const auto east = writer.at("field/Goes to X");
    const bool edge = from.x+1 == int(q.chapters[1].map.front().size());
    writer.click(ImVec2(Hands::spot("field/Goes to X").high.x-(edge ? 34 : 8),east.y));
    CHECK(q.chapters[1].units[3].to->x == from.x+(edge ? -1 : 1) && tale.problem.empty());
    hit("scene"); // marks the tile too
    hit("map");
    pick("behaviour","wait");
    CHECK(!q.chapters[1].units[3].to && tale.problem.empty());
    hit("undo"); hit("undo");
    CHECK(back());
    // Turn of arrival: the two buttons at the end of the field.
    auto arrive = [&](bool later) {
        const auto middle = writer.at("field/Turn of arrival");
        writer.click(ImVec2(Hands::spot("field/Turn of arrival").high.x-(later ? 8 : 34),middle.y));
    };
    arrive(true); // one later than the start
    CHECK(q.chapters[1].units[3].turn == 2 && tale.problem.empty());
    arrive(true);
    CHECK(q.chapters[1].units[3].turn == 3);
    arrive(false); arrive(false); // and from the start again
    CHECK(encode(q) == whole);
    arrive(false); // no turn before the first
    CHECK(encode(q) == whole);
    arrive(true);
    pick("Comes",q.flags[0]); // under a condition, which goes with the turn
    CHECK(q.chapters[1].units[3].flag == q.flags[0] && tale.problem.empty() && tale.unplayable.empty());
    hit("arrival/flags/"+q.flags[0]);
    CHECK(q.chapters[1].units[3].counted.least == 1 && q.chapters[1].units[3].counted.most < 0 && tale.problem.empty() && tale.unplayable.empty());
    hit("arrival/most");
    CHECK(q.chapters[1].units[3].counted.most == 0 && !q.chapters[1].units[3].counted.least && tale.problem.empty());
    hit("arrival/flags/"+q.flags[0]);
    CHECK(q.chapters[1].units[3].counted.of.empty() && q.chapters[1].units[3].counted.most < 0 && tale.problem.empty());
    hit("undo"); hit("undo"); hit("undo");
    arrive(false);
    CHECK(encode(q) == whole);
    hit("undo"); hit("undo"); hit("undo");
    CHECK(encode(q) == whole);
    hit("enemies' phase"); // that of turn 1
    CHECK(q.chapters[1].units[3].turn == 1 && q.chapters[1].units[3].enemy_phase && tale.problem.empty());
    hit("enemies' phase");
    CHECK(encode(q) == whole);
    hit("undo"); hit("undo");
    for (int i = 0; i < 4; ++i) hit("undo");
    CHECK(encode(q) == whole && !tale.dirty());
    square(q.chapters[1].units[1].position); // the free place may come later
    arrive(true);
    CHECK(q.chapters[1].units[1].turn == 2 && tale.problem.empty() && back());
    { // two units on one tile, one after the other
        auto foes = [&](size_t i) -> const Unit& { return q.chapters[1].units[i]; };
        const Tile shared = foes(2).position, apart = foes(3).position;
        auto drag = [&](Tile a, Tile b) { writer.move(writer.cell(a.x,a.y)); writer.hold(true); writer.move(writer.cell(b.x,b.y)); writer.hold(false); writer.frame(); };
        drag(apart,shared); // both there from the start
        CHECK(encode(q) == whole);
        square(apart);
        arrive(true);
        drag(apart,shared);
        CHECK(same(foes(3).position,shared) && tale.problem.empty() && Hands::sees("rename/"+foes(3).id));
        pick("unit of the tile",foes(2).id);
        CHECK(Hands::sees("rename/"+foes(2).id) && !Hands::sees("rename/"+foes(3).id));
        square(foes(0).position); // the choice lasts
        square(shared);
        CHECK(Hands::sees("rename/"+foes(2).id));
        pick("unit of the tile",foes(3).id);
        drag(shared,apart); // the one that was chosen
        CHECK(same(foes(3).position,apart) && same(foes(2).position,shared) && tale.problem.empty());
        drag(apart,apart);
        for (int i = 0; i < 3; ++i) hit("undo");
        CHECK(back());
    }
    square(q.chapters[1].units[0].position); // the unit of the defeat may not
    arrive(true);
    CHECK(encode(q) == whole);
    square(q.chapters[1].units[3].position);
    pick("allegiance","player");
    CHECK(encode(q) == whole);
    type(ImGuiKey_Escape);
    type(ImGuiKey_3); // Place, for the player's side
    pick("new side of unit","player");
    const Tile spare{2,0};
    CHECK(occupant(q.chapters[1],spare) < 0);
    square(spare); // refused for the same reason
    CHECK(encode(q) == whole);
    type(ImGuiKey_Escape);
    type(ImGuiKey_3);
    hit("vacant"); // Free place
    square(spare);
    CHECK(q.chapters[1].units.size() == 5 && q.chapters[1].units[4].deploy == "free" && tale.problem.empty());
    CHECK(back());
    type(ImGuiKey_1);
    square({0,0}); hit("visit"); // a visit on an empty tile
    auto places = [&]() -> auto& { return q.chapters[1].places; }; // each addition replaces the project
    CHECK(places().size() == 1 && same(places()[0].position,{0,0}) && !places()[0].text.empty() && tale.problem.empty());
    pick("Speaker","watch");
    pick("Gives","lamp");
    CHECK(places()[0].speaker == "watch" && places()[0].item == "lamp" && tale.problem.empty() && tale.unplayable.empty());
    writer.click(ImVec2(Hands::spot("field/Gold given").high.x-8,writer.at("field/Gold given").y));
    CHECK(places()[0].gold == 1 && tale.problem.empty());
    hit("undo");
    CHECK(places()[0].gold == 0 && places()[0].item == "lamp");
    hit("destroyable");
    CHECK(places()[0].destroyable && tale.problem.empty() && tale.unplayable.empty());
    hit("destroyable");
    CHECK(!places()[0].destroyable);
    square({1,0}); hit("tree/chapter/beacon/place/0"); // the outliner selects its tile
    hit("scene"); // the same panel for the selected tile
    hit("remove place");
    CHECK(encode(q) == whole);
    hit("visit");
    CHECK(places().size() == 1 && same(places()[0].position,{0,0}) && tale.problem.empty());
    hit("map");
    hit("remove place");
    CHECK(encode(q) == whole);
    for (int i = 0; i < 8; ++i) hit("undo");
    CHECK(encode(q) == whole && !tale.dirty());
    square({0,0}); hit("chest"); // no unit can go on it
    pick("Holds","lamp");
    CHECK(places().size() == 1 && places()[0].kind == "chest" && places()[0].item == "lamp" && tale.problem.empty() && tale.unplayable.empty());
    writer.sweep(writer.cell(q.chapters[1].units[3].position.x,q.chapters[1].units[3].position.y),writer.cell(0,0));
    CHECK(occupant(q.chapters[1],{0,0}) < 0);
    square({0,0});
    hit("remove place");
    CHECK(encode(q) == whole);
    square({0,0}); hit("door"); hit("turn door");
    CHECK(places().size() == 1 && places()[0].kind == "door" && places()[0].turn == 1 && tale.problem.empty() && tale.unplayable.empty());
    hit("remove place");
    CHECK(encode(q) == whole);
    square({0,0}); hit("wall");
    CHECK(places().size() == 1 && places()[0].kind == "wall" && places()[0].hp == 20 && tale.problem.empty() && tale.unplayable.empty());
    hit("remove place");
    CHECK(encode(q) == whole);
    square({0,0}); hit("tree");
    CHECK(places().size() == 1 && places()[0].fells() && places()[0].hp == 20 && tale.problem.empty() && tale.unplayable.empty());
    auto turned = places()[0];
    if (turn_tree(q.chapters[1],turned)) hit("turn tree");
    CHECK(same(places()[0].to,turned.to) && tale.problem.empty());
    hit("remove place");
    CHECK(encode(q) == whole);
    rd::Catalog arsenal;
    arsenal.gear = {{"IID_LONGARCH","Ballista","bow","E",5,0}};
    saga.use(arsenal);
    square({0,0}); hit("ballista"); hit("turn ballista");
    CHECK(places().size() == 1 && places()[0].kind == "ballista" && places()[0].turn == 1 && rd::arch(q.items[size_t(find_id(q.items,places()[0].item))].base));
    CHECK(tale.problem.empty() && tale.unplayable.empty());
    hit("remove place");
    while (encode(q) != whole && tale.can_undo()) hit("undo"); // the item came with it
    CHECK(encode(q) == whole);
    saga.use({});
    square({0,0}); hit("vendor");
    CHECK(places().size() == 1 && places()[0].kind == "vendor" && places()[0].stock.size() == 1 && tale.problem.empty() && tale.unplayable.empty());
    {
        const auto sold = places()[0].stock[0], other = q.items[q.items[0].id == sold ? 1 : 0].id;
        hit("sell"); hit("sell/"+other);
        CHECK(places()[0].stock == (std::vector<string>{sold,other}) && tale.problem.empty() && tale.unplayable.empty());
        hit("sold/"+sold+"/remove");
        CHECK(places()[0].stock == std::vector<string>{other} && tale.problem.empty());
        hit("sold/"+other+"/remove"); // the last one stays
        CHECK(places()[0].stock == std::vector<string>{other});
    }
    hit("remove place");
    CHECK(encode(q) == whole);
    square({0,0}); hit("arena");
    CHECK(places().size() == 1 && places()[0].arena() && places()[0].stock.size() == 1 && places()[0].opponents.size() == 1 && tale.problem.empty() && tale.unplayable.empty());
    hit("met/"+places()[0].opponents[0]+"/remove"); // the last one stays
    CHECK(places()[0].opponents.size() == 1);
    hit("remove place");
    CHECK(encode(q) == whole);
    square({0,0}); hit("secret");
    CHECK(places().size() == 1 && places()[0].kind == "secret" && places()[0].needs.empty() && tale.problem.empty() && tale.unplayable.empty());
    pick("Only for who carries",q.items[0].id);
    CHECK(places()[0].needs == q.items[0].id && tale.problem.empty() && tale.unplayable.empty());
    pick("Only for who carries","");
    hit("remove place");
    CHECK(encode(q) == whole);
    while (tale.can_undo()) hit("undo");
    CHECK(encode(q) == whole && !tale.dirty());
    hit("add chapter"); // Nell cannot have died
    CHECK(q.chapters.size() == 3 && q.chapters[2].units[0].character == "nell" && tale.problem.empty());
    CHECK(back());
    open_chapter("crossing");
    square({1,0}); hit("visit"); // which brings the second unit of the player
    auto home = [&]() -> auto& { return q.chapters[0]; };
    const string friendly = home().units[1].id;
    pick("Brings",friendly);
    CHECK(home().places.size() == 1 && home().places[0].unit == friendly && home().late(home().units[1]) && tale.problem.empty() && tale.unplayable.empty());
    hit("later"); // or joins at the victory
    CHECK(home().places[0].later && home().joins_later(home().units[1]) && tale.problem.empty() && tale.unplayable.empty());
    hit("later");
    CHECK(!home().places[0].later && !home().joins_later(home().units[1]) && tale.problem.empty());
    hit("tree/chapter/crossing/dialogue"); // what it says as it comes
    hit("add line"); hit("new moment");
    pick("moment","arrival");
    CHECK(home().moments.size() == 1 && home().moments[0].kind == "arrival" && home().moments[0].unit == friendly && Hands::sees("Who arrives") && tale.problem.empty());
    hit("undo"); hit("undo"); hit("undo");
    CHECK(home().moments.empty() && home().places[0].unit == friendly);
    open_chapter("crossing");
    square(home().units[1].position); hit("remove unit"); // the visit stays, and brings nobody
    CHECK(home().units.size() == 2 && home().places[0].unit.empty());
    while (tale.can_undo() && encode(q) != whole) hit("undo");
    CHECK(encode(q) == whole);
    type(ImGuiKey_4); // Goal: the victory no longer sets the flag, then the unit seizes instead of arriving
    hit("flag/"+q.flags[0]);
    CHECK(q.chapters[0].sets.empty() && tale.problem.empty());
    CHECK(back());
    hit("add way"); // the player decides, until something else does
    CHECK(q.chapters[0].next.size() == 1 && q.chapters[0].next[0].to == q.chapters[1].id && !q.chapters[0].next[0].ask.empty() && q.chapters[0].next[0].yes == "Yes" && tale.problem.empty());
    pick("Only if set",q.flags[0]);
    CHECK(q.chapters[0].next[0].flag == q.flags[0] && tale.problem.empty());
    hit("remove way");
    CHECK(q.chapters[0].next.empty() && tale.problem.empty());
    hit("undo"); hit("undo");
    CHECK(back());
    hit("add way");
    pick("Goes to",""); // the ending
    CHECK(q.chapters[0].next.size() == 1 && q.chapters[0].next[0].to.empty() && tale.problem.empty());
    hit("undo"); hit("undo");
    CHECK(back());
    hit("depart"); hit("depart/"+q.army[0]); // still needed in the next chapter
    CHECK(q.chapters[0].departs == std::vector<string>{q.army[0]} && tale.problem.find("left the army") != string::npos);
    hit("undo");
    CHECK(back());
    hit("depart"); // closed again, for the clicks below
    pick("Item won",q.items[1].id);
    CHECK(q.chapters[0].prize == q.items[1].id && tale.problem.empty() && tale.limits.empty());
    pick("Item won","");
    CHECK(q.chapters[0].prize.empty() && encode(q) == whole);
    hit("undo");
    CHECK(back());
    pick("victory","seize");
    CHECK(q.chapters[0].reach->kind == "seize" && same(q.chapters[0].reach->target,{4,1}) && tale.problem.empty());
    CHECK(back());
    pick("victory","boss");
    CHECK(!q.chapters[0].reach && q.chapters[0].boss == q.chapters[0].units[2].id && tale.problem.empty());
    CHECK(back());
    pick("victory","survive");
    CHECK(!q.chapters[0].reach && q.chapters[0].survive == 8 && tale.problem.empty());
    CHECK(back());
    pick("victory","escape");
    CHECK(q.chapters[0].reach->kind == "escape" && q.chapters[0].reach->unit == q.chapters[0].lose_if_lost && tale.problem.empty());
    CHECK(back());
    hit("kept/"+q.chapters[0].units[1].id);
    CHECK(q.chapters[0].also_lost == std::vector<string>{q.chapters[0].units[1].id} && tale.problem.empty());
    CHECK(back());
    // What an enemy leaves when it falls. It goes with the item itself; a player unit has no such field.
    hit("tree/chapter/crossing/unit/courier");
    CHECK(Hands::sees("add item") && !Hands::sees("Item dropped"));
    hit("tree/chapter/crossing/unit/sentry");
    pick("Item dropped",q.chapters[0].units[2].items[0]);
    CHECK(q.chapters[0].units[2].drop == q.chapters[0].units[2].items[0] && tale.problem.empty() && tale.limits.empty());
    hit("item/0/remove");
    CHECK(q.chapters[0].units[2].items.empty() && q.chapters[0].units[2].drop.empty() && tale.problem.empty());
    hit("undo");
    CHECK(!q.chapters[0].units[2].drop.empty() && back());
    // A line that plays during the chapter, with a portrait. The moment goes with its last line.
    hit("tree/chapter/crossing/dialogue");
    hit("add line");
    pick("Portrait","right");
    hit("new moment");
    const auto said = [&]() -> const Chapter& { return q.chapters[0]; }; // undo replaces the project
    CHECK(said().moments.size() == 1 && said().moments[0].kind == "turn" && said().events.back().side == "right" && tale.problem.empty());
    pick("moment","talk");
    CHECK(said().moments[0].unit == said().units[0].id && said().moments[0].with == said().units[1].id && tale.problem.empty());
    pick("To whom",said().units[2].id);
    CHECK(said().moments[0].with == said().units[2].id && tale.problem.empty());
    const auto enlisted = q.army;
    hit("joins"); // refused: the watch is an enemy in the next chapter too
    type(ImGuiKey_Escape);
    CHECK(!said().moments[0].joins && q.army == enlisted && tale.problem.empty());
    pick("moment","battle");
    pick("Against",said().units[0].id);
    CHECK(said().moments[0].unit == said().units[2].id && said().moments[0].with == said().units[0].id && tale.problem.empty());
    pick("moment","death");
    CHECK(said().moments[0].unit == said().units[2].id && said().moments[0].with.empty() && tale.problem.empty());
    pick("Who falls",said().units[1].id);
    CHECK(said().moments[0].unit == said().units[1].id && tale.problem.empty());
    pick("moment","area");
    CHECK(said().moments[0].kind == "area" && tale.problem.empty());
    { // a door that only these lines open. Without the door nothing is left to open
        const auto plain = encode(q);
        const auto lines = tale.can_undo();
        CHECK(lines && said().places.empty());
        open_chapter("crossing");
        square({0,0}); hit("door"); hit("sealed");
        CHECK(said().places.size() == 1 && said().places[0].sealed && tale.problem.empty());
        hit("tree/chapter/crossing/dialogue");
        hit("opens/0, 0");
        CHECK(said().moments[0].opens.size() == 1 && same(said().moments[0].opens[0],{0,0}) && tale.problem.empty() && tale.unplayable.empty());
        hit("opens/0, 0");
        CHECK(said().moments[0].opens.empty() && tale.problem.empty());
        hit("opens/0, 0");
        open_chapter("crossing");
        square({0,0}); hit("remove place");
        CHECK(said().places.empty() && said().moments[0].opens.empty() && tale.problem.empty());
        while (encode(q) != plain) hit("undo");
        hit("tree/chapter/crossing/dialogue");
    }
    pick("Trigger","start");
    CHECK(said().moments.empty() && said().events.back().trigger == "start" && tale.problem.empty());
    hit("undo");
    CHECK(said().moments.size() == 1 && tale.problem.empty());
    hit("remove");
    CHECK(said().moments.empty() && tale.problem.empty());
    while (tale.can_undo() && encode(q) != whole) hit("undo");
    CHECK(encode(q) == whole);
    { // with a character of its own the enemy joins the army, until the line is gone
        auto alone = q;
        alone.characters.push_back(alone.characters.back());
        alone.characters.back().id = "turncoat";
        alone.chapters[0].units[2].character = "turncoat";
        alone.characters.push_back(alone.characters.back());
        alone.characters.back().id = "comrade";
        { // another enemy, who can join in the same talk
            auto& c = alone.chapters[0];
            auto more = c.units[2];
            more.id = more.character = "comrade";
            more.position = {0,0};
            while (occupant(c,more.position) >= 0) ++more.position.x;
            c.units.push_back(std::move(more));
        }
        CHECK(const_cast<Document&>(tale).replace(std::move(alone)).empty());
        const auto before = encode(q);
        hit("tree/chapter/crossing/dialogue");
        hit("add line"); hit("new moment");
        pick("moment","talk");
        pick("To whom",said().units[2].id);
        const auto plain = encode(q);
        hit("joins");
        CHECK(said().moments[0].joins && q.army.back() == "turncoat" && tale.problem.empty() && tale.unplayable.empty());
        hit("also/comrade");
        CHECK(said().moments[0].also == std::vector<string>{"comrade"} && q.army.back() == "comrade" && tale.problem.empty() && tale.unplayable.empty());
        hit("also/comrade");
        CHECK(said().moments[0].also.empty() && q.army.back() == "turncoat" && tale.problem.empty());
        hit("undo");
        hit("undo");
        hit("undo");
        CHECK(encode(q) == plain);
        hit("flag/"+q.flags[0]);
        CHECK(said().moments[0].sets == std::vector<string>{q.flags[0]} && tale.problem.empty());
        pick("Hidden",q.flags[0]);
        CHECK(said().events.back().unless == q.flags[0] && said().events.back().flag.empty() && tale.problem.empty());
        hit("undo");
        hit("undo");
        CHECK(encode(q) == plain);
        hit("joins");
        hit("tree/chapter/crossing/dialogue");
        pick("To whom",said().units[1].id); // a player unit does not join
        CHECK(!said().moments[0].joins && q.army == enlisted && tale.problem.empty());
        hit("undo");
        hit("remove");
        CHECK(said().moments.empty() && q.army == enlisted && encode(q) == before);
        while (tale.can_undo() && encode(q) != whole) hit("undo");
        CHECK(encode(q) == whole);
        hit("tree/chapter/crossing/dialogue");
    }
    // A scene: a line in front of a picture takes any place, a face, or nobody.
    hit("add line");
    auto& stage = const_cast<Chapter&>(said()).events;
    const auto last = stage.size() - 1;
    stage[last].background = "s/f94";
    turn();
    CHECK(tale.problem.empty());
    pick("Portrait","mid-left");
    pick("Expression","smile");
    pick("Eyes","closed");
    CHECK(said().events[last].side == "mid-left" && said().events[last].mood == "smile" && said().events[last].eyes == "closed" && tale.problem.empty());
    pick("Trigger","outro");
    CHECK(said().events[last].trigger == "outro" && tale.problem.empty());
    pick("does","leave");
    CHECK(said().events[last].leave && said().events[last].side.empty() && said().events[last].text.empty() && !tale.problem.empty()); // nobody came in
    pick("does","");
    CHECK(!said().events[last].leave);
    pick("Speaker","");
    CHECK(said().events[last].speaker.empty() && tale.problem.empty()); // a picture alone
    while (tale.can_undo()) hit("undo");
    CHECK(encode(q) == whole);
    // Line after line from the keyboard: the text wraps on the screen only, Enter goes on with the other speaker.
    {
        auto lines = [&]() -> const auto& { return said().events; };
        auto with = [&](ImGuiKey mod, ImGuiKey code) { io.AddKeyEvent(mod,true); type(code); io.AddKeyEvent(mod,false); turn(); };
        const auto command = io.ConfigMacOSXBehaviors ? ImGuiMod_Super : ImGuiMod_Ctrl; // ImGui swaps the two on macOS
        auto writes = [&](const string& words) { for (char c : words) { io.AddInputCharacter(unsigned(c)); } turn(); };
        { // The button stays where it is, however long the dialogue gets.
            const auto button = Hands::spot("add line");
            const auto before = encode(q);
            for (int i = 0; i < 30; ++i) { hit("add line"); writes("More."); }
            const auto now = Hands::spot("add line");
            CHECK(now.low.x == button.low.x && now.low.y == button.low.y);
            while (tale.can_undo() && encode(q) != before) hit("undo");
            CHECK(encode(q) == before);
        }
        const auto old = lines().size();
        hit("add line");
        const auto at = lines().size() == old+1 ? size_t(lines().size()-1) : 0;
        CHECK(at && lines()[at].text == "New dialogue");
        const auto trigger = lines()[at].trigger, one = lines()[at].speaker;
        const auto small = Hands::spot("field/Text");
        const string speech = "The ford is low tonight, and whoever holds the far bank holds the road to the mountains. We cross before the moon is up, or we do not cross at all.";
        writes(speech); // over the whole text, without a click
        turn();
        const auto grown = Hands::spot("field/Text");
        CHECK(lines()[at].text == speech && grown.high.y-grown.low.y > small.high.y-small.low.y-1 && grown.high.x == small.high.x);
        // Up, End and Home follow the rows that are seen.
        type(ImGuiKey_UpArrow); type(ImGuiKey_End); writes("#");
        CHECK(lines()[at].text.size() == speech.size()+1 && lines()[at].text.back() != '#');
        const auto cut = lines()[at].text.find('#');
        CHECK(lines()[at].text[cut+1] == ' ');
        type(ImGuiKey_Backspace); type(ImGuiKey_DownArrow); type(ImGuiKey_Home); writes("#");
        CHECK(lines()[at].text.find('#') == cut+1);
        type(ImGuiKey_Backspace);
        CHECK(lines()[at].text == speech);
        with(ImGuiMod_Shift,ImGuiKey_Home); type(ImGuiKey_LeftArrow);
        with(command,ImGuiKey_End); with(ImGuiMod_Shift,ImGuiKey_Enter); writes("Now.");
        CHECK(lines()[at].text == speech+"\nNow.");
        with(command,ImGuiKey_Z); with(command,ImGuiKey_Z);
        CHECK(lines()[at].text == speech && lines().size() == old+1);
        with(command,ImGuiKey_Y);
        CHECK(lines()[at].text == speech+"\n");
        with(command,ImGuiKey_Z);
        // A drag selects, also when the button goes up in the same frame as the last move.
        {
            const auto field = Hands::spot("field/Text");
            const float x = field.low.x+8, y = field.low.y+10;
            io.AddMousePosEvent(x,y); turn();
            io.AddMouseButtonEvent(0,true); turn();
            io.AddMousePosEvent(field.high.x-4,y); io.AddMouseButtonEvent(0,false); turn(); turn();
            writes("#");
            CHECK(lines()[at].text.size() > 1 && lines()[at].text.size() < speech.size() && lines()[at].text.find('#') <= 1);
            with(command,ImGuiKey_Z);
            CHECK(lines()[at].text == speech);
            with(command,ImGuiKey_End);
        }
        // Tab: somebody else says it. Then the two of them take turns.
        type(ImGuiKey_Enter);
        CHECK(lines().size() == old+2 && lines()[at+1].text.empty() && lines()[at+1].trigger == trigger);
        while (lines()[at+1].speaker == one) type(ImGuiKey_Tab);
        const auto two = lines()[at+1].speaker;
        writes("Then we cross.");
        type(ImGuiKey_Enter); writes("Good.");
        type(ImGuiKey_Enter); writes("Quietly.");
        CHECK(lines().size() == old+4 && lines()[at+2].speaker == one && lines()[at+3].speaker == two && lines()[at+3].text == "Quietly." && tale.problem.empty());
        // An empty line does not stay: Enter ends, Backspace goes back to the line before, and so does leaving it.
        type(ImGuiKey_Enter); type(ImGuiKey_Enter);
        CHECK(lines().size() == old+4);
        CHECK(tale.problem.empty());
        turn();
        CHECK(!io.WantTextInput);
        hit("field/Text"); with(command,ImGuiKey_End); type(ImGuiKey_Enter); type(ImGuiKey_Backspace); writes("!");
        CHECK(lines().size() == old+4 && lines()[at+3].text == "Quietly.!");
        type(ImGuiKey_Enter);
        CHECK(lines().size() == old+5);
        hit("event/"+std::to_string(at)); turn();
        CHECK(lines().size() == old+4 && tale.problem.empty());
        // In the middle, and one undo takes one line.
        hit("field/Text"); type(ImGuiKey_Enter); writes("Wait.");
        CHECK(lines().size() == old+5 && lines()[at+1].text == "Wait." && lines()[at+2].text == "Then we cross.");
        type(ImGuiKey_Escape); hit("undo");
        CHECK(lines().size() == old+4 && lines()[at+1].text == "Then we cross.");
        while (tale.can_undo()) hit("undo");
        CHECK(encode(q) == whole);
    }
    // The world map: the disc's, a camera, a light and a route, and all of it goes away again.
    hit("add line");
    {
        const auto at = said().events.size() - 1;
        auto now = [&]() -> const auto& { return said().events[at]; };
        pick("Trigger","intro");
        hit("disc map");
        CHECK(now().map == "tellius" && tale.problem.empty());
        pick("camera","here");
        CHECK(now().view && now().view->height == 160 && tale.problem.empty());
        const auto spot = writer.at("field/View X");
        writer.click(ImVec2(Hands::spot("field/View X").high.x-8,spot.y));
        CHECK(now().view->at.x == 241 && tale.problem.empty());
        pick("marks","here");
        CHECK(now().marks && now().marks->empty() && tale.problem.empty());
        hit("add mark");
        pick("Mark color 1","yellow");
        CHECK(now().marks->size() == 1 && now().marks->front().color == "yellow" && now().marks->front().at.x == 241 && tale.problem.empty());
        hit("remove mark 1");
        CHECK(now().marks->empty());
        hit("add route"); hit("add point");
        pick("Route color","blue");
        CHECK(now().route && now().route->points.size() == 3 && now().route->color == "blue" && tale.problem.empty());
        hit("remove point 1");
        CHECK(now().route->points.size() == 2);
        hit("no route");
        CHECK(!now().route && tale.problem.empty());
        hit("no world map");
        CHECK(now().map.empty() && !tale.problem.empty()); // the camera has no map, and its field stays in sight
        pick("camera","");
        CHECK(!now().view);
    }
    while (tale.can_undo()) hit("undo");
    CHECK(encode(q) == whole);
    // Units that walk: a line becomes a walk, takes a second unit, and speaks again.
    hit("add line");
    const auto told = said().events.size() - 1;
    pick("does","walk");
    CHECK(said().events[told].walks.size() == 1 && said().events[told].speaker.empty() && said().events[told].text.empty() && tale.problem.empty());
    const auto first = said().events[told].walks[0];
    hit("add walk");
    CHECK(said().events[told].walks.size() == 2 && tale.problem.empty());
    pick("Who walks 2",said().units[2].id);
    CHECK(said().events[told].walks[1].unit == said().units[2].id && tale.problem.empty());
    hit("walk leaves 2");
    CHECK(said().events[told].walks[1].leave && tale.problem.empty());
    hit("undo"); hit("undo"); hit("undo");
    CHECK(said().events[told].walks.size() == 1 && said().events[told].walks[0].unit == first.unit && same(said().events[told].walks[0].to,first.to));
    const auto goal = writer.at("field/To X");
    writer.click(ImVec2(Hands::spot("field/To X").high.x-8,goal.y));
    CHECK(said().events[told].walks[0].to.x == first.to.x+1);
    hit("tree/chapter/crossing/unit/courier");
    hit("scene"); // the tile is marked for the unit that is selected
    hit("map");
    hit("tree/chapter/crossing/dialogue");
    hit("undo");
    CHECK(said().events[told].walks[0].to.x == first.to.x);
    pick("does","");
    CHECK(said().events[told].walks.empty() && !said().events[told].speaker.empty() && !said().events[told].text.empty() && tale.problem.empty());
    while (tale.can_undo()) hit("undo");
    CHECK(encode(q) == whole);
    hit("settings");
    hit("add flag");
    CHECK(q.flags == std::vector<string>({"beacon_warned","flag_1"}) && tale.problem.empty());
    CHECK(back());
    for (auto* name : ui::tables) { // a new record of each table
        hit(string("tree/database/")+name); hit("add entry");
        CHECK(tale.problem.empty() && tale.limits.size() == (string(name) != "Terrain"));
        CHECK(back());
    }
    // The beacon first: Nell now joins there. Two steps, and the project is broken between them.
    open_chapter("beacon");
    type(ImGuiKey_4);
    hit("up");
    CHECK(q.chapters[0].id == "beacon" && !tale.problem.empty());
    type(ImGuiKey_1);
    square(q.chapters[0].units[0].position);
    pick("deployment","join");
    CHECK(q.chapters[0].units[0].deploy == "join" && tale.problem.find("chapters/crossing.json#/units/0/deploy") == 0);
    // The checks have a panel of their own, which leads to what is wrong.
    hit("checks");
    turn();
    hit("show");
    CHECK(tale.chapter == 1);
    open_chapter("crossing");
    square(q.chapters[1].units[0].position);
    pick("deployment","forced"); // must stand here
    CHECK(q.chapters[1].units[0].deploy == "forced" && q.chapters[1].units[0].items.empty() && tale.problem.empty());
    hit("undo"); hit("undo");
    CHECK(back());
    // A copy of the first chapter: who joined in the original is in the army.
    open_chapter("crossing");
    type(ImGuiKey_4);
    hit("copy");
    CHECK(q.chapters.size() == 3 && q.chapters[1].units[1].deploy == "forced" && tale.problem.empty());
    CHECK(back());
    { // and so is an enemy who joined in a talk
        auto won = q;
        won.characters.push_back(won.characters.back());
        won.characters.back().id = "turncoat";
        won.army.push_back("turncoat");
        auto& first = won.chapters[0];
        first.units[2].character = "turncoat";
        first.moments.push_back({"sway","talk",0,{},1,1,first.units[0].id,first.units[2].id,true});
        first.events.push_back({"sway","turncoat","I am with you."});
        CHECK(const_cast<Document&>(tale).replace(std::move(won)).empty());
        open_chapter("crossing");
        type(ImGuiKey_4);
        hit("copy");
        const auto& next = q.chapters[1];
        CHECK(next.units[2].side == "player" && next.units[2].deploy == "forced" && next.units[2].items.empty() && !next.moments[0].joins);
        hit("undo");
        hit("undo");
        CHECK(encode(q) == whole);
    }
    // The same project in Scene: units of the disc join the army, the details follow the deployment.
    Values person, job, sword;
    person.level = 4;
    person.stats = {{"str",2},{"mag",0},{"skl",3},{"spd",3},{"lck",8},{"def",0},{"res",0},{"con",0}};
    person.growths = {{"hp",85},{"str",60},{"mag",5},{"skl",65},{"spd",60},{"lck",50},{"def",35},{"res",20}};
    person.ranks = {{"sword","D"}};
    person.skills = {"SID_WRATH"};
    job.stats = {{"str",5},{"mag",0},{"skl",8},{"spd",9},{"lck",0},{"def",5},{"res",0},{"con",7}};
    job.caps = {{"hp",30},{"str",20},{"mag",10},{"skl",20},{"spd",20},{"lck",30},{"def",20},{"res",10}};
    job.ranks = {{"sword","A"}};
    job.skills = {"SID_SHOVE","SID_CRIT5"};
    sword.weapon = {{"might",6},{"hit",90},{"crit",0},{"weight",7}};
    sword.rank = "D";
    Values lancer = job;
    lancer.ranks = {{"lance","A"}};
    catalog.values = {{"PID_EDDIE",person},{"JID_BLADE",job},{"JID_SOLDIER",lancer},{"JID_HALBERDIER",lancer},{"IID_IRONSWORD",sword}};
    for (const char* id : {"JID_HALBERDIER","JID_SOLDIER"}) // of the same move as the Myrmidon, or not
        if (!catalog.job(id)) catalog.jobs.push_back({id,id+4,"",string(id) == "JID_SOLDIER" ? catalog.job("JID_BLADE")->move : 9,18,30});
    catalog.gear.push_back({"IID_IRONSWORD","Iron Sword","sword","D",40,12});
    catalog.skills = {{"SID_CRIT5","Critical +5"},{"SID_SHOVE","Shove"},{"SID_WRATH","Wrath"}};
    saga.use(catalog);
    auto bring = [&](const string& card, ImVec2 to) { writer.carry(card,to); };
    hit("tree/chapter/beacon"); hit("scene");
    type(ImGuiKey_1);
    const ImVec2 ground = tile(0,0);
    // A drop replaces the project: read the units again each time.
    auto posts = [&]() -> const auto& { return q.chapters[1].units; };
    CHECK(story.editing && story.chapter == 1);
    hit("menu/Window"); hit("menu/Project checks"); // closed again: the assets have the panel
    turn();
    hit("source/people");
    const string eddie = "card/PID_EDDIE";
    pick("new side","enemy");
    bring(eddie,ground); // an enemy, with his own weapon
    CHECK(posts().size() == 5 && posts()[4].side == "enemy" && posts()[4].character == "eddie" && same(posts()[4].position,{0,0}) && q.army.size() == 2);
    CHECK(tale.problem.empty() && back());
    pick("new side","player");
    bring(eddie,ground);
    CHECK(posts()[4].deploy == "join" && posts()[4].items == std::vector<string>{"knife"} && q.army.size() == 3);
    CHECK(tale.problem.empty() && back());
    hit("source/own");
    const string first_own = string("card/")+free_place, second_own = "card/nell";
    bring(first_own,ground); // a free place, on the ground and never for the leader
    CHECK(posts().size() == 5 && posts()[4].deploy == "free" && tale.problem.empty() && back());
    bring(first_own,tile(1,3));
    CHECK(encode(q) == whole);
    bring(second_own,tile(0,3)); // Nell stands on the map already
    CHECK(encode(q) == whole);
    type(ImGuiKey_Escape); // the message
    writer.sweep(tile(0,3),ground); // the free place moves
    CHECK(same(posts()[1].position,{0,0}) && posts()[1].deploy == "free" && back());
    writer.click(tile(0,3));
    pick("deployment",""); // someone in particular
    CHECK(posts()[1].character == "ivo" && posts()[1].deploy == "forced" && back());
    CHECK(story.editing && story.chapter == 1 && !story.playing);

    // Database: the numbers, ranks and skills a record changes in the one it copies.
    auto fill = [&](const string& name, const char* typed) { writer.fill(name,typed); };
    hit("tree/database/Characters"); // Nell
    fill("field/Starting level","7");
    CHECK(q.characters[0].own.level == 7 && tale.problem.empty() && back());
    fill("STARTING STATISTICS/str","12");
    CHECK(q.characters[0].own.stats == (std::map<string,int>{{"str",12}}) && tale.problem.empty());
    fill("STARTING STATISTICS/str",""); // the copy's again
    CHECK(q.characters[0].own.stats.empty() && encode(q) == whole);
    while (tale.dirty()) hit("undo");
    fill("GROWTHS, IN PERCENT/str","900"); // no more than a byte
    CHECK(q.characters[0].own.growths == (std::map<string,int>{{"str",255}}) && tale.problem.empty() && back());
    pick("rank sword","C"); // after E and D
    CHECK(q.characters[0].own.ranks == (std::map<string,string>{{"sword","C"}}) && tale.problem.empty() && back());
    hit("skill/SID_WRATH/remove");
    CHECK(q.characters[0].own.skills && q.characters[0].own.skills->empty() && tale.problem.empty() && back());
    hit("tree/database/Classes"); // Runner
    fill("HIGHEST STATISTICS/hp","40");
    CHECK(q.classes[0].own.caps == (std::map<string,int>{{"hp",40}}) && tale.problem.empty() && back());
    pick("add type","lance"); // with the look of a class that has it and moves as far
    CHECK(q.classes[0].own.ranks == (std::map<string,string>{{"sword","A"},{"lance","A"}}) && tale.problem.empty());
    CHECK(q.classes[0].looks == (std::map<string,string>{{"lance","JID_SOLDIER"}}));
    pick("look lance","JID_HALBERDIER");
    CHECK(q.classes[0].looks.at("lance") == "JID_HALBERDIER" && tale.problem.empty());
    pick("rank lance","D"); // so that the list opens near its top
    pick("rank lance",""); // Cannot use it
    CHECK(q.classes[0].looks.empty() && !q.classes[0].own.ranks.count("lance") && tale.problem.empty());
    while (tale.dirty()) hit("undo");
    CHECK(back());
    pick("Promotes to",q.classes[1].id); // Runner has a next class
    CHECK(q.classes[0].promotes == q.classes[1].id && tale.problem.empty());
    pick("Promotes to","");
    CHECK(q.classes[0].promotes.empty() && encode(q) == whole);
    while (tale.dirty()) hit("undo");
    fill("GAINED ON PROMOTION TO IT/hp","5");
    CHECK(q.classes[0].own.gains == (std::map<string,int>{{"hp",5}}) && tale.problem.empty() && back());
    hit("skill/SID_CRIT5/remove");
    CHECK(q.classes[0].own.skills == std::vector<string>{"SID_SHOVE"} && tale.problem.empty() && back());
    hit("tree/database/Items"); // the knife
    fill("WEAPON/might","9");
    CHECK(q.items[0].own.weapon == (std::map<string,int>{{"might",9}}) && tale.problem.empty());
    hit("restore/WEAPON"); // As the copy
    CHECK(encode(q) == whole);
    hit("undo");
    CHECK(q.items[0].own.weapon.size() == 1 && back());
    fill("field/PRICE OF EACH USE","12"); // kept when the uses change
    CHECK(q.items[0].price == 12*q.items[0].uses && tale.problem.empty());
    fill("field/Initial uses","7");
    CHECK(q.items[0].uses == 7 && q.items[0].price == 84 && tale.problem.empty());
    fill("field/PRICE OF EACH USE","");
    CHECK(!q.items[0].price && tale.problem.empty());
    while (tale.dirty()) hit("undo");
    CHECK(back());
    hit("settings");
    fill("field/Gold","1200");
    CHECK(q.gold == 1200 && tale.problem.empty());
    hit("promotion");
    CHECK(q.promotion_by_item && tale.problem.empty());
    while (tale.dirty()) hit("undo");
    CHECK(back());
    hit("tree/database/Items");
    pick("Rank to use it","E");
    CHECK(q.items[0].own.rank == "E" && tale.problem.empty() && back());
    pick("Only for",q.characters[0].id);
    CHECK(q.items[0].only == q.characters[0].id && tale.problem.empty() && tale.limits.empty());
    hit("effective/horse"); hit("effective/armor");
    CHECK(q.items[0].effective == (std::vector<string>{"horse","armor"}) && tale.problem.empty() && tale.limits.empty());
    hit("effective/horse");
    CHECK(q.items[0].effective == std::vector<string>{"armor"} && tale.problem.empty());
    pick("Only for","");
    hit("effective/armor"); // as the copy again
    hit("reaver");
    CHECK(q.items[0].reaver && tale.problem.empty() && tale.limits.empty());
    hit("magic");
    CHECK(q.items[0].magic && tale.problem.empty() && tale.limits.empty());
    pick("Beside the damage","backfires");
    CHECK(q.items[0].effect == "backfires" && tale.problem.empty() && tale.limits.empty());
    hit("magic");
    pick("Beside the damage","pierces");
    CHECK(q.items[0].effect == "pierces" && tale.problem.empty() && tale.limits.empty());
    pick("Beside the damage","");
    CHECK(q.items[0].effect.empty());
    hit("reaver");
    CHECK(q.items[0].only.empty() && q.items[0].effective.empty() && !q.items[0].reaver && !q.items[0].magic && encode(q) == whole);
    while (tale.dirty()) hit("undo");
    CHECK(back());
    for (auto [base,effect] : {std::pair{"IID_SLEEP","enrages"},std::pair{"IID_RESCUE","warps"},std::pair{"IID_MSHIELD","raises-avoid"}}) { // these staves have a list of their own
        auto& draft = const_cast<Document&>(tale); // the picker of the copied item has no staff in this catalog
        draft.before_change();
        draft.project.items[0].base = base;
        turn();
        pick("What it does",effect);
        CHECK(q.items[0].effect == effect && tale.problem.empty() && tale.limits.empty());
        pick("What it does","");
        CHECK(q.items[0].effect.empty());
        while (tale.dirty()) hit("undo");
        CHECK(back());
    }

    hit("tree/database/Terrain"); // the riverbank
    fill("BONUSES/avoid","20");
    fill("BONUSES/heal","900"); // no more than all of it
    CHECK(q.terrain[0].own == (std::map<string,int>{{"avoid",20},{"heal",100}}) && tale.problem.empty() && tale.limits.empty());
    fill("COSTS OF MOVEMENT/foot","3");
    fill("COSTS OF MOVEMENT/rider","90");
    CHECK(q.terrain[0].costs == (std::map<string,int>{{"foot",3},{"rider",20}}) && tale.problem.empty() && tale.limits.empty());
    hit("restore/COSTS OF MOVEMENT");
    CHECK(q.terrain[0].costs.empty());
    pick("Ground texture","grass-dry"); // near the top of the list
    CHECK(q.terrain[0].look == "grass-dry" && tale.problem.empty() && tale.limits.empty());
    pick("Ground texture","");
    CHECK(q.terrain[0].look.empty());
    pick("Scene of a fight","forest"); // near the top of the list
    CHECK(q.terrain[0].fight == "forest" && tale.problem.empty() && tale.limits.empty());
    pick("Scene of a fight","");
    hit("restore/BONUSES");
    CHECK(q.terrain[0].own.empty() && encode(q) == whole);
    while (tale.dirty()) hit("undo");
    CHECK(back());

    // A package is a format 2 campaign with an ID of its own, checked against a disc.
    auto pack = [&] { hit("menu/Build"); hit("menu/Make package..."); };
    pack(); // no disc
    CHECK(saga.requested == Picker::None && FindWindowByName("##studio dialog")->Active);
    type(ImGuiKey_Escape);
    hit("menu/File"); hit("menu/New campaign");
    CHECK(q.format == 2 && q.id == "new-campaign" && tale.root().empty() && tale.problem.empty() && tale.limits.empty());
    CHECK(q.army.size() == 1 && q.chapters[0].units[0].deploy == "join" && q.chapters[0].units[0].items.size() == 1);
    CHECK(story.editing && tale.unplayable.empty());
    pack();
    type(ImGuiKey_Escape);
    CHECK(saga.requested == Picker::None && FindWindowByName("##studio dialog") && q.id == "new-campaign");
    hit("rename/new-campaign"); // the refusal opened Project settings: Rename
    io.AddKeyEvent(ImGuiMod_Ctrl,true); type(ImGuiKey_A); io.AddKeyEvent(ImGuiMod_Ctrl,false); turn();
    io.AddInputCharactersUTF8("first-steps"); turn();
    type(ImGuiKey_Enter); turn();
    CHECK(q.id == "first-steps" && saga.package_place() == fs::path("first-steps.zip"));

    // A picture for a character: the project keeps a copy, so it needs a folder first.
    hit("tree/database/Characters");
    hit("portrait");
    CHECK(saga.requested == Picker::None && q.characters[0].portrait.empty());
    const auto gallery_home = fs::path(root).concat("-faces");
    fs::remove_all(gallery_home);
    fs::create_directories(gallery_home);
    hit("save");
    CHECK(saga.requested == Picker::SaveAs);
    saga.picked(Picker::SaveAs,gallery_home / "project",{});
    turn();
    // One grey pixel, stored without compression.
    auto grey = [&](const char* name, char shade) {
        const char bytes[] = {'\x89','P','N','G',13,10,26,10, 0,0,0,13,'I','H','D','R',0,0,0,1,0,0,0,1,8,0,0,0,0,0,0,0,0,
                              0,0,0,13,'I','D','A','T',0x78,1,1,2,0,'\xfd','\xff',0,shade,0,0,0,0,0,0,0,0,0,0,0,0,'I','E','N','D',0,0,0,0};
        std::ofstream(gallery_home / name,std::ios::binary).write(bytes,sizeof bytes);
        return gallery_home / name;
    };
    const auto sitter = q.characters[0].id;
    auto choose = [&](const fs::path& picture, const char* field = "portrait") {
        hit(field);
        const bool asked = saga.requested == Picker::Picture;
        saga.picked(Picker::Picture,picture,{});
        turn();
        return asked;
    };
    CHECK(choose({}) && q.characters[0].portrait.empty() && !tale.dirty()); // cancelled
    CHECK(choose(grey("one.png",'\x10')) && q.characters[0].portrait == sitter+".png" && tale.problem.empty() && tale.dirty());
    CHECK(fs::exists(gallery_home / "project/art" / (sitter+".png")));
    CHECK(choose(grey("two.png",'\x20')) && q.characters[0].portrait == sitter+"-2.png"); // the first stays, for undo
    hit("undo");
    CHECK(q.characters[0].portrait == sitter+".png" && tale.problem.empty());
    CHECK(choose(gallery_home / "two.png") && q.characters[0].portrait == sitter+"-2.png" && !fs::exists(gallery_home / "project/art" / (sitter+"-3.png")));
    { // One of the project's own pictures: no copy.
        fs::create_directories(gallery_home / "project/art/faces");
        fs::copy_file(gallery_home / "two.png",gallery_home / "project/art/faces/three.png");
        CHECK(choose(gallery_home / "project/art/faces/three.png") && q.characters[0].portrait == "faces/three.png" && tale.problem.empty());
        CHECK(!fs::exists(gallery_home / "project/art" / (sitter+"-3.png")));
        hit("undo");
        CHECK(q.characters[0].portrait == sitter+"-2.png");
    }
    std::ofstream(gallery_home / "bad.png") << "no picture";
    CHECK(choose(gallery_home / "bad.png") && q.characters[0].portrait == sitter+"-2.png" && FindWindowByName("##studio dialog")->Active);
    type(ImGuiKey_Escape);
    { // The mouth and the eyes of the portrait: chosen, placed by themselves, moved by hand.
        auto person = [&]() -> const Character& { return q.characters[0]; };
        // Grey pixels, stored without compression.
        auto drawing = [&](const char* name, int width, int height, auto shade) {
            string body;
            for (int y = 0; y < height; ++y) {
                body += '\0';
                for (int x = 0; x < width; ++x) body += char(shade(x,y));
            }
            auto word = [](unsigned v) { return string{char(v >> 24),char(v >> 16),char(v >> 8),char(v)}; };
            const auto size = unsigned(body.size());
            const string block = string("\x78\x01\x01",3)+char(size)+char(size >> 8)+char(~size)+char(~size >> 8)+body+word(0);
            auto chunk = [&](const char* kind, const string& data) { return word(unsigned(data.size()))+kind+data+word(0); };
            std::ofstream(gallery_home / name,std::ios::binary) << "\x89PNG\r\n\x1a\n" << chunk("IHDR",word(unsigned(width))+word(unsigned(height))+string("\x08\0\0\0\0",5)) << chunk("IDAT",block) << chunk("IEND",{});
            return gallery_home / name;
        };
        auto shade = [](int x, int y) { return int((unsigned(x+50)*7919u ^ unsigned(y+50)*104729u)%239u); }; // no part twice
        const auto was = encode(q);
        CHECK(choose(drawing("bust.png",96,80,shade)) && person().portrait == sitter+"-3.png" && tale.problem.empty());
        CHECK(Hands::sees("face") && !Hands::sees("face/mouth") && !Hands::sees("speaks"));
        // The third mouth and the first eyes are cut out of the portrait: that is where they go.
        const auto mouth = drawing("mouth.png",32,96,[&](int x, int y) { return y/16 == 2 ? shade(24+x,48+y-32) : 250; });
        CHECK(choose(mouth,"mouth") && person().mouth.picture == sitter+"-mouth.png" && person().mouth.at.x == 24 && person().mouth.at.y == 48);
        const auto eyes = drawing("eyes.png",32,48,[&](int x, int y) { return y/16 == 0 ? shade(30+x,20+y) : 250; });
        CHECK(choose(eyes,"eyes") && person().eyes.picture == sitter+"-eyes.png" && person().eyes.at.x == 30 && person().eyes.at.y == 20 && tale.problem.empty());
        turn();
        const auto face = Hands::spot("face"), box = Hands::spot("face/mouth");
        const float scale = (face.high.x-face.low.x)/96;
        CHECK(Hands::sees("face/eyes") && Hands::sees("smiles") && std::abs(box.low.x-face.low.x-24*scale) < 1 && std::abs(box.high.y-face.low.y-64*scale) < 1);
        // A drag is one step, and stops at the edge.
        auto drag = [&](ImVec2 from, ImVec2 by) {
            io.AddMousePosEvent(from.x,from.y); turn();
            io.AddMouseButtonEvent(0,true); turn();
            for (int i = 1; i <= 4; ++i) { io.AddMousePosEvent(from.x+by.x*float(i)/4,from.y+by.y*float(i)/4); turn(); }
            io.AddMouseButtonEvent(0,false); turn(); turn();
        };
        drag(writer.at("face/mouth"),{-5*scale,3*scale});
        CHECK(person().mouth.at.x == 19 && person().mouth.at.y == 51 && person().eyes.at.x == 30 && tale.problem.empty());
        drag(writer.at("face/eyes"),{900,-900});
        CHECK(person().eyes.at.x == 64 && person().eyes.at.y == 0 && person().mouth.at.x == 19);
        hit("undo");
        CHECK(person().eyes.at.x == 30 && person().eyes.at.y == 20);
        hit("undo");
        CHECK(person().mouth.at.x == 24 && person().mouth.at.y == 48);
        { // The button goes up in the frame of the only move.
            const auto from = writer.at("face/mouth");
            io.AddMousePosEvent(from.x,from.y); turn();
            io.AddMouseButtonEvent(0,true); turn();
            io.AddMousePosEvent(from.x+4*scale,from.y); io.AddMouseButtonEvent(0,false); turn(); turn();
            CHECK(person().mouth.at.x == 28 && person().mouth.at.y == 48);
            hit("undo");
            writer.click("face/mouth"); // moves nothing
            CHECK(person().mouth.at.x == 24 && person().mouth.at.y == 48);
        }
        drag({face.low.x+2,face.low.y+2},{40,40}); // beside both
        CHECK(person().mouth.at.x == 24 && person().eyes.at.x == 30);
        // Another sheet of the same size stays where the author put it.
        drag(writer.at("face/mouth"),{2*scale,0});
        CHECK(person().mouth.at.x == 26);
        CHECK(choose(drawing("mouth-2.png",32,96,[&](int x, int y) { return y/16 == 2 ? shade(24+x,48+y-32) : 240; }),"mouth") && person().mouth.picture == sitter+"-mouth-2.png" && person().mouth.at.x == 26);
        hit("undo"); hit("undo");
        // Not a sheet of six frames, and one that is larger than the portrait.
        for (auto& [name,width,height] : {std::tuple{"odd.png",32,95},{"wide.png",97,96}}) {
            CHECK(choose(drawing(name,width,height,shade),"mouth") && person().mouth.picture == sitter+"-mouth.png" && FindWindowByName("##studio dialog")->Active);
            type(ImGuiKey_Escape); turn();
        }
        hit("speaks"); hit("smiles");
        // A larger portrait takes them along.
        CHECK(choose(drawing("bust-2.png",120,100,[&](int x, int y) { return shade(x-10,y-15); })) && person().portrait == sitter+"-4.png");
        CHECK(person().mouth.at.x == 34 && person().mouth.at.y == 63 && person().eyes.at.x == 40 && person().eyes.at.y == 35 && tale.problem.empty());
        hit("undo");
        CHECK(person().mouth.at.x == 24);
        hit("no eyes");
        CHECK(person().eyes.picture.empty() && !person().mouth.picture.empty() && tale.problem.empty());
        hit("undo");
        hit("no portrait"); // all of it goes in one step
        CHECK(person().portrait.empty() && person().mouth.picture.empty() && person().eyes.picture.empty() && tale.problem.empty());
        for (int i = 0; i < 4; ++i) hit("undo");
        CHECK(encode(q) == was);
    }
    { // A world map of the project, for a line.
        auto& lines = const_cast<Chapter&>(q.chapters[0]).events;
        hit("tree/chapter/"+q.chapters[0].id+"/dialogue");
        CHECK(lines.empty());
        hit("add line");
        pick("Trigger","intro");
        CHECK(choose(gallery_home / "one.png","world map") && lines[0].map == q.chapters[0].id+"-map.png" && lines[0].background.empty() && tale.problem.empty());
        hit("no world map");
        CHECK(lines[0].map.empty());
        CHECK(choose(gallery_home / "one.png","background") && lines[0].background == q.chapters[0].id+"-scene.png" && lines[0].map.empty());
        hit("no background");
        hit("black screen");
        CHECK(lines[0].background == fe10::campaign::dark && tale.problem.empty());
        hit("no background");
        CHECK(choose(gallery_home / "one.png","illustration") && lines[0].illustration == q.chapters[0].id+"-picture.png" && lines[0].background.empty() && tale.problem.empty());
        hit("add line"); // it goes on with the scene
        CHECK(lines.size() == 2 && lines[1].trigger == "intro" && tale.problem.empty() && !Hands::sees("Portrait")); // nobody stands there
        for (int i = 0; i < 10; ++i) hit("undo");
        CHECK(q.chapters[0].events.empty() && tale.problem.empty());
        hit("tree/database/Characters");
    }
    hit("no portrait");
    CHECK(q.characters[0].portrait.empty() && tale.problem.empty());
    // And one for an item, under a name of its own.
    hit("tree/database/Items");
    const auto thing = q.items[0].id;
    CHECK(choose(gallery_home / "one.png","icon") && q.items[0].icon == thing+"-icon.png" && q.characters[0].portrait.empty());
    CHECK(fs::exists(gallery_home / "project/art" / (thing+"-icon.png")) && tale.problem.empty());
    hit("save");
    CHECK(!tale.dirty());
    std::string trouble;
    const auto stored = fe10::campaign::load(gallery_home / "project",trouble);
    CHECK(stored && stored->items[0].icon == q.items[0].icon);
    hit("no icon");
    CHECK(q.items[0].icon.empty() && tale.problem.empty());
    hit("undo");
    CHECK(q.items[0].icon == thing+"-icon.png");
    // Music of a chapter: a WAV file, or a piece of the disc.
    hit("tree/chapter/"+q.chapters[0].id+"/goal");
    const auto place = q.chapters[0].id;
    auto play = [&](const fs::path& sound) {
        hit("own music");
        const bool asked = saga.requested == Picker::Music;
        saga.picked(Picker::Music,sound,{});
        turn();
        return asked;
    };
    CHECK(play(gallery_home / "bad.png") && q.chapters[0].music.empty() && FindWindowByName("##studio dialog")->Active);
    type(ImGuiKey_Escape);
    string sound("RIFF\0\0\0\0WAVEfmt \x10\0\0\0\1\0\1\0\x40\x1f\0\0\x80\x3e\0\0\2\0\x10\0" "data\x80\x3e\0\0",44);
    sound.resize(44+16000); // a second of silence
    std::ofstream(gallery_home / "hum.wav",std::ios::binary) << sound;
    CHECK(play(gallery_home / "hum.wav") && q.chapters[0].music == place+".wav" && tale.problem.empty() && tale.dirty());
    CHECK(fs::file_size(gallery_home / "project/art" / (place+".wav")) == sound.size());
    pick("Theme of the map","");
    CHECK(q.chapters[0].music.empty() && tale.problem.empty());
    hit("undo");
    CHECK(q.chapters[0].music == place+".wav");
    hit("preparations");
    CHECK(q.chapters[0].preparations && tale.problem.empty() && tale.unplayable.empty());
    hit("undo");
    CHECK(!q.chapters[0].preparations);
    fs::remove_all(gallery_home);
    std::puts("Campaign Studio editing, RD controls, save and close gestures passed.");
    return 0;
}

int main() {
    IMGUI_CHECKVERSION();
    CreateContext();
    Studio::configure(1);
    auto& io = GetIO();
    io.DisplaySize = {1280,800};
    io.DeltaTime = 1.f/60;
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    unsigned char* pixels;
    int width, height;
    io.Fonts->GetTexDataAsRGBA32(&pixels,&width,&height);
    int status = run();
    DestroyContext();
    return status;
}
