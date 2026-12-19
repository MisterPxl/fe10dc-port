#include "mod_install.hpp"

#include "package.hpp"
#include "fe10/json.hpp"
#include "fe10/mod_catalog.hpp"
#include "fe10/mods.h"

#include <zlib.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string_view>
#include <unordered_set>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#elif defined(__APPLE__)
#include <stdio.h>
#else
#include <fcntl.h>
#include <sys/syscall.h>
#include <unistd.h>
#endif

namespace fe10::ui {
namespace {
namespace fs = std::filesystem;

// Stream the contents of ordinary single-volume ZIPs. Bound expansion and
// path depth before creating files, including implicit parent directories.
constexpr uint64_t kMaxExpandedBytes = 32ull << 30;
constexpr size_t kMaxPathDepth = 64;
constexpr size_t kMaxEntries = 100000;
constexpr size_t kBufferSize = 64 * 1024;

std::string utf8(const fs::path& path) {
    auto bytes = path.u8string();
    return {bytes.begin(), bytes.end()};
}

fs::path fromUtf8(std::string_view text) {
    return fs::path(std::u8string(text.begin(), text.end()));
}

std::string lowerAscii(std::string_view text) {
    std::string result(text);
    for (char& ch : result)
        if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    return result;
}

bool validUtf8(std::string_view text) {
    unsigned tails = 0;
    unsigned low = 0x80, high = 0xbf;
    for (unsigned char ch : text) {
        if (tails != 0) {
            if (ch < low || ch > high) return false;
            --tails;
            low = 0x80;
            high = 0xbf;
        } else if (ch >= 0xc2 && ch <= 0xf4) {
            tails = ch >= 0xf0 ? 3 : ch >= 0xe0 ? 2 : 1;
            if (ch == 0xe0) low = 0xa0;
            if (ch == 0xed) high = 0x9f;
            if (ch == 0xf0) low = 0x90;
            if (ch == 0xf4) high = 0x8f;
        } else if (ch >= 0x80) {
            return false;
        }
    }
    return tails == 0;
}

bool portableComponent(std::string_view name) {
    if (name.empty() || name.size() > 255 || name == "." || name == ".." ||
        name.back() == '.' || name.back() == ' ' || !validUtf8(name)) return false;
    for (unsigned char ch : name)
        if (ch < 32 || ch == 127 || std::string_view(R"(/\:<>"|?*)").find(ch) != std::string_view::npos)
            return false;
    auto stem = lowerAscii(name.substr(0, name.find('.')));
    while (!stem.empty() && stem.back() == ' ') stem.pop_back();
    if (stem == "con" || stem == "prn" || stem == "aux" || stem == "nul" ||
        stem == "conin$" || stem == "conout$") return false;
    if (stem.starts_with("com") || stem.starts_with("lpt")) {
        auto number = std::string_view(stem).substr(3);
        if ((number.size() == 1 && number[0] >= '0' && number[0] <= '9') ||
            number == "\xc2\xb9" || number == "\xc2\xb2" || number == "\xc2\xb3") return false;
    }
    return true;
}

bool isLink(const fs::path& path, fs::file_status status) {
#ifdef _WIN32
    const auto attributes = GetFileAttributesW(path.c_str());
    return fs::is_symlink(status) ||
           (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_REPARSE_POINT));
#else
    (void)path;
    return fs::is_symlink(status);
#endif
}

bool publish(const fs::path& source, const fs::path& target) {
#ifdef _WIN32
    return MoveFileExW(source.c_str(), target.c_str(), 0) != 0;
#elif defined(__APPLE__)
    return renamex_np(source.c_str(), target.c_str(), RENAME_EXCL) == 0;
#else
    constexpr unsigned noReplace = 1; // RENAME_NOREPLACE
    return syscall(SYS_renameat2, AT_FDCWD, source.c_str(), AT_FDCWD, target.c_str(), noReplace) == 0;
#endif
}

struct Stage {
    fs::path path;
    ~Stage() {
        std::error_code ec;
        if (!path.empty()) fs::remove_all(path, ec);
    }
};

bool makeStage(const fs::path& mods, Stage& stage) {
    static std::atomic<unsigned> sequence{0};
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    for (unsigned i = 0; i < 16; ++i) {
        const auto candidate = mods / (".installing-" + std::to_string(stamp) + "-" +
                                       std::to_string(sequence.fetch_add(1)));
        std::error_code ec;
        if (fs::create_directory(candidate, ec)) {
            stage.path = candidate;
            return true;
        }
        if (ec && ec != std::errc::file_exists) return false;
    }
    return false;
}

bool copyFile(const fs::path& from, const fs::path& to, uint64_t remaining) {
    std::ifstream input(from, std::ios::binary);
    std::ofstream output(to, std::ios::binary);
    if (!input || !output) return false;
    std::array<char, kBufferSize> buffer;
    while (remaining != 0) {
        const auto count = std::min<uint64_t>(remaining, buffer.size());
        if (!input.read(buffer.data(), count) || !output.write(buffer.data(), count)) return false;
        remaining -= count;
    }
    if (input.peek() != std::char_traits<char>::eof() || input.bad()) return false;
    output.close();
    return bool(output);
}

std::string copyFolder(const fs::path& source, const fs::path& target) {
    std::error_code ec;
    fs::recursive_directory_iterator item(source, ec), end;
    uint64_t total = 0;
    size_t entries = 0;
    for (; !ec && item != end; item.increment(ec)) {
        const auto& from = item->path();
        const auto name = utf8(from.filename());
        if (!portableComponent(name)) return "The mod folder contains an invalid file name.";
        if (++entries > kMaxEntries || item.depth() >= int(kMaxPathDepth))
            return "The mod folder has too many files or nested folders.";

        const auto status = item->symlink_status(ec);
        if (ec) break;
        if (isLink(from, status) || (!fs::is_regular_file(status) && !fs::is_directory(status)))
            return "The mod folder contains a link or special file.";
        const auto to = target / from.lexically_relative(source);
        if (fs::is_directory(status)) {
            if (!fs::create_directory(to, ec)) return "Could not create a folder for the mod.";
            continue;
        }
        const auto size = item->file_size(ec);
        if (ec) break;
        if (size > kMaxExpandedBytes - total) return "The mod folder is too large to install.";
        total += size;
        if (fs::exists(to, ec) || ec || !copyFile(from, to, size))
            return "Could not copy a mod file into the mods folder.";
    }
    return ec ? "Could not read the mod folder." : "";
}

// ZIP fields are unaligned little-endian integers.
uint16_t le16(const unsigned char* field) {
    return uint16_t(field[0] | (unsigned(field[1]) << 8));
}

uint32_t le32(const unsigned char* field) {
    return le16(field) | (uint32_t(le16(field + 2)) << 16);
}

struct ZipDirectory {
    uint64_t start;
    uint64_t end;
    unsigned entries;
};

bool readDirectory(std::ifstream& zip, ZipDirectory& directory) {
    zip.seekg(0, std::ios::end);
    auto size = zip.tellg();
    if (size < 22) return false;
    // The end record is followed only by a comment of at most 65535 bytes.
    auto tailSize = std::min<std::streamoff>(size, 22 + 65535);
    const uint64_t tailStart = size - tailSize;
    std::vector<unsigned char> tail(tailSize);
    zip.seekg(tailStart);
    if (!zip.read(reinterpret_cast<char*>(tail.data()), tailSize)) return false;
    for (size_t cursor = tail.size() - 21; cursor-- > 0;) {
        const auto* record = tail.data() + cursor;
        if (le32(record) != 0x06054b50 || le16(record + 20) != tail.size() - cursor - 22)
            continue;
        const auto entries = le16(record + 10);
        const uint64_t start = le32(record + 16);
        const uint64_t end = start + le32(record + 12);
        if (le16(record + 4) != 0 || le16(record + 6) != 0 || le16(record + 8) != entries ||
            entries == 0xffff || end != tailStart + cursor || entries * 46ull > end - start)
            return false;
        directory = {start, end, entries};
        return true;
    }
    return false;
}

bool zipPath(std::string_view name, fs::path& path) {
    if (name.empty() || name.size() > 4096) return false;
    size_t depth = 0;
    while (!name.empty()) {
        auto slash = name.find('/');
        auto component = name.substr(0, slash);
        if (!portableComponent(component) || ++depth > kMaxPathDepth) return false;
        path /= fromUtf8(component);
        if (slash == std::string_view::npos) break;
        name.remove_prefix(slash + 1);
    }
    return true;
}

struct Inflate {
    z_stream stream{};
    bool initialized;
    explicit Inflate(bool deflate) : initialized(deflate && inflateInit2(&stream, -MAX_WBITS) == Z_OK) {}
    ~Inflate() {
        if (initialized) inflateEnd(&stream);
    }
};

bool extractData(std::ifstream& zip, std::ostream* output, bool deflate, uint32_t compressed,
                 uint32_t expanded, uint32_t expectedCrc) {
    Inflate inflater(deflate);
    if (deflate ? !inflater.initialized : compressed != expanded) return false;

    std::array<unsigned char, kBufferSize> input, unpacked;
    auto& stream = inflater.stream;
    uint32_t crc = 0;
    auto write = [&](const unsigned char* bytes, size_t count) {
        if (count > expanded) return false;
        expanded -= count;
        crc = crc32(crc, bytes, static_cast<uInt>(count));
        return count == 0 || (output && output->write(reinterpret_cast<const char*>(bytes), count));
    };

    do {
        const auto chunk = std::min<size_t>(compressed, input.size());
        if (!zip.read(reinterpret_cast<char*>(input.data()), chunk)) return false;
        compressed -= chunk;
        if (!deflate) {
            if (!write(input.data(), chunk)) return false;
            continue;
        }
        stream.next_in = input.data();
        stream.avail_in = static_cast<uInt>(chunk);
        do {
            stream.next_out = unpacked.data();
            stream.avail_out = static_cast<uInt>(unpacked.size());
            const int result = inflate(&stream, Z_NO_FLUSH);
            if ((result != Z_OK && result != Z_STREAM_END) ||
                !write(unpacked.data(), unpacked.size() - stream.avail_out)) return false;
            if (result == Z_STREAM_END)
                return compressed == 0 && stream.avail_in == 0 && expanded == 0 &&
                       crc == expectedCrc;
            if (stream.avail_in == 0 && compressed != 0) break;
        } while (stream.avail_in != 0 || stream.avail_out == 0);
    } while (compressed != 0);

    return !deflate && expanded == 0 && crc == expectedCrc;
}

std::string unpackZip(const fs::path& source, const fs::path& target) {
    std::ifstream zip(source, std::ios::binary);
    ZipDirectory directory{};
    if (!readDirectory(zip, directory))
        return "Choose a readable, single-volume ZIP archive under 4 GiB.";

    std::unordered_set<std::string> paths;
    uint64_t total = 0, cursor = directory.start;
    constexpr const char* invalid = "The ZIP contains a damaged or unsupported entry.";
    for (unsigned i = 0; i < directory.entries; ++i) {
        std::array<unsigned char, 46> entry;
        if (directory.end - cursor < entry.size()) return invalid;
        zip.seekg(cursor);
        if (!zip.read(reinterpret_cast<char*>(entry.data()), entry.size()) ||
            le32(entry.data()) != 0x02014b50) return invalid;
        const auto flags = le16(entry.data() + 8);
        const auto method = le16(entry.data() + 10);
        const auto crc = le32(entry.data() + 16);
        const auto compressed = le32(entry.data() + 20);
        const auto expanded = le32(entry.data() + 24);
        const auto nameSize = le16(entry.data() + 28);
        const auto attributes = le32(entry.data() + 38);
        const uint64_t offset = le32(entry.data() + 42);
        cursor += entry.size() + nameSize + le16(entry.data() + 30) + le16(entry.data() + 32);
        if (cursor > directory.end || le16(entry.data() + 34) != 0 || compressed == 0xffffffff ||
            expanded == 0xffffffff || (flags & ~0x080e) || (method != 0 && method != 8) ||
            nameSize == 0 || nameSize > 4096 || offset + 30 > directory.start) return invalid;

        std::string name(nameSize, '\0');
        if (!zip.read(name.data(), nameSize)) return invalid;
        const auto unixType = (attributes >> 16) & 0170000;
        const bool folder = name.back() == '/' || (attributes & 0x10) || unixType == 0040000;
        if ((attributes & 0x08) || (unixType != 0 && unixType != (folder ? 0040000u : 0100000u)))
            return "The ZIP contains a link or special file.";
        if (folder && expanded != 0) return invalid;
        if (expanded > kMaxExpandedBytes - total) return "The expanded ZIP is too large to install.";
        total += expanded;

        fs::path relative;
        if (!zipPath(name, relative) || !paths.insert(lowerAscii(utf8(relative))).second)
            return "The ZIP contains an invalid or repeated file path.";

        // Match the local name and encoding to the validated central record.
        std::array<unsigned char, 30> local;
        zip.seekg(offset);
        if (!zip.read(reinterpret_cast<char*>(local.data()), local.size()) ||
            le32(local.data()) != 0x04034b50 || le16(local.data() + 6) != flags ||
            le16(local.data() + 8) != method || le16(local.data() + 26) != nameSize ||
            (!(flags & 8) && (le32(local.data() + 14) != crc ||
                            le32(local.data() + 18) != compressed ||
                            le32(local.data() + 22) != expanded))) return invalid;
        const uint64_t data = offset + local.size() + nameSize + le16(local.data() + 28);
        std::string localName(nameSize, '\0');
        if (data + compressed > directory.start || !zip.read(localName.data(), nameSize) ||
            name != localName) return invalid;
        zip.seekg(data);

        const auto out = target / relative;
        std::error_code ec;
        fs::create_directories(folder ? out : out.parent_path(), ec);
        if (ec) return "Could not create a folder for the mod.";
        if (folder) {
            if (!extractData(zip, nullptr, method == 8, compressed, expanded, crc)) return invalid;
            continue;
        }
        if (fs::exists(out, ec) || ec) return "The ZIP contains a conflicting file path.";
        std::ofstream file(out, std::ios::binary);
        if (!file) return "Could not create a file for the mod.";
        if (!extractData(zip, &file, method == 8, compressed, expanded, crc))
            return file ? invalid : "Could not write a file for the mod.";
        file.close();
        if (!file) return "Could not write a file for the mod.";
    }
    return cursor == directory.end ? "" : invalid;
}

fs::path findPackage(fs::path root) {
    for (;;) {
        std::error_code ec;
        if (fs::is_regular_file(root / "mod.json", ec) || fs::is_regular_file(root / "mod.ini", ec) ||
            fs::is_regular_file(root / "campaign.json", ec)) return root;
        fs::path child;
        fs::directory_iterator item(root, ec), end;
        for (; !ec && item != end; item.increment(ec)) {
            const auto name = utf8(item->path().filename());
            if (name.starts_with('.') || name == "__MACOSX" || !item->is_directory(ec)) continue;
            if (!child.empty()) return {};
            child = item->path();
        }
        if (ec || child.empty()) return {};
        root = child;
    }
}

std::string_view trim(std::string_view text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string_view::npos) return {};
    return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}

bool validManifest(const fs::path& path) {
    std::ifstream ini(path, std::ios::binary);
    // Reject very long lines and NUL bytes, then check each variant folder name.
    std::array<char, 512> line;
    while (ini.getline(line.data(), line.size())) {
        const size_t size = ini.gcount() - !ini.eof();
        auto text = trim(std::string_view(line.data(), size));
        if (text.find('\0') != std::string_view::npos) return false;
        const auto equal = text.find('=');
        if (equal == std::string_view::npos || trim(text.substr(0, equal)) != "variants") continue;
        auto list = trim(text.substr(equal + 1));
        while (!list.empty()) {
            const auto comma = list.find(',');
            if (!portableComponent(trim(list.substr(0, comma)))) return false;
            if (comma == std::string_view::npos) break;
            list.remove_prefix(comma + 1);
        }
    }
    return ini.eof() && !ini.bad();
}

constexpr uintmax_t kMaxJsonManifestBytes = 1 << 20;

// An array whose items are each a string or an object with a string "id".
bool validReferenceList(const json::Value& list) {
    if (!list.is_array()) return false;
    for (const auto& item : list.array) {
        if (item.is_string()) continue;
        const auto* id = item.find("id");
        if (!item.is_object() || !id || !id->is_string()) return false;
    }
    return true;
}

bool validJsonManifest(const fs::path& path) {
    std::error_code ec;
    const auto size = fs::file_size(path, ec);
    if (ec || size > kMaxJsonManifestBytes) return false;
    std::ifstream file(path, std::ios::binary);
    const std::string text{std::istreambuf_iterator<char>(file), {}};
    if (file.bad() || text.size() != size) return false;
    const auto manifest = json::parse(text);
    if (!manifest || !manifest->is_object()) return false;

    if (const auto* id = manifest->find("id"); id && (!id->is_string() || !mods::valid_package_id(id->string)))
        return false;
    for (const char* key : {"name", "version", "author", "description", "min_port_version", "update_url"})
        if (const auto* value = manifest->find(key); value && !value->is_string()) return false;
    if (const auto* value = manifest->find("default"); value && !value->is_bool()) return false;
    if (const auto* value = manifest->find("priority");
        value && (!value->is_number() || value->number != std::floor(value->number))) return false;
    for (const char* key : {"dependencies", "conflicts"})
        if (const auto* value = manifest->find(key); value && !validReferenceList(*value)) return false;
    if (const auto* variants = manifest->find("variants")) {
        if (!variants->is_array()) return false;
        for (const auto& item : variants->array) {
            if (item.is_string()) {
                if (!portableComponent(item.string)) return false;
                continue;
            }
            const auto* folder = item.find("folder");
            const auto* label = item.find("label");
            if (!item.is_object() || !folder || !folder->is_string() || !portableComponent(folder->string) ||
                (label && !label->is_string())) return false;
        }
    }
    std::vector<mods::Manifest::Setting> settings;
    if (!mods::parse_settings(manifest->find("settings"), true, settings)) return false;
    mods::Panel panel;
    if (!mods::parse_panel(manifest->find("panel"), settings, true, panel, nullptr)) return false;
    return true;
}

std::string modId(const fs::path& package, const fs::path& source, bool zipped) {
    auto id = utf8(package.empty() ? (zipped ? source.stem() : source.filename()) : package.filename());
    for (char& ch : id) {
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
              (ch >= '0' && ch <= '9') || ch == '-' || ch == '_' || ch == '.'))
            ch = '-';
    }
    const auto start = id.find_first_not_of(".-");
    if (start == std::string::npos) return "imported-mod";
    id = id.substr(start, 128);
    while (id.back() == '.') id.pop_back();
    return portableComponent(id) ? id : "mod-" + id;
}

} // namespace

namespace {
std::string install(const std::string& utf8Path, bool replace, ModInstall& result);
std::string place(const fs::path& package, Stage& stage, const fs::path& destination, const std::string& name,
                  const std::string& kind, bool replace, ModInstall& result);
}

ModInstall installModPackage(const std::string& utf8Path, bool replace) {
    ModInstall result;
    result.error = install(utf8Path, replace, result);
    return result;
}

std::string installMod(const std::string& utf8Path) {
    return installModPackage(utf8Path, false).error;
}

namespace {
std::string install(const std::string& utf8Path, bool replace, ModInstall& result) {
    if (utf8Path.empty() || utf8Path.find('\0') != std::string::npos || !validUtf8(utf8Path))
        return "Choose a mod folder or ZIP file.";

    auto source = fromUtf8(utf8Path);
    while (source.filename().empty() && source.has_relative_path()) source = source.parent_path();
    std::error_code ec;
    const auto status = fs::symlink_status(source, ec);
    if (ec || isLink(source, status)) return "Choose an accessible mod folder or ZIP file.";

    const bool folder = fs::is_directory(status);
    if (!folder && (!fs::is_regular_file(status) || lowerAscii(utf8(source.extension())) != ".zip"))
        return "Choose a mod folder or ZIP file.";

    // fe10_mods_dir() uses the native narrow encoding, unlike UTF-8 SDL drop paths.
    const fs::path mods = fe10_mods_dir();
    fs::create_directories(mods, ec);
    if (ec) return "Could not open the mods folder.";
    if (folder) {
        // Staging must never be created inside the source being copied.
        for (auto ancestor = fs::canonical(mods, ec); !ec && !ancestor.empty();) {
            if (fs::equivalent(source, ancestor, ec)) return "Choose a folder outside the mods folder's parent paths.";
            const auto parent = ancestor.parent_path();
            if (parent == ancestor) break;
            ancestor = parent;
        }
        if (ec) return "Could not resolve the mod folder.";
    }

    Stage stage;
    if (!makeStage(mods, stage)) return "Could not prepare the mod installation.";
    auto error = folder ? copyFolder(source, stage.path) : unpackZip(source, stage.path);
    if (!error.empty()) return error;

    const auto package = findPackage(stage.path);
    if (package.empty()) return "The package must contain a mod.json, mod.ini or campaign.json file at its root.";
    // The game reads mod.json first; an accompanying mod.ini must still be sound.
    std::error_code manifestEc;
    if (!fs::exists(package / "mod.json", manifestEc) && !fs::exists(package / "mod.ini", manifestEc)) {
        result.campaign = true;
        const auto campaign = campaign::read_package(package, error);
        if (!campaign) return "This campaign cannot be installed. " + error;
        const auto& id = campaign->project.id; // checked: a portable name
        // The mods folder can be on another drive: copy, then swap inside the campaign's own folder.
        const auto home = fs::path(fe10_user_dir()) / "campaigns" / id;
        fs::create_directories(home, ec);
        Stage copy;
        if (ec || !makeStage(home, copy)) return "Could not prepare the campaign installation.";
        if (error = copyFolder(package, copy.path); !error.empty()) return error;
        return place(copy.path, copy, home / "package", campaign->project.name, "campaign", replace, result);
    }
    if (fs::is_regular_file(package / "mod.json", manifestEc) && !validJsonManifest(package / "mod.json"))
        return "The package contains an invalid mod.json file.";
    if (fs::is_regular_file(package / "mod.ini", manifestEc) && !validManifest(package / "mod.ini"))
        return "The package contains an invalid mod.ini file.";

    const auto id = modId(package == stage.path ? fs::path{} : package, source, !folder);
    return place(package, stage, mods / id, id, "mod", replace, result);
}

// Move the checked package to its final folder, beside which a replaced one waits until that has worked.
std::string place(const fs::path& package, Stage& stage, const fs::path& destination, const std::string& name,
                  const std::string& kind, bool replace, ModInstall& result) {
    std::error_code ec;
    if (publish(package, destination)) {
        if (package == stage.path) stage.path.clear();
        return "";
    }
    if (!fs::exists(fs::symlink_status(destination, ec))) return "Could not move the package into the " + kind + "s folder.";
    if (!replace) {
        result.existing = name;
        return "A " + kind + " named " + name + " is already installed.";
    }

    // Set the installed folder aside under a hidden name, which the game and the
    // launcher skip. It is deleted only after the new package has taken its place.
    Stage previous;
    if (!makeStage(destination.parent_path(), previous)) return "Could not prepare the " + kind + " replacement.";
    const auto aside = previous.path / "previous";
    if (!publish(destination, aside))
        return "Could not replace " + name + ". Check that none of its files are open.";
    if (publish(package, destination)) {
        if (package == stage.path) stage.path.clear();
        result.replaced = true;
        return "";
    }
    if (publish(aside, destination)) return "Could not move the package into the " + kind + "s folder. " + name + " was kept.";
    // Keep the only copy rather than let the staging folder delete it.
    const auto kept = previous.path;
    previous.path.clear();
    return "Could not move the package into the " + kind + "s folder. The installed " + name + " is now in " + utf8(kept) + ".";
}
} // namespace

} // namespace fe10::ui
