#ifndef FE10_UI_SAVE_MANAGER_HPP
#define FE10_UI_SAVE_MANAGER_HPP

#include "fe10/save_transfer.hpp"

#include <atomic>
#include <string>
#include <string_view>
#include <vector>

namespace fe10::ui {

class SaveManager {
public:
    enum class AfterImport { Stay, Restart, ReturnToLauncher };
    struct Row {
        enum Kind { Note, Error, Action, ImportPicker, Slot } kind;
        std::string text;
        std::string id = {};
        int slot = -1; // Of a Slot row, in the save file the page is about.
    };

    explicit SaveManager(AfterImport afterImport = AfterImport::Stay) : afterImport(afterImport) {}
    void refresh();
    void openBackups();
    std::string backupHint(std::string_view id) const;
    std::vector<Row> rows() const;
    std::string html() const;
    std::string toolbar() const;  // The buttons of the first page, apart from its slots.
    std::string focusId() const;  // The first slot with a save, on the first page.
    std::string lastSave() const; // The chapter of the newest save, or empty.
    bool action(std::string_view id); // true after a successful import or restore
    bool back(); // consume Back while reviewing a transfer or while the native dialog is open
    void poll();
    bool busy() const;
    bool browsing() const;
    bool dirty();

private:
    enum class Page { Browse, Source, Destination, Confirm, Backups, Restore };
    enum class Dialog { None, ImportFile, ImportFolder, ExportAll, ExportSlot };

    Page page = Page::Browse;
    Dialog dialog = Dialog::None;
    AfterImport afterImport;
    int from = -1;
    int to = -1;
    int exportIndex = -1;
    bool changed = false;
    bool dolphinAvailable = false;
    bool backupsFromBrowse = false;
    saves::Source local, incoming;
    std::vector<std::filesystem::path> backups;
    saves::RestorePreview restore;
    std::string status;

    // SDL can complete a native dialog on a different thread from the event loop.
    struct Pick {
        std::atomic<bool> done{false};
        std::string path, error;
    } pick;

    void choose(Dialog kind);
    void showDialog();
    void inspect(const std::filesystem::path& path);
    bool confirm();
    std::string slotMarkup(const saves::Source& data, int slot, bool exports) const;
    int newestSlot() const;
};

} // namespace fe10::ui
#endif
