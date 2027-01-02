#include "launcher.hpp"

#include "fe10/mods.h"
#include "fe10/prelaunch.hpp"

#include <algorithm>
#include <span>
#include <utility>

namespace fe10::ui {
namespace {
// On a slider's value; the other rows show the change on their label and choices.
constexpr char changedMark[] = "• ";

std::string choiceMarkup(const std::string& row, int index, const std::string& label) {
    const auto choice = std::to_string(index);
    return "<div class='pick' id='" + row + "-choice" + choice + "' data-choice='" + choice + "'>" + Rml::StringUtilities::EncodeRml(label) + "</div>";
}

// The last child stands for a value outside the choices, when a row has one.
void markChoice(Rml::Element& value, int chosen) {
    for (int i = 0; i < value.GetNumChildren(); ++i) {
        auto* child = value.GetChild(i);
        const int index = child->GetAttribute<int>("data-choice", -1);
        child->SetClass("on", index == chosen);
        if (index < 0) child->SetClass("hidden", chosen >= 0);
    }
}
}

void Launcher::buildSettings() {
    struct Row {
        const char* id;
        const char* label;
        Action action;
        std::string choice = {};
    };
    // A row that opens or does something has a plate for it, and what it is about beside the plate.
    const auto act = [](const char* name, const char* about = nullptr) {
        return std::string("<div class='choice'><div class='act'>") + name + "</div>" +
               (about ? std::string("<div class='about' id='") + about + "'></div>" : "") + "</div>";
    };
    const Row general[] = {
        {"change-disc", "Game image or folder", Action::ChangeDisc, act("Change...", "game-location")},
        {"recheck", "Installation", Action::Recheck, act("Recheck")},
        {"folders", "Folders", Action::Folders, act("Open...")},
        {"cache", "Shader cache", Action::ClearCache, act("Clear...", "cache-size")},
        {"direct", "Direct launch", Action::Direct, "<div class='choice'><div class='value' id='direct-value'>" +
            choiceMarkup("direct", 1, "On") + choiceMarkup("direct", 0, "Off") + "</div></div>"},
        {"appearance", "Appearance", Action::Appearance, act("Customize...")},
        {"diagnostics", "Diagnostics", Action::Diagnostics, act("View...")},
    };
    const Row bindings{"controllers", "Controllers and bindings", Action::Controllers, act("Configure...")};
    const auto rowMarkup = [](const Row& row) {
        return buttonMarkup(row.id, "option",
                            "<div class='pointer'></div><div class='label'>" + Rml::StringUtilities::EncodeRml(row.label) +
                            "</div>" + row.choice);
    };
    const auto mount = [this, &rowMarkup](const char* container, std::string markup, std::span<const Row> rows) {
        for (const Row& row : rows) markup += rowMarkup(row);
        get(container)->SetInnerRML(markup);
        for (const Row& row : rows) buttons.push_back({get(row.id), row.action});
    };
    // The page is ruled under each of its nine rows.
    std::string rules;
    for (int i = 1; i <= 9; ++i) rules += "<div class='rule' style='top: " + std::to_string(i * 465 / 10) + "dp'></div>";
    mount("general", rules, general);

    tabs.add("general-tab", generalPage, "General");
    size_t maxRows = 0;
    for (int i = 0; i < (int)pages.size(); ++i) {
        tabs.add(i == controlsPage ? "controls-tab" : "tab" + std::to_string(i), i, pages[i].title);
        maxRows = std::max(maxRows, pages[i].options.size());
    }
    tabs.mount(*this);

    // The option tabs share one set of rows. openTab() fills in the choices or shows the slider.
    // The Controls tab opens with the row that leads to the bindings.
    std::string rows = rules + rowMarkup(bindings);
    for (size_t i = 0; i < maxRows; ++i) {
        const std::string id = std::to_string(i);
        rows += buttonMarkup("row" + id, "option", "<div class='pointer'></div><div class='label' id='label" + id +
            "'></div><div class='choice'>" + sliderMarkup("slider" + id, (int)i) +
            "<div class='value' id='value" + id + "'></div></div>");
    }
    get("rows")->SetInnerRML(rows);
    buttons.push_back({get(bindings.id), bindings.action});
    for (int i = 0; i < (int)maxRows; ++i)
        buttons.push_back({get("row" + std::to_string(i)), Action::Option, i});
    buttons.push_back({get("reset"), Action::Reset});
    buttons.push_back({get("cancel"), Action::Cancel});
    buttons.push_back({get("save"), Action::Save});
}

void Launcher::loadSettings() {
    draft.load();
    direct = directLaunchEnabled();
    openTab(generalPage);
}

void Launcher::resetTab() {
    draft.reset(page);
    openTab(page);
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
    for (auto button : buttons) {
        if (button.action == Action::Option) {
            bool hidden = general || button.index >= (int)pages[page].options.size() || !draft.visible(page, button.index);
            button.element->SetClass("hidden", hidden);
            if (hidden) continue;
            const auto& option = pages[page].options[button.index];
            const auto id = std::to_string(button.index);
            button.element->SetClass("slider", option.slider);
            get("label" + id)->SetInnerRML(Rml::StringUtilities::EncodeRml(option.label));
            button.element->SetClass("many", option.choices.size() > 7);
            if (!option.slider) {
                std::string choices;
                for (int i = 0; i < (int)option.choices.size(); ++i) choices += choiceMarkup("row" + id, i, option.choices[i].label);
                get("value" + id)->SetInnerRML(choices + choiceMarkup("row" + id, -1, "Custom"));
            }
            renderValue(button.index);
            visible.add(button);
        } else if (button.action == Action::Controllers) {
            button.element->SetClass("hidden", page != controlsPage);
            if (page != controlsPage) continue;
            visible.add(button);
        } else if (general && button.element->GetParentNode() == get("general")) {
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

// Keeps both ends of a long path: "~/Library/.../game-1/files". Cuts between UTF-8 characters.
std::string shortened(const std::string& path, size_t length) {
    if (path.size() <= length) return path;
    const auto boundary = [&](size_t at) {
        while (at < path.size() && (static_cast<unsigned char>(path[at]) & 0xC0) == 0x80) ++at;
        return at;
    };
    return path.substr(0, boundary(length / 3)) + "..." + path.substr(boundary(path.size() - (length - length / 3 - 3)));
}
}

std::string Launcher::installationLabel() const {
    if (root.empty()) return "No verified installation";
    const int revision = disc::revision(root);
    return revision < 0 ? "RFEE01" : "RFEE01, revision " + std::to_string(revision);
}

void Launcher::refreshGeneral() {
    std::string info = "<div>" + installationLabel() + "</div>";
    if (!root.empty()) {
        // A revision this build cannot play matters more than where the files are.
        const auto mismatch = disc::revisionNotice(root);
        const auto path = shortened(homeRelative(desktopFolderPath(DesktopFolder::GameFiles, root)), 60);
        info += std::string("<div class='path") + (mismatch.empty() ? "" : " notice") + "'>" +
                Rml::StringUtilities::EncodeRml(mismatch.empty() ? path : mismatch) + "</div>";
    }
    get("game-location")->SetInnerRML(info);
    cache = shaderCache();
    const bool size = cache.error.empty() && !cache.clearPending;
    get("cache-size")->SetInnerRML(shaderCacheLabel(cache) + (size ? " used" : ""));
    renderDirect();
}

void Launcher::refreshChoice(int row) {
    const auto& options = pages[page].options;
    if (row + 1 < (int)options.size() && options[row + 1].whenPrevious &&
        get("row" + std::to_string(row + 1))->IsClassSet("hidden") == draft.visible(page, row + 1)) {
        openTab(page, "row" + std::to_string(row));
        return;
    }
    renderValue(row);
    hint();
}

void Launcher::renderValue(int row) {
    const auto id = std::to_string(row);
    const bool changed = draft.changed(page, row);
    get("row" + id)->SetClass("changed", changed);
    if (pages[page].options[row].slider) {
        get("value" + id)->SetInnerRML(std::string(changed ? changedMark : "") + draft.label(page, row));
        sliders.set(*get("slider" + id), (int)pages[page].options[row].choices.size() - 1, draft.position(page, row));
    } else {
        markChoice(*get("value" + id), draft.choice(page, row));
    }
}

void Launcher::renderDirect() {
    markChoice(*get("direct-value"), direct);
    get("direct")->SetClass("changed", direct != directLaunchEnabled());
}

void Launcher::hint() {
    if (page < 0) return;
    const auto& button = visible.current();
    const char* text = "";
    switch (button.action) {
    case Action::Option: {
        const auto& option = pages[page].options[button.index];
        const char* unavailable = option.unavailable ? option.unavailable() : nullptr;
        text = unavailable ? unavailable : option.hint;
        break;
    }
    case Action::ChangeDisc: text = "Choose another disc image or folder. It is checked first."; break;
    case Action::Recheck: text = validationHelp; break;
    case Action::Folders: text = "Find your game files, mods, saves or profile on disk."; break;
    case Action::ClearCache: text = "Clear cached shaders on the next app startup. You will be asked to confirm."; break;
    case Action::Direct: text = "Go straight to the game when the installation is valid. Hold Shift while opening the app to show the launcher."; break;
    case Action::Appearance: text = "Adjust motion, launcher audio, background, title logo and app icon."; break;
    case Action::Controllers: text = "Choose a controller and change keyboard and controller bindings. Changes there apply at once."; break;
    case Action::Saves: text = "Manage local saves and transfers."; break;
    case Action::Diagnostics: text = "Review session logs and crash reports."; break;
    case Action::Save: text = "Save changes from all tabs to settings.ini."; break;
    case Action::Reset: text = "Restore the defaults for this tab. Choose Save to keep them."; break;
    case Action::Cancel: text = "Discard changes from all tabs."; break;
    default: break;
    }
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
