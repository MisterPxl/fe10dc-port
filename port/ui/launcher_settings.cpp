#include "launcher.hpp"

#include "fe10/mods.h"
#include "fe10/prelaunch.hpp"

#include <algorithm>
#include <span>
#include <utility>

namespace fe10::ui {
namespace {
// Seen on the selected row too, where the orange bar is easy to miss.
constexpr char changedMark[] = "• ";
}

void Launcher::buildSettings() {
    struct Row {
        const char* id;
        const char* label;
        Action action;
        std::string choice = {};
    };
    const Row general[] = {
        {"change-disc", "Change game image or folder", Action::ChangeDisc},
        {"recheck", "Recheck installation", Action::Recheck},
        {"folders", "Open folder", Action::Folders},
        {"cache", "Clear shader cache", Action::ClearCache, "<div class='choice' id='cache-size'></div>"},
        {"direct", "Direct launch", Action::Direct, "<div class='choice'>" + adjustmentArrow(-1, "arrow previous") +
            "<div class='value' id='direct-value'></div>" + adjustmentArrow(1, "arrow") + "</div>"},
        {"appearance", "Appearance", Action::Appearance},
        {"diagnostics", "Diagnostics", Action::Diagnostics},
    };
    const Row bindings{"controllers", "Controllers and bindings", Action::Controllers};
    const auto rowMarkup = [](const Row& row) {
        return buttonMarkup(row.id, "option",
                            "<div class='label' data-text='" + Rml::StringUtilities::EncodeRml(row.label) + "'></div>" + row.choice);
    };
    const auto mount = [this, &rowMarkup](const char* container, std::string markup, std::span<const Row> rows) {
        for (const Row& row : rows) markup += rowMarkup(row);
        get(container)->SetInnerRML(markup);
        for (const Row& row : rows) buttons.push_back({get(row.id), row.action});
    };
    mount("general", "<div class='location' id='game-location'></div>", general);

    tabs.add("general-tab", generalPage, "General");
    size_t maxRows = 0;
    for (int i = 0; i < (int)pages.size(); ++i) {
        tabs.add(i == controlsPage ? "controls-tab" : "tab" + std::to_string(i), i, pages[i].title);
        maxRows = std::max(maxRows, pages[i].options.size());
    }
    tabs.mount(*this);

    // The option tabs share one set of rows. openTab() shows either the arrows or the slider.
    // The Controls tab opens with the row that leads to the bindings.
    std::string rows = rowMarkup(bindings);
    for (size_t i = 0; i < maxRows; ++i) {
        const std::string id = std::to_string(i);
        rows += buttonMarkup("row" + id, "option", "<div class='label' id='label" + id +
            "'></div><div class='choice'>" + adjustmentArrow(-1, "arrow previous") +
            sliderMarkup("slider" + id, (int)i) +
            "<div class='value' id='value" + id + "'></div>" + adjustmentArrow(1, "arrow") + "</div>");
    }
    get("rows")->SetInnerRML(rows);
    buttons.push_back({get(bindings.id), bindings.action});
    for (int i = 0; i < (int)maxRows; ++i)
        buttons.push_back({get("row" + std::to_string(i)), Action::Option, i});
    buttons.push_back({get("save"), Action::Save});
    buttons.push_back({get("reset"), Action::Reset});
    buttons.push_back({get("cancel"), Action::Cancel});
}

void Launcher::loadSettings() {
    draft.load();
    direct = directLaunchEnabled();
    openTab(generalPage);
}

void Launcher::resetTab() {
    draft.reset(page);
    for (int i = 0; i < (int)pages[page].options.size(); ++i) renderValue(i);
    focus(0);
}

void Launcher::saveSettings(bool ready) {
    const bool directChanged = direct != directLaunchEnabled();
    if (directChanged) fe10_setting_set(directLaunchKey, direct ? "on" : "off");
    if (!draft.save(directChanged)) {
        setHelp(*get("hint"), "Could not save settings.ini. Check folder permissions and try again.", true);
        return;
    }
    toast("Settings saved.");
    show(ready);
}

bool Launcher::settingsChanged() const {
    return draft.dirty() || direct != directLaunchEnabled();
}

void Launcher::openTab(int index, std::string_view keep) {
    page = index;
    tabs.activate(page);
    const bool general = page == generalPage;
    get("general")->SetClass("hidden", !general);
    if (general) refreshGeneral();
    get("rows")->SetClass("hidden", general);
    get("reset")->SetClass("hidden", general);
    get("sky")->SetClass("settings", true);
    get("menu")->SetClass("hidden", true);
    get("preferences")->SetClass("hidden", false);
    visible.clear();
    // Drawn here, like the option rows, so the labels follow the disc's artwork once it loads.
    const auto drawLabel = [this](Rml::Element& row) {
        auto* label = row.QuerySelector(".label");
        label->SetInnerRML(art.image("pointer") + art.label(label->GetAttribute<Rml::String>("data-text", ""), 20));
    };
    for (auto button : buttons) {
        if (button.action == Action::Option) {
            bool hidden = general || button.index >= (int)pages[page].options.size();
            button.element->SetClass("hidden", hidden);
            if (hidden) continue;
            button.element->SetClass("slider", pages[page].options[button.index].slider);
            get("label" + std::to_string(button.index))->SetInnerRML(
                art.image("pointer") + art.label(pages[page].options[button.index].label, 20));
            renderValue(button.index);
            visible.add(button);
        } else if (button.action == Action::Controllers) {
            button.element->SetClass("hidden", page != controlsPage);
            if (page != controlsPage) continue;
            drawLabel(*button.element);
            visible.add(button);
        } else if (general && button.element->GetParentNode() == get("general")) {
            drawLabel(*button.element);
            visible.add(button);
        } else if (button.action == Action::Save || (!general && button.action == Action::Reset) ||
                   button.action == Action::Cancel) {
            visible.add(button);
        }
    }
    focus(visible.initialIndex(keep));
}

void Launcher::returnToSettings() {
    screen = Screen::None;
    get("manager")->SetClass("hidden", true);
    const auto origin = std::exchange(settingsFocus, {});
    draft.refresh();
    openTab(origin.page, origin.id);
}

namespace {
std::string homeRelative(std::string path) {
    const char* home = SDL_GetUserFolder(SDL_FOLDER_HOME);
    const std::string_view prefix = home ? home : "";
    if (!prefix.empty() && path.starts_with(prefix)) path = "~" + path.substr(prefix.size() - 1);
    return path;
}
}

void Launcher::refreshGeneral() {
    const int rev = disc::revision(root);
    std::string info = "<div class='location-title'>Game files</div>";
    info += root.empty() ? "No verified installation" :
        (rev < 0 ? std::string("RFEE01") : "RFEE01, revision " + std::to_string(rev)) +
        "<br/>" + Rml::StringUtilities::EncodeRml(homeRelative(desktopFolderPath(DesktopFolder::GameFiles, root)));
    if (const auto mismatch = disc::revisionNotice(root); !mismatch.empty())
        info += "<br/>" + Rml::StringUtilities::EncodeRml(mismatch);
    get("game-location")->SetInnerRML(info);
    cache = shaderCache();
    get("cache-size")->SetInnerRML("<span>" + shaderCacheLabel(cache) + "</span>");
    renderDirect();
}

void Launcher::renderValue(int row) {
    const auto id = std::to_string(row);
    const bool changed = draft.changed(page, row);
    get("value" + id)->SetInnerRML(std::string(changed ? changedMark : "") + draft.label(page, row));
    get("row" + id)->SetClass("changed", changed);
    if (pages[page].options[row].slider)
        sliders.set(*get("slider" + id), (int)pages[page].options[row].choices.size() - 1, draft.position(page, row));
}

void Launcher::renderDirect() {
    const bool changed = direct != directLaunchEnabled();
    get("direct-value")->SetInnerRML(std::string(changed ? changedMark : "") + (direct ? "On" : "Off"));
    get("direct")->SetClass("changed", changed);
}

void Launcher::hint() {
    if (page < 0) return;
    const auto& button = visible.current();
    const char* text = "";
    const char* title = "Settings";
    switch (button.action) {
    case Action::Option: {
        const auto& option = pages[page].options[button.index];
        const char* unavailable = option.unavailable ? option.unavailable() : nullptr;
        title = option.label;
        text = unavailable ? unavailable : option.hint;
        break;
    }
    case Action::ChangeDisc: title = "Game installation"; text = "Choose a new disc image or extracted folder. The change is saved after validation."; break;
    case Action::Recheck: title = "Recheck installation"; text = validationHelp; break;
    case Action::Folders: title = "Open folder"; text = "Find your game files, mods, saves or profile on disk."; break;
    case Action::ClearCache: title = "Shader cache"; text = "Clear cached shaders on the next app startup. You will be asked to confirm."; break;
    case Action::Direct: title = "Direct launch"; text = "Go straight to the game when the installation is valid. Hold Shift while opening the app to show the launcher."; break;
    case Action::Appearance: title = "Appearance"; text = "Adjust motion, launcher audio, background, title logo and app icon."; break;
    case Action::Controllers: title = "Controllers"; text = "Choose a controller and change keyboard and controller bindings. Changes there apply at once."; break;
    case Action::Saves: title = "Saves"; text = "Manage local saves and transfers."; break;
    case Action::Diagnostics: title = "Diagnostics"; text = "Review session logs and crash reports."; break;
    case Action::Save: text = "Save changes from all tabs to settings.ini."; break;
    case Action::Reset: text = "Restore the defaults for this tab. Choose Save to keep them."; break;
    case Action::Cancel: text = "Discard changes from all tabs."; break;
    default: break;
    }
    get("hint-title")->SetInnerRML(art.label(title, 24));
    setHelp(*get("hint"), text);
}

void Launcher::finishDiscChange(const std::string& error, bool cancelled) {
    if (settingsFocus.page < 0) {
        show(!root.empty(), error);
    } else {
        returnToSettings();
        if (!error.empty()) setHelp(*get("hint"), error, true);
    }
    if (cancelled) toast("Import cancelled.");
}

void Launcher::rechecked(const std::string& error) {
    refreshGeneral();
    setHelp(*get("hint"), !error.empty() ? error :
        root.empty() ? "No installation found. Choose an image or extracted folder." : "Installation verified.",
        root.empty());
}

} // namespace fe10::ui
