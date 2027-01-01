/* links.h: walking the player's folders along links without going round in circles.
   Linked folders count (a pack may be linked into the mods folder), but each target only once and
   never back up to a folder that is being read (the same rule as port/aurora-patches/0022). */
#pragma once
#include <algorithm>
#include <filesystem>
#include <vector>

struct LinkGuard {
    std::vector<std::filesystem::path> followed;
    /* true: a linked folder that must not be entered */
    bool skip(const std::filesystem::directory_entry& e) {
        namespace fs = std::filesystem;
        std::error_code ec;
        if (!e.is_symlink(ec) || !e.is_directory(ec)) return false;
        const fs::path to = fs::canonical(e.path(), ec);
        if (ec) return true;
        const fs::path in = fs::canonical(e.path().parent_path(), ec);
        if (ec || std::mismatch(to.begin(), to.end(), in.begin(), in.end()).first == to.end() ||
            std::find(followed.begin(), followed.end(), to) != followed.end())
            return true;
        followed.push_back(to);
        return false;
    }
};
