#ifndef FE10_UI_SAVE_MANAGER_HPP
#define FE10_UI_SAVE_MANAGER_HPP

#include "fe10/save_transfer.hpp"

#include <atomic>
#include <string>

namespace fe10::ui {

class SaveManager {
public:
    void refresh();
    std::string html();
    void action(std::string id);
    void poll();
    bool busy() const;
    bool dirty();

private:
    enum class Page { Browse, Source, Destination, Confirm };
    enum class Dialog { None, ImportFile, ImportFolder, ExportAll, ExportSlot };

    Page page = Page::Browse;
    Dialog dialog = Dialog::None;
    int from = -1;
    int to = -1;
    int exportIndex = -1;
    bool changed = false;
    saves::Source local, incoming;
    std::string status;

    // SDL can complete a native dialog on a different thread from the event loop.
    struct Pick {
        std::atomic<bool> done{false};
        std::string path, error;
    } pick;

    void choose(Dialog kind);
    void inspect(const std::filesystem::path& path);
    void confirm();
};

} // namespace fe10::ui
#endif
