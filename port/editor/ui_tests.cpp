// Exercise our actual ImGui widgets. No SDL window, clipboard, GPU or game.
#include "studio.hpp"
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
    auto frame = [&] {
        NewFrame();
        studio.draw();
        Render();
    };
    auto move = [&](float x, float y) {
        io.AddMousePosEvent(x,y);
        frame();
    };
    auto click = [&](float x, float y) {
        move(x,y);
        io.AddMouseButtonEvent(0,true);
        frame();
        io.AddMouseButtonEvent(0,false);
        frame();
        frame();
    };
    auto key = [&](ImGuiKey code) {
        io.AddKeyEvent(code,true); frame();
        io.AddKeyEvent(code,false); frame();
    };

    frame(); frame();
    CHECK(GetDrawData()->TotalVtxCount > 500 && doc.example && !doc.dirty());
    auto original = encode(doc.project);
    auto& p = doc.project;
    CHECK(capture.state == Preview::Live && !capture.playing && capture.editing && capture.chapter == 0);
    // The Scene view steers the game's camera: right drag turns, middle drag moves, the wheel zooms.
    auto drag = [&](int button, float dx, float dy) {
        move(613,400);
        io.AddMouseButtonEvent(button,true); frame();
        move(613+dx,400+dy);
        io.AddMouseButtonEvent(button,false); frame();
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
    // The tools act on the picture as on the grid. A tile is 86.4 pixels wide.
    auto tile = [](int x, int y) { return ImVec2(607.5f+(x-2)*86.375f,443.5f+(y-1)*86.375f); };
    auto stroke = [&](Tile from, Tile to) {
        move(tile(from.x,from.y).x,tile(from.x,from.y).y);
        io.AddMouseButtonEvent(0,true); frame();
        move(tile(to.x,to.y).x,tile(to.x,to.y).y);
        frame(); frame();
        io.AddMouseButtonEvent(0,false); frame();
    };
    auto pick_up = [&](Tile at) {
        move(tile(at.x,at.y).x,tile(at.x,at.y).y);
        io.AddMouseButtonEvent(1,true); frame();
        io.AddMouseButtonEvent(1,false); frame();
    };
    auto undo = [&] { click(908,32); return encode(p) == original && capture.launches == 1; };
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
    click((tile(1,0).x+tile(2,0).x)*.5f,tile(1,0).y-43.19f-.45f*86.375f-18); // above the fence
    CHECK(p.chapters[0].props.size() == 1 && p.chapters[0].props[0].turn == 1);
    stroke({1,0},{2,0});
    CHECK(same(p.chapters[0].props[0].position,{2,0}) && doc.problem.empty());
    click(908,32); click(908,32);
    CHECK(undo());
    key(ImGuiKey_1);
    studio.choose("house"); // as the grid checks below expect
    // A model is taken where it is seen: a unit by the body, a tree by the crown, a tile above its own.
    auto above = [&](int x, int y) { return ImVec2(tile(x,y).x,tile(x,y).y-86.375f); };
    auto drag_model = [&](ImVec2 from, ImVec2 to) {
        move(from.x,from.y);
        io.AddMouseButtonEvent(0,true); frame();
        move(to.x,to.y); frame();
        io.AddMouseButtonEvent(0,false); frame();
    };
    drag_model(above(0,1),above(1,1));
    CHECK(same(p.chapters[0].units[0].position,{1,1}));
    CHECK(undo());
    key(ImGuiKey_6);
    studio.choose("tree");
    stroke({1,1},{1,1});
    key(ImGuiKey_1); // Select takes scenery by its model too
    drag_model(above(1,1),above(2,1));
    CHECK(p.chapters[0].props.size() == 1 && same(p.chapters[0].props[0].position,{2,1}));
    click(908,32);
    CHECK(undo());
    studio.choose("house");
    key(ImGuiKey_1);
    // The grid under the picture: one document and one gesture for both, without a new session.
    key(ImGuiKey_G); frame();
    auto low = [](int x, int y) { return ImVec2(613.f+(x-2)*38,580.f+(y-1)*38); };        // on the grid
    auto high = [](int x, int y) { return ImVec2(607.5f+(x-2)*56.1f,354.5f+(y-1)*56.1f); }; // in the picture, now smaller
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
    CHECK(!FindWindowByName("Unit##window") || !FindWindowByName("Unit##window")->Active);
    key(ImGuiKey_G); frame();
    stroke({0,1},{1,1}); // the picture has its place back
    CHECK(same(p.chapters[0].units[0].position,{1,1}));
    CHECK(undo());
    // A new session of the same chapter takes the designer's camera.
    capture.state = Preview::Idle;
    frame(); frame();
    CHECK(capture.launches == 2 && std::abs(seen.yaw-12) < 1e-3f && std::abs(seen.distance-14.4f) < 1e-3f);
    click(780,104); // Layout
    // At 1280x800 the 5x3 grid is centered on (613,452).
    click(402,165); // Paint with bank
    move(486,452);
    io.AddMouseButtonEvent(0,true); frame();
    move(739,452);
    io.AddMouseButtonEvent(0,false); frame();
    CHECK(doc.dirty() && doc.problem.empty());
    for (int x=1; x<=3; ++x) CHECK(p.chapters[0].map[1][x] == "bank");
    CHECK(capture.launches == 2 && capture.reloads > 0 && capture.state == Preview::Live); // the edit session stays up
    click(908,32);
    CHECK(encode(p) == original && !doc.dirty());
    click(951,32);
    CHECK(doc.dirty() && p.chapters[0].map[1][2] == "bank");
    click(908,32);
    key(ImGuiKey_1);
    move(355,452);
    io.AddMouseButtonEvent(0,true); frame();
    move(486,452);
    io.AddMouseButtonEvent(0,false); frame();
    CHECK(same(p.chapters[0].units[0].position,{1,1}));
    click(908,32);
    click(500,165); // Place
    click(486,452);
    CHECK(p.chapters[0].units.size() == 3 && doc.problem.empty());
    click(908,32);
    click(595,165); // Goal
    click(486,452);
    CHECK(same(p.chapters[0].reach->target,{1,1}));
    click(908,32);
    // The footer has a line for every tool, hidden while a notice shows.
    io.DeltaTime = 5; frame();
    io.DeltaTime = 1.f/60;
    for (auto code : {ImGuiKey_1,ImGuiKey_2,ImGuiKey_3,ImGuiKey_4,ImGuiKey_5,ImGuiKey_6}) { key(code); frame(); }
    click(690,165); // Height
    move(486,452);
    io.AddMouseButtonEvent(0,true); frame();
    move(739,452);
    io.AddMouseButtonEvent(0,false); frame();
    CHECK(p.chapters[0].heights.size() == 4 && p.chapters[0].heights[1] == std::vector<int>({10,5,5,5,5,10}));
    CHECK(p.chapters[0].heights[0] == std::vector<int>(6,10));
    click(908,32); // the whole stroke
    CHECK(encode(p) == original && !doc.dirty());
    // Scenery: a fence on free ground, moved, turned by the model, removed with undo.
    click(784,165);
    click(486,325); // a house does not fit at (1,0): the enemy stands in its way
    CHECK(p.chapters[0].props.empty());
    studio.choose("fence");
    click(486,325);
    CHECK(p.chapters[0].props.size() == 1 && p.chapters[0].props[0].model == "fence" && same(p.chapters[0].props[0].position,{1,0}));
    move(486,325);
    io.AddMouseButtonEvent(0,true); frame();
    move(613,325);
    io.AddMouseButtonEvent(0,false); frame();
    CHECK(p.chapters[0].props.size() == 1 && same(p.chapters[0].props[0].position,{2,0}) && doc.problem.empty());
    click(908,32); click(908,32);
    CHECK(encode(p) == original && !doc.dirty());
    key(ImGuiKey_1);
    click(102,213); // The beacon
    frame();
    CHECK(doc.chapter == 1 && capture.chapter == 1 && capture.editing);
    click(888,104); // Dialogue
    click(894,166); // Add a line
    CHECK(p.chapters[1].events.size() == 2);
    click(908,32);
    CHECK(encode(p) == original);
    click(110,308); // Characters
    click(892,120);
    CHECK(p.characters.size() == 3 && doc.problem.empty());
    click(908,32);
    click(214,96); // Add a chapter
    CHECK(doc.chapter == 2 && p.chapters.size() == 3 && doc.problem.empty());
    click(908,32);
    CHECK(p.chapters.size() == 2 && encode(p) == original);

    click(93,143);
    click(1184,32);
    CHECK(studio.playing() && capture.playing && capture.chapter == 0);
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

    click(110,500); // Project settings
    click(390,196);
    io.AddInputCharactersUTF8("ABC"); frame();
    io.AddInputCharactersUTF8("D"); frame();
    CHECK(p.name.find("ABCD") != string::npos && doc.dirty());
    click(908,32);
    CHECK(!doc.dirty() && encode(p) == original);
    click(951,32);
    click(1030,32); // Save as
    CHECK(studio.requested == Picker::SaveAs);
    studio.picked(Picker::SaveAs,root,{});
    frame();
    CHECK(!doc.example && !doc.dirty() && doc.root() == root);
    auto saved = encode(p);
    studio.open(root / "campaign.json");
    frame();
    CHECK(encode(p) == saved && doc.problem.empty());
    click(214,96);
    CHECK(doc.dirty());
    studio.close();
    frame(); frame();
    CHECK(!studio.exiting);
    key(ImGuiKey_Escape);
    CHECK(!studio.exiting && doc.dirty());
    click(908,32);
    CHECK(!doc.dirty());
    io.DisplaySize = {1000,640};
    frame(); frame();
    for (auto k : {ImGuiKey_1,ImGuiKey_2,ImGuiKey_3,ImGuiKey_4,ImGuiKey_F5,ImGuiKey_Escape}) key(k);
    studio.close();
    CHECK(studio.exiting);

    // The panel of units: drag one of the disc onto the scene, then its window. A hand-made catalogue.
    io.DisplaySize = {1280,800};
    Capture placed;
    Studio desk(".",placed);
    rd::Catalog catalog;
    catalog.jobs = {{"JID_BLADE","Myrmidon","IID_BRONZESWORD",6,18,30}};
    catalog.people = {{"PID_EDDIE","Edward","JID_BLADE",2,false,true},{"PID_NOBODY","Myrmidon","JID_BLADE",0,true}};
    catalog.gear = {{"IID_BRONZESWORD","Bronze Sword","sword","E",50,7}};
    desk.use(catalog);
    auto show = [&] { NewFrame(); desk.draw(); Render(); };
    auto at = [&](ImVec2 where) { io.AddMousePosEvent(where.x,where.y); show(); };
    auto button_down = [&](bool down) { io.AddMouseButtonEvent(0,down); show(); show(); };
    auto carry = [&](ImVec2 from, ImVec2 to) {
        at(from); button_down(true);
        at({from.x-30,from.y}); at(to); show();
        button_down(false); show();
    };
    auto shown = [&] {
        const auto* window = FindWindowByName("Unit##window");
        return window && window->Active;
    };
    show(); show(); show();
    // A drop replaces the project: read it again each time.
    auto units = [&]() -> const auto& { return desk.document().project.chapters[0].units; };
    const auto before = encode(desk.document().project);
    const ImVec2 first_row{1056,448};
    carry(first_row,tile(2,1)); // the Characters tab
    CHECK(units().size() == 3 && units()[2].character == "pid_eddie" && units()[2].side == "enemy");
    CHECK(units()[2].items == std::vector<string>{"iid_bronzesword"} && desk.document().problem.empty());
    CHECK(!shown()); // placing several units in a row stays easy
    at(tile(2,1)); button_down(true); button_down(false);
    CHECK(shown());
    const auto* window = FindWindowByName("Unit##window");
    at({window->Pos.x+window->Size.x-14,window->Pos.y+12}); button_down(true); button_down(false);
    CHECK(!shown());
    at({908,32}); button_down(true); button_down(false); // Undo
    CHECK(encode(desk.document().project) == before); // one drop is one step
    at({1118,259}); button_down(true); button_down(false); // Classes
    carry(first_row,tile(0,1)); // onto the player: same unit and side, another class
    CHECK(units().size() == 2 && units()[0].id == "courier" && units()[0].side == "player");
    CHECK(units()[0].character == "jid_blade_1" && desk.document().problem.empty());
    // The same on the grid under the scene: a drop, then a click for the window.
    at({908,32}); button_down(true); button_down(false); // Undo: a person stands once beside the player
    CHECK(encode(desk.document().project) == before);
    io.AddKeyEvent(ImGuiKey_G,true); show();
    io.AddKeyEvent(ImGuiKey_G,false); show();
    const ImVec2 spot{613,580}; // tile (2,1)
    carry(first_row,spot);
    CHECK(units().size() == 3 && same(units()[2].position,{2,1}) && !shown());
    at(spot); button_down(true); button_down(false);
    CHECK(shown());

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
        auto draw = [&] { NewFrame(); shelf.draw(); Render(); };
        auto press_at = [&](ImVec2 where, int button = 0) {
            io.AddMousePosEvent(where.x,where.y); draw();
            io.AddMouseButtonEvent(button,true); draw();
            io.AddMouseButtonEvent(button,false); draw(); draw();
        };
        draw(); draw(); draw();
        press_at({1034,260}); // Characters: ImGui keeps the tab of the other studios
        const auto clean = encode(mine.project);
        const ImVec2 card = run_again ? ImVec2(1056,383) : first_row; // the size is kept: a list the second time
        auto place = [&] {
            press_at(card);
            press_at(tile(2,1));
            return mine.project.chapters[0].units.size() == 3 &&
                   mine.project.chapters[0].units[2].character == "pid_eddie";
        };
        auto take_back = [&] { press_at({908,32}); return encode(mine.project) == clean && !mine.can_undo(); };
        auto favourites_only = [&] { press_at({1040,337}); press_at({1040,412}); };
        if (!run_again) {
            CHECK(place() && take_back()); // one step
            press_at(card,1);
            CHECK(kept().find("* PID_EDDIE\n") != std::string::npos);
            favourites_only();
            CHECK(place() && take_back());
            press_at(card,1); // no favourite any more: the card leaves the shelf
            CHECK(kept().find("* PID_EDDIE") == std::string::npos);
            CHECK(!place() && encode(mine.project) == clean);
            press_at({1040,337}); press_at({1040,383}); // All
            CHECK(place());
            press_at({1040,337}); press_at({1040,470}); // In this chapter
            press_at(card,1);
            CHECK(kept().find("* PID_EDDIE\n") != std::string::npos);
            press_at(card,1);
            CHECK(kept().find("* PID_EDDIE") == std::string::npos && take_back());
            press_at(card,1); // nobody of the disc stands there any more
            CHECK(kept().find("* PID_") == std::string::npos);
            press_at({1040,337}); press_at({1040,383});
            press_at(card,1);
            press_at({1142,337}); // the smallest size: a list
            CHECK(kept().find("# 0\n") == 0 && kept().find("* PID_EDDIE\n") != std::string::npos);
        } else {
            favourites_only();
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
    auto step = [&] { NewFrame(); bench.draw(); Render(); };
    auto press = [&](ImGuiKey code) { io.AddKeyEvent(code,true); step(); io.AddKeyEvent(code,false); step(); };
    auto sweep = [&](ImVec2 from, ImVec2 to) {
        io.AddMousePosEvent(from.x,from.y); step();
        io.AddMouseButtonEvent(0,true); step();
        io.AddMousePosEvent(to.x,to.y); step(); step();
        io.AddMouseButtonEvent(0,false); step(); step();
    };
    auto tap = [&](ImVec2 where) { sweep(where,where); };
    auto drawn = [&](ImU32 color) {
        for (const auto* list : GetDrawData()->CmdLists)
            for (const auto& v : list->VtxBuffer) if (v.col == color) return true;
        return false;
    };
    const ImVec2 undo_button{908,32};
    const ImU32 warning = IM_COL32(6,11,20,215);
    step(); step();
    const auto empty_field = encode(land);
    CHECK(field.editing && work.unplayable.empty());
    press(ImGuiKey_3); // the first click of a new project places an enemy that the game takes
    tap(tile(2,2));
    CHECK(land.chapters[0].units.size() == 2 && land.chapters[0].units[1].character == "raider");
    CHECK(work.problem.empty() && work.unplayable.empty());
    tap(undo_button);
    CHECK(encode(land) == empty_field);
    press(ImGuiKey_6);
    bench.choose("fence");
    tap(tile(3,1));
    CHECK(land.chapters[0].props.size() == 1);
    const auto fenced = encode(land);
    press(ImGuiKey_1);
    sweep(tile(1,3),tile(3,1)); // a unit let go on scenery stays, without a step to undo
    CHECK(encode(land) == fenced);
    tap(undo_button);
    CHECK(encode(land) == empty_field && !work.can_undo() && work.can_redo());
    tap({951,32}); // Redo
    CHECK(encode(land) == fenced);
    for (auto tool : {ImGuiKey_3,ImGuiKey_4}) { // nor a new unit, nor the goal: a message says why
        press(tool);
        tap(tile(3,1));
        CHECK(encode(land) == fenced && work.unplayable.empty());
        press(ImGuiKey_Escape);
    }
    // The window of a unit stays open through the undo of another change.
    press(ImGuiKey_1);
    tap(tile(1,3));
    CHECK(shown());
    tap(undo_button);
    CHECK(encode(land) == empty_field && shown());
    tap({951,32}); // Redo
    CHECK(encode(land) == fenced && shown());
    tap(tile(4,2)); // an empty tile has no window
    CHECK(!shown());
    // The paint shows its colour under the pointer: a Meadow is the preset "plain".
    press(ImGuiKey_2);
    io.AddMousePosEvent(tile(2,2).x,tile(2,2).y); step(); step();
    CHECK(drawn(IM_COL32(176,198,112,110)));
    // Deep water under the leader: the picture says that it is out of date.
    auto take_from = [&](Tile at) {
        io.AddMousePosEvent(tile(at.x,at.y).x,tile(at.x,at.y).y); step();
        io.AddMouseButtonEvent(1,true); step();
        io.AddMouseButtonEvent(1,false); step();
    };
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
    tap(undo_button);
    CHECK(encode(land) == fenced && field.launches == tries+1 && field.state == Preview::Live && !drawn(warning));
    field.state = Preview::Error; // another failure waits for Retry
    tap({951,32}); tap(undo_button);
    CHECK(field.launches == tries+1);
    field.state = Preview::Live;
    take_from({1,0}); // Road
    // The same view after an undo: a second click on the same pixel paints the same tile.
    tap({780,104}); // Layout
    press(ImGuiKey_1);
    tap({613,452});
    io.AddMouseWheelEvent(0,6); step(); step();
    press(ImGuiKey_2);
    const auto unpainted = encode(land);
    auto painted = [&] {
        tap({800,300});
        return encode(land);
    };
    const auto once = painted();
    CHECK(once != unpainted);
    tap(undo_button);
    CHECK(encode(land) == unpainted && painted() == once);
    tap(undo_button);
    // A card of scenery dragged onto the map places its piece. Without a disc the presets are the cards.
    {
        Capture garden;
        Studio yard(root / "blank",garden);
        const auto& grown = yard.document();
        auto draw = [&] { NewFrame(); yard.draw(); Render(); };
        draw(); draw();
        io.AddKeyEvent(ImGuiKey_6,true); draw(); io.AddKeyEvent(ImGuiKey_6,false); draw(); draw();
        const auto clean = encode(grown.project);
        auto pointer = [&](ImVec2 where) { io.AddMousePosEvent(where.x,where.y); draw(); };
        auto held = [&](bool down) { io.AddMouseButtonEvent(0,down); draw(); draw(); };
        pointer({1056,346}); held(true);
        pointer({1026,346}); pointer(tile(0,1)); draw();
        held(false); draw();
        const auto& placed_props = grown.project.chapters[0].props;
        CHECK(placed_props.size() == 1 && placed_props[0].model == rd::sceneries[0].key);
        CHECK(same(grown.project.chapters[0].props[0].position,{0,1}) && grown.problem.empty());
        pointer({908,32}); held(true); held(false); // Undo
        CHECK(encode(grown.project) == clean && !grown.can_undo());

        // Q and E turn the next piece, also while its card is carried.
        auto key_of = [&](ImGuiKey code) { io.AddKeyEvent(code,true); draw(); io.AddKeyEvent(code,false); draw(); };
        for (int i = 0; i < 3; ++i) key_of(ImGuiKey_E);
        pointer({1056,346}); held(true);
        pointer({1026,346}); key_of(ImGuiKey_Q); pointer(tile(0,1)); draw();
        held(false); draw();
        CHECK(grown.project.chapters[0].props.size() == 1 && grown.project.chapters[0].props[0].turn == 2);
    }

    // Format 2: the army, free places, flags and disc records. Scene and Layout show a chapter, F5 plays it.
    Capture story;
    Studio saga(".",story);
    auto turn = [&] { NewFrame(); saga.draw(); Render(); };
    auto hit = [&](float x, float y) {
        io.AddMousePosEvent(x,y); turn();
        io.AddMouseButtonEvent(0,true); turn();
        io.AddMouseButtonEvent(0,false); turn(); turn();
    };
    auto type = [&](ImGuiKey code) { io.AddKeyEvent(code,true); turn(); io.AddKeyEvent(code,false); turn(); };
    turn(); turn();
    saga.open("../river-post-2");
    turn(); turn();
    const auto& tale = saga.document();
    const auto& q = tale.project;
    CHECK(tale.army() && !tale.dirty() && story.state == Preview::Live && story.editing && story.chapter == 0);
    const auto whole = encode(q);
    auto back = [&] { hit(908,32); return encode(q) == whole && !tale.dirty(); };
    type(ImGuiKey_F5);
    turn();
    CHECK(saga.playing() && story.playing && story.chapter == 0);
    type(ImGuiKey_Escape);
    turn();
    CHECK(!saga.playing() && !story.playing && story.editing);
    auto open_chapter = [&](float y) { hit(102,y); hit(780,104); }; // in Layout
    open_chapter(213); // The beacon
    CHECK(story.editing && story.chapter == 1);
    hit(497,618); // the free place
    hit(1120,340); hit(1040,385); // Deployment: someone in particular
    CHECK(q.chapters[1].units[1].character == "ivo" && q.chapters[1].units[1].deploy == "forced" && tale.problem.empty());
    hit(1120,340); hit(1040,414); // and free again
    CHECK(encode(q) == whole);
    hit(908,32);
    CHECK(q.chapters[1].units[1].character == "ivo");
    CHECK(back());
    hit(497,503); // a Night Watch: the other one keeps this character out of the army
    hit(1120,402); hit(1040,505); // Behaviour: waits for a target
    CHECK(q.chapters[1].units[3].ai == "wait" && tale.problem.empty());
    hit(1120,402); hit(1040,447); // and the first one again
    CHECK(encode(q) == whole);
    hit(908,32);
    CHECK(q.chapters[1].units[3].ai == "wait" && back());
    hit(1234,508); // Turn of arrival: one later than the start
    CHECK(q.chapters[1].units[3].turn == 2 && tale.problem.empty());
    hit(1234,508);
    CHECK(q.chapters[1].units[3].turn == 3);
    hit(1200,508); hit(1200,508); // and from the start again
    CHECK(encode(q) == whole);
    hit(1200,508); // no turn before the first
    CHECK(encode(q) == whole);
    for (int i = 0; i < 4; ++i) hit(908,32);
    CHECK(encode(q) == whole && !tale.dirty());
    hit(1120,278); hit(1040,323); // Allegiance: player
    CHECK(encode(q) == whole);
    type(ImGuiKey_Escape);
    type(ImGuiKey_3); // Place, for the player's side
    hit(1120,303); hit(1040,348);
    hit(612,395); // refused for the same reason
    CHECK(encode(q) == whole);
    type(ImGuiKey_Escape);
    type(ImGuiKey_3);
    hit(1006,342); // Free place
    hit(612,395);
    CHECK(q.chapters[1].units.size() == 5 && q.chapters[1].units[4].deploy == "free" && tale.problem.empty());
    CHECK(back());
    type(ImGuiKey_1);
    hit(497,273); hit(1126,472); // a visit on an empty tile
    auto places = [&]() -> auto& { return q.chapters[1].places; }; // each addition replaces the project
    CHECK(places().size() == 1 && same(places()[0].position,{0,0}) && !places()[0].text.empty() && tale.problem.empty());
    hit(1120,295); hit(1040,427); // Speaker: the Night Watch
    hit(1120,357); hit(1040,489); // Gives: the lamp
    CHECK(places()[0].speaker == "watch" && places()[0].item == "lamp" && tale.problem.empty() && tale.unplayable.empty());
    hit(700,104); // Scene has the same panel for the selected tile
    hit(1126,445); // Remove
    CHECK(encode(q) == whole);
    hit(1190,96); // and the button beside the title of the units
    CHECK(places().size() == 1 && same(places()[0].position,{0,0}) && tale.problem.empty());
    hit(780,104);
    hit(1126,453); // Remove, in Layout
    CHECK(encode(q) == whole);
    for (int i = 0; i < 6; ++i) hit(908,32);
    CHECK(encode(q) == whole && !tale.dirty());
    hit(211,96); // a new chapter: Nell cannot have died
    CHECK(q.chapters.size() == 3 && q.chapters[2].units[0].character == "nell" && tale.problem.empty());
    CHECK(back());
    open_chapter(151);
    type(ImGuiKey_4); // Goal: the victory no longer sets the flag, then the unit seizes instead of arriving
    hit(1006,441);
    CHECK(q.chapters[0].sets.empty() && tale.problem.empty());
    CHECK(back());
    hit(1120,278); hit(1040,352);
    CHECK(q.chapters[0].reach->kind == "seize" && same(q.chapters[0].reach->target,{4,1}) && tale.problem.empty());
    CHECK(back());
    hit(110,500); // Project settings: a flag more
    hit(315,553);
    CHECK(q.flags == std::vector<string>({"beacon_warned","flag_1"}) && tale.problem.empty());
    CHECK(back());
    for (float y : {308.f,350.f,392.f,434.f}) { // a new record of each table
        hit(110,y); hit(892,120);
        CHECK(tale.problem.empty() && tale.limits.size() == (y < 430));
        CHECK(back());
    }
    // The beacon first: Nell now joins there. Two steps, and the project is broken between them.
    auto scroll = [&] { io.AddMousePosEvent(1120,700); turn(); io.AddMouseWheelEvent(0,-40); for (int i=0; i<30; ++i) turn(); };
    open_chapter(213);
    type(ImGuiKey_4);
    scroll();
    hit(1006,733);
    CHECK(q.chapters[0].id == "beacon" && !tale.problem.empty());
    type(ImGuiKey_1);
    hit(612,618);
    hit(1120,360); hit(1040,405); // Deployment: joins
    CHECK(q.chapters[0].units[0].deploy == "join" && tale.problem.find("chapters/crossing.json#/units/0/deploy") == 0);
    open_chapter(213);
    hit(1120,360); hit(1040,405); // must stand here
    CHECK(q.chapters[1].units[0].deploy == "forced" && q.chapters[1].units[0].items.empty() && tale.problem.empty());
    hit(908,32); hit(908,32);
    CHECK(back());
    // A copy of the first chapter: who joined in the original is in the army.
    open_chapter(151);
    type(ImGuiKey_4);
    scroll();
    hit(1084,733);
    CHECK(q.chapters.size() == 3 && q.chapters[1].units[1].deploy == "forced" && tale.problem.empty());
    CHECK(back());
    // The same project in Scene: units of the disc join the army, the unit window follows the deployment.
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
    catalog.values = {{"PID_EDDIE",person},{"JID_BLADE",job},{"IID_IRONSWORD",sword}};
    catalog.gear.push_back({"IID_IRONSWORD","Iron Sword","sword","D",40,12});
    catalog.skills = {{"SID_CRIT5","Critical +5"},{"SID_SHOVE","Shove"},{"SID_WRATH","Wrath"}};
    saga.use(catalog);
    auto bring = [&](ImVec2 from, ImVec2 to) {
        io.AddMousePosEvent(from.x,from.y); turn();
        io.AddMouseButtonEvent(0,true); turn();
        io.AddMousePosEvent(from.x-30,from.y); turn();
        io.AddMousePosEvent(to.x,to.y); turn(); turn();
        io.AddMouseButtonEvent(0,false); turn(); turn();
    };
    hit(102,213); hit(720,105); // Scene
    type(ImGuiKey_1);
    const ImVec2 ground = tile(0,0);
    // A drop replaces the project: read the units again each time.
    auto posts = [&]() -> const auto& { return q.chapters[1].units; };
    CHECK(story.editing && story.chapter == 1);
    hit(1034,260); // Characters
    hit(1120,182); hit(1040,256); // New units are: enemy
    bring(first_row,ground); // an enemy, with his own weapon
    CHECK(posts().size() == 5 && posts()[4].side == "enemy" && posts()[4].character == "eddie" && same(posts()[4].position,{0,0}) && q.army.size() == 2);
    CHECK(tale.problem.empty() && back());
    hit(1120,182); hit(1040,227); // New units are: player
    bring(first_row,ground);
    CHECK(posts()[4].deploy == "join" && posts()[4].items == std::vector<string>{"bronzesword"} && q.army.size() == 3);
    CHECK(tale.problem.empty() && back());
    hit(1186,260); // Project
    const ImVec2 first_own{1056,408}, second_own{1194,408}; // no filters here: the cards start higher
    bring(first_own,ground); // a free place, on the ground and never for the leader
    CHECK(posts().size() == 5 && posts()[4].deploy == "free" && tale.problem.empty() && back());
    bring(first_own,tile(1,3));
    CHECK(encode(q) == whole);
    bring(second_own,tile(0,3)); // Nell stands on the map already
    CHECK(encode(q) == whole);
    type(ImGuiKey_Escape); // the message
    bring(tile(0,3),ground); // the free place moves
    CHECK(same(posts()[1].position,{0,0}) && posts()[1].deploy == "free" && back());
    hit(tile(0,3).x,tile(0,3).y);
    CHECK(FindWindowByName("Unit##window")->Active);
    hit(150,385); hit(150,430); // Deployment: someone in particular
    CHECK(posts()[1].character == "ivo" && posts()[1].deploy == "forced" && back());
    CHECK(story.editing && story.chapter == 1 && !story.playing);

    // Database: the numbers, ranks and skills a record changes in the one it copies.
    auto fill = [&](float x, float y, const char* typed) {
        hit(x,y);
        type(ImGuiKey_End);
        for (int i=0; i<4; ++i) type(ImGuiKey_Backspace);
        io.AddInputCharactersUTF8(typed); turn(); turn();
        hit(600,600);
    };
    hit(281,85); // close the unit window, which covers the pages
    CHECK(!FindWindowByName("Unit##window")->Active);
    hit(110,309); // Characters: Nell
    fill(1018,539,"7");
    CHECK(q.characters[0].own.level == 7 && tale.problem.empty() && back());
    fill(1018,642,"12");
    CHECK(q.characters[0].own.stats == (std::map<string,int>{{"str",12}}) && tale.problem.empty());
    fill(1018,642,""); // the copy's again
    CHECK(q.characters[0].own.stats.empty() && encode(q) == whole);
    while (tale.dirty()) hit(908,32);
    scroll();
    fill(1085,154,"900"); // no more than a byte
    CHECK(q.characters[0].own.growths == (std::map<string,int>{{"str",255}}) && tale.problem.empty() && back());
    hit(1120,316); hit(1040,419); // Sword: C, after E and D
    CHECK(q.characters[0].own.ranks == (std::map<string,string>{{"sword","C"}}) && tale.problem.empty() && back());
    hit(1236,397); // without Wrath
    CHECK(q.characters[0].own.skills && q.characters[0].own.skills->empty() && tale.problem.empty() && back());
    hit(110,351); // Classes: Runner
    scroll();
    fill(1018,229,"40");
    CHECK(q.classes[0].own.caps == (std::map<string,int>{{"hp",40}}) && tale.problem.empty() && back());
    hit(1236,511); // without Critical +5
    CHECK(q.classes[0].own.skills == std::vector<string>{"SID_SHOVE"} && tale.problem.empty() && back());
    hit(110,393); // Items: the knife
    fill(1018,459,"9");
    CHECK(q.items[0].own.weapon == (std::map<string,int>{{"might",9}}) && tale.problem.empty());
    hit(1200,403); // As the copy
    CHECK(encode(q) == whole);
    hit(908,32);
    CHECK(q.items[0].own.weapon.size() == 1 && back());
    hit(1120,523); hit(1040,597); // Rank to use it: E
    CHECK(q.items[0].own.rank == "E" && tale.problem.empty() && back());

    // A package is a format 2 campaign with an ID of its own, checked against a disc.
    auto pack = [&] { hit(271,32); hit(305,202); };
    pack(); // no disc
    CHECK(saga.requested == Picker::None && FindWindowByName("##studio dialog")->Active);
    type(ImGuiKey_Escape);
    hit(271,32); hit(305,80); // New campaign
    CHECK(q.format == 2 && q.id == "new-campaign" && tale.root().empty() && tale.problem.empty() && tale.limits.empty());
    CHECK(q.army.size() == 1 && q.chapters[0].units[0].deploy == "join" && q.chapters[0].units[0].items.size() == 1);
    CHECK(story.editing && tale.unplayable.empty());
    pack();
    type(ImGuiKey_Escape);
    CHECK(saga.requested == Picker::None && FindWindowByName("##studio dialog") && q.id == "new-campaign");
    hit(903,235); // the refusal opened Project settings: Rename
    io.AddKeyEvent(ImGuiMod_Ctrl,true); type(ImGuiKey_A); io.AddKeyEvent(ImGuiMod_Ctrl,false); turn();
    io.AddInputCharactersUTF8("first-steps"); turn();
    type(ImGuiKey_Enter); turn();
    CHECK(q.id == "first-steps" && saga.package_place() == fs::path("first-steps.zip"));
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
