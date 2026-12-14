#pragma once

#include "fe10/mods.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <system_error>

namespace fe10::ui {
class DiscProgress {
    std::filesystem::path partial;
    std::uint64_t totalBytes = 0;

    static std::uint32_t readBe32(const unsigned char* bytes) {
        return (std::uint32_t{bytes[0]} << 24) | (std::uint32_t{bytes[1]} << 16) |
               (std::uint32_t{bytes[2]} << 8) | bytes[3];
    }

    static std::uint64_t readTotal(const std::filesystem::path& fst) {
        namespace fs = std::filesystem;
        std::error_code error;
        if (!fs::is_regular_file(fs::symlink_status(fst, error))) return 0;
        const auto size = fs::file_size(fst, error);
        if (error) return 0;

        std::ifstream input(fst, std::ios::binary);
        std::array<unsigned char, 12> entry;
        const auto readEntry = [&] {
            return static_cast<bool>(input.read(reinterpret_cast<char*>(entry.data()), entry.size()));
        };
        if (!readEntry() || entry[0] != 1) return 0;
        const auto count = readBe32(entry.data() + 8);
        if (count < 2 || count > size / entry.size()) return 0;

        std::uint64_t total = 0;
        for (std::uint32_t i = 1; i < count; ++i) {
            if (!readEntry() || entry[0] > 1) return 0;
            if (entry[0] == 0) total += readBe32(entry.data() + 8);
        }
        return total;
    }

public:
    explicit DiscProgress(const std::filesystem::path& path = std::filesystem::path(fe10_user_dir()) / "game.partial")
        : partial(path) {}

    // Called off the UI thread. A negative value means the byte total is unavailable.
    int sample() {
        namespace fs = std::filesystem;
        std::error_code error;
        if (!fs::is_directory(fs::symlink_status(partial, error))) return -1;

        const auto files = partial / "files";
        // dtk writes sys/fst.bin before creating files/ and extracting its entries.
        if (!fs::is_directory(fs::symlink_status(files, error))) return -1;
        if (totalBytes == 0) {
            const auto sys = partial / "sys";
            if (!fs::is_directory(fs::symlink_status(sys, error))) return -1;
            totalBytes = readTotal(sys / "fst.bin");
            if (totalBytes == 0) return -1;
        }

        std::uint64_t written = 0;
        fs::recursive_directory_iterator file(files, error), end;
        if (error) return -1;
        for (; file != end; file.increment(error)) {
            const auto status = file->symlink_status(error);
            if (error) return -1;
            if (!fs::is_regular_file(status)) continue;
            const auto size = file->file_size(error);
            if (error) return -1;
            if (size >= totalBytes - written) return 99;
            written += size;
        }
        if (error) return -1;
        const auto percent = 100.0 * static_cast<double>(written) / static_cast<double>(totalBytes);
        return std::min(99, static_cast<int>(percent));
    }
};
} // namespace fe10::ui
