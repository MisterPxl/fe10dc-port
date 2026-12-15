#pragma once

#include "fe10/mods.h"

#include <cstdint>
#include <filesystem>
#include <optional>
#include <vector>

namespace fe10::ui {

struct DiscBytes {
    std::uint64_t done = 0;
    std::uint64_t total = 0; // Zero while the file table is unavailable.
};

// Measures a dtk extraction from the file table it writes first. dtk extracts
// files one after another in file table order, so finished files are counted
// once and each sample only looks at the file being written.
class DiscProgress {
    struct Entry {
        std::filesystem::path path; // Empty when the name is not plain ASCII.
        std::uint64_t size;
    };

    std::filesystem::path partial;
    std::vector<Entry> entries;
    std::size_t next = 0;
    std::uint64_t done = 0, total = 0;

    bool load();
    std::optional<std::uint64_t> size(const Entry& entry) const;

public:
    explicit DiscProgress(const std::filesystem::path& path = std::filesystem::path(fe10_user_dir()) / "game.partial")
        : partial(path) {}

    // Called off the UI thread.
    DiscBytes sample();
};

} // namespace fe10::ui
