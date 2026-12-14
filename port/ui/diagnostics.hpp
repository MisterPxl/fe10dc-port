#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace fe10::ui {

class Diagnostics {
    std::vector<std::filesystem::path> reports, beforeSession;
    std::string fileTitle, message, text;
    std::vector<size_t> lineStarts;
    size_t page = 0;
    bool clipped = false;
    bool viewingLog = false;
    bool hasLog = false;

    void refresh();
    void read(const std::filesystem::path& path, const std::string& title, bool tail);

public:
    void open();
    void startSession();
    void showFailure();
    bool back();
    bool turnPage(int direction);
    void action(const std::string& id);
    std::string html() const;
    std::string notice() const;
};

} // namespace fe10::ui
