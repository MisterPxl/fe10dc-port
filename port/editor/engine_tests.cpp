// Opt-in local integration test. Needs a matching FE10 build and personal
// RFEE01 extract. No game data, saves or captures are produced in the tree.
#include "session.hpp"
#include "studio.hpp"
#include <SDL3/SDL.h>
#include <cstdio>

using namespace fe10::editor;
using namespace ImGui;

#define CHECK(test) do { if (!(test)) { \
    std::fprintf(stderr,"RD check failed at %d: %s (%s, frame %u, cursor %d,%d)\n", \
        __LINE__, #test, game.error.c_str(), game.frame.number,game.frame.x,game.frame.y); \
    return 1; \
} } while (false)

static int run(const fs::path& sample, const fs::path& host, const fs::path& files) {
    Session game(host,files);
    Studio ui(sample,game);
    auto& io = GetIO();
    const auto& doc = ui.document();
    CHECK(doc.example);
    auto source = encode(doc.project);
    auto deadline = SDL_GetTicks()+180000;
    unsigned images = 0;
    bool visible = false;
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
        NewFrame();
        ui.draw();
        Render();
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

    // Design mode must also project unsaved changes without touching the
    // example or accidentally running a project's optional Luau resources.
    auto modified = doc.project;
    modified.characters.front().hp = 22;
    modified.chapters.front().units.front().position.x = 1;
    modified.items.front().uses = 6;
    modified.modules = {"intentionally-absent.luau"};
    game.start(modified,0,false);
    visible = false;
    CHECK(wait_for(running));
    CHECK(game.frame.units[0].x == 16 && game.frame.units[0].hp == 22 && game.frame.units[0].uses == 6);

    // Start the full script from the real F5 gesture. These waits are in
    // RD frames, independent of the editor render rate.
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
    if (argc != 4) {
        std::fprintf(stderr,"Usage: fe10_editor_engine_tests SAMPLE FE10_HOST RFEE01_FILES\n");
        return 2;
    }
    if (!SDL_Init(0)) return 1;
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
    int status = run(fs::absolute(argv[1]),fs::absolute(argv[2]),fs::absolute(argv[3]));
    DestroyContext();
    SDL_Quit();
    return status;
}
