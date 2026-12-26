#include "session.hpp"
#include "radiant.hpp"
#include <SDL3/SDL.h>
#include <cstdlib>
#include <cstring>
#include <fstream>
#ifndef _WIN32
#include <unistd.h>
#endif
#include <tuple>

namespace fe10::editor {
namespace {
string utf8(const fs::path& path) {
    auto u = path.u8string();
    return {u.begin(), u.end()};
}
fs::path path_of(const char* s) {
    return s ? fs::path(reinterpret_cast<const char8_t*>(s)) : fs::path{};
}
bool file(const fs::path& path) {
    std::error_code ec;
    return fs::is_regular_file(path, ec);
}
fs::path base_path() {
    auto base = path_of(SDL_GetBasePath());
    if (base.filename().empty()) base = base.parent_path();
#ifdef __APPLE__
    if (base.parent_path().filename() == "Contents") base = base.parent_path().parent_path().parent_path();
#endif
    return base;
}

// Do not search PATH, a dropped project or the working directory for code.
fs::path locate_host(fs::path base) {
    if (auto* env = SDL_getenv("FE10_EDITOR_HOST")) return path_of(env);
#ifdef _WIN32
    const auto name = "fe10_host.exe";
#else
    const auto name = "fe10_host";
#endif
    if (file(base / name)) return base / name;
    if (base.filename() == "editor") {
        auto parent = base.parent_path();
        if (file(parent / name)) return parent / name;
        // The standalone development build lives in build/editor. Its
        // sibling graphics build contains the matching desktop host.
        if (parent.filename() == "build") return parent / "ci-gfx" / name;
    }
    if (base.parent_path().filename() == "editor")
        return base.parent_path().parent_path() / base.filename() / name;
    return {};
}
fs::path locate_files(const fs::path& host) {
    if (auto* env = SDL_getenv("FE10_EDITOR_FILES")) return path_of(env);
    auto base = host.parent_path();
    for (int i = 0; i < 5 && !base.empty(); ++i, base = base.parent_path()) {
        auto path = base / "orig/RFEE01/files";
        if (file(path / "FE10Data.cms")) return path;
    }
    return {};
}

fs::path scratch() {
    std::error_code ec;
    auto tmp = fs::temp_directory_path(ec);
    if (ec) return {};
#ifdef _WIN32
    for (int i = 0; i < 32; ++i) {
        auto dir = tmp / ("fe10-editor-" + std::to_string(SDL_GetTicksNS()) + "-" + std::to_string(i));
        if (fs::create_directory(dir, ec)) return dir;
        if (ec) return {};
    }
    return {};
#else
    auto pattern = (tmp / "fe10-editor-XXXXXX").string();
    return mkdtemp(pattern.data()) ? fs::path(pattern) : fs::path{};
#endif
}

// The selected chapter, including unsaved edits. Overlays are dropped before validation. The rules
// of a project only run when its author plays it (F5): never on open, and not in the Scene.
string copy(const Project& p, int index, bool play, Project& out, std::vector<int>& from) {
    if (auto why = rd::stage(p, index, out, from, play); !why.empty()) return why;
    if (play && p.format == 1) out.chapters[0].events = p.chapters[size_t(index)].events; // scene editing starts on the map
    return {};
}

string check(const Project& snapshot, const fs::path& root, rd::Plan& layout, bool edit) {
    if (auto why = validate(snapshot, root); !why.empty()) return why;
    if (snapshot.format == 2) { // to play: the host builds it from the disc, as a package
        if (auto issues = fe10_limits(snapshot); !issues.empty()) return issues.front();
        layout = {};
        return rd::lay(snapshot, snapshot.chapters[0], layout);
    }
    return rd::plan(snapshot, 0, layout, edit);
}

// What the host reloads: the map's content and the units' tiles, and in edit mode the units
// themselves. The rest must be equal.
bool reloadable(const Project& was, const Project& next, const rd::Plan& next_layout, bool edit) {
    rd::Plan layout;
    if (!rd::plan(was, 0, layout, edit).empty() || layout.map != next_layout.map || layout.width != next_layout.width ||
        layout.height != next_layout.height) return false;
    const auto& w = was.chapters[0];
    auto rest = next;
    auto kept = was;
    // A record of the disc carries no text of its own: in edit mode, placing one adds it to the database
    // and the host makes the unit again.
    if (edit)
        for (auto* project : {&rest, &kept}) {
            auto drop = [](auto& list) {
                list.erase(std::remove_if(list.begin(), list.end(), [](auto& r) { return !r.base.empty(); }), list.end());
            };
            drop(project->classes);
            drop(project->characters);
            drop(project->items);
        }
    // The game reads the bonuses, costs and names of a project's own terrains once, when it starts.
    auto bonuses = [](const Project& p) {
        std::vector<std::tuple<string, string, string, std::map<string, int>, std::map<string, int>, string>> found;
        for (auto& t : p.terrain) if (t.changed()) found.emplace_back(t.id, t.name, t.radiant, t.own, t.costs, t.fight);
        return found;
    };
    if (bonuses(rest) != bonuses(kept)) return false;
    auto& c = rest.chapters[0];
    if (edit) c.units = w.units;
    else if (c.units.size() != w.units.size()) return false;
    else for (size_t i = 0; i < c.units.size(); ++i) c.units[i].position = w.units[i].position;
    rest.terrain = kept.terrain;
    c.map = w.map;
    c.heights = w.heights;
    c.props = w.props;
    c.reach = w.reach;
    c.radiant = w.radiant;
    return encode(rest) == encode(kept);
}

bool take(const fs::path& from, const std::vector<string>& names, const fs::path& folder) {
    std::error_code ec;
    for (auto& name : names) {
        const fs::path path(std::u8string(name.begin(), name.end()));
        fs::create_directories((folder / path).parent_path(), ec);
        if (ec || !fs::copy_file(from / path, folder / path, ec)) return false;
    }
    return true;
}

bool write(const Project& p, const fs::path& root, const fs::path& folder) {
    std::error_code ec;
    fs::remove_all(folder, ec);
    if (!fs::create_directories(folder / "chapters", ec)) return false;
    for (auto& f : encode(p)) {
        std::ofstream out(folder / f.first, std::ios::binary);
        out << f.second;
        out.close();
        if (!out) return false;
    }
    return take(root / "art", art_files(p), folder / "art") && take(root / "res", p.modules, folder / "res");
}

// The rules run as the only script mod of the session.
bool write_rules(const Project& p, const fs::path& root, const fs::path& mods) {
    if (p.modules.empty()) return true;
    if (!take(root / "res", p.modules, mods / "rules/res")) return false;
    std::ofstream out(mods / "rules/mod.json", std::ios::binary);
    out << rules_manifest(p);
    out.close();
    return bool(out);
}
} // namespace

Session::Session(fs::path executable, fs::path extract) {
    host = executable.empty() ? locate_host(base_path()) : std::move(executable);
    select_disc(extract.empty() ? locate_files(host) : std::move(extract));
}

void Session::select_disc(const fs::path& root) {
    files = root;
    if (files.empty()) { disc.clear(); return; }
    if (files.filename().empty()) files = files.parent_path();
    if (files.filename() != "files") files /= "files";
    disc = utf8(files.parent_path().filename());
}

bool Session::spawn() {
    auto env = SDL_CreateEnvironment(true);
    if (!env) return false;
    auto vars = SDL_GetEnvironmentVariables(env);
    bool ok = vars != nullptr;
    for (auto v = vars; v && *v; ++v) {
        if (SDL_strncasecmp(*v, "FE10_", 5) != 0 || SDL_strncasecmp(*v, "FE10_SND_OUT=", 13) == 0) continue; // tests are silent
        string key(*v);
        ok &= SDL_UnsetEnvironmentVariable(env, key.substr(0, key.find('=')).c_str());
    }
    SDL_free(vars);
    auto set = [&](const char* key, const string& value) {
        ok &= SDL_SetEnvironmentVariable(env, key, value.c_str(), true);
    };
    set("FE10_EDITOR_SESSION", utf8(temporary));
    set("FE10_USER_DIR", utf8(temporary / "profile"));
    set("FE10_NAND_DIR", utf8(temporary / "nand"));
    set("FE10_MODS_DIR", utf8(temporary / "mods"));
    if (running.modules.empty()) set("FE10_SESSION_NO_MODS", "1");
    set("FE10_NO_SAVE_BACKUP", "1");
    set("FE10_CRASH_DIALOG", "0");
    set("FE10_OFFSCREEN", "1280x800");

    auto program = utf8(host), source = utf8(files);
    const char* args[] = {program.c_str(), source.c_str(), nullptr};
    auto props = SDL_CreateProperties();
    ok &= SDL_SetPointerProperty(props, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, args);
    ok &= SDL_SetPointerProperty(props, SDL_PROP_PROCESS_CREATE_ENVIRONMENT_POINTER, env);
    ok &= SDL_SetStringProperty(props, SDL_PROP_PROCESS_CREATE_WORKING_DIRECTORY_STRING, utf8(temporary).c_str());
    if (ok) child = SDL_CreateProcessWithProperties(props);
    SDL_DestroyProperties(props);
    SDL_DestroyEnvironment(env);
    return child != nullptr;
}

void Session::start(const Project& p, int index, bool play) { launch(p, index, play, false); }

void Session::edit(const Project& p, int index) { launch(p, index, false, true); }

void Session::launch(const Project& p, int index, bool play, bool edit) {
    stop();
    if (!host.is_absolute() || !file(host))
        return fail("Build fe10_host beside the editor or set FE10_EDITOR_HOST to its absolute path.");
    if (!files.is_absolute() || !file(files / "FE10Data.cms") || !file(files.parent_path() / "sys/main.dol"))
        return fail("Choose the RFEE01 folder containing files and sys from your own copy of Radiant Dawn.");
    Project first;
    rd::Plan layout;
    // Format 1 keeps the rules of play in its scene. The scene of format 2 has more players.
    if (auto why = copy(p, index, play, first, places); !why.empty()) return fail(why);
    if (auto why = check(first, project, layout, edit && p.format == 2); !why.empty()) return fail(why);
    arriving = places;
    temporary = scratch();
    if (temporary.empty()) return fail("Cannot create a private RD preview folder.");
    std::error_code ec;
    for (auto sub : {"profile", "nand", "mods"})
        if (!fs::create_directories(temporary / sub, ec)) return fail("Cannot prepare the RD preview folder.");
    if (!write(first, project, temporary / "source") || !write_rules(first, project, temporary / "mods")) return fail("Cannot write the RD preview snapshot.");
    running = first;
    shown = encode(first);
    refused.clear();
    if (!channel.open(temporary, true)) return fail("Cannot create the RD framebuffer.");
    channel.get()->edit = edit;
    channel.get()->chapter = uint32_t(index) + 1;
    if (!spawn()) return fail("Cannot start fe10_host. " + string(SDL_GetError()));
    state = Booting;
    launched = SDL_GetTicks();
}

bool Session::reload(const Project& p, int index) {
    auto* box = channel.get();
    Project next;
    std::vector<int> from;
    if (!box || state != Live) return false;
    if (behind = copy(p, index, false, next, from); !behind.empty()) return true;
    auto encoded = encode(next);
    if (encoded == shown) { arriving = std::move(from); return true; } // an empty place has gone or come
    if (encoded == refused) { behind = refusal; return true; }
    if (box->reload.load() != box->reloaded.load())
        return true; // a pending reload: the change goes next frame
    rd::Plan layout;
    if (auto why = check(next, project, layout, p.format == 2); !why.empty()) { // the game keeps the last valid map
        refused = std::move(encoded);
        behind = refusal = std::move(why);
        return true;
    }
    if (!reloadable(running, next, layout, box->edit != 0)) return false;
    if (!write(next, project, temporary / "next")) {
        fail("Cannot write the RD preview snapshot.");
        return true;
    }
    running = std::move(next);
    shown = std::move(encoded);
    arriving = std::move(from);
    box->reload.fetch_add(1);
    return true;
}

void Session::look(const rd::Camera& camera) {
    auto* box = channel.get();
    if (!box || state != Live) return;
    box->look.fetch_add(1, std::memory_order_acq_rel);
    std::atomic_thread_fence(std::memory_order_release);
    std::memcpy(&box->camera, &camera, sizeof camera);
    box->look.fetch_add(1, std::memory_order_release);
}

bool Session::reloaded(uint32_t& build_us, uint32_t& load_us) const {
    auto* box = channel.get();
    if (!box || box->reload.load() != box->reloaded.load(std::memory_order_acquire)) return false;
    build_us = box->build_us;
    load_us = box->load_us;
    return true;
}

void Session::input(uint32_t held, uint32_t taps) {
    auto* box = channel.get();
    if (!box || state != Live) return;
    box->buttons.store(held);
    if (taps) box->taps.fetch_or(taps);
}

void Session::update(const Upload& upload) {
    auto* box = channel.get();
    if (!box) return;
    box->heartbeat.fetch_add(1);
    boot = box->boot.load();
    if (box->failed.load()) return fail(string(box->problem, strnlen(box->problem, sizeof box->problem)));
    if (auto result = box->outcome.load()) {
        state = result == 1 ? Victory : Defeat;
        cleanup();
        return;
    }
    int code;
    if (SDL_WaitProcess(child, false, &code)) {
        SDL_DestroyProcess(child);
        child = nullptr;
        return fail("fe10_host stopped (exit " + std::to_string(code) + "). Check the build and RFEE01 game files.");
    }
    if (state == Booting && SDL_GetTicks() - launched > 45000)
        return fail("RD did not return an image. Rebuild fe10_host with the desktop editor bridge.");
    if (!box->ready.load(std::memory_order_acquire)) return;
    frame = box->frame;
    if (box->reload.load() == box->reloaded.load(std::memory_order_acquire)) places = arriving;
    // The units of the chapter, whatever the snapshot leaves out.
    const auto sent = std::to_array(frame.units);
    for (auto& unit : frame.units) unit = {-1, -1};
    for (size_t i = 0; i < places.size() && i < sent.size(); ++i)
        if (places[i] < int(sent.size())) frame.units[places[i]] = sent[i];
    if (!frame.width || !frame.height || frame.width > rd::max_width || frame.height > rd::max_height)
        return fail("Bad image size returned by fe10_host.");
    image = upload(frame, box->rgba);
    if (frame.has_depth) depth.assign(std::begin(box->depth), std::end(box->depth));
    else depth.clear();
    box->ready.store(0, std::memory_order_release);
    if (!image) return fail("Cannot display the RD image on this graphics device.");
    state = Live;
}

void Session::cleanup() {
    if (child) {
        channel.get()->close.store(1);
        auto deadline = SDL_GetTicks() + 200;
        int code;
        while (!SDL_WaitProcess(child, false, &code)) {
            if (SDL_GetTicks() >= deadline) {
                SDL_KillProcess(child, true);
                SDL_WaitProcess(child, true, &code);
                break;
            }
            SDL_Delay(4);
        }
        SDL_DestroyProcess(child);
        child = nullptr;
    }
    channel.reset();
    if (!temporary.empty()) {
        std::error_code ec;
        fs::remove_all(temporary, ec);
        temporary.clear();
    }
}

void Session::stop() {
    cleanup();
    error.clear();
    behind.clear();
    frame = {};
    boot = image = 0;
    state = Idle;
}

void Session::fail(string why) {
    stop();
    state = Error;
    error = std::move(why);
}
} // namespace fe10::editor
