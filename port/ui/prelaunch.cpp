#include "fe10/prelaunch.hpp"
#include "fe10/mods.h"
#include "prelaunch_rml.hpp"
#include "settings_draft.hpp"
#include "disc_progress.hpp"
#include "mod_manager.hpp"
#include "mod_install.hpp"
#include "save_manager.hpp"
#include <future>
#include <chrono>
#include <aurora/gfx.h>

#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/rmlui.hpp>
#include <RmlUi/Core.h>
#include <SDL3/SDL.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <utility>
#include <vector>

namespace fe10::ui {
namespace {
using namespace aurora::input;

bool loadFonts() {
#ifdef _WIN32
    const char* windows = std::getenv("WINDIR");
    const std::string dir = std::string(windows ? windows : "C:/Windows") + "/Fonts/";
    const auto body = dir + "arial.ttf";
    const auto title = dir + "georgia.ttf";
#else
    const std::string dir = "/System/Library/Fonts/Supplemental/";
    const auto body = dir + "Arial.ttf";
    const auto title = dir + "Georgia.ttf";
#endif
    using Rml::Style::FontStyle;
    using Rml::Style::FontWeight;
    if (!Rml::LoadFontFace(body, "interface", FontStyle::Normal, FontWeight::Normal, true))
        return Rml::LoadFontFace(title, "interface", FontStyle::Normal, FontWeight::Normal, true) &&
               Rml::LoadFontFace(title, "display", FontStyle::Normal);
    return Rml::LoadFontFace(title, "display", FontStyle::Normal) ||
           Rml::LoadFontFace(body, "display", FontStyle::Normal);
}

enum class Action { None, Play, Image, Folder, Settings, Mods, Saves, Manage, Reorder, Quit, Tab, Option, Save, Reset, Cancel };

// The input layer and listeners live exactly as long as the visible document.
// Keyboard and mouse share a focus list for the current screen.
class Launcher final : public Rml::EventListener {
    struct Button {
        Rml::Element* element;
        Action action;
        int index = 0;
    };
    Rml::ElementDocument* document;
    std::vector<Button> buttons, visible;
    SettingsDraft draft;
    ModManager mods;
    SaveManager saves;
    Action manager = Action::None;
    std::string source, target, dropped, notice;
    std::future<std::string> installation;

    bool busy() { return saves.busy() || installation.valid(); }

    void renderManager(const std::string& keep = {}) {
        visible.clear();
        get("menu")->SetClass("hidden", true);
        get("manager")->SetClass("hidden", false);
        get("manager-content")->SetScrollTop(0);
        get("manager-title")->SetInnerRML(manager == Action::Mods ? "Mods" : "Saves");
        auto* body = get("manager-content");
        auto* status = get("manager-notice");
        status->SetInnerRML(manager == Action::Mods && notice.empty() && dropped.empty() && !installation.valid()
            ? "Drop a mod folder or .zip here to install it."
            : Rml::StringUtilities::EncodeRml(notice));
        const bool confirm = !dropped.empty();
        if (confirm) {
            body->SetInnerRML("<p>Install this mod?<br/>" + Rml::StringUtilities::EncodeRml(dropped) +
                              "</p><button class='manager-button' id='install'>Install</button>");
        } else if (installation.valid()) {
            body->SetInnerRML("Installing mod...");
        } else {
            body->SetInnerRML(manager == Action::Mods ? mods.html() : saves.html());
        }
        Rml::ElementList items;
        // Query in document order so nested import actions precede Export all.
        body->QuerySelectorAll(items, ".manager-button");
        selected = 0;
        for (auto* item : items) {
            if (item->GetId() == keep) selected = (int)visible.size();
            visible.push_back({item, Action::Manage});
        }
        auto* back = get("manager-back");
        back->SetInnerRML(confirm ? "Cancel" : "Back");
        back->SetClass("hidden", busy());
        back->SetClass("selected", false);
        if (!busy()) visible.push_back({back, Action::Cancel});
        if (confirm) selected = (int)visible.size() - 1;
        focus(selected);
    }

    void manage(std::string id) {
        if (manager == Action::Saves) saves.action(id);
        else if (id == "install") {
            installation = std::async(std::launch::async, installMod, std::exchange(dropped, {}));
        } else {
            notice.clear();
            mods.action(id);
        }
        renderManager(id);
    }

    int page = -1;
    int selected = 0;
    bool stickHeld = false;
#ifdef __APPLE__
    SDL_FPoint mousePosition{};
    bool mouseHeld = false;
#endif
    LayerId layer;
    Action pending = Action::None;
    uint32_t lastQueued = 0;
    uint64_t nextStats = 0;

    Rml::Element* get(const std::string& id) { return document->GetElementById(id); }

    void hint() {
        if (page < 0) return;
        const auto& button = visible[selected];
        const char* text = "";
        switch (button.action) {
        case Action::Option: text = pages[page].options[button.index].hint; break;
        case Action::Save: text = "Save changes from all tabs to settings.ini."; break;
        case Action::Reset: text = "Restore the defaults for this tab. Choose Save to keep them."; break;
        case Action::Cancel: text = "Discard changes from all tabs."; break;
        default: break;
        }
        get("hint")->SetClass("error", false);
        get("hint")->SetInnerRML(text);
    }

    void focus(int index) {
        if (visible.empty()) return;
        visible[selected].element->SetClass("selected", false);
        const int count = (int)visible.size();
        selected = (index + count) % count;
        visible[selected].element->SetClass("selected", true);
        visible[selected].element->Focus();
        if (std::getenv("FE10_TRACE_LAUNCHER"))
            std::fprintf(stderr, "fe10-launcher: focus %s\n", visible[selected].element->GetId().c_str());
        if (manager != Action::None)
            visible[selected].element->ScrollIntoView(Rml::ScrollIntoViewOptions(Rml::ScrollAlignment::Nearest));
        hint();
    }

    void renderValue(int row) {
        const auto id = std::to_string(row);
        get("value" + id)->SetInnerRML(draft.label(page, row));
        get("row" + id)->SetClass("changed", draft.changed(page, row));
    }

    void openTab(int index) {
        const int count = (int)pages.size();
        page = (index + count) % count;
        get("menu")->SetClass("hidden", true);
        get("preferences")->SetClass("hidden", false);
        visible.clear();
        for (auto button : buttons) {
            button.element->SetClass("selected", false);
            if (button.action == Action::Tab) {
                button.element->SetClass("active", button.index == page);
            } else if (button.action == Action::Option) {
                bool hidden = button.index >= (int)pages[page].options.size();
                button.element->SetClass("hidden", hidden);
                if (hidden) continue;
                get("label" + std::to_string(button.index))->SetInnerRML(pages[page].options[button.index].label);
                renderValue(button.index);
                visible.push_back(button);
            } else if (button.action == Action::Save || button.action == Action::Reset || button.action == Action::Cancel) {
                visible.push_back(button);
            }
        }
        selected = 0;
        focus(0);
    }

    void adjust(int direction) {
        if (visible[selected].action != Action::Option) return;
        int row = visible[selected].index;
        draft.step(page, row, direction);
        renderValue(row);
        hint();
    }

    void activate(int direction = 1) {
        if (visible[selected].action == Action::Option) adjust(direction);
        else pending = visible[selected].action;
    }

    void back() {
        if (page >= 0 || manager != Action::None) pending = Action::Cancel;
        else focus((int)visible.size() - 1);
    }

    void input(const InputEvent& event) {
        if (visible.empty() || pending != Action::None || busy()) return;
        if (auto key = event.payload.get_if<InputEvent::KeyChanged>()) {
            if (!key->pressed) return;
            switch (key->scancode) {
            case SDL_SCANCODE_UP: focus(selected - 1); break;
            case SDL_SCANCODE_DOWN: focus(selected + 1); break;
            case SDL_SCANCODE_LEFT: adjust(-1); break;
            case SDL_SCANCODE_RIGHT: adjust(1); break;
            case SDL_SCANCODE_TAB: {
                int step = key->modifiers & SDL_KMOD_SHIFT ? -1 : 1;
                if (page >= 0) openTab(page + step);
                else focus(selected + step);
                break;
            }
            case SDL_SCANCODE_RETURN:
            case SDL_SCANCODE_KP_ENTER:
            case SDL_SCANCODE_SPACE:
                if (!key->repeat) activate();
                break;
            case SDL_SCANCODE_ESCAPE: if (!key->repeat) back(); break;
            default: break;
            }
        } else if (auto button = event.payload.get_if<InputEvent::ButtonChanged>()) {
            if (!button->pressed) return;
            switch (button->button) {
            case SDL_GAMEPAD_BUTTON_DPAD_UP: focus(selected - 1); break;
            case SDL_GAMEPAD_BUTTON_DPAD_DOWN: focus(selected + 1); break;
            case SDL_GAMEPAD_BUTTON_DPAD_LEFT: adjust(-1); break;
            case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: adjust(1); break;
            case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: if (page >= 0) openTab(page - 1); break;
            case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: if (page >= 0) openTab(page + 1); break;
            case SDL_GAMEPAD_BUTTON_SOUTH: activate(); break;
            case SDL_GAMEPAD_BUTTON_EAST: back(); break;
            default: break;
            }
        } else if (auto axis = event.payload.get_if<InputEvent::AxisChanged>()) {
            if (axis->axis != SDL_GAMEPAD_AXIS_LEFTY) return;
            if (std::abs(axis->value) < kAxisNeutral) stickHeld = false;
            if (!stickHeld && std::abs(axis->value) > 0.6f) {
                focus(selected + (axis->value > 0 ? 1 : -1));
                stickHeld = true;
            }
        } else {
            if (event.payload.is<InputEvent::Cancelled>()) stickHeld = false;
#ifdef __APPLE__
            // Captured macOS releases can report a different coordinate space.
            // Use the last motion in window coordinates, or the press for a click.
            using Pointer = InputEvent::PointerChanged;
            if (event.payload.is<InputEvent::Cancelled>()) mouseHeld = false;
            if (auto* ptr = event.payload.get_if<Pointer>(); ptr && event.source.kind == InputSource::Kind::Mouse) {
                if (ptr->phase == Pointer::Phase::Cancel) mouseHeld = false;
                if (ptr->phase == Pointer::Phase::Down && ptr->button == SDL_BUTTON_LEFT) {
                    mouseHeld = true;
                    mousePosition = ptr->position;
                }
                if (mouseHeld && ptr->phase == Pointer::Phase::Move) mousePosition = ptr->position;
                if (mouseHeld && ptr->phase == Pointer::Phase::Up && ptr->button == SDL_BUTTON_LEFT) {
                    mouseHeld = false;
                    auto release = *ptr;
                    release.position = mousePosition;
                    aurora::rmlui::process_input({event.source, event.timestampNs, release});
                    return;
                }
            }
#endif
            aurora::rmlui::process_input(event);
        }
    }

    void ProcessEvent(Rml::Event& event) override {
        if (pending != Action::None) return;
        auto* current = event.GetCurrentElement();
        if (current == get("manager")) {
            if (manager == Action::None || busy()) return;
            current = event.GetTargetElement();
            if (event.GetId() == Rml::EventId::Dragdrop) {
                auto* handle = static_cast<Rml::Element*>(event.GetParameter<void*>("drag_element", nullptr));
                if (!handle || !handle->IsClassSet("mod-handle")) return;
                while (current && !current->IsClassSet("mod-row")) current = current->GetParentNode();
                if (current) {
                    source = handle->GetId();
                    target = current->GetId();
                    pending = Action::Reorder;
                }
                return;
            }
            while (current && current != get("manager-back") && !current->IsClassSet("manager-button"))
                current = current->GetParentNode();
            if (!current) return;
        }
        bool click = event.GetId() == Rml::EventId::Click;
        if (current->IsClassSet("tab")) {
            if (click && page >= 0) openTab(current->GetAttribute<int>("data-page", 0));
            return;
        }
        for (int i = 0; i < (int)visible.size(); ++i) {
            if (current != visible[i].element) continue;
            if (i != selected) focus(i);
            if (click) {
                // RmlUi dispatches Click to the focusable row, even over a child arrow.
                auto* hover = document->GetContext()->GetHoverElement();
                activate(hover && hover->IsClassSet("previous") ? -1 : 1);
            }
            return;
        }
    }

public:
    explicit Launcher(Rml::ElementDocument* doc) : document(doc), buttons{
        {get("play"), Action::Play}, {get("image"), Action::Image},
        {get("folder"), Action::Folder}, {get("settings"), Action::Settings},
        {get("mods"), Action::Mods}, {get("saves"), Action::Saves}, {get("quit"), Action::Quit},
    } {
        std::string tabs, rows;
        size_t maxRows = 0;
        for (int i = 0; i < (int)pages.size(); ++i) {
            auto id = std::to_string(i);
            tabs += "<button class='tab' id='tab" + id + "' data-page='" + id + "'>" + pages[i].title + "</button>";
            maxRows = std::max(maxRows, pages[i].options.size());
        }
        get("tabs")->SetInnerRML(tabs);
        for (int i = 0; i < (int)pages.size(); ++i)
            buttons.push_back({get("tab" + std::to_string(i)), Action::Tab, i});
        for (size_t i = 0; i < maxRows; ++i) {
            auto id = std::to_string(i);
            rows += "<button class='option' id='row" + id + "'>"
                    "<div class='label' id='label" + id + "'></div><div class='choice'>"
                    "<div class='arrow previous'>&lt;</div><div class='value' id='value" + id + "'></div>"
                    "<div class='arrow'>&gt;</div></div></button>";
        }
        get("rows")->SetInnerRML(rows);
        for (int i = 0; i < (int)maxRows; ++i)
            buttons.push_back({get("row" + std::to_string(i)), Action::Option, i});
        buttons.push_back({get("save"), Action::Save});
        buttons.push_back({get("reset"), Action::Reset});
        buttons.push_back({get("cancel"), Action::Cancel});
        for (auto button : buttons) {
            button.element->AddEventListener(Rml::EventId::Mouseover, this);
            button.element->AddEventListener(Rml::EventId::Click, this);
        }
        for (auto type : {Rml::EventId::Click, Rml::EventId::Mouseover, Rml::EventId::Dragdrop})
            get("manager")->AddEventListener(type, this);
        layer = register_layer({
            .label = "Prelaunch",
            // Prelaunch is the only interactive UI until Play hands off to the game.
            .priority = kImGuiLayerPriority + 1,
            .onEvent = [](const InputEvent& event, void* data) {
                static_cast<Launcher*>(data)->input(event);
                return EventResult::Consume;
            },
            .pointerMode = [](void*) { return PointerMode::Visible; },
            .userdata = this,
        });
        document->Show();
    }

    ~Launcher() override {
        unregister_layer(layer);
        for (auto button : buttons) {
            button.element->RemoveEventListener(Rml::EventId::Mouseover, this);
            button.element->RemoveEventListener(Rml::EventId::Click, this);
        }
        for (auto type : {Rml::EventId::Click, Rml::EventId::Mouseover, Rml::EventId::Dragdrop})
            get("manager")->RemoveEventListener(type, this);
        document->Close();
    }

    void show(bool ready, const std::string& error = "", const std::string& busy = "") {
        Action returning = page >= 0 ? Action::Settings : manager;
        manager = Action::None;
        get("manager")->SetClass("hidden", true);
        page = -1;
        get("preferences")->SetClass("hidden", true);
        get("menu")->SetClass("hidden", false);
        get("progress")->SetClass("hidden", true);
        auto* status = get("status");
        std::string message = ready ? "US disc verified  /  RFEE01"
                                    : "Select your Wii disc image or its extracted folder.<br/>US edition  /  RFEE01  /  Revision 0 or 1";
        if (!error.empty()) message = Rml::StringUtilities::EncodeRml(error);
        if (!busy.empty()) message = busy;
        status->SetInnerRML(message);
        status->SetClass("error", !error.empty());
        visible.clear();
        int initial = 0;
        for (auto button : buttons) {
            if (button.action != Action::Play && button.action != Action::Image && button.action != Action::Folder &&
                button.action != Action::Settings && button.action != Action::Mods &&
                button.action != Action::Saves && button.action != Action::Quit) continue;
            bool enabled = busy.empty() && (button.action == Action::Quit || button.action == Action::Settings ||
                                           button.action == Action::Mods || button.action == Action::Saves ||
                                           (ready ? button.action == Action::Play :
                                                    button.action == Action::Image || button.action == Action::Folder));
            button.element->SetClass("hidden", !enabled);
            button.element->SetClass("selected", false);
            if (!enabled) continue;
            if (button.action == returning) initial = (int)visible.size();
            visible.push_back(button);
        }
        selected = 0;
        focus(initial);
    }

    void progress(int percent) {
        get("status")->SetInnerRML("Extracting game files  /  " + std::to_string(percent) + "%");
        get("progress")->SetClass("hidden", false);
        get("fill")->SetProperty("width", std::to_string(percent) + "%");
    }

    void drop(const char* path) {
        if (std::getenv("FE10_TRACE_LAUNCHER")) std::fprintf(stderr, "fe10-launcher: file drop\n");
        if (!path || !*path || page >= 0 || visible.empty() || busy() || !dropped.empty() ||
            manager == Action::Saves || pending != Action::None) return;
        dropped = path;
        notice.clear();
        manager = Action::Mods;
        renderManager();
    }

    bool pollJobs() {
        if (installation.valid() && installation.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
            notice = installation.get();
            if (notice.empty()) notice = "Mod installed.";
            mods.refresh();
            renderManager();
        }
        if (manager == Action::Saves) {
            saves.poll();
            if (saves.dirty()) {
                SDL_RaiseWindow(aurora_get_window());
                renderManager();
            }
        }
        return busy();
    }

    void pipelines() {
        const auto now = SDL_GetTicks();
        if (now < nextStats) return;
        nextStats = now + 150;
        // Match Aurora's atomic updates in lib/gfx/pipeline_cache.cpp.
        const auto& queued = aurora_get_stats()->queuedPipelines;
        const auto count = __atomic_load_n(&queued, __ATOMIC_RELAXED);
        if (count == lastQueued) return;
        lastQueued = count;
        auto* badge = get("pipelines");
        badge->SetClass("hidden", count == 0);
        if (count) badge->SetInnerRML("Compiling " + std::to_string(count) + (count == 1 ? " pipeline" : " pipelines"));
    }

    Action takeAction(bool ready) {
        auto action = std::exchange(pending, Action::None);
        switch (action) {
        case Action::Mods:
        case Action::Saves:
            manager = action;
            notice.clear();
            if (manager == Action::Mods) mods.refresh();
            else saves.refresh();
            renderManager();
            break;
        case Action::Manage:
            manage(visible[selected].element->GetId());
            break;
        case Action::Reorder:
            mods.reorder(source, target);
            renderManager();
            break;
        case Action::Settings:
            draft.load();
            openTab(0);
            break;
        case Action::Reset:
            draft.reset(page);
            for (int i = 0; i < (int)pages[page].options.size(); ++i) renderValue(i);
            focus(0);
            break;
        case Action::Save:
            if (!draft.save()) {
                get("hint")->SetClass("error", true);
                get("hint")->SetInnerRML("Could not save settings.ini. Check folder permissions and try again.");
                break;
            }
            [[fallthrough]];
        case Action::Cancel:
            if (!dropped.empty()) {
                dropped.clear();
                mods.refresh();
                renderManager();
            } else show(ready);
            break;
        default: return action;
        }
        return Action::None;
    }
};

// SDL may deliver the result on a different thread. Keep pumping even on
// close until the callback or the extraction worker has released its data.
struct Selection {
    std::string source, root, error;
    std::atomic<bool> done{false};

    static void SDLCALL chosen(void* data, const char* const* paths, int) {
        auto& selection = *static_cast<Selection*>(data);
        if (!paths) selection.error = SDL_GetError();
        else if (*paths) selection.source = *paths;
        selection.done = true;
    }
};

bool frame(Launcher& home) {
    home.pollJobs();
    home.pipelines();
    for (auto* event = aurora_update(); event && event->type != AURORA_NONE; ++event)
        if (event->type == AURORA_EXIT) return false;
        else if (event->type == AURORA_SDL_EVENT && event->sdl.type == SDL_EVENT_DROP_FILE)
            home.drop(event->sdl.drop.data);
    const auto size = aurora_get_window_size();
    aurora::rmlui::set_ui_scale(std::min(size.native_fb_width / 760.f, size.native_fb_height / 680.f));
    if (aurora_begin_frame()) aurora_end_frame();
    SDL_Delay(12);
    return true;
}

bool choose(Launcher& home, bool folder, const std::string& exeDir, std::string& root) {
    Selection selection;
    home.show(false, "", "Waiting for your selection...");
    static constexpr SDL_DialogFileFilter filters[] = {
        {"Wii disc images", "wbfs;iso;rvz;wia;ciso;gcz"}, {"All files", "*"}
    };
    if (folder)
        SDL_ShowOpenFolderDialog(Selection::chosen, &selection, aurora_get_window(), nullptr, false);
    else
        SDL_ShowOpenFileDialog(Selection::chosen, &selection, aurora_get_window(), filters, 2, nullptr, false);

    bool closing = false;
    while (!selection.done) {
        if (!frame(home)) closing = true;
    }
    if (closing) return false;
    if (!selection.source.empty()) {
        home.show(false, "", folder ? "Checking game files..." : "Checking and extracting your disc...<br/>This may take a few minutes.");
        selection.done = false;
        std::atomic<int> percent{-1};
        int shown = -1;
        std::thread worker([&] {
            DiscProgress progress;
            selection.error = disc::prepare(selection.source, folder, exeDir, selection.root, [&] {
                percent = progress.sample();
            });
            selection.done = true;
        });
        while (!selection.done) {
            const int value = percent.load();
            if (value > shown) {
                shown = value;
                home.progress(value);
            }
            if (!frame(home)) closing = true;
        }
        worker.join();
        if (selection.error.empty()) {
            root = selection.root;
            disc::save(root, selection.source);
        }
    }
    home.show(!root.empty(), selection.error);
    return !closing;
}
} // namespace

std::string prelaunch(const std::string& exeDir, const std::string& executable) {
    auto* context = aurora::rmlui::get_context();
    auto* document = context && loadFonts() ? context->LoadDocumentFromMemory(homeDocument) : nullptr;
    if (!document) {
        std::fprintf(stderr, "fe10: could not initialize the launcher document or fonts\n");
        aurora_shutdown();
        std::exit(1);
    }
    SDL_SetEventEnabled(SDL_EVENT_DROP_FILE, true);
    SDL_SetWindowTitle(aurora_get_window(), "Radiant Dawn");
    Launcher home(document);
    std::string root;
    auto error = disc::installed(root);
    home.show(!root.empty(), error);
    while (frame(home)) {
        auto action = home.takeAction(!root.empty());
        if (action == Action::Quit) break;
        if (action == Action::Play && !root.empty()) {
            if (executable.empty()) return root + "/files"; // standalone preview
            // The launcher keeps its document, GPU and event loop. Each game
            // owns a fresh Wii scheduler and process-global game state.
            auto* window = aurora_get_window();
            SDL_HideWindow(window);
            const int result = disc::runSession(executable, root + "/files", [] {
                SDL_Event event;
                while (SDL_PollEvent(&event)) {} // drain stale input while hidden
            });
            if (result == 0) break;
            fe10_settings_load();
            error = disc::installed(root);
            if (result != fe10_return_to_launcher)
                error = "The game could not start or ended unexpectedly. Check the game log.";
            std::fprintf(stderr, "fe10: back at launcher (game exit %d)\n", result);
            home.show(!root.empty(), error);
            SDL_ShowWindow(window);
            SDL_RaiseWindow(window);
        }
        if (action == Action::Image || action == Action::Folder) {
            if (!choose(home, action == Action::Folder, exeDir, root)) break;
        }
    }
    while (home.pollJobs()) {
        SDL_PumpEvents();
        SDL_Delay(12);
    }
    return {};
}
} // namespace fe10::ui
