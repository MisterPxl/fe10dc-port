#include "diagnostics.hpp"
#include "fe10/mod_catalog.hpp"
#include "fe10/mods.h"

#include <RmlUi/Core/StringUtilities.h>
#include <SDL3/SDL_clipboard.h>

#include <algorithm>
#include <fstream>
#include <tuple>

namespace fe10::ui {
namespace {
namespace fs = std::filesystem;
using Rml::StringUtilities::EncodeRml;

constexpr std::streamoff maxBytes = 256 * 1024;
constexpr size_t linesPerPage = 16;

fs::path userDir() { return fe10::mods::path_from_text(fe10_user_dir()); }

bool regularFile(const fs::path& path) {
    std::error_code ec;
    return fs::is_regular_file(fs::symlink_status(path, ec));
}

std::string reportName(const fs::path& folder) {
    return fe10::mods::path_text(folder.filename());
}

// The report names end in an unpadded counter after a sortable timestamp.
auto reportOrder(const fs::path& folder) {
    const auto name = reportName(folder);
    const auto separator = name.rfind('_');
    const auto counter = separator == std::string::npos ? std::string{} : name.substr(separator + 1);
    return std::tuple(name.substr(0, separator), counter.size(), counter);
}

std::vector<fs::path> discoverReports() {
    const auto root = userDir() / "crash_reports";
    std::error_code ec;
    std::vector<fs::path> result;
    if (!fs::is_directory(fs::symlink_status(root, ec))) return result;
    for (fs::directory_iterator it(root, ec), end; it != end && !ec; it.increment(ec)) {
        std::error_code statusError;
        if (fs::is_directory(it->symlink_status(statusError)) && regularFile(it->path() / "report.txt"))
            result.push_back(it->path());
    }
    std::sort(result.begin(), result.end(), [](const fs::path& a, const fs::path& b) {
        return reportOrder(a) > reportOrder(b);
    });
    return result;
}

std::string button(const std::string& id, const std::string& label) {
    return "<button class='manager-button' id='" + id + "'>" + EncodeRml(label) + "</button>";
}
} // namespace

void Diagnostics::refresh() {
    reports = discoverReports();
    hasLog = regularFile(userDir() / "last_run.log");
}

void Diagnostics::open() {
    fileTitle.clear();
    message.clear();
    refresh();
}

void Diagnostics::startSession() {
    beforeSession = discoverReports();
    std::sort(beforeSession.begin(), beforeSession.end());
}

void Diagnostics::showFailure() {
    open();
    auto report = std::find_if(reports.begin(), reports.end(), [&](const fs::path& folder) {
        return !std::binary_search(beforeSession.begin(), beforeSession.end(), folder);
    });
    if (report != reports.end()) {
        read(*report / "report.txt", reportName(*report), false);
        message = message.empty() ? "The game ended unexpectedly." : "The game ended unexpectedly. " + message;
    } else {
        message = "The game ended unexpectedly. No new crash report was found.";
    }
}

void Diagnostics::read(const fs::path& path, const std::string& title, bool tail) {
    fileTitle = title;
    viewingLog = tail;
    page = 0;
    clipped = false;
    text.clear();
    lineStarts = {0};
    message.clear();

    if (!regularFile(path)) {
        message = "This file is unavailable.";
        return;
    }
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    const std::streamoff size = file.tellg();
    if (size < 0) {
        message = "Could not read this file.";
        return;
    }
    clipped = size > maxBytes;
    file.seekg(tail && clipped ? size - maxBytes : 0);
    text.resize(static_cast<size_t>(std::min(size, maxBytes)));
    file.read(text.data(), static_cast<std::streamsize>(text.size()));
    const auto bytesRead = file.gcount();
    if (file.bad() || (file.fail() && !file.eof())) {
        text.clear();
        message = "Could not read this file.";
        return;
    }
    text.resize(static_cast<size_t>(bytesRead));
    if (tail && clipped) {
        // Skip a partial first line when the read starts in the middle of the file.
        const auto firstEnd = text.find('\n');
        if (firstEnd != std::string::npos) text.erase(0, firstEnd + 1);
    }
    std::erase(text, '\r');
    for (char& ch : text)
        if (static_cast<unsigned char>(ch) < 0x20 && ch != '\n' && ch != '\t') ch = ' ';
    if (text.starts_with("\xef\xbb\xbf")) text.erase(0, 3);

    for (size_t next = 0; (next = text.find('\n', next)) != std::string::npos;) {
        if (++next < text.size()) lineStarts.push_back(next);
    }
    if (tail) page = (lineStarts.size() - 1) / linesPerPage;
}

bool Diagnostics::back() {
    if (fileTitle.empty()) return false;
    open();
    return true;
}

bool Diagnostics::turnPage(int direction) {
    if (fileTitle.empty()) return false;
    const auto last = (lineStarts.size() - 1) / linesPerPage;
    const auto next = direction < 0 ? (page ? page - 1 : page) : std::min(page + 1, last);
    if (page == next) return false;
    page = next;
    return true;
}

void Diagnostics::action(const std::string& id) {
    if (id == "diagnostics-refresh") {
        open();
    } else if (id == "diagnostics-log") {
        read(userDir() / "last_run.log", "Last recorded game log", true);
    } else if (id == "diagnostics-previous") {
        turnPage(-1);
    } else if (id == "diagnostics-next") {
        turnPage(1);
    } else if (id == "diagnostics-copy") {
        message = SDL_SetClipboardText(text.c_str()) ? "Copied to clipboard." : "Could not copy to clipboard.";
    } else if (id.starts_with("diagnostics-report-")) {
        const auto i = std::stoul(id.substr(sizeof "diagnostics-report-" - 1));
        if (i < reports.size()) read(reports[i] / "report.txt", reportName(reports[i]), false);
    }
}

std::string Diagnostics::notice() const {
    if (fileTitle.empty())
        return message.empty() ? "Crash reports and the last recorded game log." : message;
    std::string info = fileTitle;
    if (clipped) info += viewingLog ? " · Last 256 KiB" : " · First 256 KiB";
    if (!message.empty()) info += " · " + message;
    return info;
}

std::string Diagnostics::html() const {
    if (fileTitle.empty()) {
        std::string result = button("diagnostics-refresh", "Refresh");
        if (hasLog) result += button("diagnostics-log", "Last recorded game log");
        if (reports.empty()) result += "<p>No crash reports found.</p>";
        for (size_t i = 0; i < reports.size(); ++i)
            result += button("diagnostics-report-" + std::to_string(i), reportName(reports[i]));
        return result;
    }
    if (text.empty()) return message.empty() ? "<p>This file is empty.</p>" : "";
    const auto first = page * linesPerPage;
    const auto next = first + linesPerPage;
    const auto start = lineStarts[first];
    const auto end = next < lineStarts.size() ? lineStarts[next] : text.size();
    std::string result = "<div class='diagnostics-toolbar'>";
    if (page) result += button("diagnostics-previous", "Previous page");
    result += "<div>Page " + std::to_string(page + 1) + " / " +
              std::to_string((lineStarts.size() - 1) / linesPerPage + 1) + "</div>";
    if (next < lineStarts.size()) result += button("diagnostics-next", "Next page");
    result += button("diagnostics-copy", clipped ? "Copy excerpt" : "Copy text");
    result += "</div><div class='diagnostics-text'>" + EncodeRml(text.substr(start, end - start)) + "</div>";
    return result;
}

} // namespace fe10::ui
