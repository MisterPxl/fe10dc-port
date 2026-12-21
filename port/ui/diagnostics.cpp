#include "diagnostics.hpp"
#include "ui_markup.hpp"
#include "setting_pages.hpp"
#include "fe10/mod_catalog.hpp"
#include "fe10/mods.h"

#include <RmlUi/Core/StringUtilities.h>
#include <SDL3/SDL_clipboard.h>

#include <algorithm>
#include <charconv>
#include <chrono>
#include <fstream>
#include <string_view>
#include <tuple>

namespace fe10::ui {
namespace {
namespace fs = std::filesystem;
using Rml::StringUtilities::EncodeRml;

constexpr std::streamoff maxBytes = 256 * 1024;
constexpr size_t linesPerPage = 16;

fs::path userDir() { return fe10::mods::host_path(fe10_user_dir()); }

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

struct TextFile {
    std::string text, error;
    bool clipped = false;
};

TextFile readText(const fs::path& path, bool tail) {
    if (!regularFile(path)) return {{}, "This file is unavailable."};
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    const std::streamoff size = file.tellg();
    if (size < 0) return {{}, "Could not read this file."};
    TextFile result;
    result.clipped = size > maxBytes;
    file.seekg(tail && result.clipped ? size - maxBytes : 0);
    result.text.resize(static_cast<size_t>(std::min(size, maxBytes)));
    file.read(result.text.data(), static_cast<std::streamsize>(result.text.size()));
    if (file.bad() || (file.fail() && !file.eof())) return {{}, "Could not read this file."};
    result.text.resize(static_cast<size_t>(file.gcount()));
    if (tail && result.clipped) {
        const auto firstEnd = result.text.find('\n');
        if (firstEnd == std::string::npos) result.text.clear();
        else result.text.erase(0, firstEnd + 1);
    }
    std::erase(result.text, '\r');
    for (char& ch : result.text)
        if (static_cast<unsigned char>(ch) < 0x20 && ch != '\n' && ch != '\t') ch = ' ';
    if (result.text.starts_with("\xef\xbb\xbf")) result.text.erase(0, 3);
    return result;
}

// Paths in stack traces and logs can contain spaces. Remove the rest of the line
// from the first path-like token so components such as a username never survive.
std::string redactPaths(std::string_view text) {
    std::string out;
    while (!text.empty()) {
        const auto end = text.find('\n');
        const auto line = text.substr(0, end);
        const auto slash = line.find_first_of("/\\");
        if (slash != std::string_view::npos) {
            auto start = slash;
            const auto prior = line.substr(0, slash);
            // A relative path inside quotes may start several words before its first separator.
            const auto quote = prior.find_last_of("\"'");
            if (quote != std::string_view::npos &&
                std::count(prior.begin(), prior.end(), prior[quote]) % 2 != 0) {
                start = quote;
            } else {
                if (start >= 2 && line[start - 1] == ':' &&
                    ((line[start - 2] >= 'a' && line[start - 2] <= 'z') ||
                     (line[start - 2] >= 'A' && line[start - 2] <= 'Z')))
                    start -= 2;
                if (start && line[start - 1] == '~') --start;
                constexpr std::string_view delimiters = " \t\"'([{=,<>";
                if (start && delimiters.find(line[start - 1]) == std::string_view::npos)
                    start = 0;
            }
            out.append(line.substr(0, start));
            out += "[path redacted]";
        } else {
            out.append(line);
        }
        out += '\n';
        if (end == std::string_view::npos) break;
        text.remove_prefix(end + 1);
    }
    return out;
}

const char* platform() {
#if defined(_WIN32)
    return "Windows";
#elif defined(__APPLE__)
    return "macOS";
#elif defined(__linux__)
    return "Linux";
#else
    return "Unknown";
#endif
}

const char* architecture() {
#if defined(__aarch64__) || defined(_M_ARM64)
    return "ARM64";
#elif defined(__x86_64__) || defined(_M_X64)
    return "x64";
#else
    return "Unknown";
#endif
}
} // namespace

void Diagnostics::refresh() {
    reports = discoverReports();
    const auto stamp = logStamp();
    hasLog = stamp.has_value() && (!failed || stamp != beforeLog);
}

void Diagnostics::open() {
    fileTitle.clear();
    message.clear();
    currentReport.clear();
    previewingExport = false;
    refresh();
}

void Diagnostics::startSession() {
    failed = false;
    failureReport.clear();
    beforeLog = logStamp();
    beforeSession = discoverReports();
    std::sort(beforeSession.begin(), beforeSession.end());
}

void Diagnostics::showFailure() {
    failed = true;
    open();
    auto report = std::find_if(reports.begin(), reports.end(), [&](const fs::path& folder) {
        return !std::binary_search(beforeSession.begin(), beforeSession.end(), folder);
    });
    if (report != reports.end()) {
        currentReport = failureReport = *report;
        read(currentReport / "report.txt", reportName(currentReport), false);
        message = message.empty() ? "The game ended unexpectedly." : "The game ended unexpectedly. " + message;
    } else {
        failureReport.clear();
        message = "The game ended unexpectedly. No new crash report was found.";
    }
}

std::optional<Diagnostics::FileStamp> Diagnostics::logStamp() {
    const auto path = userDir() / "last_run.log";
    if (!regularFile(path)) return {};
    std::error_code ec;
    const auto modified = fs::last_write_time(path, ec);
    if (ec) return {};
    const auto bytes = fs::file_size(path, ec);
    if (ec) return {};
    return FileStamp{modified, bytes};
}

void Diagnostics::indexText(bool tail) {
    page = 0;
    lineStarts = {0};
    for (size_t next = 0; (next = text.find('\n', next)) != std::string::npos;) {
        if (++next < text.size()) lineStarts.push_back(next);
    }
    if (tail) page = (lineStarts.size() - 1) / linesPerPage;
}

void Diagnostics::read(const fs::path& path, const std::string& title, bool tail) {
    fileTitle = title;
    viewingLog = tail;
    const auto result = readText(path, tail);
    text = result.text;
    message = result.error;
    clipped = result.clipped;
    indexText(tail);
}

void Diagnostics::previewExport() {
    refresh();
    const auto report = currentReport.empty() ? failureReport : currentReport;
    fileTitle = "Bug report preview";
    message = "Review the text that will be written to your profile’s bug_reports folder.";
    previewingExport = true;
    clipped = false;
    text = "Fire Emblem: Radiant Dawn native port bug report\n";
    text += std::string("Platform: ") + platform() + " " + architecture() + "\n";
#ifdef FE10_BUILD_REVISION
    text += "Source revision: " FE10_BUILD_REVISION "\n";
#endif
    text += "Diagnostics build: " __DATE__ " " __TIME__ "\n";
    if (failed && (report.empty() || report == failureReport))
        text += "Session ended unexpectedly.\n";

    auto append = [&](const fs::path& path, const char* heading, bool tail) {
        text += "\n";
        text += heading;
        text += "\n";
        const auto result = readText(path, tail);
        if (!result.error.empty()) {
            text += result.error + "\n";
            return;
        }
        if (result.clipped) text += tail ? "[Last 256 KiB]\n" : "[First 256 KiB]\n";
        text += redactPaths(result.text);
    };

    if (hasLog && (report.empty() || report == failureReport))
        append(userDir() / "last_run.log", "Last recorded game log", true);
    else if (failed && (report.empty() || report == failureReport))
        text += "\nNo new game log was recorded for this session.\n";
    if (!report.empty() && std::find(reports.begin(), reports.end(), report) != reports.end())
        append(report / "report.txt", "Crash report", false);
    else if (failed)
        text += "\nNo new crash report was found for this session.\n";
    indexText(false);
}

void Diagnostics::exportPreview() {
    if (!previewingExport) return;
    const auto root = userDir() / "bug_reports";
    std::error_code ec;
    fs::create_directories(root, ec);
    if (!ec && fs::is_directory(fs::symlink_status(root, ec))) {
        const auto stamp = std::chrono::system_clock::now().time_since_epoch().count();
        for (int i = 0; i < 100; ++i) {
            const auto dir = root / ("Radiant-Dawn-" + std::to_string(stamp) + "-" + std::to_string(i + 1));
            if (!fs::create_directory(dir, ec)) {
                if (ec) break;
                continue;
            }
            const auto path = dir / "bug-report.txt";
            std::ofstream out(path, std::ios::binary);
            out.write(text.data(), static_cast<std::streamsize>(text.size()));
            out.close();
            if (out) {
                message = "Saved to " + fe10::mods::path_text(path);
                return;
            }
            fs::remove(path, ec);
            fs::remove(dir, ec);
            break;
        }
    }
    message = "The bug report could not be saved to your profile’s bug_reports folder.";
}

bool Diagnostics::back() {
    if (fileTitle.empty()) return false;
    open();
    return true;
}

bool Diagnostics::paged() const {
    return !fileTitle.empty() && !lineStarts.empty() && (lineStarts.size() - 1) / linesPerPage > 0;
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
    } else if (id == "diagnostics-log" && hasLog) {
        currentReport.clear();
        read(userDir() / "last_run.log", "Last recorded game log", true);
    } else if (id == "diagnostics-preview-export") {
        previewExport();
    } else if (id == "diagnostics-export") {
        exportPreview();
    } else if (id == "diagnostics-previous") {
        turnPage(-1);
    } else if (id == "diagnostics-next") {
        turnPage(1);
    } else if (id == "diagnostics-copy") {
        // Copied text usually ends up in a public issue. Apply the same redaction as the export.
        const auto shared = previewingExport ? text : redactPaths(text);
        message = SDL_SetClipboardText(shared.c_str()) ? "Copied to clipboard. Paths are redacted."
                                                       : "Could not copy to clipboard.";
    } else if (id.starts_with("diagnostics-report-")) {
        const auto first = id.data() + sizeof "diagnostics-report-" - 1;
        const auto last = id.data() + id.size();
        size_t i = 0;
        const auto parsed = std::from_chars(first, last, i);
        if (parsed.ec == std::errc{} && parsed.ptr == last && i < reports.size()) {
            currentReport = reports[i];
            read(currentReport / "report.txt", reportName(currentReport), false);
        }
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
        std::string result = managerButton("diagnostics-preview-export", "Preview bug report") +
                             managerButton("diagnostics-refresh", "Refresh");
        if (hasLog) result += managerButton("diagnostics-log", "Last recorded game log");
        if (reports.empty()) result += "<p>No crash reports found.</p>";
        for (size_t i = 0; i < reports.size(); ++i)
            result += managerButton("diagnostics-report-" + std::to_string(i), reportName(reports[i]));
        return result;
    }
    if (text.empty()) {
        return managerButton("diagnostics-preview-export", "Preview bug report") +
               (message.empty() ? "<p>This file is empty.</p>" : "");
    }
    const auto first = page * linesPerPage;
    const auto next = first + linesPerPage;
    const auto start = lineStarts[first];
    const auto end = next < lineStarts.size() ? lineStarts[next] : text.size();
    std::string result = "<div class='diagnostics-toolbar'>";
    if (page) result += managerButton("diagnostics-previous", "Previous page");
    result += "<div>Page " + std::to_string(page + 1) + " / " +
              std::to_string((lineStarts.size() - 1) / linesPerPage + 1) + "</div>";
    if (next < lineStarts.size()) result += managerButton("diagnostics-next", "Next page");
    if (previewingExport) result += managerButton("diagnostics-export", "Save bug report");
    else result += managerButton("diagnostics-preview-export", "Preview bug report") +
                   managerButton("diagnostics-copy", clipped ? "Copy excerpt" : "Copy text");
    result += "</div><div class='diagnostics-text'>" + EncodeRml(text.substr(start, end - start)) + "</div>";
    return result;
}

bool resetRecoveryGraphics() {
    for (const auto& page : pages) {
        for (const auto& option : page.options) {
            if (std::string_view(option.key).starts_with("graphics."))
                fe10_setting_set(option.key, option.choices[option.defaultIndex].value.c_str());
        }
    }
    if (fe10_settings_save()) return true;
    fe10_settings_load();
    return false;
}

} // namespace fe10::ui
