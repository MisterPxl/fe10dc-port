#include "save_manager.hpp"

#include <aurora/aurora.h>
#include <SDL3/SDL.h>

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
    return "<button class='manager-button' id='save-" + std::string(id) + "'>" +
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
}

bool SaveManager::busy() const { return dialog != Dialog::None; }

bool SaveManager::dirty() { return std::exchange(changed, false); }

std::string SaveManager::html() {
    if (busy()) return "<p>Waiting for the file dialog...</p>";

    std::string out;
    if (!status.empty()) {
        const bool error = status.starts_with('!');
        out += std::string(error ? "<p class='mod-conflict'>" : "<p>") +
               markup(error ? std::string_view(status).substr(1) : status) + "</p>";
    }

    if (page == Page::Source) {
        out += "<p>" + markup(saves::displayPath(incoming.path.filename())) + "</p>";
        out += button("cancel", "Cancel import");
        out += button("source-all", "Import all slots");
        if (local.full() && local.err.empty() && !local.banner.empty()) {
            for (int i = 0; i < 6; ++i)
                if (incoming.has(i)) out += button("source-" + std::to_string(i), slotLine(incoming, i));
        }
        return out;
    }

    if (page == Page::Destination) {
        out += "<p>Choose the local slot to replace.</p>" + button("cancel", "Cancel import");
        for (int i = 0; i < 6; ++i)
            out += button("destination-" + std::to_string(i), slotLine(local, i));
        return out;
    }

    if (page == Page::Confirm) {
        if (from < 0) {
            out += "<p>Replace all six local slots and their battle saves with the selected save file?</p>";
        } else {
            const auto imported = incoming.slotText(from);
            const auto current = local.slotText(to);
            out += "<p>Replace local " + markup(slotName(to)) + " and its battle save?</p>"
                   "<p>Current save: " + markup(current) + "<br/>Incoming save: " + markup(imported) + "</p>";
        }
        out += "<p>Existing save files are backed up to save_backups before import.</p>";
        return out + button("cancel", "Cancel import") +
               button("confirm", from < 0 ? "Replace all saves" : "Replace " + slotName(to));
    }

    out += "<div class='mod-options'>";
    out += button("file", "Import file...") + button("folder", "Import folder...");
    std::error_code ec;
    if (fs::is_regular_file(saves::dolphinDat(), ec))
        out += button("dolphin", "Import from Dolphin...");
    out += "</div>";
    if (!local.err.empty()) return out + "<p class='mod-conflict'>" + markup(local.err) + "</p>";
    if (!local.full()) return out + "<p>No local saves yet.</p>";
    out += button("export-all", "Export all saves...");
    for (int i = 0; i < 6; ++i) {
        // RmlUi needs an element for text inside a flex container.
        out += "<div class='mod-row mod-options save-row'><div class='slot-summary'>" +
               markup(slotLine(local, i)) + "</div>";
        if (local.has(i)) out += button("export-" + std::to_string(i), "Export .rdsave...");
        out += "</div>";
    }
    return out;
}

void SaveManager::choose(Dialog kind) {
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
    pick.done = false;
    pick.path.clear();
    pick.error.clear();
    dialog = kind;
    auto* window = aurora_get_window();
    switch (kind) {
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

void SaveManager::confirm() {
    const auto current = saves::localSaves();
    if (current.dat != local.dat || current.banner != local.banner || current.err != local.err) {
        refresh();
        status = "!The local saves changed during import. Review the current slots and try again.";
        return;
    }
    std::string backup;
    const auto result = saves::importSaves(incoming, from, to, &backup);
    refresh();
    if (!result.empty()) {
        status = result;
        return;
    }
    status = "Saves imported.";
    if (!backup.empty()) status += "\nBackup: " + backup;
}

void SaveManager::action(std::string id) {
    if (busy()) return;
    if (id == "save-cancel") {
        refresh();
        return;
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
        if (id == "save-confirm") confirm();
        break;
    }
}

void SaveManager::poll() {
    if (!busy() || !pick.done) return;
    const Dialog finished = std::exchange(dialog, Dialog::None);
    changed = true;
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
