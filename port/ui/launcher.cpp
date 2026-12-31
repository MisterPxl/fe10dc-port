#include "launcher.hpp"

#include "fe10/prelaunch.hpp"

#include <aurora/aurora.h>
#include <aurora/gfx.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <utility>

namespace fe10::ui {
using namespace aurora::input;

Launcher::Launcher(Rml::ElementDocument* doc, SDL_Window* hostWindow, const std::string& gameRoot)
    : document(doc), buttons{
    {get("play"), Action::Play}, {get("setup"), Action::Setup}, {get("campaigns"), Action::Campaigns},
    {get("mods"), Action::Mods}, {get("saves"), Action::Saves}, {get("settings"), Action::Settings},
    {get("quit"), Action::Quit}, {get("cancel-import"), Action::CancelImport},
}, tabs(*get("tabs")), root(gameRoot), window(hostWindow) {
    art.appearance.load(window);
    configurePresentation();
    refreshArt();
    buildSettings();
    for (auto button : buttons) button.element->AddEventListener(Rml::EventId::Click, this);
    for (auto type : {Rml::EventId::Click, Rml::EventId::Dragdrop, Rml::EventId::Change})
        get("manager")->AddEventListener(type, this);
    get("rows")->AddEventListener(Rml::EventId::Change, this);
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

Launcher::~Launcher() {
    audio.stop();
    unregister_layer(layer);
    for (auto button : buttons) {
        button.element->RemoveEventListener(Rml::EventId::Click, this);
    }
    for (auto type : {Rml::EventId::Click, Rml::EventId::Dragdrop, Rml::EventId::Change})
        get("manager")->RemoveEventListener(type, this);
    get("rows")->RemoveEventListener(Rml::EventId::Change, this);
    tabs.unmount(*this);
    document->Close();
}

void Launcher::show(bool ready, const std::string& error, const std::string& busy) {
    extraction.reset();
    progressText.clear();
    const bool fromSettings = page >= 0 || settingsFocus.page >= 0;
    const auto from = std::exchange(screen, Screen::None);
    get("sky")->SetClass("settings", false);
    if (busy.empty()) settingsFocus = {};
    recoveryFocus.clear();
    get("manager")->SetClass("hidden", true);
    page = -1;
    get("preferences")->SetClass("hidden", true);
    get("menu")->SetClass("hidden", false);
    get("progress")->SetClass("hidden", true);
    endCancel();
    auto* status = get("status");
    std::string message;
    if (!error.empty()) message = Rml::StringUtilities::EncodeRml(error);
    else if (ready) message = Rml::StringUtilities::EncodeRml(disc::revisionNotice(root));
    if (!busy.empty()) message = busy;
    status->SetInnerRML((error.empty() ? "" : errorMark) + message);
    status->SetClass("error", !error.empty());
    if (busy.empty()) showFacts();
    if (!busy.empty()) setHelp(*get("home-line"), "");
    get("facts")->SetClass("hidden", !busy.empty());
    get("about-title")->SetInnerRML(busy.empty() ? "Your game" : "Set up game");
    visible.clear();
    int initial = 0;
    for (auto button : buttons) {
        if (button.element->GetParentNode() != get("actions")) continue;
        const bool enabled = busy.empty() && (button.action == Action::Quit || button.action == Action::Settings ||
                                              button.action == Action::Mods || button.action == Action::Saves ||
                                              button.action == Action::Campaigns ||
                                              button.action == (ready ? Action::Play : Action::Setup));
        button.element->SetClass("hidden", !enabled);
        if (!enabled) continue;
        // Return to the button that opened the tabs or the screen.
        if (fromSettings ? button.action == Action::Settings
                         : from != Screen::None && screenFor(button.action) == from)
            initial = visible.size();
        visible.add(button);
    }
    focus(initial);
    // Tests and pictures: the first home screen goes on to a page of the settings, by its title.
    static const char* first = std::getenv("FE10_LAUNCHER_PAGE");
    if (first && busy.empty())
        if (const int index = pageIndex(std::exchange(first, nullptr)); index >= 0) {
            loadSettings();
            openTab(index);
        }
}

Launcher::Action Launcher::takeAction(bool ready) {
    const auto action = std::exchange(pending, Action::None);
    if (const auto next = screenFor(action); next != Screen::None) {
        openScreen(next);
        return Action::None;
    }
    switch (action) {
    case Action::PickArt:
        if (pickArtwork()) return action;
        break;
    case Action::PlayCampaign: campaigns.choose(visible.current().element->GetId()); return action;
    case Action::ModZip:
    case Action::ModFolder:
        picking = true;
        return action;
    case Action::Manage: manage(visible.current().element->GetId()); break;
    case Action::Reorder:
        installOpen = false;
        mods.reorder(source, target);
        renderScreen();
        break;
    case Action::Settings: loadSettings(); break;
    case Action::Reset: resetTab(); break;
    case Action::Save: saveSettings(ready); break;
    case Action::Discard: show(ready); break;
    case Action::Cancel:
        if (stepBack()) break;
        if (page >= 0 && settingsChanged()) openScreen(Screen::DiscardSettings);
        else if (!recoveryFocus.empty()) recovery("Choose how to continue.", std::string(recoveryFocus));
        else if (settingsFocus.page >= 0) returnToSettings();
        else show(ready);
        break;
    default: return action;
    }
    return Action::None;
}

void Launcher::focus(int index, bool reveal) {
    if (visible.empty()) return;
    if (visible.select(index, reveal && screen != Screen::None)) audio.play(LauncherSound::Move);
    auto* item = visible.current().element;
    // Not under a passing pointer: the details would change on the way to them.
    if (reveal && screen == Screen::Mods && item->IsClassSet("mod-item")) showMod(*item);
    if (std::getenv("FE10_TRACE_LAUNCHER"))
        std::fprintf(stderr, "fe10-launcher: focus %s\n", item->GetId().c_str());
    if (screen != Screen::None) {
        auto help = item->GetAttribute<Rml::String>("data-help", screenHelp);
        if (screen == Screen::Saves && item->GetId().starts_with("save-backup-"))
            help = saves.backupHint(item->GetId());
        setHelp(*get("manager-help"), help);
    } else if (page < 0) {
        setHelp(*get("home-line"), item->GetAttribute<Rml::String>("data-help", ""));
    }
    hint();
}

// The parchment beside the buttons of Home: what is installed, whichever button has the focus.
void Launcher::showFacts() {
    const auto fact = [](const char* name, const std::string& value, const char* id = "") {
        return std::string("<div class='fact'><div class='fact-name'>") + name + "</div><div class='fact-value' id='" + id + "'>" +
               Rml::StringUtilities::EncodeRml(value) + "</div></div>";
    };
    mods.refresh();
    saves.refresh();
    const auto active = mods.summary(), last = saves.lastSave();
    get("facts")->SetInnerRML(fact("Disc", root.empty() ? "None yet" : installationLabel()) +
                              fact("Campaign", "Radiant Dawn") +
                              fact("Last save", last.empty() ? "None yet" : last) +
                              fact("Mods on", active.empty() ? "None installed" : active) +
                              fact("Player 1", playerOne(), "port-one"));
}

void Launcher::toast(const std::string& text) {
    auto* el = get("toast");
    el->SetInnerRML(Rml::StringUtilities::EncodeRml(text));
    el->SetClass("hidden", text.empty());
    toastUntil = SDL_GetTicks() + 4000;
}

void Launcher::configurePresentation() {
    const auto& prefs = art.appearance.preferences();
    audio.configure(prefs);
    get("sky")->SetClass("reduced-motion", prefs.reduceMotion);
}

void Launcher::refreshArt() {
    const bool custom = art.appearance.get(Artwork::Background) != nullptr;
    get("scene")->SetInnerRML("<div class='drift'><img class='landscape' src='fe10ui://" + art.background() + "'/></div>");
    get("scene")->SetClass("animated", !custom);
    get("sky")->SetClass("custom-scene", custom);
    sceneSize = {};
    auto logo = art.appearance.preview(Artwork::Logo, 460, 84);
    get("custom-logo")->SetInnerRML(logo);
    get("custom-logo")->SetClass("hidden", logo.empty());
    get("branding")->SetClass("hidden", !logo.empty());
}

void Launcher::fitBackground() {
    const auto imageSize = art.backgroundSize();
    if (!imageSize.x || !imageSize.y) return;
    const auto size = document->GetContext()->GetDimensions();
    if (size == sceneSize) return;
    sceneSize = size;
    auto* layer = get("scene")->QuerySelector(".landscape");
    if (!layer) return;
    bool wide = size.x * imageSize.y > size.y * imageSize.x;
    layer->SetProperty("width", wide ? "100%" : "auto");
    layer->SetProperty("height", wide ? "auto" : "100%");
}

void Launcher::progress(DiscBytes bytes) {
    extraction.update(bytes, SDL_GetTicksNS(), art.appearance.preferences().reduceMotion);
    renderProgress();
}

void Launcher::offerCancel() {
    auto* button = get("cancel-import");
    button->SetClass("hidden", false);
    cancellable = true;
    visible.clear();
    visible.add({button, Action::CancelImport});
    focus(0);
}

bool Launcher::cancelRequested() {
    if (pending != Action::CancelImport) return false;
    pending = Action::None;
    endCancel();
    get("status")->SetInnerRML("Cancelling the import...");
    return true;
}

void Launcher::endCancel() {
    if (!cancellable) return;
    cancellable = false;
    visible.clear();
    get("cancel-import")->SetClass("hidden", true);
}

void Launcher::completeProgress() {
    endCancel();
    extraction.complete();
    renderProgress();
}

void Launcher::renderProgress() {
    if (auto text = extraction.markup(); text != progressText) {
        progressText = std::move(text);
        get("status")->SetInnerRML(progressText);
    }
    char width[24];
    std::snprintf(width, sizeof(width), "%.2f%%", extraction.fraction() * 100.);
    get("progress")->SetClass("hidden", false);
    get("fill")->SetProperty("width", width);
}

void Launcher::pipelines() {
    // Match Aurora's atomic updates in lib/gfx/pipeline_cache.cpp.
    const auto* stats = aurora_get_stats();
    shaders.update(__atomic_load_n(&stats->queuedPipelines, __ATOMIC_RELAXED),
                   __atomic_load_n(&stats->createdPipelines, __ATOMIC_RELAXED), SDL_GetTicks(),
                   art.appearance.preferences().reduceMotion);
    get("pipelines")->SetClass("hidden", !shaders.visible());
    if (!shaders.visible()) return;
    if (auto text = shaders.label(); text != shaderText) {
        shaderText = std::move(text);
        get("pipelines-label")->SetInnerRML(Rml::StringUtilities::EncodeRml(shaderText));
    }
    char width[24];
    std::snprintf(width, sizeof(width), "%.1f%%", shaders.fraction() * 100.);
    if (shaderWidth != width) {
        shaderWidth = width;
        get("pipelines-fill")->SetProperty("width", shaderWidth);
    }
}

void Launcher::updateControllers() {
    const auto now = SDL_GetTicks();
    if (now >= nextControllers) {
        nextControllers = now + 150;
        const auto focused = screen == Screen::Controllers && !visible.empty()
            ? visible.current().element->GetId() : "";
        if (controllers.refresh() && screen == Screen::Controllers)
            renderScreen(focused == "manager-back" ? controllers.focusId() : focused);
        auto status = controllers.footerStatus();
        if (status != portStatus) {
            portStatus = std::move(status);
            if (auto* fact = get("port-one")) fact->SetInnerRML(Rml::StringUtilities::EncodeRml(playerOne()));
        }
    }
    using Shortcut = Controllers::Shortcut;
    auto list = capturing() ? std::vector<Shortcut>{{"Esc", "Cancel"}}
                            : Controllers::shortcuts(shortcutPad, page >= 0, shortcutMouse);
    const auto markup = [](const Shortcut& item) {
        return "<div class='cap'>" + Rml::StringUtilities::EncodeRml(item.key) + "</div><span>" +
               Rml::StringUtilities::EncodeRml(item.label) + "</span>";
    };
    // Home has nothing to go back to. On the other screens Back is a button at the end of the line.
    const bool atHome = page < 0 && screen == Screen::None;
    const auto back = markup(list.back());
    if (atHome || (backInLine() && !capturing())) list.pop_back();
    std::string line;
    const bool value = page >= 0 && !visible.empty() &&
                       (visible.current().action == Action::Option || visible.current().action == Action::Direct);
    for (auto& item : list) {
        if (item.label == "Change" && !value) item = {"Enter", "Select"};
        if (item.label == "Select" && !visible.empty()) item.label = confirmLabel(*visible.current().element);
        line += "<div class='key'>" + markup(item) + "</div>";
    }
    if (line != shortcuts) {
        shortcuts = line;
        get("shortcuts")->SetInnerRML(shortcuts);
    }
    get("shortcuts")->SetClass("beside-back", backInLine());
    if (backInLine() && back != backMarkup) {
        backMarkup = back;
        get("manager-back")->SetInnerRML(backMarkup);
    }
}

std::string Launcher::confirmLabel(const Rml::Element& item) const {
    if (item.IsClassSet("mod-item")) return "On / Off";
    return item.IsClassSet("slot") ? "Export" : "Select";
}

void Launcher::updatePresentation() {
    if (toastUntil && SDL_GetTicks() >= toastUntil) {
        get("toast")->SetClass("hidden", true);
        toastUntil = 0;
    }
}

bool Launcher::beginTransition() {
    launching = true;
    if (art.appearance.preferences().reduceMotion) return false;
    get("sky")->SetClass("launching", true);
    return true;
}

void Launcher::startSession() {
    audio.stop();
    diagnostics.startSession();
}

void Launcher::resume() {
    launching = false;
    configurePresentation();
    get("sky")->SetClass("launching", false);
    audio.start();
}

} // namespace fe10::ui
