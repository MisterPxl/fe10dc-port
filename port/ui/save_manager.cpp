#include "save_manager.hpp"
#include "ui_markup.hpp"

#include <aurora/aurora.h>
#include <SDL3/SDL.h>

#include <charconv>
#include <cstdio>
#include <cstdlib>
#include <string_view>
#include <utility>

namespace fe10::ui {
namespace {
namespace fs = std::filesystem;

std::string slotName(int slot) { return "Slot " + std::to_string(slot + 1); }

std::string slotLine(const saves::Source& data, int slot) {
    return slotName(slot) + "  /  " + data.slotText(slot);
}

int slotIndex(std::string_view id, std::string_view prefix) {
    if (id.starts_with(prefix) && id.size() == prefix.size() + 1 && id.back() >= '0' && id.back() <= '5')
        return id.back() - '0';
    return -1;
}

size_t backupIndex(std::string_view id) {
    constexpr std::string_view prefix = "save-backup-";
    if (!id.starts_with(prefix)) return std::string_view::npos;
    id.remove_prefix(prefix.size());
    size_t index = 0;
    const auto result = std::from_chars(id.data(), id.data() + id.size(), index);
    return result.ec == std::errc{} && result.ptr == id.data() + id.size() ? index : std::string_view::npos;
}

// The native dialog asks before replacing the file it shows. A name without the
// extension becomes a different file, which the player has not confirmed.
bool confirmedExportPath(const fs::path& path) {
    auto extension = saves::displayPath(path.extension());
    for (char& ch : extension)
        if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    return extension == ".rdsave";
}

std::string backupLabel(const fs::path& path) {
    const auto name = saves::displayPath(path.filename());
    if (name.size() < 15 || name[8] != '-') return name;
    return name.substr(0, 4) + "-" + name.substr(4, 2) + "-" + name.substr(6, 2) +
           " " + name.substr(9, 2) + ":" + name.substr(11, 2) + ":" + name.substr(13, 2) +
           (name.size() > 16 ? " (" + name.substr(16) + ")" : "");
}
} // namespace

void SaveManager::refresh() {
    local = saves::localSaves();
    incoming = {};
    restore = {};
    backups.clear();
    backupsFromBrowse = false;
    page = Page::Browse;
    status.clear();
    std::error_code ec;
    dolphinAvailable = fs::is_regular_file(saves::dolphinDat(), ec);
}

void SaveManager::openBackups() {
    if (busy() || afterImport != AfterImport::Stay) return;
    page = Page::Backups;
    backups = saves::saveBackups();
    restore = {};
    status.clear();
}

// Inspect only the highlighted entry. Reading every DAT on open would stall
// the list on profiles with dozens of backups or a slow external disk.
std::string SaveManager::backupHint(std::string_view id) const {
    const auto index = backupIndex(id);
    if (page != Page::Backups || index >= backups.size()) return {};
    const auto preview = saves::previewRestore(backups[index]);
    if (!preview.err.empty()) return preview.err;
    int count = 0;
    std::string first;
    for (int slot = 0; slot < 6; ++slot) {
        if (!preview.source.has(slot)) continue;
        if (count++ == 0) first = slotLine(preview.source, slot);
    }
    if (!count) return "All six slots are empty.";
    if (count == 1) return first;
    return first + " · " + std::to_string(count) + " occupied slots";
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

    if (page == Page::Backups) {
        if (backups.empty()) out.push_back({Row::Note, "No automatic save backups found."});
        for (size_t i = 0; i < backups.size(); ++i)
            action("backup-" + std::to_string(i), backupLabel(backups[i]));
        return out;
    }

    if (page == Page::Restore) {
        action("cancel-restore", "Back to backups");
        out.push_back({Row::Note, "Backup from " + backupLabel(restore.source.path)});
        if (!restore.err.empty()) out.push_back({Row::Error, restore.err});
        if (restore.source.full() && restore.source.err.empty())
            for (int i = 0; i < 6; ++i) out.push_back({Row::Slot, slotLine(restore.source, i), {}, i});
        if (restore.err.empty()) {
            std::string destination = "Restore to " + saves::displayPath(restore.destination) +
                                      "\nFiles: FE10_US.dat and banner.bin";
            if (restore.hasCurrentSave || restore.hasCurrentBanner)
                destination += "\nYour current save files will be backed up before replacement.";
            else
                destination += "\nThere are no current save files at this location.";
            out.push_back({Row::Note, std::move(destination)});
            if (restore.hasCurrentSave && restore.current.err.empty()) {
                for (int i = 0; i < 6; ++i)
                    out.push_back({Row::Note, "Current " + slotLine(restore.current, i)});
            } else if (restore.hasCurrentSave) {
                out.push_back({Row::Error, restore.current.err});
            }
            action("confirm-restore", restore.hasCurrentSave || restore.hasCurrentBanner
                ? "Replace current saves with this backup" : "Restore these saves");
        }
        return out;
    }

    action("file", "Import file...", Row::ImportPicker);
    action("folder", "Import folder...", Row::ImportPicker);
    if (dolphinAvailable) action("dolphin", "Import from Dolphin...", Row::ImportPicker);
    if (!local.err.empty()) {
        out.push_back({Row::Error, local.err});
    } else if (!local.full()) {
        out.push_back({Row::Note, "No local saves yet."});
    } else {
        action("export-all", "Export all saves...");
        for (int i = 0; i < 6; ++i)
            out.push_back({Row::Slot, slotLine(local, i), local.has(i) ? "save-export-" + std::to_string(i) : "", i});
    }
    if (afterImport == AfterImport::Stay) action("backups", "Save backups...");
    return out;
}

int SaveManager::newestSlot() const {
    int newest = -1;
    uint64_t when = 0;
    for (int i = 0; i < 6; ++i) {
        const auto info = local.slotInfo(i);
        if ((info.save || info.battle) && (newest < 0 || info.saved > when)) newest = i, when = info.saved;
    }
    return newest;
}

std::string SaveManager::lastSave() const {
    const int slot = newestSlot();
    return slot < 0 ? "" : local.slotInfo(slot).title;
}

std::string SaveManager::focusId() const {
    if (browsing())
        for (int i = 0; i < 6; ++i)
            if (local.has(i)) return "save-export-" + std::to_string(i);
    return {};
}

// A bar like the game's file menu: green for the newest save, red while a battle save waits, else blue.
std::string SaveManager::slotMarkup(const saves::Source& data, int slot, bool exports) const {
    const auto info = data.slotInfo(slot);
    if (!info.save && !info.battle)
        return std::string("<div class='slot empty'>") + (info.damaged ? "Damaged" : "No Data") + "</div>";
    // A slot with only a battle save is named after it; otherwise the battle save is a note.
    const std::string dot = " \xC2\xB7 ", turn = "turn " + std::to_string(info.turn);
    const std::string title = info.save ? info.title : "Battle save";
    std::string detail = slotName(slot) + dot;
    if (!info.save) detail += info.title + ", " + turn + dot;
    detail += info.difficulty;
    if (info.save && info.battle) detail += dot + "Battle save, " + turn;
    const std::string contents = "<div class='pointer'></div><div class='slot-text'><div class='slot-title'>" + escapeMarkup(title) +
        "</div><div class='slot-detail'>" + escapeMarkup(detail) + "</div></div><div class='slot-time'>" + info.time + "</div>";
    const std::string kind = info.battle ? "slot battle" : exports && slot == newestSlot() ? "slot newest" : "slot";
    if (!exports) return "<div class='" + kind + "'>" + contents + "</div>";
    return buttonMarkup("save-export-" + std::to_string(slot), "manager-button", contents, {.classes = kind});
}

std::string SaveManager::toolbar() const {
    std::string tools;
    for (const auto& row : rows())
        if (row.kind == Row::Action || row.kind == Row::ImportPicker)
            tools += buttonMarkup(row.id, "manager-button tab", escapeMarkup(row.text));
    return tools;
}

std::string SaveManager::html() const {
    const auto list = rows();
    if (browsing()) { // The buttons are in toolbar().
        std::string body = "<div id='save-slots'>";
        for (const auto& row : list) {
            if (row.kind == Row::Note) body += "<div class='slot empty'>" + escapeMarkup(row.text) + "</div>";
            else if (row.kind == Row::Error) body += "<p class='mod-conflict'>" + escapeMarkup(row.text, true) + "</p>";
            else if (row.kind == Row::Slot) body += slotMarkup(local, row.slot, true);
        }
        return body + "</div>";
    }
    std::string out;
    for (const auto& row : list) {
        switch (row.kind) {
        case Row::Note: out += "<p>" + escapeMarkup(row.text, true) + "</p>"; break;
        case Row::Error: out += "<p class='mod-conflict'>" + escapeMarkup(row.text, true) + "</p>"; break;
        case Row::Action:
        case Row::ImportPicker:
            out += managerButton(row.id, row.text, {.cancelConfirmation =
                (page == Page::Confirm && row.id == "save-cancel") ||
                (page == Page::Restore && row.id == "save-cancel-restore")});
            break;
        case Row::Slot: out += slotMarkup(restore.source, row.slot, false); break;
        }
    }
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
    if (page == Page::Restore) {
        openBackups();
        return true;
    }
    if (page == Page::Backups && !backupsFromBrowse) return false;
    refresh();
    return true;
}

bool SaveManager::action(std::string_view id) {
    if (busy()) return false;
    if (std::getenv("FE10_TRACE_MENU"))
        std::fprintf(stderr, "fe10-saves: action %.*s\n", (int)id.size(), id.data());
    if (id == "save-cancel" || id == "save-cancel-restore") {
        back();
        return false;
    }
    switch (page) {
    case Page::Browse:
        status.clear();
        if (id == "save-file") choose(Dialog::ImportFile);
        else if (id == "save-folder") choose(Dialog::ImportFolder);
        else if (id == "save-dolphin") inspect(saves::dolphinDat());
        else if (id == "save-backups" && afterImport == AfterImport::Stay) {
            openBackups();
            backupsFromBrowse = true;
        }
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
    case Page::Backups:
        if (const auto index = backupIndex(id); index < backups.size()) {
            status.clear();
            restore = saves::previewRestore(backups[index]);
            page = Page::Restore;
        }
        break;
    case Page::Restore:
        if (id == "save-confirm-restore" && restore.err.empty()) {
            std::string backup;
            auto result = saves::restoreBackup(restore, &backup);
            openBackups();
            if (!result.empty()) {
                status = std::move(result);
                return false;
            }
            status = "Save backup restored.";
            if (!backup.empty()) status += "\nPrevious saves backed up to " + backup;
            return true;
        }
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
    if (finished == Dialog::ExportSlot) status = saves::exportSlot(exportIndex, path, confirmedExportPath(path));
    else if (finished == Dialog::ExportAll) status = saves::exportAllToNewFolder(path);
    else inspect(path);
}

} // namespace fe10::ui
