#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace fe10::ui {

class Diagnostics {
    std::vector<std::filesystem::path> reports, beforeSession;
    std::filesystem::path currentReport, failureReport;
    struct FileStamp {
        std::filesystem::file_time_type modified;
        std::uintmax_t bytes;
        bool operator==(const FileStamp&) const = default;
    };
    std::optional<FileStamp> beforeLog;
    std::string fileTitle, message, text;
    std::vector<size_t> lineStarts;
    size_t page = 0;
    bool clipped = false;
    bool viewingLog = false;
    bool hasLog = false;
    bool failed = false;
    bool previewingExport = false;

    void refresh();
    void read(const std::filesystem::path& path, const std::string& title, bool tail);
    static std::optional<FileStamp> logStamp();
    void indexText(bool tail);
    void previewExport();
    void exportPreview();

public:
    void open();
    void startSession();
    void showFailure();
    bool back();
    bool turnPage(int direction);
    bool paged() const; // An open document longer than one page.
    void action(const std::string& id);
    std::string html() const;
    std::string notice() const;
};

bool resetRecoveryGraphics();

} // namespace fe10::ui
