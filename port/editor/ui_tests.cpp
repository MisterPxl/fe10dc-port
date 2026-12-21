// Exercise our actual ImGui widgets. No SDL window, clipboard, GPU or game.
#include "studio.hpp"

#include <chrono>
#include <cstdio>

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
        void start(const Project&, int index, bool run) override {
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
            frame.projection[1][1] = 2;
            image = 1;
        }
        void edit(const Project& p, int index) override {
            start(p,index,false);
            editing = true;
        }
        bool reload(const Project&, int index) override {
            ++reloads;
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
    click(780,104); // Layout
    // At 1280x800 the 5x3 grid is centered on (613,452).
    click(402,165); // Paint with bank
    move(486,452);
    io.AddMouseButtonEvent(0,true); frame();
    move(739,452);
    io.AddMouseButtonEvent(0,false); frame();
    CHECK(doc.dirty() && doc.problem.empty());
    for (int x=1; x<=3; ++x) CHECK(p.chapters[0].map[1][x] == "bank");
    CHECK(capture.launches == 1 && capture.reloads > 0 && capture.state == Preview::Live); // the edit session stays up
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
