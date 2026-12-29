#include "pack.hpp"
#include "recipe.hpp"

#include "fe10/vfs.hpp"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <set>
#include <unordered_map>

namespace fe10::editor::rd {
namespace {
namespace fs = std::filesystem;
constexpr size_t run = 64;

bool read_bytes(const fs::path& path, Bytes& out) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    out.assign(std::istreambuf_iterator<char>(in), {});
    return !in.bad();
}

Bytes unpacked(const Bytes& file) {
    Bytes raw;
    return lz10_read(file, raw) ? raw : file;
}

// Whether both hold the same 64 bytes in a row. Padding and tables of zeros do not count.
bool shared_run(const Bytes& ours, const Bytes& disc) {
    if (ours.size() < run || disc.size() < run/2) return false;
    auto telling = [](const uint8_t* at) { return std::set<uint8_t>(at, at + run/2).size() >= 12; };
    // A common run of 64 bytes covers a whole block of 32 that starts at a multiple of 32.
    constexpr uint64_t base = 0x100000001b3;
    uint64_t top = 1;
    for (size_t i = 1; i < run/2; ++i) top *= base;
    auto hash = [](const uint8_t* at) {
        uint64_t h = 0;
        for (size_t i = 0; i < run/2; ++i) h = h*base + at[i] + 1;
        return h;
    };
    std::unordered_map<uint64_t, size_t> blocks;
    for (size_t at = 0; at + run/2 <= disc.size(); at += run/2)
        if (telling(&disc[at])) blocks.emplace(hash(&disc[at]), at);
    uint64_t h = hash(ours.data());
    for (size_t at = 0;; ++at) {
        auto found = blocks.find(h);
        if (found != blocks.end()) {
            size_t a = at, b = found->second, length = 0;
            while (a && b && ours[a-1] == disc[b-1]) --a, --b;
            while (a + length < ours.size() && b + length < disc.size() && ours[a+length] == disc[b+length]) ++length;
            if (length >= run) return true;
        }
        if (at + run/2 >= ours.size()) return false;
        h = (h - (ours[at] + 1)*top)*base + ours[at + run/2] + 1;
    }
}
} // namespace

Disc disc_folder(const fs::path& files) {
    return [files](const string& path, Bytes& out) { return read_bytes(files / fs::u8path(path), out); };
}

Disc art_of(const fe10::campaign::Package& package) {
    return [&package](const string& path, Bytes& out) {
        auto found = package.files.find("art/" + path);
        if (found == package.files.end()) return false;
        out.assign(found->second.begin(), found->second.end());
        return true;
    };
}

string copied_from_disc(const fe10::campaign::Package& package, const fs::path& disc_files) {
    if (package.project.overlays.empty()) return {};
    std::map<string, fs::path> names;
    std::multimap<uintmax_t, fs::path> sizes;
    std::error_code ec;
    for (fs::recursive_directory_iterator it(disc_files, ec), end; !ec && it != end; it.increment(ec)) {
        if (!it->is_regular_file(ec)) continue;
        const auto name = it->path().lexically_relative(disc_files).generic_u8string();
        names.emplace(vfs::key(string(name.begin(), name.end())), it->path());
        sizes.emplace(it->file_size(ec), it->path());
    }
    if (ec || names.empty()) return "Cannot read the files of your disc.";
    for (const auto& overlay : package.project.overlays) {
        const auto& text = package.files.at("files/" + overlay);
        const Bytes ours(text.begin(), text.end());
        Bytes theirs;
        auto same = sizes.equal_range(ours.size());
        for (auto it = same.first; it != same.second && ours.size() >= 32; ++it) {
            if (!read_bytes(it->second, theirs)) return "Cannot read the files of your disc.";
            if (ours == theirs) {
                const auto name = it->second.lexically_relative(disc_files).generic_u8string();
                return "files/" + overlay + ": this is " + string(name.begin(), name.end()) +
                       " of the disc. A package cannot hold it.";
            }
        }
        auto replaced = names.find(vfs::key(overlay));
        if (replaced == names.end()) continue;
        if (!read_bytes(replaced->second, theirs)) return "Cannot read the files of your disc.";
        if (shared_run(unpacked(ours), unpacked(theirs)))
            return "files/" + overlay + ": still holds parts of the disc file it replaces. A package cannot hold it.";
    }
    return {};
}

// The recipes of battle models are made from the disc's: they may name its parts, not hold them.
string copied_models(const fe10::campaign::Package& package, const fs::path& disc_files) {
    const auto disc = disc_folder(disc_files), art = art_of(package);
    std::set<string> seen;
    for (auto& c : package.project.characters) {
        Bytes file;
        Recipe recipe;
        RecipeParts parts;
        if (c.model.empty() || !seen.insert(c.model).second) continue;
        if (!art(c.model, file) || !recipe_read(file, recipe) || !recipe_parts(recipe, disc, parts)) return "art/" + c.model + ": cannot be read.";
        parts.drawn.push_back(std::move(parts.own));
        for (auto& ours : parts.drawn) for (auto& theirs : parts.disc)
            if (shared_run(ours, theirs)) return "art/" + c.model + ": holds parts of a model of the disc as they are. A package cannot hold it.";
    }
    return {};
}

string check_package(const fe10::campaign::Package& package, const fs::path& disc_files) {
    Built built;
    if (auto why = build(package.project, disc_folder(disc_files), art_of(package), built); !why.empty()) return why;
    if (!built.notes.empty()) return built.notes[0];
    std::set<string> made;
    for (auto& [name, bytes] : built.files) made.insert(vfs::key(name));
    for (auto& overlay : package.project.overlays)
        if (made.count(vfs::key(overlay)))
            return "files/" + overlay + ": the game builds this file from the campaign. Remove it from the overlays.";
    if (auto why = copied_models(package, disc_files); !why.empty()) return why;
    return copied_from_disc(package, disc_files);
}

} // namespace fe10::editor::rd
