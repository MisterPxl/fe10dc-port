#include "launcher.hpp"

#include "fe10/cloud.h"
#include "fe10/mods.h"
#include "fe10/prelaunch.hpp"

#include <cstdio>
#include <cstdlib>
#include <utility>

namespace fe10::ui {

Launcher::Screen Launcher::screenFor(Action action) {
    switch (action) {
    case Action::Setup:
    case Action::ChangeDisc: return Screen::Setup;
    case Action::Folders: return Screen::Folders;
    case Action::ClearCache: return Screen::ClearCache;
    case Action::Appearance: return Screen::Appearance;
    case Action::Mods: return Screen::Mods;
    case Action::Campaigns: return Screen::Campaigns;
    case Action::Saves: return Screen::Saves;
    case Action::Controllers: return Screen::Controllers;
    case Action::Diagnostics: return Screen::Diagnostics;
    default: return Screen::None;
    }
}

void Launcher::openScreen(Screen next) {
    if (page >= 0) {
        settingsFocus = {page, visible.focusedId()};
        page = -1;
        get("preferences")->SetClass("hidden", true);
    }
    screen = next;
    notice.clear();
    installOpen = false;
    if (screen == Screen::Mods) mods.refresh();
    else if (screen == Screen::Campaigns) campaigns.refresh();
    else if (screen == Screen::Saves) saves.refresh();
    else if (screen == Screen::Controllers) controllers.open();
    else if (screen == Screen::Diagnostics) diagnostics.open();
    renderScreen();
}

Launcher::ScreenView Launcher::setupView() {
    ScreenView view{root.empty() ? "Set up game" : "Change game", validationHelp};
    const int revision = disc::buildRevision();
    view.notice = "Use your US Wii disc (RFEE01, revision " +
        (revision < 0 ? std::string("0 or 1") : std::to_string(revision)) + ").";
    if (!root.empty()) {
        if (const auto current = disc::source(); !current.empty())
            view.content = "<p>Current source<br/>" + Rml::StringUtilities::EncodeRml(current) + "</p>";
    }
    view.content += managerButton("image", "Choose disc image") + managerButton("folder", "Use extracted folder");
    return view;
}

Launcher::ScreenView Launcher::foldersView() const {
    return {"Open folder", "Open a folder in your system file manager.", notice,
            managerButton("open-game", "Game files") + managerButton("open-mods", "Mods") +
                managerButton("open-saves", "Saves") + managerButton("open-profile", "Profile")};
}

Launcher::ScreenView Launcher::clearCacheView() const {
    ScreenView view{"Clear shader cache?", "", cache.error};
    view.confirm = true;
    if (cache.error.empty())
        view.content = confirmationMarkup("Clear " + shaderCacheLabel(cache) +
            " when you close and reopen the app? Shaders will rebuild as needed. "
            "The first launch may take longer. Settings and saves are kept.",
            "confirm-clear", "Clear on next app startup");
    return view;
}

Launcher::ScreenView Launcher::modsView() {
    ScreenView view{"Mods", "Drop a folder or ZIP to install it. Right opens the details.", notice};
    if (installer.active()) {
        view.content = installer.html();
    } else {
        const auto list = mods.html(); // Reads the folder first when needed.
        view.split = view.open = !mods.showingPanel();
        if (view.split) {
            const auto tool = [](const char* id, const char* text) { return buttonMarkup(id, "manager-button tab", text); };
            // Two choices: a native dialog picks either files or folders.
            if (!mods.confirming())
                view.tools = installOpen || mods.empty()
                    ? tool("install-zip", "From a ZIP...") + tool("install-folder", "From a folder...")
                    : tool("install-mod", "+ Install mod");
        }
        view.content += list;
    }
    view.confirm = installer.confirming() || mods.confirming();
    return view;
}

Launcher::ScreenView Launcher::campaignsView() {
    ScreenView view{"Campaigns", "Each version of a campaign has its own saves. Your Radiant Dawn saves and mods are "
                                 "not used.", notice};
    if (installer.active()) {
        view.content = installer.html();
    } else {
        if (view.notice.empty()) view.notice = "Drop a campaign .zip here to install it.";
        view.content = campaigns.html(!root.empty());
    }
    view.confirm = installer.confirming() || campaigns.confirming();
    return view;
}

Launcher::ScreenView Launcher::recoveryView() const {
    return {"Session recovery", "Launching once without mods keeps your selections and load order.", notice,
            (root.empty() ? managerButton("retry-setup", "Set up game")
                          : managerButton("retry", "Try again") + managerButton("retry-clean", "Play once without mods")) +
                managerButton("reset-graphics", "Reset graphics") +
                managerButton("recovery-diagnostics", "Diagnostics") +
                managerButton("recovery-backups", "Save backups")};
}

Launcher::ScreenView Launcher::view() {
    switch (screen) {
    case Screen::Setup: return setupView();
    case Screen::Folders: return foldersView();
    case Screen::ClearCache: return clearCacheView();
    case Screen::Mods: return modsView();
    case Screen::Campaigns: return campaignsView();
    case Screen::Recovery: return recoveryView();
    case Screen::ResetGraphics:
        return {"Reset graphics?", "", "",
                confirmationMarkup("Restore the default graphics settings for your next game session? "
                    "This will replace your saved graphics preferences.", "confirm-graphics", "Reset graphics"), true};
    case Screen::DiscardSettings:
        return {"Discard changes?", "", "",
                confirmationMarkup("Your changes in Settings have not been saved.", "confirm-discard", "Discard"),
                true, false, "Keep editing"};
    case Screen::Appearance:
        return {"Appearance", "Changes apply immediately to this profile.", notice, art.appearance.rows()};
    case Screen::Saves:
    {
        ScreenView view{"Saves", saves.browsing() ? "Import, back up and restore. Changes apply immediately."
                                                  : "Review the destination before replacing a save.", notice};
        view.content = saves.html();
        view.open = saves.browsing();
        if (view.open) view.tools = saves.toolbar() + cloudRow();
        return view;
    }
    case Screen::Controllers:
        return {"Controllers", "Changes apply immediately. Left and Right pick the keyboard or controller binding.",
                controllers.notice(),
                controllers.html(), controllers.confirming(), controllers.modal()};
    case Screen::Diagnostics:
        return {"Diagnostics", diagnostics.paged() ? "Use Left and Right to turn pages. Review the report before exporting."
                                                   : "Review the report before exporting.",
                diagnostics.notice(), diagnostics.html()};
    case Screen::None: break;
    }
    return {};
}

// What a screen button queues. Most are carried out by manage().
Launcher::Action Launcher::buttonAction(const std::string& id) const {
    if (screen == Screen::Setup) return id == "image" ? Action::Image : Action::Folder;
    if (screen == Screen::DiscardSettings) return Action::Discard;
    if (screen == Screen::Appearance && id.starts_with("pick-")) return Action::PickArt;
    if (screen == Screen::Mods && id == "install-zip") return Action::ModZip;
    if (screen == Screen::Mods && id == "install-folder") return Action::ModFolder;
    if (screen == Screen::Recovery && id == "retry") return Action::Play;
    if (screen == Screen::Recovery && id == "retry-clean") return Action::PlayWithoutMods;
    if (screen == Screen::Campaigns && fe10::ui::Campaigns::plays(id)) return Action::PlayCampaign;
    return Action::Manage;
}

void Launcher::renderScreen(const std::string& keep) {
    const auto scrolled = [this](const char* id) {
        auto* element = get(id);
        return element ? element->GetScrollTop() : 0.f;
    };
    const float listTop = scrolled("mod-list"), detailTop = scrolled("mod-body");
    visible.clear();
    get("menu")->SetClass("hidden", true);
    get("manager")->SetClass("hidden", false);
    auto* body = get("manager-content");
    body->SetScrollTop(0);
    const auto shown = view();
    get("manager")->SetClass("split", shown.split);
    get("manager")->SetClass("open", shown.open);
    asking = shown.dismiss || shown.confirm || shown.cancels;
    get("manager")->SetClass("asking", asking);
    backMarkup.clear(); // updateControllers() writes the key that goes back.
    get("manager-title")->SetInnerRML(Rml::StringUtilities::EncodeRml(shown.title));
    screenHelp = shown.help;
    get("manager-notice")->SetInnerRML(Rml::StringUtilities::EncodeRml(shown.notice));
    body->SetInnerRML(shown.content);
    get("manager-tools")->SetInnerRML(shown.tools);
    showColumn();
    auto* back = get("manager-back");
    back->SetInnerRML(shown.dismiss ? shown.dismiss : asking ? "Cancel" : "<span>Back</span>");
    back->SetClass("hidden", busy());
    if (shown.confirm) back->SetAttribute("data-confirm-cancel", true);
    else back->RemoveAttribute("data-confirm-cancel");
    collectButtons();
    // The rebuilt rows need their layout before focus can scroll to one.
    document->UpdateDocument();
    if (visible.empty()) setHelp(*get("manager-help"), screenHelp);
    else {
        if (shown.split) {
            // The same rows as before, most of the time. The focus still scrolls to its button.
            if (auto* list = get("mod-list")) list->SetScrollTop(listTop);
            if (auto* detail = get("mod-body")) detail->SetScrollTop(detailTop);
        }
        focus(visible.initialIndex(!keep.empty() ? keep : shown.split ? mods.focusId()
                                   : screen == Screen::Saves ? saves.focusId() : keep));
    }
}

void Launcher::collectButtons() {
    Rml::ElementList items;
    // In document order: the band under the title, then the screen.
    get("manager-tools")->QuerySelectorAll(items, ".manager-button");
    get("manager-content")->QuerySelectorAll(items, ".manager-button");
    for (auto* item : items) visible.add({item, buttonAction(item->GetId())});
    if (!busy()) visible.add({get("manager-back"), Action::Cancel});
}

// The details follow the focused row. The list stays as it is, so the row keeps the focus.
void Launcher::showMod(Rml::Element& row) {
    const int index = row.GetAttribute<int>("data-row", -1);
    if (index < 0 || !mods.select(size_t(index))) return;
    Rml::ElementList rows;
    get("mod-list")->QuerySelectorAll(rows, ".mod-row");
    for (auto* item : rows) item->SetClass("current", item == row.GetParentNode());
    visible.clear();
    get("mod-detail")->SetInnerRML(mods.details());
    collectButtons();
    visible.select(visible.indexOf(&row), false);
}

// Up and Down stay in the list or in the details of the Mods screen, and reach the buttons around both.
int Launcher::neighbour(int direction) const {
    int index = visible.index() + direction;
    if (screen != Screen::Mods || visible.empty()) return index;
    const char* other = within(*visible.current().element, "mod-detail") ? "mod-list" : "mod-detail";
    for (int i = 0; i < visible.size() && within(*visible.at(index).element, other); ++i) index += direction;
    return index;
}

bool Launcher::within(Rml::Element& element, const char* id) const {
    return closestElement(&element, get("manager"), [&](const Rml::Element& parent) { return parent.GetId() == id; });
}

// Left and Right on the Mods screen: change a value, or go between the list and the details.
void Launcher::adjustMod(int direction) {
    auto& current = *visible.current().element;
    if (current.IsClassSet("mod-setting")) {
        step = direction;
        pending = Action::Manage;
        audio.play(LauncherSound::Move);
    } else if (direction > 0 && within(current, "mod-list")) {
        showMod(current); // The pointer may have left the focus on another row.
        for (int i = 0; i < visible.size(); ++i)
            if (within(*visible.at(i).element, "mod-detail")) {
                focus(i);
                return;
            }
    } else if (direction < 0 && within(current, "mod-detail")) {
        focusMod();
    }
}

void Launcher::focusMod() {
    if (const int index = visible.indexOf(get(mods.focusId())); index >= 0) focus(index);
}

void Launcher::showColumn() {
    get("manager-content")->SetClass("pad-column", screen == Screen::Controllers &&
                                     controllers.column() == fe10::input::Column::Controller);
}

void Launcher::manage(const std::string& id) {
    switch (screen) {
    case Screen::Recovery: manageRecovery(id); return;
    case Screen::ResetGraphics:
        recovery(resetRecoveryGraphics() ? "Graphics defaults saved." : "Could not save graphics defaults.",
                 "reset-graphics");
        return;
    case Screen::ClearCache: manageCache(); return;
    case Screen::Folders: manageFolders(id); return;
    case Screen::Appearance: manageAppearance(id); return;
    case Screen::Controllers:
        controllers.action(id);
        renderScreen(controllers.focusId());
        return;
    case Screen::Saves:
        if (id == cloudId) toggleCloud();
        else if (saves.action(id)) toast(id == "save-confirm-restore" ? "Backup restored." : "Saves imported.");
        break;
    case Screen::Diagnostics: diagnostics.action(id); break;
    case Screen::Mods:
        if (id == "install-mod") {
            installOpen = true;
            renderScreen("install-zip");
            return;
        }
        installOpen = false;
        if (!installer.action(id)) {
            notice.clear();
            const bool value = visible.current().element->IsClassSet("mod-setting");
            mods.action(value ? id + (step < 0 ? "-prev" : "-next") : id);
            renderScreen(mods.showingPanel() ? id : mods.focusId(id));
            return;
        }
        break;
    case Screen::Campaigns:
        if (!installer.action(id)) {
            notice.clear();
            campaigns.action(id);
        }
        break;
    default: return;
    }
    renderScreen(id);
}

// Like the in-game Cloud page: applies at once, and a setting left on stays visible so it can be turned off.
std::string Launcher::cloudRow() const {
    const bool on = std::string_view(fe10_setting(fe10::cloud::key, "off")) != "off";
    const char* unavailable = fe10_cloud_unavailable();
    if (unavailable && !on) return {};
    return buttonMarkup(cloudId, "manager-button tab", std::string("Cloud saves · ") + (on ? "On" : "Off"),
                        {.help = unavailable ? unavailable : fe10::cloud::help});
}

void Launcher::toggleCloud() {
    const std::string previous = fe10_setting(fe10::cloud::key, "off");
    const bool on = previous != "off";
    if (!on && fe10_cloud_unavailable()) return;
    fe10_setting_set(fe10::cloud::key, on ? "off" : "icloud");
    if (fe10_settings_save()) return;
    fe10_setting_set(fe10::cloud::key, previous.c_str());
    notice = "Could not save settings.ini. Check folder permissions and try again.";
}

void Launcher::manageRecovery(const std::string& id) {
    recoveryFocus = id;
    if (id == "reset-graphics") screen = Screen::ResetGraphics;
    else if (id == "recovery-diagnostics") screen = Screen::Diagnostics;
    else if (id == "retry-setup") screen = Screen::Setup;
    else if (id == "recovery-backups") {
        screen = Screen::Saves;
        saves.openBackups();
    }
    notice.clear();
    renderScreen();
}

void Launcher::manageCache() {
    cache.error = scheduleShaderCacheClear();
    if (!cache.error.empty()) {
        renderScreen();
        return;
    }
    returnToSettings();
    toast("Close and reopen the app to clear the shader cache.");
}

void Launcher::manageFolders(const std::string& id) {
    const auto folder = id == "open-game" ? DesktopFolder::GameFiles : id == "open-mods" ? DesktopFolder::Mods :
                        id == "open-saves" ? DesktopFolder::Saves : DesktopFolder::Profile;
    notice = openDesktopFolder(folder, root);
    if (notice.empty()) notice = desktopFolderPath(folder, root);
    renderScreen(id);
}

void Launcher::manageAppearance(const std::string& id) {
    if (auto message = art.appearance.changePreference(id)) {
        configurePresentation();
        notice = *message;
        renderScreen(id);
        return;
    }
    for (auto item : artworkItems) {
        if (id != std::string("reset-") + artworkName(item)) continue;
        notice = art.appearance.change(item, {}, window);
        refreshArt();
        renderScreen(std::string("pick-") + artworkName(item));
        return;
    }
}

bool Launcher::pickArtwork() {
    for (auto item : artworkItems) {
        if (visible.current().element->GetId() != std::string("pick-") + artworkName(item)) continue;
        picked = item;
        picking = true;
        return true;
    }
    return false;
}

// Back within the screen: a question, a capture or a sub-page closes before the screen does.
bool Launcher::stepBack() {
    switch (screen) {
    case Screen::Saves:
        if (!saves.back()) return false;
        break;
    case Screen::Controllers:
        if (!controllers.back()) return false;
        renderScreen(controllers.focusId());
        return true;
    case Screen::Diagnostics:
        if (!diagnostics.back()) return false;
        break;
    case Screen::Mods:
        if (installer.cancel()) mods.refresh();
        else if (mods.back()) break;
        else if (installOpen) {
            installOpen = false;
            renderScreen("install-mod");
            return true;
        } else if (!visible.empty() && within(*visible.current().element, "mod-detail")) {
            focusMod();
            return true;
        } else return false;
        break;
    case Screen::Campaigns:
        if (installer.cancel()) campaigns.refresh();
        else if (!campaigns.back()) return false;
        break;
    default: return false;
    }
    renderScreen();
    return true;
}

void Launcher::drop(const char* path) {
    if (std::getenv("FE10_TRACE_LAUNCHER")) std::fprintf(stderr, "fe10-launcher: file drop\n");
    if (launching || cancellable || !path || !*path || page >= 0 || visible.empty() || busy() || installer.confirming() ||
        (screen != Screen::None && screen != Screen::Mods && screen != Screen::Campaigns) || pending != Action::None) return;
    offerMod(path);
}

void Launcher::finishModPick(const std::string& path, const std::string& error) {
    picking = false;
    if (!path.empty()) {
        offerMod(path);
        return;
    }
    notice = error;
    renderScreen();
}

// Asks before installing, whether the package was dropped or chosen.
void Launcher::offerMod(const std::string& path) {
    installer.offer(path);
    notice.clear();
    installOpen = false;
    mods.back(); // A pending removal gives way to the new package.
    campaigns.back();
    if (screen != Screen::Campaigns) screen = Screen::Mods; // pollJobs() moves to Campaigns when it is one.
    renderScreen();
}

bool Launcher::pollJobs() {
    if (auto outcome = installer.poll()) {
        notice = std::move(outcome->notice);
        if (outcome->installed) toast(notice);
        if (outcome->campaign) screen = Screen::Campaigns;
        else if (outcome->installed || installer.confirming()) screen = Screen::Mods;
        mods.refresh();
        campaigns.refresh();
        renderScreen();
    }
    if (screen == Screen::Saves) {
        saves.poll();
        if (saves.dirty()) renderScreen();
    }
    return busy();
}

void Launcher::recovery(std::string message, const std::string& keep) {
    screen = Screen::Recovery;
    notice = std::move(message);
    recoveryFocus.clear();
    renderScreen(keep);
}

void Launcher::showSessionFailure() {
    diagnostics.showFailure();
    recovery(diagnostics.notice());
}

// Session recovery is for the normal game: it must not be what "Try again" starts after a campaign.
void Launcher::showCampaigns(int result) {
    openScreen(Screen::Campaigns);
    if (result == fe10_return_to_launcher) return;
    notice = result == disc::campaignRefused ? campaigns.name() + " could not start."
        : campaigns.name() + " closed unexpectedly (code " + std::to_string(result) + "). The report is in its save folder.";
    renderScreen();
}

void Launcher::finishArtwork(const std::string& path, const std::string& error) {
    picking = false;
    if (path.empty() && error.empty()) return; // Cancellation never means restore.
    notice = error.empty() ? art.appearance.change(picked, path, window) : error;
    refreshArt();
    renderScreen(std::string("pick-") + artworkName(picked));
}

} // namespace fe10::ui
