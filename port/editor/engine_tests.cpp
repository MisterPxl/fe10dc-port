// Opt-in local integration test. Needs a matching FE10 build and personal
// RFEE01 extract. No game data, saves or captures are produced in the tree.
#include "session.hpp"
#include "ui.hpp"
#include "formats.hpp"
#include "radiant.hpp"
#include "build.hpp"
#include "pick.hpp"
#include <tuple>
#include <SDL3/SDL.h>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iterator>

using namespace fe10::editor;
using namespace ImGui;

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr,"RD check failed at %d: %s (%s, frame %u, cursor %d,%d)\n", \
        __LINE__, #test, game.error.c_str(), game.frame.number,game.frame.x,game.frame.y); \
    return 1; \
} } while (false)

static rd::Bytes read(const fs::path& path) {
    std::ifstream in(path,std::ios::binary);
    return {std::istreambuf_iterator<char>(in),{}};
}

// The disc's own scene through every reader and writer, before the game sees it.
// With an output folder, keeps both archives there for tools/formats/mapdata.py.
static int rebuild(const Project& plain, const Project& changed, const fs::path& files, const fs::path& out,
                   const char* name) {
    rd::Plan plan;
    const rd::Disc models = [&](const string& path, rd::Bytes& to) { to = read(files / path); return !to.empty(); };
    const auto disc = read(files / "zmap/bmap0101/map.cmp");
    for (auto* project : {&plain,&changed}) {
        auto first = disc, second = disc;
        rd::Bytes before, after;
        auto why = rd::plan(*project,0,plan);
        if (why.empty()) why = rd::scene(first,plan,models);
        if (!why.empty() || !rd::scene(second,plan,models).empty() || first != second || !rd::lz10_read(disc,before) || !rd::lz10_read(first,after) ||
            (before == after) != plan.terrain.empty()) {
            std::fprintf(stderr,"Cannot rebuild the disc scene. %s\n",why.c_str());
            return 1;
        }
        if (!out.empty()) {
            std::ofstream file(out / (project == &plain ? "plain.cmp" : name),std::ios::binary);
            file.write(reinterpret_cast<const char*>(first.data()),std::streamsize(first.size()));
            if (!file) return 1;
        }
    }
    return 0;
}

// All terrain presets on a 16 x 12 field in an 18 x 14 map: the smallest margin, with a unit or the
// goal in each corner.
static Project field(const Project& sample) {
    auto p = sample;
    p.terrain[0].radiant = "plain";
    p.terrain[1].radiant = "shallows";
    p.terrain[2].radiant = "bushes";
    for (auto key : {"paved","sand","marsh"}) p.terrain.push_back({{key,key},key});
    auto& c = p.chapters[0];
    c.map.assign(12,std::vector<string>(16,"bank"));
    for (auto& row : c.map) row[8] = "ford";
    for (auto& tile : c.map[5]) tile = "path";
    for (int x = 2; x < 5; ++x) {
        c.map[2][x] = c.map[3][x] = "paved";
        c.map[7][x] = c.map[8][x] = "sand";
        c.map[7][x+8] = c.map[8][x+8] = "marsh";
    }
    c.radiant = Scene{rd::flat_scene,{1,1}};
    c.units.resize(2);
    c.units[0].position = {0,0};
    c.units[1].position = {15,0};
    c.units.push_back(c.units[1]);
    c.units[2].id = "south";
    c.units[2].position = {0,11};
    c.units.push_back(c.units[1]);
    c.units[3].id = "near";
    c.units[3].position = {2,0}; // attacks in its first phase
    c.reach->target = {15,11};
    return p;
}

// One game session, driven by frames.
struct Play {
    Session game;
    fs::path out;
    uint64_t deadline = SDL_GetTicks()+180000;
    std::vector<uint8_t> last{};

    template<class Condition> bool wait_for(Condition condition) {
        do {
            game.update([&](const rd::Frame& f, const uint8_t* pixels) -> uint64_t {
                last.assign(pixels,pixels+size_t(f.width)*f.height*4);
                return 1;
            });
            SDL_Delay(3);
            if (SDL_GetTicks() > deadline || !game.error.empty()) return false;
        } while (!condition());
        return true;
    }
    void picture(const string& name) { // PPM, next to the maps
        if (out.empty()) return;
        std::ofstream file(out / name,std::ios::binary);
        file << "P6 " << game.frame.width << ' ' << game.frame.height << " 255\n";
        for (size_t i = 0; i+3 < last.size(); i += 4) file.write(reinterpret_cast<const char*>(&last[i]),3);
    }
    bool settle(unsigned frames) {
        auto from = game.frame.number;
        return wait_for([&]{ return game.frame.number >= from+frames; });
    }
    bool tap(uint32_t button, unsigned pause) {
        const auto from = game.frame.number;
        game.input(0,button);
        return wait_for([&]{ return game.frame.number >= from+pause || game.state == Preview::Victory; });
    }
};

static int run_flat(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    const auto flat = field(*source);
    if (rebuild(*source,flat,files,out,"flat.cmp")) return 1;
    Play play{Session(host,files),out};
    auto& game = play.game;
    game.start(flat,0,false);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300)); // the turn banner
    CHECK(game.frame.map_width == 18 && game.frame.map_height == 14);
    CHECK(game.frame.units[0].x == 1 && game.frame.units[0].y == 1);
    CHECK(game.frame.units[1].x == 16 && game.frame.units[1].y == 1);
    CHECK(game.frame.units[2].x == 1 && game.frame.units[2].y == 12);
    for (int y = 0; y < 14; ++y) {
        for (int x = 0; x < 18; ++x) {
            const bool margin = x < 1 || y < 1 || x > 16 || y > 12;
            const bool band = y == 8 || y == 9;
            const int want = margin ? 167 : y == 6 ? 64 : x == 9 ? 55 : (y == 3 || y == 4) && x > 2 && x < 6 ? 21 :
                             band && x > 2 && x < 6 ? 57 : band && x > 10 && x < 14 ? 106 : 1;
            CHECK(game.frame.terrain[x+64*y] == want);
        }
    }
    play.picture("start.ppm");
    // Push the cursor against each edge for longer than the field is wide.
    struct { uint32_t button; const char* name; int x, y; } const way[]{
        {rd::Right,"east.ppm",16,1},{rd::Down,"south.ppm",16,12},{rd::Left,"west.ppm",1,12},{rd::Up,"north.ppm",1,1}};
    for (auto& [button,name,x,y] : way) {
        const auto from = game.frame.number;
        game.input(button,0);
        CHECK(play.wait_for([&]{ return game.frame.number >= from+240; }));
        game.input(0,0);
        CHECK(play.settle(90));
        CHECK(game.frame.x == x && game.frame.y == y);
        play.picture(name);
    }

    // Wait in place. Two enemies cross the field, the third one fights.
    CHECK(play.tap(rd::Confirm,64) && play.tap(rd::Confirm,130) && play.tap(rd::Down,35) && play.tap(rd::Confirm,30));
    CHECK(play.wait_for([&]{ return game.frame.phase == 1; }) && play.settle(420));
    play.picture("enemy.ppm");
    CHECK(play.wait_for([&]{ return game.frame.turn == 2 && game.frame.phase == 0; }));
    std::fprintf(stderr,"after the fight: nell %d hp, near %d hp\n",game.frame.units[0].hp,game.frame.units[3].hp);
    CHECK(game.frame.units[0].hp < 18 || game.frame.units[3].hp < 8);
    CHECK(game.frame.units[1].x < 16 && game.frame.units[2].y < 12 && game.frame.units[2].hp > 0);
    CHECK(play.settle(60));
    play.picture("turn2.ppm");

    // The largest map. Walk into its far corner: the goal ends the chapter there and nowhere else.
    auto large = flat;
    auto& c = large.chapters[0];
    c.map.assign(62,std::vector<string>(62,"bank"));
    for (int i = 0; i < 62; ++i) c.map[i][i] = "paved";
    c.units[0].position = {58,61};
    c.units.pop_back();
    c.reach->target = {61,61};
    game.start(large,0,false);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300));
    CHECK(game.frame.map_width == 64 && game.frame.map_height == 64);
    CHECK(game.frame.x == 59 && game.frame.y == 62);
    CHECK(game.frame.terrain[62+64*62] == 21 && game.frame.terrain[61+64*62] == 1 && game.frame.terrain[63+64*63] == 167);
    CHECK(play.tap(rd::Confirm,64));
    for (int i = 0; i < 3; ++i) CHECK(play.tap(rd::Right,20));
    CHECK(game.frame.x == 62 && game.state == Preview::Live);
    play.picture("large.ppm");
    CHECK(play.tap(rd::Confirm,130) && play.tap(rd::Down,35)); // walk, Items -> Wait
    CHECK(game.state == Preview::Live);
    CHECK(play.tap(rd::Confirm,600) && game.state == Preview::Victory);

    // A new project is playable as it is.
    game.start(blank(),0,false);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(30));
    CHECK(game.frame.map_width == 18 && game.frame.map_height == 14 && game.frame.units[0].x == 6);
    play.picture("blank.ppm");
    game.stop();
    std::puts("Flat map passed.");
    return 0;
}

// A river in its bed, a cliff and a hill. The ford sits in `row`.
static Project valley(const Project& sample, int row) {
    auto p = sample;
    p.terrain[0].radiant = "plain";
    p.terrain[1].radiant = "shallows";
    p.terrain[2].radiant = "paved";
    p.terrain.push_back({{"river","River"},"deep"});
    p.terrain.push_back({{"cliff","Cliff"},"cliff"});
    auto& c = p.chapters[0];
    c.heights.clear();
    c.map.assign(12,std::vector<string>(16,"bank"));
    for (int y = 0; y < 12; ++y) {
        c.map[y][8] = y == row ? "ford" : "river";
        set_height(c,{8,y},y == row ? 7 : 4);
    }
    for (int x = 11; x < 15; ++x) { // a hill with a cliff to the south, higher than 0.2 tiles a step
        set_height(c,{x,2},25);
        set_height(c,{x,3},25);
        c.map[4][x] = "cliff";
    }
    c.radiant = Scene{rd::flat_scene,{1,1}};
    c.units.resize(2);
    c.units[0].position = {6,5};
    c.units[1].position = {12,3}; // on the hill
    c.reach->target = {9,5};      // 5 movement through a ford in row 5: 1 + 3 + 1
    return p;
}

// The ford decides how far the player goes. Nothing else differs between the two maps.
static int run_hills(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    Play play{Session(host,files),out};
    auto& game = play.game;
    auto walk = [&] { // three tiles east, across row 5, then Wait
        bool ok = play.tap(rd::Confirm,64);
        for (int i = 0; i < 3; ++i) ok = ok && play.tap(rd::Right,20);
        return ok && play.tap(rd::Confirm,150) && play.tap(rd::Down,35) && play.tap(rd::Confirm,400);
    };
    const auto near = valley(*source,5), far = valley(*source,10);
    if (rebuild(*source,near,files,out,"valley.cmp")) return 1;
    game.start(near,0,false);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300));
    CHECK(game.frame.terrain[9+64*6] == 55 && game.frame.terrain[9+64*5] == 95 && game.frame.terrain[12+64*5] == 80);
    play.picture("valley.ppm");
    CHECK(walk() && game.state == Preview::Victory);

    game.start(far,0,false);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300));
    CHECK(game.frame.terrain[9+64*6] == 95 && game.frame.terrain[9+64*11] == 55);
    CHECK(walk() && game.state == Preview::Live && game.frame.units[0].x == 7 && game.frame.units[0].y == 6);
    std::puts("Valley passed. The ford sets the reach of the player.");
    return 0;
}

// M4.2e spike. The running game takes a new map and new tiles for its units without a new process.
// It starts with the ford out of reach; only the reloaded ford lets Nell reach the goal.
static int run_reload(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    Play play{Session(host,files),out};
    auto& game = play.game;
    auto far = valley(*source,10), near = valley(*source,5);
    far.chapters[0].props.push_back({"house",{0,0},0});
    near.chapters[0].units[1].position = {13,2}; // the sentry, still on the hill
    const auto launched = SDL_GetTicks();
    game.start(far,0,false);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }));
    const auto restart = SDL_GetTicks()-launched;
    CHECK(play.settle(300));
    CHECK(game.frame.terrain[9+64*6] == 95 && game.frame.terrain[9+64*11] == 55);
    play.picture("reload0.ppm");
    for (int i = 1; i <= 3; ++i) {
        const auto& next = i%2 ? near : far;
        const auto asked = SDL_GetTicks();
        uint32_t build_us = 0, load_us = 0;
        CHECK(game.reload(next,0));
        CHECK(play.wait_for([&]{ return game.reloaded(build_us,load_us); }));
        CHECK(play.settle(10)); // frames read before the reload may still be on their way
        std::fprintf(stderr,"reload %d: %u ms seen by the editor, build %u us, free and load %u us, restart %u ms\n",
                     i,unsigned(SDL_GetTicks()-asked),build_us,load_us,unsigned(restart));
        const bool ford5 = i%2;
        CHECK(game.frame.terrain[9+64*6] == (ford5 ? 55 : 95) && game.frame.terrain[9+64*11] == (ford5 ? 95 : 55));
        CHECK(game.frame.units[1].x == (ford5 ? 14 : 13) && game.frame.units[1].y == (ford5 ? 3 : 4));
        CHECK(game.frame.units[0].x == 7 && game.frame.units[0].y == 6 && game.frame.map_width == 18);
        CHECK(play.settle(60));
        play.picture("reload"+std::to_string(i)+".ppm");
    }
    CHECK(play.tap(rd::Confirm,64));
    for (int i = 0; i < 3; ++i) CHECK(play.tap(rd::Right,20));
    CHECK(play.tap(rd::Confirm,150) && play.tap(rd::Down,35) && play.tap(rd::Confirm,400));
    CHECK(game.state == Preview::Victory);
    std::puts("Reload passed. The running game took a new ford and a new tile for the sentry, three times.");
    return 0;
}

static Project crossing(const Project& sample, int row);

// M4.2e step 2. Edit mode: the map and its units stand still whatever the keys, and a reload moves the
// ford and swaps two units at once.
static int run_edit(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    Play play{Session(host,files),out};
    auto& game = play.game;
    const auto made = crossing(*source,5);
    auto swapped = crossing(*source,10);
    std::swap(swapped.chapters[0].units[0].position,swapped.chapters[0].units[1].position);
    game.edit(made,0);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300));
    const auto first = game.frame;
    std::fprintf(stderr,"edit mode: turn %d, phase %d, cursor %d,%d\n",first.turn,first.phase,first.x,first.y);
    CHECK(first.map_width == 18 && first.units[0].x == 7 && first.units[0].y == 6 && first.units[1].x == 13 && first.units[1].y == 4);
    CHECK(first.terrain[9+64*6] == 55 && first.terrain[9+64*11] == 95);
    play.picture("edit0.ppm");
    auto still = [&](const rd::Frame& was) {
        const auto& f = game.frame;
        return f.turn == was.turn && f.phase == was.phase && f.x == was.x && f.y == was.y &&
               f.units[0].x == was.units[0].x && f.units[0].y == was.units[0].y &&
               f.units[1].x == was.units[1].x && f.units[1].y == was.units[1].y && f.units[0].hp == was.units[0].hp;
    };
    for (uint32_t button : {rd::Right,rd::Down,rd::Confirm,rd::Plus,rd::Confirm}) CHECK(play.tap(button,40));
    game.input(rd::Left,0);
    CHECK(play.settle(240));
    game.input(0,0);
    CHECK(play.settle(600) && game.state == Preview::Live && still(first));

    uint32_t build_us = 0, load_us = 0;
    CHECK(game.reload(swapped,0) && play.wait_for([&]{ return game.reloaded(build_us,load_us); }) && play.settle(10));
    std::fprintf(stderr,"edit reload: build %u us, free and load %u us\n",build_us,load_us);
    const auto second = game.frame;
    CHECK(second.units[0].x == 13 && second.units[0].y == 4 && second.units[1].x == 7 && second.units[1].y == 6);
    CHECK(second.terrain[9+64*6] == 95 && second.terrain[9+64*11] == 55);
    CHECK(play.settle(60));
    play.picture("edit1.ppm");
    CHECK(play.settle(600) && game.state == Preview::Live && still(second));

    // Units come, go and change in the running game. The host checks that each stands on its tile.
    auto recast = [&](const Project& p, const string& picture) {
        if (!game.reload(p,0) || !play.wait_for([&]{ return game.reloaded(build_us,load_us); }) || !play.settle(60)) return false;
        const auto& c = p.chapters[0];
        const auto origin = c.radiant->origin;
        for (size_t i = 0; i < c.units.size(); ++i)
            if (game.frame.units[i].x != origin.x+c.units[i].position.x ||
                game.frame.units[i].y != origin.y+c.units[i].position.y) return false;
        play.picture(picture);
        return game.state == Preview::Live;
    };
    auto more = swapped;
    auto extra = more.chapters[0].units[1];
    extra.id = "extra";
    extra.position = {3,2};
    more.chapters[0].units.push_back(extra);
    CHECK(recast(more,"edit2.ppm"));
    auto fewer = more; // the first enemy leaves, and the player comes in again with other items
    fewer.chapters[0].units.erase(fewer.chapters[0].units.begin()+1);
    fewer.chapters[0].units[0].items.clear();
    fewer.chapters[0].units[0].position = {3,4};
    CHECK(recast(fewer,"edit3.ppm"));
    CHECK(recast(more,"edit4.ppm"));
    for (int i = 0; i < 20; ++i) CHECK(recast(i%2 ? more : fewer,"edit5.ppm"));
    CHECK(recast(made,"edit6.ppm") && play.settle(300) && game.state == Preview::Live);
    game.stop();
    std::puts("Edit mode passed. No turn and no input; reloads moved the ford and added, removed and swapped units.");
    return 0;
}

// The camera looks from `eye - at`: R_z(yaw) R_x(pitch) (0, 0, -1), the rotation of cameraBuildViewMatrices. With a
// GX view matrix (C_MTXLookAt), the third row is that direction and the eye is -R^T t.
struct Look { float eye[3], back[3]; };
static Look look_of(const rd::Frame& f) {
    Look l{};
    for (int i = 0; i < 3; ++i) {
        l.back[i] = f.view[2][i];
        for (int k = 0; k < 3; ++k) l.eye[i] -= f.view[k][i]*f.view[k][3];
    }
    return l;
}
static void expected_back(const rd::Camera& c, float out[3]) {
    const float y = c.yaw*0.017453292f, p = c.pitch*0.017453292f;
    out[0] = -std::sin(y)*std::sin(p);
    out[1] = std::cos(y)*std::sin(p);
    out[2] = -std::cos(p);
}
// A world point in the picture's pixels, through the frame's matrices.
static bool on_screen(const rd::Frame& f, const float p[3], float& x, float& y) {
    if (!rd::on_picture(f,p,x,y)) return false;
    x *= float(f.width);
    y *= float(f.height);
    return true;
}

// M4.2e step 3. The editor drives the map camera of edit mode; each frame reports it with the matrices.
static int run_camera(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    Play play{Session(host,files),out};
    auto& game = play.game;
    game.edit(crossing(*source,5),0);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300));
    auto report = [&](const char* name) {
        const auto& f = game.frame;
        const auto l = look_of(f);
        std::fprintf(stderr,"%s: target %.1f %.1f %.1f, yaw %.2f, pitch %.2f, distance %.1f; viewport %.0f %.0f %.0f %.0f; "
                     "eye %.1f %.1f %.1f, back %.3f %.3f %.3f; picture %ux%u\n",name,f.camera.target[0],f.camera.target[1],
                     f.camera.target[2],f.camera.yaw,f.camera.pitch,f.camera.distance,f.viewport[0],f.viewport[1],f.viewport[2],
                     f.viewport[3],l.eye[0],l.eye[1],l.eye[2],l.back[0],l.back[1],l.back[2],f.width,f.height);
        play.picture(string(name)+".ppm");
    };
    report("camera0");
    const auto first = game.frame.camera;
    CHECK(first.distance > 0);
    // Each camera, then the same checks: the game shows it, looks along it, and its look-at point is the
    // middle of the picture.
    auto shown = [&](const rd::Camera& want, const char* name) {
        game.look(want);
        if (!play.settle(30)) return false;
        const auto& f = game.frame;
        report(name);
        const auto& c = f.camera;
        if (std::fabs(c.yaw-want.yaw) > .01f || std::fabs(c.pitch-want.pitch) > .01f || std::fabs(c.distance-want.distance) > .01f)
            return false;
        float back[3], at[3], x, y;
        expected_back(c,back);
        const auto l = look_of(f);
        for (int i = 0; i < 3; ++i) {
            if (std::fabs(l.back[i]-back[i]) > .01f) return false;
            at[i] = l.eye[i]-c.distance*back[i];
        }
        if (!on_screen(f,at,x,y)) return false;
        std::fprintf(stderr,"%s: look-at point at %.1f, %.1f\n",name,x,y);
        return std::fabs(x-f.width*.5f) < 2 && std::fabs(y-f.height*.5f) < 2;
    };
    auto turned = first;
    turned.yaw += 40;
    turned.pitch += 10;
    CHECK(shown(turned,"camera1"));
    auto moved = turned;
    moved.target[0] += 20;
    moved.target[1] += 10;
    CHECK(shown(moved,"camera2"));
    const auto gone = game.frame.camera;
    std::fprintf(stderr,"target asked %.1f %.1f, shown %.1f %.1f\n",moved.target[0],moved.target[1],gone.target[0],gone.target[1]);
    auto far = moved;
    far.distance *= 1.6f;
    far.yaw -= 100;
    CHECK(shown(far,"camera3"));
    CHECK(play.settle(120) && game.state == Preview::Live && game.frame.camera.yaw == far.yaw);
    game.stop();
    std::puts("Camera passed. The editor turned, moved and zoomed the game's camera; the matrices agree with it.");
    return 0;
}

// M4.2e step 4. A point on a tile, seen in the picture, picks that tile and that point of the ground the game
// reports: the four corners of the valley and of its margin, its hill, cliff and ford. With an output folder,
// valley.cmp is there for tools/formats/mapdata.py.
static int run_pick(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    const auto near = valley(*source,5), far = valley(*source,10);
    if (rebuild(*source,near,files,out,"valley.cmp")) return 1;
    Play play{Session(host,files),out};
    auto& game = play.game;
    game.edit(near,0);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300));
    CHECK(game.frame.map_width == 18 && game.frame.map_height == 14);
    auto whole = game.frame.camera; // the whole map, from the south
    whole.target[0] = 9;
    whole.target[1] = 7;
    whole.yaw = 0;
    whole.pitch = 35;
    whole.distance = 34;
    game.look(whole);
    CHECK(play.settle(30));
    play.picture("pick.ppm");
    auto picked = [&](int x, int y, float& height) {
        const auto& f = game.frame;
        float c[4][3];
        for (int i = 0; i < 4; ++i) rd::corner_point(f,x,y,i,c[i]);
        const float p[3] = {x+.7f,y+.3f,c[0][2]+.7f*(c[1][2]-c[0][2])+.3f*(c[3][2]-c[1][2])}; // on corners 0, 1, 3
        float u, v;
        if (!rd::on_picture(f,p,u,v) || u < 0 || u > 1 || v < 0 || v > 1) return false;
        const auto hit = rd::pick(f,u,v);
        std::fprintf(stderr,"tile %d,%d: corners %.2f %.2f %.2f %.2f; picture %.3f %.3f (%.0f, %.0f); picked %d,%d at %.3f %.3f %.3f\n",
                     x,y,c[0][2],c[1][2],c[2][2],c[3][2],u,v,u*f.width,v*f.height,hit ? hit->x : -1,hit ? hit->y : -1,
                     hit ? hit->point[0] : 0,hit ? hit->point[1] : 0,hit ? hit->point[2] : 0);
        if (!hit || hit->x != x || hit->y != y) return false;
        for (int i = 0; i < 3; ++i) if (std::fabs(hit->point[i]-p[i]) > 1e-3f) return false;
        height = hit->point[2];
        // The picture's depth agrees: the ground is not behind itself, something under it is.
        const float below[3] = {p[0],p[1],p[2]+.4f}, over[3] = {p[0],p[1],p[2]-.4f};
        const bool drawn = x > 0 && y > 0 && x < 17 && y < 13; // the margin has no ground model
        if (game.depth.empty() || (drawn && (rd::hidden(f,game.depth,p) || rd::hidden(f,game.depth,over) ||
                                             !rd::hidden(f,game.depth,below)))) {
            std::fprintf(stderr,"The depth of tile %d,%d does not match.\n",x,y);
            return false;
        }
        return true;
    };
    float height = 0;
    // Ground level is 1 tile up, the hill 2.5. The ford slopes from 0.7 down to the river at 0.4. The margin
    // has heights but no ground model.
    for (auto [x,y] : {std::pair{1,1},{16,1},{1,12},{16,12},{0,0},{17,0},{0,13},{17,13}})
        CHECK(picked(x,y,height) && std::fabs(height+1) < 1e-3f);
    CHECK(picked(13,4,height) && std::fabs(height+2.5f) < 1e-3f); // on the hill
    CHECK(picked(13,5,height) && height < -1.1f && height > -2.4f); // its cliff
    CHECK(picked(9,6,height) && height < -.5f && height > -.7f);    // the ford
    uint32_t build_us = 0, load_us = 0;
    CHECK(game.reload(far,0) && play.wait_for([&]{ return game.reloaded(build_us,load_us); }) && play.settle(10));
    CHECK(picked(9,6,height) && std::fabs(height+.4f) < 1e-3f);     // the river where the ford was
    CHECK(picked(9,11,height) && height < -.5f && height > -.7f);
    game.stop();
    std::puts("Picking passed. Corners, hill, cliff and ford were found under the pointer, also after a reload.");
    return 0;
}

// A row of scenery closes column 8 but for one gap, and every model of the catalogue stands somewhere.
static Project village(const Project& sample, int gap) {
    auto p = sample;
    p.terrain[0].radiant = "plain";
    p.terrain[1].radiant = p.terrain[2].radiant = "paved";
    auto& c = p.chapters[0];
    c.heights.clear();
    c.map.assign(12,std::vector<string>(30,"bank"));
    c.map[5][8] = c.map[10][8] = "path";
    const char* const row[]{"fence","wall","barrel","tree","well","wall-tall","cart","wagon","stall","tree-tall","watchtower","fence"};
    for (int y = 0; y < 12; ++y) if (y != gap) c.props.push_back({row[y],{8,y},y%4});
    for (auto& [model,x,y,turn] : std::vector<std::tuple<string,int,int,int>>{
             {"house",0,0,0},{"house",4,0,1},{"house",0,3,2},{"house",4,9,3},{"house-low",0,9,0},{"house-wide",11,0,0},
             {"house-wide",16,0,1},{"stable",20,0,0},{"tent",24,0,1},{"grove",11,8,0},{"grove",16,8,2},{"wall-long",21,9,0},
             {"wall-long",24,9,1},{"fence-long",11,4,0},{"fence-long",14,4,1},{"crates",21,11,0},{"crates",28,4,3},{"stall-wide",18,5,0}})
        c.props.push_back({model,{x,y},turn});
    for (int x = 25; x < 29; ++x) set_height(c,{x,9},25); // a hill under nothing but a fence
    c.props.push_back({"fence",{27,9},0});
    c.radiant = Scene{rd::flat_scene,{1,1}};
    c.units.resize(2);
    c.units[0].position = {6,5};
    c.units[1].position = {22,6};
    c.reach->target = {9,5};
    return p;
}

// Moving the gap opens one way and closes the other. Pictures show each model in its place.
static int run_props(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    const auto open = village(*source,5), shut = village(*source,10);
    if (rebuild(*source,open,files,out,"village.cmp")) return 1;
    Play play{Session(host,files),out};
    auto& game = play.game;
    auto walk = [&] {
        bool ok = play.tap(rd::Confirm,64);
        for (int i = 0; i < 3; ++i) ok = ok && play.tap(rd::Right,20);
        return ok && play.tap(rd::Confirm,150) && play.tap(rd::Down,35) && play.tap(rd::Confirm,400);
    };
    game.start(shut,0,false);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300));
    CHECK(game.frame.terrain[9+64*6] != 1 && game.frame.terrain[9+64*6] != 21 && game.frame.terrain[9+64*11] == 21);
    CHECK(walk() && game.state == Preview::Live && game.frame.units[0].x == 7);

    game.start(open,0,false);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300));
    CHECK(game.frame.terrain[9+64*6] == 21 && game.frame.terrain[9+64*11] != 21);
    play.picture("village0.ppm");
    for (int i = 1; i <= 4; ++i) { // along the map and back
        for (int n = 0; n < 5; ++n) CHECK(play.tap(rd::Right,12));
        CHECK(play.settle(40));
        play.picture("village"+std::to_string(i)+".ppm");
    }
    for (int n = 0; n < 20; ++n) CHECK(play.tap(rd::Left,12));
    CHECK(walk() && game.state == Preview::Victory);
    std::puts("Village passed. Scenery closes the way on foot, and only where it stands.");
    return 0;
}

// A bridge over a river nobody enters, then stairs up to a plateau: a unit walks on both, and stands on them.
static int run_steps(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    auto p = *source;
    p.terrain[0].radiant = "plain";
    p.terrain.push_back({{"lake","Lake"},"deep"});
    auto& c = p.chapters[0];
    c.map.assign(12,std::vector<string>(16,"bank"));
    c.heights.clear();
    c.props.clear();
    c.radiant = Scene{rd::flat_scene,{1,1}};
    c.units.resize(2);
    c.units[0].position = {7,5};
    c.units[1].position = {15,11};
    c.reach->target = {11,5};
    auto up = p;
    for (auto& row : c.map) row[8] = row[9] = row[10] = "lake";
    for (int y = 0; y < 12; ++y) set_height(c,{9,y},4);
    c.props.push_back({"bmap0107/brdg03",{8,5},0});
    for (int y = 0; y < 12; ++y) for (int x = 10; x < 16; ++x) set_height(up.chapters[0],{x,y},20);
    up.chapters[0].props.push_back({"bmap0101/strs_day02",{8,5},3});
    if (auto why = rd::learn(rd::disc_folder(files),p); !why.empty()) { std::fprintf(stderr,"%s\n",why.c_str()); return 1; }
    if (auto why = rd::learn(rd::disc_folder(files),up); !why.empty()) { std::fprintf(stderr,"%s\n",why.c_str()); return 1; }
    Play play{Session(host,files),out};
    auto& game = play.game;
    for (const bool stairs : {false,true}) {
        const auto& project = stairs ? up : p;
        CHECK(fits(project.chapters[0],{"fence",{0,0},0}) && !barred(project.chapters[0],{8,5}));
        game.edit(project,0); // on foot: how high the ground is under a unit
        CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(240));
        const auto& g = game.frame.ground;
        for (int x = 8; x <= (stairs ? 9 : 10); ++x) {
            const float want = stairs ? -1-(x-8)*.5f : -1.f;
            std::fprintf(stderr,"%s, tile %d: %.2f %.2f\n",stairs ? "stairs" : "bridge",x,g[x+1+64*6][0],g[x+1+64*6][1]);
            CHECK(std::fabs(g[x+1+64*6][0]-want) < .02f && std::fabs(g[x+1+64*6][1]-(stairs ? want-.5f : want)) < .02f);
        }
        play.picture(stairs ? "stairs.ppm" : "bridge.ppm");
        game.start(project,0,false);
        CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300));
        CHECK(play.tap(rd::Confirm,64));
        for (int i = 0; i < 2; ++i) CHECK(play.tap(rd::Right,20));
        CHECK(play.tap(rd::Confirm,150));
        play.picture(stairs ? "on-stairs.ppm" : "on-bridge.ppm");
        CHECK(play.tap(rd::Cancel,40) && play.tap(rd::Cancel,60)); // back to where it was
        CHECK(play.tap(rd::Confirm,64));
        for (int i = 0; i < 4; ++i) CHECK(play.tap(rd::Right,20));
        CHECK(play.tap(rd::Confirm,150) && play.tap(rd::Down,35) && play.tap(rd::Confirm,400));
        CHECK(game.state == Preview::Victory);
    }
    std::puts("Steps passed. A unit crosses a river on a bridge and climbs a plateau by its stairs.");
    return 0;
}

// Every model of the disc that can be placed, a map full at a time, in one running game. Two frames in every map:
// the piece must neither stop the game nor give another rule than the one announced.
static int run_pieces(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    std::vector<rd::Piece> all;
    if (auto why = rd::read_pieces(rd::disc_folder(files),all); !why.empty()) { std::fprintf(stderr,"%s\n",why.c_str()); return 1; }
    rd::learn(all);
    all.erase(std::remove_if(all.begin(),all.end(),[](auto& p) { return !p.why.empty(); }),all.end());
    std::stable_sort(all.begin(),all.end(),[](auto& a, auto& b) { return a.depth > b.depth; });
    constexpr int columns = 40, rows = 28;
    auto empty = *source;
    empty.terrain[0].radiant = "plain";
    auto& ground = empty.chapters[0];
    ground.heights.clear();
    ground.props.clear();
    ground.map.assign(rows,std::vector<string>(columns,"bank"));
    ground.radiant = Scene{rd::flat_scene,{1,1}};
    ground.units.resize(2);
    ground.units[0].position = {0,rows-1};
    ground.units[1].position = {columns-1,rows-1};
    ground.reach->target = {2,rows-1};

    Play play{Session(host,files),out,SDL_GetTicks()+900000};
    auto& game = play.game;
    size_t done = 0, unseen = 0, animated = 0, moving = 0;
    std::vector<uint8_t> bare; // the picture of the map without scenery
    for (int map = -1; done < all.size(); ++map) { // the first one is empty
        auto next = empty;
        auto& c = next.chapters[0];
        const size_t first = done;
        // Rows of pieces, a free tile between them.
        for (int y = 0; map >= 0 && done < all.size() && y+all[done].depth < rows-1;) {
            const int deep = all[done].depth;
            for (int x = 0; done < all.size() && x+all[done].width <= columns; ++done) {
                c.props.push_back({all[done].key,{x,y},0});
                x += all[done].width+1;
            }
            y += deep+1;
        }
        rd::Plan plan;
        rd::Bytes archive, raw;
        CHECK(rd::plan(next,0,plan,true).empty());
        archive = read(files / "zmap/bmap0101/map.cmp");
        if (auto why = rd::scene(archive,plan,rd::disc_folder(files)); !why.empty()) { std::fprintf(stderr,"%s\n",why.c_str()); return 1; }
        CHECK(rd::lz10_read(archive,raw));
        std::fprintf(stderr,"map %d: %zu models from %s, %zu KB unpacked\n",map,done-first,all[first].key.c_str(),raw.size()/1024);
        if (map >= 0) {
            uint32_t build_us = 0, load_us = 0;
            CHECK(game.reload(next,0) && game.behind.empty());
            CHECK(play.wait_for([&]{ return game.reloaded(build_us,load_us); }));
        } else {
            game.edit(next,0);
            CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(240));
        }
        rd::Camera above = game.frame.camera;
        above.target[0] = columns/2.f;
        above.target[1] = rows/2.f;
        above.yaw = 0;
        above.pitch = 60;
        above.distance = 46;
        game.look(above);
        CHECK(play.settle(180)); // shaders of new models compile while the game runs
        play.picture("pieces"+std::to_string(map)+".ppm");
        if (map < 0) { bare = play.last; continue; }
        CHECK(play.last.size() == bare.size());
        const auto before = play.last;
        CHECK(play.settle(25)); // an animated model has moved by then
        const int plain = game.frame.terrain[1+columns-1+64*rows];
        for (size_t i = first; i < done; ++i) {
            const auto& p = c.props[i-first];
            const bool open = all[i].terrain.empty(), stays = game.frame.terrain[p.position.x+1+64*(p.position.y+1)] == plain;
            if (open != stays) std::fprintf(stderr,"%s has another terrain than announced\n",all[i].key.c_str());
            CHECK(open == stays);
            // Something in the box of the model must have another tint than the bare ground: the shadows of
            // clouds pass over it.
            float x0 = 1e9f, y0 = 1e9f, x1 = 0, y1 = 0;
            for (int k = 0; k < 8; ++k) {
                const float at[3]{p.position.x+1.f+(k&1)*all[i].width,p.position.y+1.f+(k>>1&1)*all[i].depth,k>>2 ? -all[i].top/100.f : 0.f};
                float x, y;
                CHECK(on_screen(game.frame,at,x,y));
                x0 = std::min(x0,x), y0 = std::min(y0,y), x1 = std::max(x1,x), y1 = std::max(y1,y);
            }
            int changed = 0, moved = 0;
            for (int y = std::max(0,int(y0)); y < std::min<int>(game.frame.height,int(y1)+1); ++y)
                for (int x = std::max(0,int(x0)); x < std::min<int>(game.frame.width,int(x1)+1); ++x) {
                    const size_t at = 4*(size_t(y)*game.frame.width+x);
                    auto apart = [&](const std::vector<uint8_t>& other) {
                        const int now = play.last[at]+play.last[at+1]+play.last[at+2]+3, was = other[at]+other[at+1]+other[at+2]+3;
                        float away = 0;
                        for (int k = 0; k < 3; ++k) away += std::fabs(float(play.last[at+k]+1)/now-float(other[at+k]+1)/was);
                        return away > .15f;
                    };
                    changed += apart(bare);
                    moved += apart(before);
                }
            animated += all[i].animated();
            moving += all[i].animated() && moved >= 6;
            if (changed < 6) {
                ++unseen;
                std::fprintf(stderr,"%s (number %zu) cannot be seen, flags %x\n",all[i].key.c_str(),i-first,all[i].flags);
            }
        }
    }
    std::printf("Pieces passed. The game took %zu models of the disc and drew all but %zu. %zu of %zu with an animation moved.\n",done,unseen,moving,animated);
    return 0;
}

// The enemy comes down the hill and crosses at the ford, wherever it is.
static int run_chase(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    Play play{Session(host,files),out};
    auto& game = play.game;
    for (int row : {1,10}) {
        auto chase = valley(*source,row);
        chase.chapters[0].units[0].position = {3,row};
        chase.chapters[0].reach->target = {0,11};
        game.start(chase,0,false);
        CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300));
        bool seen = false;
        auto before = game.frame.units[1];
        for (int turn = 1; turn < 9 && !seen; ++turn) {
            CHECK(play.tap(rd::Confirm,64) && play.tap(rd::Confirm,130) && play.tap(rd::Down,35) && play.tap(rd::Confirm,30));
            CHECK(play.wait_for([&]{ return game.frame.turn == turn+1 && game.frame.phase == 0; }));
            const auto& u = game.frame.units[1];
            std::fprintf(stderr,"ford %d, turn %d: the enemy is at %d,%d\n",row+1,turn+1,u.x,u.y);
            CHECK(u.x != 9 || u.y == row+1);
            seen = u.x <= 9; // in the ford or past it
            // It has 4 movement and pays 2 in the ford: too few to cross anywhere else in the same turn.
            if (u.x < 9) {
                const int there = before.x == 9 ? 0 : std::abs(before.x-10)+std::abs(before.y-row-1)+2;
                CHECK(there+1+std::abs(8-u.x)+std::abs(u.y-row-1) <= 4);
            }
            before = u;
            CHECK(play.settle(120));
            if (turn == 2) play.picture("chase"+std::to_string(row)+".ppm");
        }
        CHECK(seen);
    }
    std::puts("Chase passed. The ford sets the route of the enemy.");
    return 0;
}

// M4.2d. Across the ford as a designer builds it on a blank map: the valley's river, hill and cliff,
// a ford in `row`, a few pieces of scenery and a goal beyond the river, two turns away.
static Project crossing(const Project& sample, int row) {
    auto p = valley(sample,row);
    auto& c = p.chapters[0];
    c.name = "Across the ford";
    c.reach->target = {12,5};
    for (auto& [model,x,y,turn] : std::vector<std::tuple<string,int,int,int>>{
             {"house",0,0,0},{"house-low",3,0,0},{"well",1,3,0},{"fence",4,9,1},{"tree",1,9,0},{"tree-tall",14,9,0},{"cart",11,8,2}})
        c.props.push_back({model,{x,y},turn});
    return p;
}

// Units of the disc, as Campaign Studio places them: they come into the running game with their basic
// weapon, then fight.
static int run_units(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    rd::Catalog catalog;
    const rd::Disc disc = [&](const string& path, rd::Bytes& to) { to = read(files / path); return !to.empty(); };
    if (auto why = rd::read_catalog(disc,catalog); !why.empty()) { std::fprintf(stderr,"%s\n",why.c_str()); return 1; }
    size_t armed = 0;
    for (auto& job : catalog.jobs) {
        armed += !job.weapon.empty();
        std::fprintf(stderr,"class %s | %s | %s | move %d, hp %d/%d\n",job.id.c_str(),job.name.c_str(),job.weapon.c_str(),job.move,job.hp,job.cap);
    }
    std::fprintf(stderr,"catalogue: %zu classes (%zu armed), %zu persons, %zu items\n",catalog.jobs.size(),armed,
                 catalog.people.size(),catalog.gear.size());
    Play play{Session(host,files),out};
    auto& game = play.game;
    const auto made = crossing(*source,5);
    // Every class of the disc gets its usual weapon when the project has it, and only then.
    int unarmed = 0;
    for (auto& job : catalog.jobs) {
        auto lone = made;
        const auto id = adopt_class(lone,catalog,job.id);
        const auto who = lone.characters[size_t(find_id(lone.characters,id))];
        CHECK(weapon_for(lone,catalog,who).empty());
        if (job.weapon.empty()) continue;
        const auto usual = adopt_item(lone,catalog,job.weapon);
        if (weapon_for(lone,catalog,who) == usual) continue;
        std::fprintf(stderr,"no weapon for %s, which starts with %s\n",job.id.c_str(),job.weapon.c_str());
        ++unarmed;
    }
    CHECK(!unarmed);
    auto more = made;
    adopt_item(more,catalog,catalog.job("JID_SOLDIER")->weapon);
    adopt_item(more,catalog,catalog.job(catalog.person("PID_IKE")->job)->weapon);
    // Ike takes the player's place; the others are enemies around him.
    CHECK(place_unit(more,0,catalog,"PID_IKE",{6,5},"enemy") == 0);
    for (auto& [record,tile] : std::vector<std::pair<string,Tile>>{
             {"JID_SOLDIER",{7,5}},{"JID_BEASTTRIBE_L",{3,3}},{"JID_DRAGONTRIBE_R",{3,8}},{"JID_BIRDTRIBE_H",{10,8}}})
        CHECK(place_unit(more,0,catalog,record,tile,"enemy") >= 0);
    auto placed = [&](const Project& p) {
        const auto& c = p.chapters[0];
        for (size_t i = 0; i < c.units.size(); ++i) {
            const auto& u = game.frame.units[i];
            std::fprintf(stderr,"%s: %d,%d hp %d/%d move %d uses %d\n",c.units[i].character.c_str(),u.x,u.y,u.hp,u.maximum,u.move,u.uses);
            if (u.x != c.radiant->origin.x+c.units[i].position.x || u.y != c.radiant->origin.y+c.units[i].position.y) return false;
        }
        return true;
    };
    game.edit(made,0);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300));
    const auto booted = game.frame.number;
    uint32_t build_us = 0, load_us = 0;
    CHECK(game.reload(more,0) && play.wait_for([&]{ return game.reloaded(build_us,load_us); }) && play.settle(90));
    CHECK(game.frame.number > booted && placed(more)); // the same process
    play.picture("units-edit.ppm");
    CHECK(play.settle(600) && game.state == Preview::Live);

    game.start(more,0,false);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(375));
    CHECK(play.tap(rd::Confirm,331) && placed(more)); // opening TalkEvent
    play.picture("units-play.ppm");
    const auto soldier = game.frame.units[2].hp;
    // Attack the soldier: select, stay, Attack, weapon, target, forecast.
    CHECK(play.tap(rd::Confirm,64) && play.tap(rd::Confirm,150) && play.tap(rd::Confirm,70));
    CHECK(play.tap(rd::Confirm,65));
    play.picture("units-weapon.ppm");
    CHECK(play.tap(rd::Confirm,80) && play.tap(rd::Confirm,100));
    CHECK(play.wait_for([&]{ return game.frame.phase == 1; }) && play.settle(420));
    play.picture("units-enemy.ppm");
    CHECK(play.wait_for([&]{ return game.frame.turn == 2 && game.frame.phase == 0 || game.state != Preview::Live; }));
    CHECK(play.settle(120));
    placed(more);
    std::fprintf(stderr,"turn %d: ike %d hp, soldier %d of %d hp\n",game.frame.turn,game.frame.units[0].hp,game.frame.units[2].hp,soldier);
    CHECK(game.frame.units[2].hp < soldier);
    play.picture("units-turn2.ppm");
    game.stop();
    std::puts("Units of the disc passed. They came into the running game and fought.");
    return 0;
}

// A format 2 campaign in edit mode: several players, copies of one person, a free place, all four sides.
static int run_army(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample.parent_path() / "river-post-2",error);
    if (!source) { std::fprintf(stderr,"%s\n",error.c_str()); return 1; }
    rd::Catalog catalog;
    const rd::Disc disc = [&](const string& path, rd::Bytes& to) { to = read(files / path); return !to.empty(); };
    if (auto why = rd::read_catalog(disc,catalog); !why.empty()) { std::fprintf(stderr,"%s\n",why.c_str()); return 1; }
    Play play{Session(host,files),out};
    auto& game = play.game;
    // Every unit on its tile, but the free places that nobody takes.
    auto placed = [&](const Project& p, int chapter, int vacant) {
        const auto& c = p.chapters[size_t(chapter)];
        for (size_t i = 0; i < c.units.size(); ++i) {
            const auto& u = game.frame.units[i];
            std::fprintf(stderr,"%s: %d,%d hp %d/%d move %d\n",c.units[i].id.c_str(),u.x,u.y,u.hp,u.maximum,u.move);
            if (int(i) == vacant ? u.x >= 0 : u.x != c.radiant->origin.x+c.units[i].position.x || u.y != c.radiant->origin.y+c.units[i].position.y)
                return false;
        }
        return true;
    };
    auto reload = [&](const Project& p, int chapter, int vacant, const string& picture) {
        uint32_t build_us = 0, load_us = 0;
        if (!game.reload(p,chapter) || !game.behind.empty() || !play.wait_for([&]{ return game.reloaded(build_us,load_us); }) ||
            !play.settle(90)) return false;
        play.picture(picture);
        return placed(p,chapter,vacant) && game.state == Preview::Live;
    };
    game.edit(*source,0);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300) && placed(*source,0,-1));
    CHECK(game.frame.units[0].hp == 18 && game.frame.units[1].hp == 16); // Nell and Ivo, one person of the disc
    play.picture("army-ford.ppm");
    auto p = *source;
    std::swap(p.chapters[0].units[0].position,p.chapters[0].units[1].position);
    CHECK(reload(p,0,-1,"army-swap.ppm"));
    CHECK(place_unit(p,0,catalog,"PID_IKE",{1,0},"player") == 3 && place_unit(p,0,catalog,"PID_EDDIE",{3,1},"player") == 4);
    CHECK(reload(p,0,-1,"army-more.ppm"));
    for (int i = 0; i < 6; ++i) CHECK(reload(i%2 ? p : *source,0,-1,"army-again.ppm"));
    { // a ground texture changes in the running game, like the tiles
        auto snowy = [&] { // how much of the picture is white, in thousandths
            size_t found = 0;
            for (size_t i = 0; i+3 < play.last.size(); i += 4)
                found += std::min({play.last[i],play.last[i+1],play.last[i+2]}) > 170;
            return found*4000/std::max<size_t>(1,play.last.size());
        };
        CHECK(reload(p,0,-1,"army-again.ppm") && snowy() < 5);
        auto white = p;
        for (auto& t : white.terrain) t.look = "snow";
        CHECK(reload(white,0,-1,"army-snow.ppm") && snowy() > 25);
        CHECK(reload(p,0,-1,"army-again.ppm") && snowy() < 5);
    }
    { // two units on one tile, one after the other: the scene has the first
        auto stacked = *source;
        auto late = stacked.chapters[0].units[2];
        late.id = "late";
        late.turn = 2;
        stacked.chapters[0].units.push_back(late);
        CHECK(reload(stacked,0,3,"army-stacked.ppm"));
        stacked.chapters[0].units[3].position = {1,0};
        CHECK(reload(stacked,0,-1,"army-apart.ppm") && reload(*source,0,-1,"army-again.ppm"));
    }
    CHECK(!game.reload(*source,1)); // another chapter needs a new session

    game.edit(*source,1);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300) && placed(*source,1,-1));
    CHECK(game.frame.units[1].hp == 16); // Ivo takes the free place
    play.picture("army-beacon.ppm");
    p = *source;
    CHECK(place_unit(p,1,catalog,free_place,{1,1},"player") == 4);
    CHECK(reload(*source,1,-1,"army-same.ppm") && game.reload(p,1) && play.settle(10) && placed(p,1,4)); // nobody is left for it
    p.chapters[1].units[2].side = "ally";
    p.chapters[1].units[3].side = "other";
    CHECK(place_unit(p,1,catalog,"JID_SOLDIER",{0,0},"ally") == 5);
    CHECK(reload(p,1,4,"army-sides.ppm"));
    auto turned = p; // sides change in the running game, the leader too leaves and comes back
    turned.chapters[1].units[2].side = "enemy";
    turned.chapters[1].units[5].side = "other";
    turned.characters[0].hp = 20;
    CHECK(reload(turned,1,4,"army-turned.ppm") && game.frame.units[0].hp == 20);
    for (int i = 0; i < 6; ++i) CHECK(reload(i%2 ? turned : p,1,4,"army-again.ppm"));
    auto broken = p; // the game keeps the last map, and says why
    broken.characters[0].base.clear();
    CHECK(game.reload(broken,1) && !game.behind.empty() && play.settle(30) && game.state == Preview::Live);
    CHECK(reload(turned,1,4,"army-turned.ppm") && play.settle(600) && game.state == Preview::Live);
    // The first session of a chapter with all four sides.
    game.edit(p,1);
    CHECK(play.wait_for([&]{ return game.state == Preview::Live; }) && play.settle(300) && placed(p,1,4));
    play.picture("army-four.ppm");
    game.stop();
    std::puts("The army passed. Two chapters of a format 2 campaign, with every side and a free place, changed in the running game.");
    return 0;
}

// Saves to a new folder, reads it again and compares every document.
static bool keep(const fs::path& sample, const Project& made, const fs::path& folder) {
    ProjectFiles files;
    std::string error;
    if (!files.open(sample,error)) return false;
    std::error_code ec;
    fs::remove_all(folder,ec);
    if (auto why = files.save_as(made,folder); !why.empty()) {
        std::fprintf(stderr,"Cannot save %s: %s\n",folder.string().c_str(),why.c_str());
        return false;
    }
    const auto again = load(folder,error);
    return again && encode(*again) == encode(made);
}

// Campaign Studio opens each saved project as a fresh snapshot, F5 plays it with its whole script.
struct Desk {
    Session& game;
    Studio ui;
    fs::path out;
    uint64_t deadline = SDL_GetTicks()+300000;
    bool visible = false;
    std::vector<uint8_t> last{};
    Desk(Session& session, const fs::path& project, fs::path pictures)
        : game(session), ui(project,session), out(std::move(pictures)) {}
    void picture(const string& name) { // PPM, next to the maps
        if (out.empty()) return;
        std::ofstream file(out / name,std::ios::binary);
        file << "P6 " << game.frame.width << ' ' << game.frame.height << " 255\n";
        for (size_t i = 0; i+3 < last.size(); i += 4) file.write(reinterpret_cast<const char*>(&last[i]),3);
    }
    bool pump() {
        game.update([&](const rd::Frame& f, const uint8_t* pixels) -> uint64_t {
            last.assign(pixels,pixels+size_t(f.width)*f.height*4);
            int lit = 0;
            for (size_t i = 0; i < size_t(f.width)*f.height; i += 503) if (pixels[4*i] > 45) ++lit;
            if (lit > 100) visible = true;
            return 1;
        });
        NewFrame();
        ui.draw();
        Render();
        SDL_Delay(3);
        return SDL_GetTicks() < deadline && game.error.empty();
    }
    template<class Condition> bool wait_for(Condition condition) {
        do { if (!pump()) return false; } while (!condition());
        return true;
    }
    bool frames(unsigned n) {
        const auto from = game.frame.number;
        return wait_for([&]{ return game.frame.number >= from+n || game.state == Preview::Victory || game.state == Preview::Defeat; });
    }
    bool key(ImGuiKey code, unsigned then = 0) {
        auto& io = GetIO();
        io.AddKeyEvent(code,true);
        bool ok = pump();
        io.AddKeyEvent(code,false);
        return pump() && ok && frames(then);
    }
    bool live() {
        visible = false;
        return wait_for([&]{ return game.state == Preview::Live && visible; });
    }
    // Select the unit under the cursor, move it `steps` to the right, then Wait. An adjacent enemy adds Attack on top.
    bool walk(int steps, bool attack_first = false) {
        bool ok = key(ImGuiKey_Enter,64);
        for (int i = 0; i < steps && ok; ++i) ok = key(ImGuiKey_RightArrow,20);
        ok = ok && key(ImGuiKey_Enter,150) && key(ImGuiKey_DownArrow,35);
        if (attack_first) ok = ok && key(ImGuiKey_DownArrow,35);
        return ok && key(ImGuiKey_Enter,400);
    }
};

static bool next_to(const rd::UnitState& a, const rd::UnitState& b) {
    return b.hp > 0 && std::abs(a.x-b.x)+std::abs(a.y-b.y) == 1;
}

static int run_ford(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample,error);
    if (!source) return 1;
    const auto base = out.empty() ? fs::temp_directory_path() / ("fe10-ford-"+std::to_string(SDL_GetTicksNS())) : out;
    const auto made = crossing(*source,5), moved = crossing(*source,10);
    auto lost = made;
    lost.chapters[0].units[1].position = {6,3};
    for (auto& who : lost.characters) who.hp = who.id == "nell" ? 1 : 30;
    lost.chapters[0].events.push_back({"defeat","watch","The ford is ours."});
    for (const Project* p : {&made,&moved,static_cast<const Project*>(&lost)}) {
        const auto& c = p->chapters[0];
        for (size_t i = 0; i < c.props.size(); ++i)
            if (!fits(c,c.props[i],int(i))) { std::fprintf(stderr,"%s does not fit\n",c.props[i].model.c_str()); return 1; }
    }
    if (rebuild(*source,made,files,out,"crossing.cmp")) return 1;
    if (!keep(sample,made,base / "across-the-ford") || !keep(sample,moved,base / "ford-moved") || !keep(sample,lost,base / "ford-lost"))
        return 1;
    Session game(host,files);

    {   // The crossing, the sentry's attack, the goal, then The Beacon on the disc's own scene.
        Desk desk(game,base / "across-the-ford",out);
        const auto& doc = desk.ui.document();
        CHECK(desk.live() && !desk.ui.playing());
        CHECK(game.frame.map_width == 18 && game.frame.map_height == 14);
        CHECK(game.frame.units[0].x == 7 && game.frame.units[0].y == 6 && game.frame.units[1].x == 13 && game.frame.units[1].y == 4);
        CHECK(game.frame.terrain[9+64*6] == 55 && game.frame.terrain[9+64*5] == 95 && game.frame.terrain[12+64*5] == 80);
        CHECK(desk.frames(60));
        desk.picture("crossing.ppm");
        CHECK(desk.key(ImGuiKey_F5) && desk.ui.playing() && desk.live());
        CHECK(desk.frames(375) && desk.key(ImGuiKey_Enter,331)); // opening TalkEvent
        CHECK(game.frame.x == 7 && game.frame.y == 6);
        CHECK(desk.walk(3) && game.frame.units[0].x == 10 && game.frame.units[0].y == 6);
        bool enemy_phase = false;
        CHECK(desk.wait_for([&]{
            if (game.frame.phase == 1) enemy_phase = true;
            return game.frame.turn == 2 && game.frame.phase == 0;
        }));
        const auto nell = game.frame.units[0], sentry = game.frame.units[1];
        std::fprintf(stderr,"turn 2: nell %d,%d %d hp, sentry %d,%d %d hp\n",nell.x,nell.y,nell.hp,sentry.x,sentry.y,sentry.hp);
        CHECK(enemy_phase && nell.hp > 0 && (nell.hp < 18 || sentry.hp < 8)); // they fought
        CHECK(desk.frames(120) && game.frame.x == 10 && game.frame.y == 6);
        desk.picture("crossing-turn2.ppm");
        CHECK(desk.walk(3) && game.frame.units[0].x == 13 && game.frame.units[0].y == 6);
        if (game.state != Preview::Victory) CHECK(desk.key(ImGuiKey_Enter)); // victory TalkEvent
        CHECK(desk.wait_for([&]{ return game.state == Preview::Victory; }));
        CHECK(desk.key(ImGuiKey_Enter) && desk.live()); // next chapter
        CHECK(doc.chapter == 1 && desk.ui.playing() && game.frame.map_width == 32 && game.frame.units[0].y == 19);
        CHECK(game.frame.units[1].x == 17 && game.frame.units[2].x == 15);
        CHECK(desk.key(ImGuiKey_Escape) && !desk.ui.playing()); // back to editing
        CHECK(desk.live() && !doc.dirty());
    }
    {   // The same buttons with the ford five rows further south leave Nell on her bank.
        Desk desk(game,base / "ford-moved",out);
        CHECK(desk.live() && game.frame.terrain[9+64*6] == 95 && game.frame.terrain[9+64*11] == 55);
        CHECK(desk.key(ImGuiKey_F5) && desk.live());
        CHECK(desk.frames(375) && desk.key(ImGuiKey_Enter,331));
        CHECK(desk.walk(3) && game.state == Preview::Live && game.frame.units[0].x == 7 && game.frame.units[0].y == 6);
        CHECK(desk.key(ImGuiKey_Escape) && !desk.ui.playing());
    }
    {   // Defeat: Nell at 1 HP waits; the sentry is too strong to fall first.
        Desk desk(game,base / "ford-lost",out);
        CHECK(desk.live() && desk.key(ImGuiKey_F5) && desk.live());
        CHECK(desk.frames(375) && desk.key(ImGuiKey_Enter,331));
        int played = 0;
        uint32_t pressed = game.frame.number;
        while (game.state != Preview::Defeat && game.frame.turn < 8) {
            if (game.frame.phase == 0 && game.frame.turn > played) {
                played = game.frame.turn;
                CHECK(desk.frames(120) && desk.walk(0,next_to(game.frame.units[0],game.frame.units[1])));
            } else if (game.frame.phase == 1 && game.frame.number > pressed+150) { // the defeat TalkEvent
                pressed = game.frame.number;
                CHECK(desk.key(ImGuiKey_Enter));
            } else CHECK(desk.pump());
        }
        std::fprintf(stderr,"defeat at turn %d\n",game.frame.turn);
        CHECK(game.state == Preview::Defeat);
        CHECK(desk.key(ImGuiKey_Escape) && !desk.ui.playing());
    }
    game.stop();
    if (out.empty()) { std::error_code ec; fs::remove_all(base,ec); }
    std::puts("Across the ford passed. A blank map with a river, scenery, a battle, the goal, The Beacon, a moved ford and a defeat.");
    return 0;
}

// F5 on a format 2 campaign: each chapter from the files that its package would give, with the army of the story.
static int tale_part(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out, bool defeat) {
    std::string error;
    const auto source = load(sample.parent_path() / "river-post-2",error);
    if (!source) { std::fprintf(stderr,"%s\n",error.c_str()); return 1; }
    const auto base = out.empty() ? fs::temp_directory_path() / ("fe10-tale-"+std::to_string(SDL_GetTicksNS())) : out;
    Session game(host,files);
    auto at = [&](int unit, int x, int y) { return game.frame.units[unit].x == x && game.frame.units[unit].y == y; };
    auto tell = [&](const char* when) {
        std::fprintf(stderr,"%s: turn %d phase %d cursor %d,%d",when,game.frame.turn,game.frame.phase,game.frame.x,game.frame.y);
        for (int i = 0; i < 4; ++i) std::fprintf(stderr," | %d,%d %d/%d",game.frame.units[i].x,game.frame.units[i].y,game.frame.units[i].hp,game.frame.units[i].maximum);
        std::fputc('\n',stderr);
    };
    // Select the unit under the cursor, move it, then choose the entry `down` places under the first one.
    auto act = [](Desk& desk, ImGuiKey way, int steps, int down) {
        bool ok = desk.key(ImGuiKey_Enter,64);
        for (int i = 0; i < steps && ok; ++i) ok = desk.key(way,20);
        ok = ok && desk.key(ImGuiKey_Enter,150);
        for (int i = 0; i < down && ok; ++i) ok = desk.key(ImGuiKey_DownArrow,35);
        return ok && desk.key(ImGuiKey_Enter,200);
    };
    auto next_turn = [&](Desk& desk, int turn) {
        return desk.wait_for([&]{ return (game.frame.turn == turn && game.frame.phase == 0) || game.state != Preview::Live; }) &&
               (game.state != Preview::Live || desk.frames(120));
    };
    auto cursor = [&](Desk& desk, int x, int y) {
        for (int i = 0; i < 40 && (game.frame.x != x || game.frame.y != y); ++i)
            if (!desk.key(game.frame.x < x ? ImGuiKey_RightArrow : game.frame.x > x ? ImGuiKey_LeftArrow :
                          game.frame.y < y ? ImGuiKey_DownArrow : ImGuiKey_UpArrow,20)) return false;
        return game.frame.x == x && game.frame.y == y;
    };
    if (!defeat) { // Nell crosses the ford and arrives; then she seizes the beacon, with Ivo on the free place.
        Desk desk(game,sample.parent_path() / "river-post-2",out);
        const auto& doc = desk.ui.document();
        CHECK(desk.live() && desk.key(ImGuiKey_F5) && desk.ui.playing() && desk.live());
        CHECK(desk.frames(375));
        desk.picture("tale-line.ppm");
        CHECK(desk.key(ImGuiKey_Enter,150));
        desk.picture("tale-title.ppm");
        CHECK(desk.frames(180));
        tell("the ford");
        CHECK(at(0,7,7) && at(1,7,8) && at(2,10,6) && game.frame.units[0].hp == 18 && game.frame.units[1].hp == 16 && game.frame.units[2].hp == 8);
        CHECK(game.frame.units[0].move == 5 && game.frame.units[2].move == 4);
        CHECK(cursor(desk,7,7) && act(desk,ImGuiKey_RightArrow,3,2) && at(0,10,7)); // Attack, Items, Wait
        CHECK(cursor(desk,7,8) && act(desk,ImGuiKey_RightArrow,0,1));
        CHECK(next_turn(desk,2));
        tell("turn 2");
        CHECK(game.state == Preview::Live && game.frame.units[0].hp > 0 && cursor(desk,10,7));
        CHECK(desk.key(ImGuiKey_Enter,64) && desk.key(ImGuiKey_RightArrow,20) && desk.key(ImGuiKey_Enter,150));
        desk.picture("tale-arrive.ppm");
        CHECK(desk.key(ImGuiKey_Enter,60) && desk.key(ImGuiKey_LeftArrow,60) && desk.key(ImGuiKey_Enter,60)); // Arrive, then Yes
        for (int i = 0; i < 20 && game.state == Preview::Live; ++i) CHECK(desk.key(ImGuiKey_Enter,60)); // the victory line
        CHECK(game.state == Preview::Victory && desk.key(ImGuiKey_Enter) && desk.live());
        CHECK(doc.chapter == 1 && desk.ui.playing());
        CHECK(desk.frames(375));
        desk.picture("tale-flag.ppm"); // the line that the first chapter's flag allows
        CHECK(desk.key(ImGuiKey_Enter,150));
        desk.picture("tale-title2.ppm");
        CHECK(desk.frames(180));
        tell("the beacon");
        CHECK(at(0,9,8) && at(1,8,8) && at(2,10,7) && at(3,8,7) && game.frame.units[1].hp == 16);
        CHECK(cursor(desk,9,8) && desk.key(ImGuiKey_Enter,64));
        for (int i = 0; i < 3; ++i) CHECK(desk.key(ImGuiKey_UpArrow,20));
        CHECK(desk.key(ImGuiKey_Enter,150));
        desk.picture("tale-seize.ppm");
        CHECK(desk.key(ImGuiKey_Enter,60) && desk.key(ImGuiKey_LeftArrow,60) && desk.key(ImGuiKey_Enter,60)); // Seize, then Yes
        for (int i = 0; i < 20 && game.state == Preview::Live; ++i) CHECK(desk.frames(60));
        CHECK(game.state == Preview::Victory && desk.key(ImGuiKey_Escape) && !desk.ui.playing());
        CHECK(desk.wait_for([&]{ return game.state == Preview::Live; }) && !doc.dirty() && doc.chapter == 1);
    } else { // Defeat: Nell at 1 HP waits beside the sentry, without a weapon.
        auto lost = *source;
        lost.characters[0].hp = 1;
        lost.chapters[0].units[0].items = {"lamp"}; // she cannot strike back, so only the number of turns is left to luck
        lost.chapters[0].events.push_back({"defeat","watch","The ford is ours."});
        CHECK(keep(sample.parent_path() / "river-post-2",lost,base / "tale-lost"));
        Desk desk(game,base / "tale-lost",out);
        CHECK(desk.live() && desk.key(ImGuiKey_F5) && desk.live() && desk.frames(375) && desk.key(ImGuiKey_Enter,331));
        CHECK(game.frame.units[0].hp == 1 && cursor(desk,7,7) && act(desk,ImGuiKey_RightArrow,3,1)); // Items, Wait
        for (int turn = 2; game.state == Preview::Live && turn < 13; ++turn) {
            const auto ivo = game.frame.units[1];
            CHECK(cursor(desk,ivo.x,ivo.y) && act(desk,ImGuiKey_RightArrow,0,next_to(ivo,game.frame.units[2]) ? 2 : 1));
            auto pressed = game.frame.number;
            CHECK(desk.wait_for([&]{
                if (game.state != Preview::Live || (game.frame.turn == turn && game.frame.phase == 0)) return true;
                if (game.frame.number > pressed+150) { pressed = game.frame.number; desk.key(ImGuiKey_Enter); } // the defeat's line
                return false;
            }));
            if (game.state != Preview::Live) break;
            CHECK(desk.frames(120));
            tell("still there");
            CHECK(cursor(desk,10,7) && act(desk,ImGuiKey_RightArrow,0,1));
        }
        CHECK(game.state == Preview::Defeat && desk.key(ImGuiKey_Escape) && !desk.ui.playing());
    }
    game.stop();
    if (out.empty()) { std::error_code ec; fs::remove_all(base,ec); }
    std::puts(defeat ? "The defeat passed. F5 played a chapter of a format 2 campaign until its leader fell."
                     : "The tale passed. F5 played both chapters of a format 2 campaign: Arrive, the army, a flag and Seize.");
    return 0;
}
static int run_tale(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    return tale_part(sample,host,files,out,false);
}
static int run_fall(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    return tale_part(sample,host,files,out,true);
}

// F5 with units that arrive. The sentry strikes Nell and dies of it; two more of its character come at turn 2.
// Between them Ivo visits the tile he stands on.
static int run_arrive(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    auto source = load(sample.parent_path() / "river-post-2",error);
    if (!source) { std::fprintf(stderr,"%s\n",error.c_str()); return 1; }
    const auto base = out.empty() ? fs::temp_directory_path() / ("fe10-arrive-"+std::to_string(SDL_GetTicksNS())) : out;
    Session game(host,files);
    source->items[0].own.weapon = {{"might",60},{"hit",255}};
    auto& c = source->chapters[0];
    c.events.clear();
    c.units[1].position = {4,2}; // beside Nell, both menus would have Trade
    c.units[2].position = {1,1};
    c.units[0].items = {"knife"}; // the lamp comes from the visit only
    c.places = {{"visit",{4,2},"watch","Take the lamp.","lamp"}, {"chest",{0,0},{},{},"lamp"},
                {"door",{0,2}}}; // the chest and the door are only shown
    for (int x : {3,4}) {
        auto late = c.units[2];
        late.id = "late"+std::to_string(x);
        late.position = {x,0};
        late.ai = "idle";
        late.turn = 2;
        c.units.push_back(late);
    }
    auto pia = source->characters[1]; // and a player unit
    pia.id = "pia";
    source->characters.push_back(pia);
    source->army.push_back("pia");
    auto joins = c.units[1];
    joins.id = joins.character = "pia";
    joins.position = {2,0};
    joins.turn = 2;
    c.units.push_back(joins);
    auto walker = c.units[2]; // without a weapon, so it only goes to its tile
    walker.id = "walker";
    walker.position = {1,2};
    walker.items.clear();
    walker.ai = "walk";
    walker.to = Tile{2,2};
    c.units.push_back(walker);
    CHECK(keep(sample.parent_path() / "river-post-2",*source,base / "late"));
    Desk desk(game,base / "late",out);
    desk.deadline = SDL_GetTicks()+60000;
    const auto& units = game.frame.units;
    CHECK(desk.live() && units[3].x == 10 && units[4].x == 11 && units[5].x == 9); // everybody stands in the scene
    desk.picture("closed.ppm");
    CHECK(desk.key(ImGuiKey_F5) && desk.live() && desk.frames(500));
    CHECK(units[0].hp == 18 && units[2].x == 8 && units[2].hp == 8 && units[3].hp <= 0 && units[4].hp <= 0 && units[5].hp <= 0);
    auto wait = [&](int down) { // the unit under the cursor stays: Wait is `down` entries under the first
        bool ok = desk.key(ImGuiKey_Enter,64) && desk.key(ImGuiKey_Enter,150);
        for (int i = 0; i < down && ok; ++i) ok = desk.key(ImGuiKey_DownArrow,35);
        return ok && desk.key(ImGuiKey_Enter,200);
    };
    CHECK(game.frame.x == 7 && game.frame.y == 7 && wait(2)); // Attack, Items, Wait
    for (int i = 0; i < 20 && game.frame.x != 11; ++i) CHECK(desk.key(ImGuiKey_RightArrow,20));
    CHECK(desk.key(ImGuiKey_DownArrow,20) && game.frame.x == 11 && game.frame.y == 8);
    CHECK(desk.key(ImGuiKey_Enter,64) && desk.key(ImGuiKey_Enter,150) && desk.key(ImGuiKey_Enter,200)); // Visit, the first entry
    desk.picture("visit.ppm");
    CHECK(desk.key(ImGuiKey_Enter,200)); // the item is shown, and the turn ends
    CHECK(desk.wait_for([&]{ return game.state != Preview::Live || (game.frame.turn == 2 && game.frame.phase == 0); }) && desk.frames(300));
    desk.picture("arrive.ppm");
    for (int i = 0; i < 7; ++i) std::fprintf(stderr,"%d,%d hp %d\n",units[i].x,units[i].y,units[i].hp);
    CHECK(game.state == Preview::Live && units[0].hp > 0 && units[2].hp <= 0);
    CHECK(units[3].x == 10 && units[3].y == 6 && units[3].hp == 8 && units[4].x == 11 && units[4].y == 6 && units[4].hp == 8);
    CHECK(units[5].x == 9 && units[5].y == 6 && units[5].hp == 16);
    CHECK(units[6].x == 9 && units[6].y == 8 && units[6].hp == 8);
    game.stop();
    if (out.empty()) { std::error_code ec; fs::remove_all(base,ec); }
    std::puts("The arrivals passed. F5 shows two enemies that come at turn 2, after one of the same character died, a player unit too, a visit, and an enemy that walks to its tile.");
    return 0;
}

// F5 with the goals that end on a turn or a death, and with a talk that has portraits. Nell is alone; the sentry only strikes in the first chapter, and dies of it.
static int run_goals(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample.parent_path() / "river-post-2",error);
    if (!source) { std::fprintf(stderr,"%s\n",error.c_str()); return 1; }
    const auto base = out.empty() ? fs::temp_directory_path() / ("fe10-goals-"+std::to_string(SDL_GetTicksNS())) : out;
    Session game(host,files);
    const char* only = std::getenv("FE10_GOAL"); // one of them alone
    for (std::string goal : {"boss","survive","limit","talk","scene"}) {
        if (only && goal != only) continue;
        auto p = *source;
        auto& c = p.chapters[0];
        p.items[0].own.weapon = {{"might",60},{"hit",255}};
        c.events.clear();
        c.units.erase(c.units.begin()+1);
        if (goal == "boss" || goal == "talk") c.units[1].position = {1,1};
        if (goal != "boss") c.units[1].ai = "idle";
        CHECK(set_victory(c,goal == "limit" ? "rout" : goal == "talk" || goal == "scene" ? "survive" : goal,{0,0}).empty());
        if (goal == "survive" || goal == "talk" || goal == "scene") c.survive = 1;
        if (goal == "talk") {
            c.events = {{"start",c.units[0].character,"Good evening.",{},"left"},{"start",c.units[1].character,"Who goes there?",{},"right"}};
            add_moment(c,0);
            CHECK(set_moment(c,0,"talk",{0,0}).empty());
            c.events[1].trigger = c.events[0].trigger;
            c.events.push_back({c.events[0].trigger}); // then the enemy walks away
            c.events.back().walks = {{c.units[1].id,{1,0}}};
        }
        if (goal == "limit") c.limit = 1;
        CHECK(keep(sample.parent_path() / "river-post-2",p,base / goal));
        // How many points of the picture have this color: full blue, with full red, full green or neither.
        auto count = [](const std::vector<uint8_t>& picture, bool red, bool green) {
            auto is = [](int v, bool full) { return full ? v > 230 : v < 25; };
            int n = 0;
            for (size_t i = 0; i+3 < picture.size(); i += 4) n += is(picture[i],red) && is(picture[i+1],green) && is(picture[i+2],true);
            return n;
        };
        if (goal == "talk") { // Nell and her weapon have pictures of the project: one magenta or cyan pixel, stored without compression
            char pixel[] = {'\x89','P','N','G',13,10,26,10, 0,0,0,13,'I','H','D','R',0,0,0,1,0,0,0,1,8,2,0,0,0,0,0,0,0,
                                  0,0,0,15,'I','D','A','T',0x78,1,1,4,0,'\xfb','\xff',0,'\xff',0,'\xff',0,0,0,0,0,0,0,0,0,0,0,0,'I','E','N','D',0,0,0,0};
            fs::create_directories(base / goal / "art");
            std::ofstream(base / goal / "art/nell.png",std::ios::binary).write(pixel,sizeof pixel);
            pixel[49] = 0, pixel[50] = '\xff';
            std::ofstream(base / goal / "art/blade.png",std::ios::binary).write(pixel,sizeof pixel);
            ProjectFiles project;
            auto drawn = project.open(base / goal,error);
            CHECK(drawn);
            drawn->characters[size_t(find_id(drawn->characters,c.units[0].character))].portrait = "nell.png";
            drawn->items[size_t(find_id(drawn->items,c.units[0].items[0]))].icon = "blade.png";
            CHECK(project.save(*drawn).empty());
        }
        if (goal == "survive" || goal == "limit") { // F5 also takes the music along: a second of silence, or a piece of the disc
            std::string sound("RIFF\0\0\0\0WAVEfmt \x10\0\0\0\1\0\1\0\x40\x1f\0\0\x80\x3e\0\0\2\0\x10\0" "data\x80\x3e\0\0",44);
            sound.resize(44+16000);
            fs::create_directories(base / goal / "art");
            std::ofstream(base / goal / "art/hum.wav",std::ios::binary) << sound;
            ProjectFiles project;
            auto heard = project.open(base / goal,error);
            CHECK(heard);
            heard->chapters[0].music = goal == "limit" ? "BGM_MAP04" : "hum.wav";
            CHECK(project.save(*heard).empty());
        }
        if (goal == "scene") { // in front of a magenta picture before the map, and of a cyan one after the victory
            char pixel[] = {'\x89','P','N','G',13,10,26,10, 0,0,0,13,'I','H','D','R',0,0,0,1,0,0,0,1,8,2,0,0,0,0,0,0,0,
                                  0,0,0,15,'I','D','A','T',0x78,1,1,4,0,'\xfb','\xff',0,'\xff',0,'\xff',0,0,0,0,0,0,0,0,0,0,0,0,'I','E','N','D',0,0,0,0};
            fs::create_directories(base / goal / "art");
            std::ofstream(base / goal / "art/dusk.png",std::ios::binary).write(pixel,sizeof pixel);
            pixel[49] = 0, pixel[50] = '\xff';
            std::ofstream(base / goal / "art/dawn.png",std::ios::binary).write(pixel,sizeof pixel);
            ProjectFiles project;
            auto told = project.open(base / goal,error);
            CHECK(told);
            auto& lines = told->chapters[0].events;
            const auto who = told->chapters[0].units[0].character;
            lines = {{"intro",who,"Good evening.",{},"center"},{"outro",who,"Good morning."}};
            lines[0].background = "dusk.png", lines[1].illustration = "dawn.png";
            CHECK(project.save(*told).empty());
        }
        Desk desk(game,base / goal,out);
        desk.deadline = SDL_GetTicks()+60000;
        CHECK(desk.live() && desk.key(ImGuiKey_F5) && desk.live() && desk.frames(500));
        if (goal == "scene") {
            desk.picture("scene-0.ppm");
            const int magenta = count(desk.last,true,false);
            std::fprintf(stderr,"opening scene: %d pixels\n",magenta);
            CHECK(magenta > 20000 && desk.key(ImGuiKey_Enter,700));
            desk.picture("scene-1.ppm");
        }
        if (goal == "talk") { // the panel of the map shows the weapon
            desk.picture("talk-0.ppm");
            const int cyan = count(desk.last,false,true);
            std::fprintf(stderr,"icon: %d pixels\n",cyan);
            CHECK(cyan > 300);
        }
        CHECK(game.frame.x == 7 && game.frame.y == 7 && desk.key(ImGuiKey_Enter,64) && desk.key(ImGuiKey_Enter,150));
        if (goal == "talk") { // Talk, the first entry, then whom. Without it these keys would attack, and kill
            CHECK(desk.key(ImGuiKey_Enter,60) && desk.key(ImGuiKey_Enter,250));
            desk.picture("talk-1.ppm");
            const int magenta = count(desk.last,true,false);
            std::fprintf(stderr,"portrait: %d pixels\n",magenta);
            CHECK(magenta > 2000);
            CHECK(desk.key(ImGuiKey_Enter,250));
            desk.picture("talk-2.ppm");
            CHECK(desk.key(ImGuiKey_Enter,250) && game.frame.units[1].hp == 8);
            CHECK(desk.wait_for([&]{ return game.frame.units[1].x == c.radiant->origin.x+1 && game.frame.units[1].y == c.radiant->origin.y; }) && desk.frames(60));
            desk.picture("talk-3.ppm");
        }
        CHECK(desk.key(ImGuiKey_UpArrow,35) && desk.key(ImGuiKey_Enter,200)); // Wait, the last entry
        if (goal == "scene") {
            CHECK(desk.wait_for([&]{ return count(desk.last,false,true) > 20000 || game.state != Preview::Live; }));
            desk.picture("scene-2.ppm");
            std::fprintf(stderr,"closing scene: %d pixels\n",count(desk.last,false,true));
            CHECK(count(desk.last,false,true) > 20000 && desk.frames(200) && desk.key(ImGuiKey_Enter,100));
        }
        CHECK(desk.wait_for([&]{ return game.state != Preview::Live; }));
        std::fprintf(stderr,"%s: %s\n",goal.c_str(),game.state == Preview::Victory ? "victory" : game.state == Preview::Defeat ? "defeat" : "?");
        CHECK(game.state == (goal == "limit" ? Preview::Defeat : Preview::Victory));
        CHECK(desk.key(ImGuiKey_Escape) && !desk.ui.playing());
        game.stop();
    }
    if (out.empty()) { std::error_code ec; fs::remove_all(base,ec); }
    if (only) std::printf("The goal %s passed.\n",only);
    else std::puts("The goals passed. F5 ends with a boss, after the turns to survive, and at a turn limit. A unit with a picture of the project talks to an enemy. Scenes play before the map and after the victory.");
    return 0;
}

// F5 with the rules of a project: those of the Game Boy Advance games, then modules that stop with an error.
static int run_rules(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    std::string error;
    const auto source = load(sample.parent_path() / "river-post-2",error);
    if (!source) { std::fprintf(stderr,"%s\n",error.c_str()); return 1; }
    const auto base = out.empty() ? fs::temp_directory_path() / ("fe10-rules-"+std::to_string(SDL_GetTicksNS())) : out;
    Session game(host,files);
    struct Case { const char* name; std::string main; int hp; const char* error; int def = 0; };
    for (const Case& now : {
        // Constitution carries the weapon: speed 6 against 2, two strikes of 9. By strength it is 7 against 6, one strike.
        Case{"gba","require('./gba').apply()\n",12,""}, Case{"none","",21,""},
        Case{"terrain","",28,"",4}, // both stand on a road that gives 4 defense, and 3 HP at the start of a phase
        Case{"syntax","local = 1\n",0,"main.luau"},
        Case{"late","require('fe10.game').on_turn(function() error('no such rule') end)\n",0,"no such rule"}}) {
        auto p = *source;
        auto& c = p.chapters[0];
        c.events.clear();
        c.units.erase(c.units.begin()+1);
        c.units[1].position = {1,1};
        c.units[1].ai = "idle";
        auto person = [&](const Unit& u) -> auto& { return p.characters[size_t(find_id(p.characters,u.character))]; };
        auto weapon = [&](const Unit& u) -> auto& { return p.items[size_t(find_id(p.items,u.items[0]))]; };
        auto& nell = person(c.units[0]);
        auto& watch = person(c.units[1]);
        nell.hp = watch.hp = 30;
        nell.own.stats = {{"str",6},{"skl",0},{"spd",10},{"lck",7},{"def",5},{"con",5}};
        watch.own.stats = {{"str",10},{"skl",0},{"spd",8},{"lck",5},{"def",3},{"con",6}};
        nell.own.level = watch.own.level = 1;
        for (auto& role : p.classes) role.own.skills = std::vector<std::string>{};
        nell.own.skills = watch.own.skills = std::vector<std::string>{};
        weapon(c.units[0]).own.weapon = {{"might",5},{"hit",255},{"crit",0},{"weight",9}};
        weapon(c.units[1]).own.weapon = {{"might",4},{"hit",255},{"crit",0},{"weight",12}};
        const auto folder = base / now.name;
        CHECK(keep(sample.parent_path() / "river-post-2",p,folder));
        fs::create_directories(folder / "res");
        fs::copy_file(sample.parent_path() / "rules/gba.luau",folder / "res/gba.luau",fs::copy_options::overwrite_existing);
        std::ofstream(folder / "res/main.luau",std::ios::binary) << now.main;
        ProjectFiles project;
        auto ruled = project.open(folder,error);
        CHECK(ruled);
        if (!now.main.empty()) ruled->modules = {"main.luau","gba.luau"};
        else ruled->modules.clear();
        auto& road = ruled->terrain[size_t(find_id(ruled->terrain,ruled->chapters[0].map[1][0]))];
        if (now.def) road.own = {{"def",now.def},{"heal",10}};
        CHECK(project.save(*ruled).empty());
        Desk desk(game,folder,out);
        desk.deadline = SDL_GetTicks()+60000;
        CHECK(desk.live()); // the Scene never runs them, broken or not
        if (*now.error) {
            desk.key(ImGuiKey_F5);
            CHECK(!desk.wait_for([]{ return false; }) && game.state == Preview::Error);
            std::fprintf(stderr,"%s: %s\n",now.name,game.error.c_str());
            CHECK(game.error.find("The rules of the project stopped.") == 0 && game.error.find(now.error) != std::string::npos);
            game.stop();
            continue;
        }
        CHECK(desk.key(ImGuiKey_F5) && desk.live() && desk.frames(500));
        if (now.def) { // the map can change under the game, the bonuses cannot
            road.own["def"] = 1;
            CHECK(!game.reload(*ruled,0));
        }
        CHECK(desk.key(ImGuiKey_Enter,64) && desk.key(ImGuiKey_Enter,150)); // stay, then Attack, the first entry
        CHECK(desk.key(ImGuiKey_Enter,60));
        desk.picture((std::string(now.name)+".ppm").c_str());
        CHECK(desk.key(ImGuiKey_Enter,60) && desk.key(ImGuiKey_Enter,60) && desk.frames(1200));
        std::fprintf(stderr,"%s: the sentry has %d HP\n",now.name,int(game.frame.units[1].hp));
        CHECK(game.frame.units[1].hp == now.hp);
        if (now.def) {
            CHECK(desk.wait_for([&]{ return game.frame.turn == 2 && game.frame.phase == 0; }) && desk.frames(300));
            std::fprintf(stderr,"%s: Nell has %d HP\n",now.name,int(game.frame.units[0].hp));
            CHECK(game.frame.units[0].hp == 29); // 30, less 10 + 4 - 1 (axe against sword) - 5 - 4, and 3 back
        }
        game.stop();
    }
    if (out.empty()) { std::error_code ec; fs::remove_all(base,ec); }
    std::puts("The rules passed. F5 runs the modules of a project, shows the error of one that stops, and gives terrain its bonuses.");
    return 0;
}

// New campaign, as it is: F5 to its victory, then its package from the File menu.
static int run_fresh(const fs::path&, const fs::path& host, const fs::path& files, const fs::path& out) {
    Session game(host,files);
    const auto base = out.empty() ? fs::temp_directory_path() / ("fe10-fresh-"+std::to_string(SDL_GetTicksNS())) : out;
    auto made = blank();
    made.id = "first-steps";
    ProjectFiles project;
    CHECK(project.save_as(made,base / "first-steps").empty());
    Desk desk(game,base / "first-steps",out);
    CHECK(desk.live() && desk.key(ImGuiKey_F5) && desk.live() && desk.frames(500));
    desk.picture("fresh.ppm");
    const auto& hero = game.frame.units[0];
    CHECK(hero.x == 6 && hero.y == 7 && hero.hp == 20 && hero.move == 4);
    CHECK(desk.walk(4) && desk.wait_for([&]{ return game.frame.turn == 2 && game.frame.phase == 0; }) && desk.frames(120));
    CHECK(hero.x == 10 && desk.key(ImGuiKey_Enter,64) && desk.key(ImGuiKey_RightArrow,20) && desk.key(ImGuiKey_Enter,150));
    CHECK(desk.key(ImGuiKey_Enter,60) && desk.key(ImGuiKey_LeftArrow,60) && desk.key(ImGuiKey_Enter,60)); // Arrive, then Yes
    CHECK(desk.frames(300) && game.state == Preview::Victory && desk.key(ImGuiKey_Escape) && !desk.ui.playing());

    std::map<string,ui::Spot> places;
    ui::spots = &places;
    auto click = [&](const char* name) { // a widget by the name that ui.hpp notes
        const auto found = places.find(name);
        if (found == places.end()) return false;
        const auto [x,y] = (found->second.low+found->second.high)*.5f;
        auto& io = GetIO();
        io.AddMousePosEvent(x,y);
        bool ok = desk.pump();
        io.AddMouseButtonEvent(0,true);
        ok = desk.pump() && ok;
        io.AddMouseButtonEvent(0,false);
        return desk.pump() && desk.pump() && ok;
    };
    auto bytes = [](const fs::path& path) {
        std::ifstream in(path,std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(in),{});
    };
    CHECK(desk.pump()); // a first frame that notes them
    std::string error;
    const auto package = fe10::campaign::pack(base / "first-steps",error);
    CHECK(package && fe10::campaign::write_package(*package,base / "expected.zip").empty());
    std::ofstream(base / "mine.zip") << "an older package";
    for (auto* name : {"mine.zip","other"}) { // a file that the system's dialog agreed to replace, a name without .zip
        const auto from = SDL_GetTicks();
        CHECK(click("menu/Build") && click("menu/Make package...") && desk.ui.requested == Picker::Package);
        std::fprintf(stderr,"checked in %d ms\n",int(SDL_GetTicks()-from));
        CHECK(desk.ui.package_place().filename() == "first-steps.zip");
        desk.ui.picked(Picker::Package,base / name,{});
        CHECK(desk.pump() && desk.ui.requested == Picker::None && desk.key(ImGuiKey_Escape));
    }
    CHECK(!bytes(base / "expected.zip").empty() && bytes(base / "mine.zip") == bytes(base / "expected.zip"));
    CHECK(bytes(base / "other.zip") == bytes(base / "expected.zip") && !fs::exists(base / "mine.new.zip"));
    CHECK(click("menu/Build") && click("menu/Make package..."));
    desk.ui.picked(Picker::Package,base / "other",{}); // nobody was asked about other.zip
    CHECK(desk.pump() && bytes(base / "other.zip") == bytes(base / "expected.zip"));
    game.stop();
    if (out.empty()) { std::error_code ec; fs::remove_all(base,ec); }
    std::puts("The new campaign passed. It was won with F5, then packaged from the Build menu.");
    return 0;
}

static int run(const fs::path& sample, const fs::path& host, const fs::path& files, const fs::path& out) {
    Session game(host,files);
    Studio ui(sample,game);
    auto& io = GetIO();
    const auto& doc = ui.document();
    CHECK(doc.example);
    auto source = encode(doc.project);
    auto modified = doc.project;
    CHECK(modified.terrain[1].id == "ford");
    modified.terrain[1].radiant = "shallows";
    CHECK(rebuild(doc.project,modified,files,out,"ford.cmp") == 0);
    auto deadline = SDL_GetTicks()+180000;
    unsigned images = 0;
    bool visible = false, drawing = true; // Studio keeps the session on the document's chapter
    auto pump = [&] {
        game.update([&](const rd::Frame& f, const uint8_t* pixels) -> uint64_t {
            ++images;
            const size_t count = size_t(f.width)*f.height;
            int lit = 0;
            for (size_t i = 0; i < count; i += 503) {
                if (pixels[4*i+3] != 255) return 0;
                if (pixels[4*i] > 45) ++lit;
            }
            if (lit > 150) visible = true;
            return 1;
        });
        if (drawing) {
            NewFrame();
            ui.draw();
            Render();
        }
        SDL_Delay(3);
        return SDL_GetTicks() < deadline && game.error.empty();
    };
    auto key = [&](ImGuiKey code) {
        io.AddKeyEvent(code,true);
        bool ok = pump();
        io.AddKeyEvent(code,false);
        return pump() && ok;
    };
    auto wait_for = [&](auto condition) {
        do { if (!pump()) return false; } while (!condition());
        return true;
    };
    auto running = [&] { return game.state == Preview::Live && visible; };
    CHECK(wait_for(running));
    CHECK(!ui.playing() && game.frame.turn == 1 && game.frame.units[0].x == 15);
    CHECK(game.frame.units[0].hp == 18 && game.frame.units[0].move == 5 && game.frame.units[0].uses == 3);
    CHECK(game.frame.units[1].hp == 8 && game.frame.units[1].move == 4);

    CHECK(game.frame.map_width == 32 && game.frame.map_height == 30);
    const auto before = game.frame;

    // Design mode must also project unsaved changes without touching the
    // example or accidentally running a project's optional Luau resources.
    modified.characters.front().hp = 22;
    modified.chapters.front().units.front().position.x = 1;
    modified.items.front().uses = 6;
    modified.modules = {"intentionally-absent.luau"};
    drawing = false;
    game.start(modified,0,false);
    visible = false;
    CHECK(wait_for(running));
    CHECK(game.frame.units[0].x == 16 && game.frame.units[0].hp == 22 && game.frame.units[0].uses == 6);

    // The ford is the only difference, as the running game reads it: 21 is paved ground, 55 shallows.
    for (int y = 0; y < 30; ++y) {
        for (int x = 0; x < 32; ++x) {
            const bool ford = x == 17 && y >= 17 && y <= 19;
            const int was = before.terrain[x+64*y], now = game.frame.terrain[x+64*y];
            CHECK(ford ? was == 21 && now == 55 : was == now);
        }
    }

    // Start the full script from the real F5 gesture. These waits are in
    // RD frames, independent of the editor render rate.
    drawing = true;
    CHECK(key(ImGuiKey_F5) && ui.playing());
    CHECK(wait_for([&]{ return game.state == Preview::Live; }));
    auto first = game.frame.number;
    auto advance = [&](unsigned delta) {
        return wait_for([&]{ return game.frame.number >= first+delta || game.state == Preview::Victory; });
    };
    CHECK(advance(375) && key(ImGuiKey_Enter)); // opening TalkEvent
    CHECK(advance(706) && key(ImGuiKey_Enter)); // select Nell
    for (unsigned i=0; i<4; ++i) {
        CHECK(advance(770+i*20) && key(ImGuiKey_RightArrow));
        CHECK(advance(788+i*20) && game.frame.x == int(16+i));
    }
    CHECK(advance(875) && game.frame.x == 19 && game.frame.y == 18);
    CHECK(key(ImGuiKey_Enter)); // walk
    CHECK(advance(1005) && key(ImGuiKey_DownArrow)); // Items -> Wait
    CHECK(advance(1040) && key(ImGuiKey_Enter));
    CHECK(advance(1370) && game.frame.units[0].x == 19 && key(ImGuiKey_Enter)); // victory TalkEvent
    CHECK(advance(1510) && game.state == Preview::Victory);
    visible = false;
    CHECK(key(ImGuiKey_Enter)); // next chapter
    CHECK(wait_for(running));
    CHECK(doc.chapter == 1 && ui.playing() && game.frame.units[0].y == 19);
    CHECK(game.frame.units[1].x == 17 && game.frame.units[2].x == 15);
    CHECK(game.frame.units[1].hp == 8 && game.frame.units[2].hp == 8);
    first = game.frame.number;
    CHECK(advance(285) && key(ImGuiKey_Enter)); // select
    CHECK(advance(350) && key(ImGuiKey_UpArrow));
    CHECK(advance(400) && game.frame.x == 16 && game.frame.y == 18 && key(ImGuiKey_Enter));
    // Attack, item, target, forecast. One enemy remains for RD's AI phase.
    for (unsigned delta : {550,620,685,765}) CHECK(advance(delta) && key(ImGuiKey_Enter));
    bool enemy_phase = false;
    CHECK(wait_for([&]{
        if (game.frame.phase == 1) enemy_phase = true;
        return game.state == Preview::Victory || game.state == Preview::Defeat ||
               game.frame.turn > 1 || game.frame.number > first+4200;
    }));
    CHECK(enemy_phase && game.state == Preview::Victory);
    CHECK(!doc.dirty() && encode(doc.project) == source);
    game.stop();
    std::printf("RD preview passed. %u images, edited deployment, reach, battle, enemy phase and rout.\n",images);
    return 0;
}

int main(int argc, char** argv) {
    const bool flat = argc > 1 && std::string(argv[1]) == "--flat"; // the generated map alone, about 30 s
    const bool hills = argc > 1 && std::string(argv[1]) == "--hills"; // heights, a river and its ford
    const bool chase = argc > 1 && std::string(argv[1]) == "--chase"; // the enemy on the same map
    const bool props = argc > 1 && std::string(argv[1]) == "--props"; // scenery of the disc
    const bool pieces = argc > 1 && std::string(argv[1]) == "--pieces"; // every model of the disc that can be placed
    const bool steps = argc > 1 && std::string(argv[1]) == "--steps"; // a bridge and stairs of the disc
    const bool ford = argc > 1 && std::string(argv[1]) == "--ford"; // M4.2d: Across the ford on a map of our own, in Campaign Studio
    const bool again = argc > 1 && std::string(argv[1]) == "--reload"; // M4.2e: a new map in the running game
    const bool edit = argc > 1 && std::string(argv[1]) == "--edit"; // M4.2e: edit mode, nothing moves on its own
    const bool camera = argc > 1 && std::string(argv[1]) == "--camera"; // M4.2e: the editor's camera and the matrices
    const bool pick = argc > 1 && std::string(argv[1]) == "--pick"; // M4.2e: the tile and ground under the pointer
    const bool units = argc > 1 && std::string(argv[1]) == "--units"; // units of the disc, placed and played
    const bool army = argc > 1 && std::string(argv[1]) == "--army"; // a format 2 campaign in edit mode
    const bool tale = argc > 1 && std::string(argv[1]) == "--tale"; // a format 2 campaign played with F5
    const bool fall = argc > 1 && std::string(argv[1]) == "--fall"; // the same, lost
    const bool fresh = argc > 1 && std::string(argv[1]) == "--fresh"; // New campaign, played and packaged
    const bool arrive = argc > 1 && std::string(argv[1]) == "--arrive"; // units that arrive at a turn, with F5
    const bool rules = argc > 1 && std::string(argv[1]) == "--rules"; // the Luau modules of a project
    const bool goals = argc > 1 && std::string(argv[1]) == "--goals"; // a boss, turns to survive, a turn limit, with F5
    if (rules || goals || arrive || flat || hills || chase || props || pieces || steps || ford || again || edit || camera || pick || units || army || tale || fall || fresh) { ++argv; --argc; }
    if (argc != 4 && argc != 5) {
        std::fprintf(stderr,"Usage: fe10_editor_engine_tests [--flat | --hills | --chase | --props | --pieces | --steps | --ford | --reload | --edit | --camera | --pick | --units | --army | --tale | --fall | --fresh | --arrive | --goals | --rules] SAMPLE FE10_HOST RFEE01_FILES [MAP_OUTPUT]\n");
        return 2;
    }
    if (!SDL_Init(0)) return 1;
    SDL_setenv_unsafe("FE10_SND_OUT","null",0); // no sound comes out of the computer
    IMGUI_CHECKVERSION();
    CreateContext();
    Studio::configure(1);
    auto& io = GetIO();
    io.DisplaySize = {1280,800};
    io.DeltaTime = 1.f/60;
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    unsigned char* pixels;
    int w,h;
    io.Fonts->GetTexDataAsRGBA32(&pixels,&w,&h);
    int status = (rules ? run_rules : goals ? run_goals : arrive ? run_arrive : flat ? run_flat : hills ? run_hills : chase ? run_chase : props ? run_props : pieces ? run_pieces : steps ? run_steps : ford ? run_ford : again ? run_reload : edit ? run_edit : camera ? run_camera : pick ? run_pick : units ? run_units : army ? run_army : tale ? run_tale : fall ? run_fall : fresh ? run_fresh : run)(fs::absolute(argv[1]),fs::absolute(argv[2]),fs::absolute(argv[3]),
                                         argc == 5 ? fs::absolute(argv[4]) : fs::path{});
    DestroyContext();
    SDL_Quit();
    return status;
}
