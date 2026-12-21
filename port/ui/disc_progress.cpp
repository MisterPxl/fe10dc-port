#include "disc_progress.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace fe10::ui {
namespace fs = std::filesystem;
namespace {

std::uint32_t readBe32(const unsigned char* bytes) {
    return (std::uint32_t{bytes[0]} << 24) | (std::uint32_t{bytes[1]} << 16) |
           (std::uint32_t{bytes[2]} << 8) | bytes[3];
}

// Names outside printable ASCII depend on how dtk converts them. Such files are
// counted once a later file appears instead.
bool plain(const std::string& name) {
    if (name.empty() || name == "." || name == "..") return false;
    return std::all_of(name.begin(), name.end(), [](char c) {
        return c >= 0x20 && c < 0x7f && c != '/' && c != '\\' && c != ':';
    });
}

// A missing file is followed by this many entries at most before giving up.
// RFEE01 has runs of 25 files under one Shift JIS folder name.
constexpr std::size_t kLookahead = 64;

} // namespace

bool DiscProgress::load() {
    std::error_code error;
    const auto fst = partial / "sys" / "fst.bin";
    if (!fs::is_regular_file(fs::symlink_status(fst, error))) return false;
    std::ifstream input(fst, std::ios::binary);
    const std::vector<unsigned char> data{std::istreambuf_iterator<char>(input), {}};
    if (data.size() < 12 || data[0] != 1) return false;
    const std::uint64_t count = readBe32(data.data() + 8);
    const std::uint64_t names = count * 12;
    if (count < 2 || names > data.size()) return false;

    const auto name = [&](std::uint32_t offset, std::string& out) {
        const auto start = names + offset;
        if (start >= data.size()) return false;
        const auto begin = data.begin() + static_cast<std::ptrdiff_t>(start);
        const auto end = std::find(begin, data.end(), 0);
        if (end == data.end()) return false;
        out.assign(begin, end);
        return true;
    };

    struct Folder {
        std::uint64_t end;
        fs::path path; // Empty when the folder name is not plain ASCII.
    };
    std::vector<Folder> folders{{count, fs::path(".")}};
    std::vector<Entry> list;
    std::uint64_t bytes = 0;
    std::string text;
    for (std::uint64_t i = 1; i < count; ++i) {
        while (folders.size() > 1 && i >= folders.back().end) folders.pop_back();
        const auto* entry = data.data() + i * 12;
        if (entry[0] > 1 || !name(readBe32(entry) & 0xFFFFFF, text)) return false;
        const auto& parent = folders.back().path;
        fs::path path = parent.empty() || !plain(text) ? fs::path() : parent / text;
        const std::uint64_t value = readBe32(entry + 8);
        if (entry[0] == 1) {
            if (value <= i || value > folders.back().end) return false;
            folders.push_back({value, std::move(path)});
        } else {
            list.push_back({std::move(path), value});
            bytes += value;
        }
    }
    if (!bytes) return false;
    entries = std::move(list);
    total = bytes;
    return true;
}

std::optional<std::uint64_t> DiscProgress::size(const Entry& entry) const {
    if (entry.path.empty()) return std::nullopt;
    const auto path = partial / "files" / entry.path;
#ifdef _WIN32
    // Directory listings keep the size NTFS had when the writer opened the file.
    // An open handle reports what has been written so far.
    const HANDLE file = CreateFileW(path.c_str(), FILE_READ_ATTRIBUTES,
                                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                    OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return std::nullopt;
    LARGE_INTEGER bytes{};
    const bool read = GetFileSizeEx(file, &bytes) && bytes.QuadPart >= 0;
    CloseHandle(file);
    if (!read) return std::nullopt;
    return static_cast<std::uint64_t>(bytes.QuadPart);
#else
    std::error_code error;
    const auto bytes = fs::file_size(path, error);
    if (error) return std::nullopt;
    return bytes;
#endif
}

DiscBytes DiscProgress::sample() {
    std::error_code error;
    if (!fs::is_directory(fs::symlink_status(partial, error))) return {};
    // dtk writes sys/fst.bin before creating files/ and extracting its entries.
    if (!fs::is_directory(fs::symlink_status(partial / "files", error))) return {};
    if (!total && !load()) return {};

    while (next < entries.size()) {
        const auto& entry = entries[next];
        if (const auto bytes = size(entry)) {
            if (*bytes < entry.size) return {done + *bytes, total};
            done += entry.size;
            ++next;
            continue;
        }
        // Not written yet, or not visible under this name. A later file proves
        // that dtk has finished every file before it.
        const auto limit = std::min(entries.size(), next + 1 + kLookahead);
        std::size_t later = next + 1;
        while (later < limit && !size(entries[later])) ++later;
        if (later == limit) break;
        for (; next < later; ++next) done += entries[next].size;
    }
    return {done, total};
}

void ExtractionBar::update(DiscBytes bytes, std::uint64_t nowNs, bool reduceMotion) {
    const double elapsed = ticks ? double(nowNs - ticks) / 1e9 : 0.;
    ticks = nowNs;
    latest = bytes;
    if (bytes.total) target = std::max(target, std::min(1., double(bytes.done) / double(bytes.total)));
    if (reduceMotion) shown = target;
    else shown += (target - shown) * (1. - std::exp(-std::min(elapsed, .25) / .18));
    if (target - shown < 1e-4) shown = target;
}

void ExtractionBar::complete() {
    shown = target = 1.;
    latest.done = latest.total;
    completed = true;
}

std::string ExtractionBar::markup() const {
    if (completed) return "Game files ready.";
    if (!latest.total) return "Reading your disc...<br/>This may take a few minutes.";
    if (latest.done >= latest.total) return "Checking the extracted files...";
    char text[160];
    std::snprintf(text, sizeof(text), "Extracting game files · %d%%<br/>%.1f of %.1f GB",
                  int(shown * 100.), shown * double(latest.total) / 1e9, latest.total / 1e9);
    return text;
}

} // namespace fe10::ui
