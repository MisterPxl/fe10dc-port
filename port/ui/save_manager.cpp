#include "save_manager.hpp"

#include <aurora/aurora.h>
#include <SDL3/SDL.h>

#include <cstdio>
#include <cstdlib>
#include <string_view>
#include <utility>

namespace fe10::ui {
namespace {
namespace fs = std::filesystem;

std::string markup(std::string_view text) {
    std::string out;
    for (char c : text) {
        switch (c) {
        case '&': out += "&amp;"; break;
        case '<': out += "&lt;"; break;
        case '>': out += "&gt;"; break;
        case '\n': out += "<br/>"; break;
        default: out += c; break;
        }
    }
    return out;
}

std::string button(std::string_view id, std::string_view label) {
    return "<button class='manager-button' id='" + std::string(id) + "'>" +
           markup(label) + "</button>";
}

std::string slotName(int slot) { return "Slot " + std::to_string(slot + 1); }

std::string slotLine(const saves::Source& data, int slot) {
    return slotName(slot) + "  /  " + data.slotText(slot);
}

int slotIndex(std::string_view id, std::string_view prefix) {
    if (id.starts_with(prefix) && id.size() == prefix.size() + 1 && id.back() >= '0' && id.back() <= '5')
        return id.back() - '0';
    return -1;
}
} // namespace

void SaveManager::refresh() {
    local = saves::localSaves();
    incoming = {};
    page = Page::Browse;
    status.clear();
    std::error_code ec;
    dolphinAvailable = fs::is_regular_file(saves::dolphinDat(), ec);
}

bool SaveManager::busy() const { return dialog != Dialog::None; }
bool SaveManager::browsing() const { return page == Page::Browse && !busy(); }

bool SaveManager::dirty() { return std::exchange(changed, false); }

std::vector<SaveManager::Row> SaveManager::rows() const {
    if (busy()) return {{Row::Note, "Waiting for the file dialog..."}};

    std::vector<Row> out;
    auto action = [&out](std::string id, std::string label, Row::Kind kind = Row::Action) {
        out.push_back({kind, std::move(label), "save-" + id});
    };
    if (!status.empty()) {
        const bool error = status.starts_with('!');
        out.push_back({error ? Row::Error : Row::Note, error ? status.substr(1) : status});
    }

    if (page == Page::Source) {
        out.push_back({Row::Note, saves::displayPath(incoming.path.filename())});
        action("cancel", "Cancel import");
        action("source-all", "Import all slots");
        if (local.full() && local.err.empty() && !local.banner.empty()) {
            for (int i = 0; i < 6; ++i)
                if (incoming.has(i)) action("source-" + std::to_string(i), slotLine(incoming, i));
        }
        return out;
    }

    if (page == Page::Destination) {
        out.push_back({Row::Note, "Choose the local slot to replace."});
        action("cancel", "Cancel import");
        for (int i = 0; i < 6; ++i)
            action("destination-" + std::to_string(i), slotLine(local, i));
        return out;
    }

    if (page == Page::Confirm) {
        if (from < 0) {
            out.push_back({Row::Note, "Replace all six local slots and their battle saves with the selected save file?"});
        } else {
            out.push_back({Row::Note, "Replace local " + slotName(to) + " and its battle save?"});
            out.push_back({Row::Note, "Current save: " + local.slotText(to) + "\nIncoming save: " + incoming.slotText(from)});
        }
        out.push_back({Row::Note, "Existing save files are backed up to save_backups before import."});
        if (afterImport != AfterImport::Stay) {
            out.push_back({Row::Error, afterImport == AfterImport::ReturnToLauncher
                ? "The game will return to the launcher. Unsaved progress will be lost. Select Play to load the imported saves."
                : "The game will restart to load the imported saves. Unsaved progress will be lost."});
        }
        action("cancel", "Cancel import");
        action("confirm", from < 0 ? "Replace all saves" : "Replace " + slotName(to));
        return out;
    }

    action("file", "Import file...", Row::ImportPicker);
    action("folder", "Import folder...", Row::ImportPicker);
    if (dolphinAvailable) action("dolphin", "Import from Dolphin...", Row::ImportPicker);
    if (!local.err.empty()) {
        out.push_back({Row::Error, local.err});
        return out;
    }
    if (!local.full()) {
        out.push_back({Row::Note, "No local saves yet."});
        return out;
    }
    action("export-all", "Export all saves...");
    for (int i = 0; i < 6; ++i) {
        out.push_back({Row::Slot, slotLine(local, i), local.has(i) ? "save-export-" + std::to_string(i) : ""});
    }
    return out;
}

std::string SaveManager::html() const {
    std::string out;
    bool inPickers = false;
    for (const auto& row : rows()) {
        const bool picker = row.kind == Row::ImportPicker;
        if (picker != inPickers) {
            out += picker ? "<div class='mod-options'>" : "</div>";
            inPickers = picker;
        }
        switch (row.kind) {
        case Row::Note: out += "<p>" + markup(row.text) + "</p>"; break;
        case Row::Error: out += "<p class='mod-conflict'>" + markup(row.text) + "</p>"; break;
        case Row::Action:
        case Row::ImportPicker: out += button(row.id, row.text); break;
        case Row::Slot:
            out += "<div class='mod-row mod-options save-row'><div class='slot-summary'>" + markup(row.text) + "</div>";
            if (!row.id.empty()) out += button(row.id, "Export .rdsave...");
            out += "</div>";
            break;
        }
    }
    if (inPickers) out += "</div>";
    return out;
}

void SaveManager::choose(Dialog kind) {
    pick.done = false;
    pick.path.clear();
    pick.error.clear();
    dialog = kind;
    // The launcher already runs on the main thread. The game menu runs on the Wii scheduler.
    if (!SDL_RunOnMainThread([](void* data) { static_cast<SaveManager*>(data)->showDialog(); }, this, false)) {
        dialog = Dialog::None;
        status = "!The file dialog could not open: " + std::string(SDL_GetError());
    }
}

void SaveManager::showDialog() {
    if (std::getenv("FE10_TRACE_MENU")) std::fprintf(stderr, "fe10-saves: opening SDL file dialog\n");
    static constexpr SDL_DialogFileFilter importFilters[] = {
        {"Radiant Dawn saves", "rdsave;dat;bin"}, {"All files", "*"}
    };
    static constexpr SDL_DialogFileFilter exportFilters[] = {{"Radiant Dawn slot", "rdsave"}};
    const auto callback = [](void* data, const char* const* paths, int) {
        auto& result = *static_cast<Pick*>(data);
        if (!paths) {
            result.error = SDL_GetError();
            if (result.error.empty()) result.error = "No details were provided by the system.";
        } else if (*paths) {
            result.path = *paths;
        }
        result.done = true;
    };
    auto* window = aurora_get_window();
    switch (dialog) {
    case Dialog::ImportFile:
        SDL_ShowOpenFileDialog(callback, &pick, window, importFilters, 2, nullptr, false);
        break;
    case Dialog::ExportSlot:
        SDL_ShowSaveFileDialog(callback, &pick, window, exportFilters, 1, nullptr);
        break;
    default:
        SDL_ShowOpenFolderDialog(callback, &pick, window, nullptr, false);
        break;
    }
}

void SaveManager::inspect(const fs::path& path) {
    local = saves::localSaves();
    incoming = saves::readSource(path);
    if (!incoming.err.empty()) {
        status = "!" + incoming.err;
        incoming = {};
        return;
    }
    if (incoming.full()) {
        page = Page::Source;
        return;
    }
    if (!local.full() || !local.err.empty() || local.banner.empty()) {
        status = "!Import a full save with its banner, or create a save in the game before importing a slot.";
        incoming = {};
        return;
    }
    from = 0;
    page = Page::Destination;
}

bool SaveManager::confirm() {
    const auto current = saves::localSaves();
    if (current.dat != local.dat || current.banner != local.banner || current.err != local.err) {
        refresh();
        status = "!The local saves changed during import. Review the current slots and try again.";
        return false;
    }
    std::string backup;
    const auto result = saves::importSaves(incoming, from, to, &backup);
    refresh();
    if (!result.empty()) {
        status = result;
        return false;
    }
    status = "Saves imported.";
    if (!backup.empty()) status += "\nBackup: " + backup;
    return true;
}

bool SaveManager::back() {
    if (busy()) return true;
    if (page == Page::Browse) return false;
    refresh();
    return true;
}

bool SaveManager::action(std::string_view id) {
    if (busy()) return false;
    if (std::getenv("FE10_TRACE_MENU"))
        std::fprintf(stderr, "fe10-saves: action %.*s\n", (int)id.size(), id.data());
    if (id == "save-cancel") {
        back();
        return false;
    }
    switch (page) {
    case Page::Browse:
        status.clear();
        if (id == "save-file") choose(Dialog::ImportFile);
        else if (id == "save-folder") choose(Dialog::ImportFolder);
        else if (id == "save-dolphin") inspect(saves::dolphinDat());
        else if (id == "save-export-all") choose(Dialog::ExportAll);
        else if (const int which = slotIndex(id, "save-export-"); which >= 0 && local.has(which)) {
            exportIndex = which;
            choose(Dialog::ExportSlot);
        }
        break;
    case Page::Source:
        if (id == "save-source-all") {
            from = to = -1;
            page = Page::Confirm;
        } else if (const int which = slotIndex(id, "save-source-"); which >= 0 && incoming.has(which)) {
            from = which;
            page = Page::Destination;
        }
        break;
    case Page::Destination:
        if (const int which = slotIndex(id, "save-destination-"); which >= 0) {
            to = which;
            page = Page::Confirm;
        }
        break;
    case Page::Confirm:
        if (id == "save-confirm") return confirm();
        break;
    }
    return false;
}

void SaveManager::poll() {
    if (!busy() || !pick.done) return;
    const Dialog finished = std::exchange(dialog, Dialog::None);
    changed = true;
    if (std::getenv("FE10_TRACE_MENU"))
        std::fprintf(stderr, "fe10-saves: SDL file dialog %s\n",
                     !pick.error.empty() ? "failed" : pick.path.empty() ? "cancelled" : "accepted");
    SDL_RunOnMainThread([](void*) { SDL_RaiseWindow(aurora_get_window()); }, nullptr, false);
    if (!pick.error.empty()) {
        status = "!The file dialog could not open: " + pick.error;
        return;
    }
    if (pick.path.empty()) return;
    const fs::path path(std::u8string(pick.path.begin(), pick.path.end()));
    if (finished == Dialog::ExportSlot) status = saves::exportSlot(exportIndex, path, false);
    else if (finished == Dialog::ExportAll) status = saves::exportAllToNewFolder(path);
    else inspect(path);
}

} // namespace fe10::ui
