#include "studio.hpp"
#include "session.hpp"
#include <aurora/gfx.hpp>

#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/input.hpp>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <cstdio>
#include <cstring>
#include <memory>
#include <mutex>
#include <vector>

namespace {
using namespace fe10::editor;

fs::path utf8(const char* s) {
    return fs::path(reinterpret_cast<const char8_t*>(s));
}

fs::path bundled_example() {
    std::error_code ec;
    auto* root = SDL_GetBasePath();
    auto base = root ? utf8(root) : fs::path(".");
    for (const auto& path : {base / "river-post", base / "../Resources/river-post",
                             fs::path("sdk/campaigns/river-post")})
        if (fs::is_regular_file(path / "campaign.json", ec)) return path;
    return base / "river-post";
}

// Only this side owns the editor GPU texture. Reuse it for the life of
// the viewport rather than registering another ImGui image each frame.
// Dawn's device is not thread-safe and Aurora submits from its render worker, so the pixels are
// written there too: from this thread, Metal sometimes aborted in WriteTexture.
struct Viewport {
    struct Write { wgpu::Texture texture; std::vector<uint8_t> pixels; };
    wgpu::Texture texture;
    wgpu::TextureView view;
    std::unique_ptr<Write> next; // the last picture, until a frame takes it
    aurora::gfx::EncoderTaskId task = aurora::gfx::InvalidEncoderTask;

    uint64_t upload(const rd::Frame& f, const uint8_t* pixels) {
        if (!texture || texture.GetWidth() != f.width || texture.GetHeight() != f.height) {
            aurora::gfx::synchronize();
            wgpu::TextureDescriptor desc{};
            desc.label = "Radiant Dawn viewport";
            desc.usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst;
            desc.format = wgpu::TextureFormat::RGBA8Unorm;
            desc.size = {f.width,f.height,1};
            texture = aurora::gfx::device().CreateTexture(&desc);
            view = texture.CreateView();
        }
        next = std::make_unique<Write>(Write{texture,{pixels,pixels+size_t(4)*f.width*f.height}});
        return reinterpret_cast<uint64_t>(view.Get());
    }

    // Inside a frame, before anything draws the picture.
    void send() {
        if (!next) return;
        if (task == aurora::gfx::InvalidEncoderTask)
            task = aurora::gfx::register_encoder_task_type({.label = "Radiant Dawn picture", .callback = write});
        auto* raw = next.get();
        if (aurora::gfx::push_encoder_task(task,&raw,sizeof raw)) (void)next.release(); // write() frees it
    }

    static void write(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder&, const void* payload,
                      size_t, void*) {
        Write* raw;
        std::memcpy(&raw,payload,sizeof raw);
        const std::unique_ptr<Write> job(raw);
        const wgpu::Extent3D size{job->texture.GetWidth(),job->texture.GetHeight(),1};
        wgpu::TexelCopyTextureInfo dest{};
        dest.texture = job->texture;
        wgpu::TexelCopyBufferLayout layout{};
        layout.bytesPerRow = 4*size.width;
        layout.rowsPerImage = size.height;
        ctx.queue.WriteTexture(&dest,job->pixels.data(),job->pixels.size(),&layout,&size);
    }

    void close() {
        aurora::gfx::synchronize();
        if (task != aurora::gfx::InvalidEncoderTask) aurora::gfx::unregister_encoder_task_type(task);
        *this = {};
    }
};

// SDL may call back from another thread. Consume the result on the UI thread
// and keep the window alive until any open system dialog has returned.
struct FolderDialog {
    std::mutex mutex;
    Picker showing = Picker::None;
    bool done = false;
    fs::path path;
    string error, offer;

    static void SDLCALL finish(void* data, const char* const* names, int) {
        auto& self = *static_cast<FolderDialog*>(data);
        std::lock_guard lock(self.mutex);
        if (!names) self.error = SDL_GetError();
        else if (*names) self.path = utf8(*names);
        self.done = true;
    }

    void update(Studio& studio, SDL_Window* window) {
        if (showing != Picker::None) {
            std::lock_guard lock(mutex);
            if (!done) return;
            studio.picked(showing, path, error);
            showing = Picker::None;
        }
        if (studio.requested != Picker::None) {
            path.clear();
            error.clear();
            done = false;
            showing = studio.requested;
            // A project is a folder: "Save as" names a new one, which saving creates.
            if (showing == Picker::SaveAs) SDL_ShowSaveFileDialog(finish, this, window, nullptr, 0, nullptr);
            else if (showing == Picker::Package) {
                auto place = studio.package_place();
                const char* home = place.has_parent_path() ? nullptr : SDL_GetUserFolder(SDL_FOLDER_DOCUMENTS);
                if (home) place = utf8(home) / place;
                const auto name = place.u8string();
                offer.assign(name.begin(),name.end());
                static const SDL_DialogFileFilter zip{"Campaign package","zip"};
                SDL_ShowSaveFileDialog(finish, this, window, &zip, 1, offer.c_str());
            } else SDL_ShowOpenFolderDialog(finish, this, window, nullptr, false);
        }
    }
};
} // namespace

int main(int argc, char** argv) {
    char* pref = SDL_GetPrefPath(nullptr, "Campaign Studio");
    if (!pref) {
        std::fprintf(stderr, "Cannot open the editor settings folder. %s\n", SDL_GetError());
        return 1;
    }
    const string user(pref);
    SDL_free(pref);
    const string cache = user + "cache";
    if (!SDL_CreateDirectory(cache.c_str())) return 1;
    AuroraConfig config{};
    config.appName = "Campaign Studio";
    config.userPath = user.c_str();
    config.cachePath = cache.c_str();
    config.windowWidth = 1280;
    config.windowHeight = 800;
    config.windowPosX = config.windowPosY = SDL_WINDOWPOS_CENTERED;
    config.vsync = true;
    config.imGuiInitCallback = [](const AuroraWindowSize* size) { Studio::configure(size->scale); };
    config.logCallback = [](AuroraLogLevel level, const char* module, const char* message, unsigned len) {
        if (level >= LOG_WARNING) std::fprintf(stderr, "%s: %.*s\n", module, int(len), message);
    };
    auto info = aurora_initialize(argc,argv,&config);
    // The pinned SDL ImGui backend only queues coordinates for motion events.
    // A window can receive a press without prior motion (focus, pen, remote
    // desktop). Queue its local position immediately before ImGui sees it.
    using namespace aurora::input;
    auto input = register_layer({
        .label = "Campaign Studio pointer",
        .priority = kImGuiLayerPriority+1,
        .onEvent = [](const InputEvent& e, void*) {
            using Pointer = InputEvent::PointerChanged;
            auto* p = e.payload.get_if<Pointer>();
            if (e.source.kind == InputSource::Kind::Mouse && p && p->phase == Pointer::Phase::Down)
                ImGui::GetIO().AddMousePosEvent(p->position.x,p->position.y);
            return EventResult::Pass;
        },
        .pointerMode = [](void*) { return PointerMode::Visible; },
    });
    SDL_SetWindowMinimumSize(info.window, 1000, 640);
    FolderDialog picker;
    Session session;
    Viewport viewport;
    Studio studio(bundled_example(),session);
    bool smoke = argc == 2 && string(argv[1]) == "--smoke";
    bool rd_smoke = argc == 2 && string(argv[1]) == "--rd-smoke";
    if (!smoke && argc == 2 && argv[1][0] != '-') studio.open(utf8(argv[1]));
    int frames = 0;
    string last_title;
    auto began = SDL_GetTicks();
    int pictures = 0;
    while (!studio.exiting && (!smoke || frames < 4)) {
        for (auto* e = aurora_update(); e && e->type != AURORA_NONE; ++e) {
            if (e->type == AURORA_EXIT) studio.close();
            if (e->type == AURORA_SDL_EVENT && e->sdl.type == SDL_EVENT_DROP_FILE && e->sdl.drop.data)
                studio.open(utf8(e->sdl.drop.data));
        }
        picker.update(studio,info.window);
        session.update([&](const rd::Frame& frame, const uint8_t* pixels) {
            ++pictures;
            return viewport.upload(frame,pixels);
        });
        if (aurora_begin_frame()) {
            viewport.send();
            studio.draw();
            auto& doc = studio.document();
            string title = (doc.dirty() ? "* " : "") + doc.project.name + " — " + doc.current().name;
            if (studio.playing()) title += " — Radiant Dawn";
            title += " — Campaign Studio";
            if (title != last_title) {
                SDL_SetWindowTitle(info.window,title.c_str());
                last_title = std::move(title);
            }
            aurora_end_frame();
            ++frames;
        } else SDL_Delay(10);
        if (rd_smoke && (pictures >= 180 || !session.error.empty() || SDL_GetTicks()-began > 60000)) break;
    }
    int result = 0;
    if (rd_smoke) {
        std::printf("Displayed %d RD frames. %s\n",pictures,session.error.c_str());
        if (pictures < 180 || session.state != Preview::Live) result = 1;
    }
    session.stop();
    viewport.close();
    unregister_layer(input);
    aurora_shutdown();
    if (smoke) {
        if (frames != 4 || !studio.document().example || !studio.document().problem.empty()) return 1;
        std::printf("Rendered four frames of %s.\n",studio.document().project.name.c_str());
    }
    return result;
}
