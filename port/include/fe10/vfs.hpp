// Virtual file system over the disc (dvd_rvl.cpp, docs/port/VFS.md).
//
// Every file the game opens through the DVD API, and every stream the sound engine opens,
// resolves in this order:
//   1. an in-memory buffer registered with add_buffer()
//   2. the file of the highest-priority enabled mod that ships <mod>/files/<disc path>
//   3. the file of the extracted disc
// A path that is not in the disc's FST is a new ("virtual") file: mods and buffers can add
// files the original disc does not have.
#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace fe10::vfs {

using Bytes = std::shared_ptr<const std::vector<uint8_t>>;

// Where the current data of a disc path comes from. `memory` is set for a buffer overlay;
// otherwise `host` is the path of the file to read (a mod's file or the disc's).
struct Source {
    std::string host;
    Bytes memory;
    uint32_t length = 0;
    bool fromMod = false;
};

// A disc path without leading, trailing or repeated '/', and with a backslash as '/'.
inline std::string normalize(std::string_view path) {
    std::string out;
    out.reserve(path.size());
    for (char c : path) {
        if (c == '\\') c = '/';
        if (c == '/' && (out.empty() || out.back() == '/')) continue;
        out += c;
    }
    while (!out.empty() && out.back() == '/') out.pop_back();
    return out;
}

// Lookup key of a disc path: normalize() with ASCII letters in lower case. Disc paths compare
// case-insensitively for ASCII letters, as on the console.
inline std::string key(std::string_view path) {
    std::string out = normalize(path);
    for (char& c : out)
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    return out;
}

// The functions below take disc paths ("Scripts/C0101.cmb", with or without a leading '/')
// with UTF-8 names, the form used in the extracted disc folder and in mod packages. They may
// be called from any thread once the game has called DVDInit.

// False when the path names no file (a directory is not a file).
bool resolve(const std::string& path, Source& out);
bool exists(const std::string& path);
// Current data of the file, after buffers and mods.
bool read(const std::string& path, std::vector<uint8_t>& out);
// Data of the disc's own file, ignoring buffers and mods. False for a file the disc lacks.
bool read_original(const std::string& path, std::vector<uint8_t>& out);
// Replaces the data of a file, or adds a new file when the disc has none at this path. Files
// the game has already loaded keep their old data until the game opens them again. False when
// the path is empty, names a directory or the table of new files is full.
bool add_buffer(const std::string& path, std::vector<uint8_t>&& bytes);
// Removes a buffer: the file returns to its mod or disc data, and a file that only existed
// as a buffer disappears. False when the path has no buffer.
bool remove_buffer(const std::string& path);
// Shows every file of the folder `from` under the same name in `to` as well, except those that `to` already has.
// Nothing is copied. Buffers and mods of the moment count. Call it at load, before the game's threads read files.
// Returns the number of files.
int link_folder(const std::string& from, const std::string& to);

} // namespace fe10::vfs
