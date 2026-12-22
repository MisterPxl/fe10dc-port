#include "package.hpp"

#include "fe10/vfs.hpp"
#include "project_io.hpp"
#include "../mods/service_util.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace fe10::campaign {
namespace {
namespace fs = std::filesystem;
using std::string;
using Files = std::map<string, string>;

constexpr size_t max_bytes = 1u << 30; // the whole package is held in memory, and a ZIP32 stops at 4 GiB
constexpr size_t max_files = 20000;

uint32_t turn(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }

void sha256_block(std::array<uint32_t, 8>& h, const uint8_t* block) {
    static constexpr uint32_t k[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
        0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
        0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
        0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
        0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
        0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
        0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
    uint32_t w[64];
    for (int i = 0; i < 16; ++i)
        w[i] = uint32_t(block[4*i]) << 24 | uint32_t(block[4*i+1]) << 16 | uint32_t(block[4*i+2]) << 8 | block[4*i+3];
    for (int i = 16; i < 64; ++i)
        w[i] = w[i-16] + w[i-7] + (turn(w[i-15], 7) ^ turn(w[i-15], 18) ^ (w[i-15] >> 3)) +
               (turn(w[i-2], 17) ^ turn(w[i-2], 19) ^ (w[i-2] >> 10));
    auto v = h;
    for (int i = 0; i < 64; ++i) {
        const uint32_t a = v[7] + (turn(v[4], 6) ^ turn(v[4], 11) ^ turn(v[4], 25)) +
                           ((v[4] & v[5]) ^ (~v[4] & v[6])) + k[i] + w[i];
        const uint32_t b = (turn(v[0], 2) ^ turn(v[0], 13) ^ turn(v[0], 22)) +
                           ((v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2]));
        v = {a + b, v[0], v[1], v[2], v[3] + a, v[4], v[5], v[6]};
    }
    for (int i = 0; i < 8; ++i) h[i] += v[i];
}

// The text that `sha256sum` prints for the files in byte order of their paths, under a title line.
string content(const Files& files) {
    string list = "fe10 campaign package 1\n";
    for (const auto& [path, bytes] : files) list += sha256(bytes) + "  " + path + "\n";
    return sha256(list);
}

string utf8(const fs::path& path) {
    const auto text = path.generic_u8string();
    return {text.begin(), text.end()};
}

bool is_link(const fs::directory_entry& entry) {
    std::error_code ec;
    const auto type = fs::symlink_status(entry.path(), ec).type();
    if (ec) return true;
#ifdef _WIN32 // junctions too
    const auto attrs = GetFileAttributesW(entry.path().c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & FILE_ATTRIBUTE_REPARSE_POINT)) return true;
#endif
    return type != fs::file_type::regular && type != fs::file_type::directory;
}

// Adds the assets to the JSON documents and checks what the project reader leaves open.
bool assets(const fs::path& root, Package& package, string& error) {
    size_t total = 0;
    for (const auto& [name, bytes] : package.files) total += bytes.size();
    auto add = [&](const string& name) {
        std::vector<uint8_t> bytes;
        if (!script::util::read_file(root / fs::u8path(name), max_bytes - total, bytes)) {
            error = name + ": unreadable, or the package is over 1 GiB";
            return false;
        }
        total += bytes.size();
        package.files[name].assign(bytes.begin(), bytes.end());
        return true;
    };
    for (const auto& path : package.project.overlays)
        if (!add("files/" + path)) return false;
    for (const auto& path : art_files(package.project))
        if (!add("art/" + path)) return false;
    for (const auto& path : package.project.modules) {
        const auto name = "res/" + path;
        if (!add(name)) return false;
        const auto& text = package.files[name];
        if (text.find('\0') != string::npos || !script::util::utf8(text.data(), text.size())) {
            error = name + ": expected Luau source in UTF-8";
            return false;
        }
    }
    if (package.files.size() > max_files) {
        error = "The package has over " + std::to_string(max_files) + " files.";
        return false;
    }
    // Map/a and map/b are one folder on Windows and macOS, two elsewhere.
    std::map<string, string> folders;
    for (const auto& file : package.files) {
        const auto& name = file.first;
        for (size_t end = name.find('/'); end != string::npos; end = name.find('/', end + 1)) {
            const auto folder = name.substr(0, end);
            if (folders.emplace(vfs::key(folder), folder).first->second != folder) {
                error = name + ": another file writes the folder " + folder + " with other capitals";
                return false;
            }
        }
    }
    package.content = content(package.files);
    return true;
}

// A ZIP of stored files: no compressor, so no difference between two versions of one.
struct Zip {
    string head, index;
    unsigned entries = 0;

    static void little(string& out, uint32_t value, int bytes) {
        for (int i = 0; i < bytes; ++i) out += char(value >> 8*i);
    }

    static uint32_t crc32(const string& bytes) {
        static const auto table = [] {
            std::array<uint32_t, 256> t{};
            for (uint32_t i = 0; i < 256; ++i) {
                t[i] = i;
                for (int bit = 0; bit < 8; ++bit) t[i] = t[i] & 1 ? 0xedb88320u ^ (t[i] >> 1) : t[i] >> 1;
            }
            return t;
        }();
        uint32_t crc = ~0u;
        for (char c : bytes) crc = table[uint8_t(crc) ^ uint8_t(c)] ^ (crc >> 8);
        return ~crc;
    }

    // The header to write before the bytes of the file.
    const string& add(const string& name, const string& bytes, uint32_t offset) {
        string common;
        little(common, 10, 2); // needs version 1.0
        little(common, 0, 4);  // no flags, stored
        little(common, 0x00210000, 4); // 1980-01-01 00:00, the first date of the format
        little(common, crc32(bytes), 4);
        little(common, uint32_t(bytes.size()), 4);
        little(common, uint32_t(bytes.size()), 4);
        little(common, uint32_t(name.size()), 2);
        little(common, 0, 2);
        head.clear();
        little(head, 0x04034b50, 4);
        head += common + name;
        little(index, 0x02014b50, 4);
        little(index, 0x030a, 2); // made on Unix, for the mode below
        index += common;
        index.append(6, '\0');
        little(index, 0100644u << 16, 4); // a regular file
        little(index, offset, 4);
        index += name;
        ++entries;
        return head;
    }

    string end(uint32_t offset) const {
        string out = index;
        little(out, 0x06054b50, 4);
        little(out, 0, 4);
        little(out, entries, 2);
        little(out, entries, 2);
        little(out, uint32_t(index.size()), 4);
        little(out, offset, 4);
        little(out, 0, 2);
        return out;
    }
};

bool write_file(const fs::path& path, const string& bytes) {
    std::ofstream out(path, std::ios::binary);
    out.write(bytes.data(), std::streamsize(bytes.size()));
    out.close();
    return bool(out);
}

bool write_zip(const Package& package, const fs::path& path) {
    std::ofstream out(path, std::ios::binary);
    Zip zip;
    uint32_t offset = 0;
    auto put = [&](const string& bytes) {
        out.write(bytes.data(), std::streamsize(bytes.size()));
        offset += uint32_t(bytes.size());
    };
    for (const auto& [name, bytes] : package.files) {
        put(zip.add(package.project.id + "/" + name, bytes, offset));
        put(bytes);
    }
    put(zip.end(offset));
    out.close();
    return bool(out);
}

bool write_folder(const Package& package, const fs::path& root) {
    std::error_code ec;
    for (const auto& [name, bytes] : package.files) {
        const auto path = root / fs::u8path(name);
        fs::create_directories(path.parent_path(), ec);
        if (ec || !write_file(path, bytes)) return false;
    }
    string error;
    const auto again = read_package(root, error);
    return again && again->content == package.content;
}
} // namespace

string sha256(std::string_view bytes) {
    std::array<uint32_t, 8> h{0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    const auto* data = reinterpret_cast<const uint8_t*>(bytes.data());
    size_t at = 0;
    for (; bytes.size() - at >= 64; at += 64) sha256_block(h, data + at);
    uint8_t last[128] = {};
    const size_t rest = bytes.size() - at, end = rest < 56 ? 64 : 128;
    std::copy_n(data + at, rest, last);
    last[rest] = 0x80;
    for (int i = 0; i < 8; ++i) last[end - 1 - i] = uint8_t(uint64_t(bytes.size())*8 >> 8*i);
    for (size_t i = 0; i < end; i += 64) sha256_block(h, last + i);
    string hex;
    for (uint32_t word : h)
        for (int shift = 28; shift >= 0; shift -= 4) hex += "0123456789abcdef"[word >> shift & 15];
    return hex;
}

std::optional<Package> pack(const fs::path& root, string& error) {
    auto project = load(root, error);
    if (!project) return std::nullopt;
    return pack(std::move(*project), root, error);
}

std::optional<Package> pack(Project project, const fs::path& root, string& error) {
    if (project.format != 2) {
        error = "Only a format 2 campaign can be packaged. docs/formats/campaign.md explains the change.";
        return std::nullopt;
    }
    if (auto issues = fe10_limits(project); !issues.empty()) {
        error = issues.front();
        return std::nullopt;
    }
    if (error = validate(project, root); !error.empty()) return std::nullopt;
    Package package;
    package.files = encode(project);
    package.project = std::move(project);
    if (!assets(root, package, error)) return std::nullopt;
    return package;
}

std::optional<Package> read_package(const fs::path& root, string& error) {
    Package package;
    auto project = load(root, error, package.files);
    if (!project) return std::nullopt;
    if (project->format != 2) {
        error = "campaign.json#/format: a package has format 2";
        return std::nullopt;
    }
    package.project = std::move(*project);
    if (!assets(root, package, error)) return std::nullopt;

    std::error_code ec;
    for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
        const auto name = utf8(it->path().lexically_relative(root));
        if (is_link(*it)) {
            error = name + ": a package cannot hold links or special files";
            return std::nullopt;
        }
        if (it->is_directory(ec) || package.files.count(name)) continue;
        const auto own = utf8(it->path().filename()); // left by a file browser
        if (own == ".DS_Store" || own == "Thumbs.db" || own == "desktop.ini") continue;
        error = name + ": not declared in campaign.json, a package cannot hold it";
        return std::nullopt;
    }
    if (ec) {
        error = "Cannot read every folder of the package.";
        return std::nullopt;
    }
    return package;
}

string write_package(const Package& package, const fs::path& out) {
    const bool zip = vfs::key(utf8(out.extension())) == ".zip";
    std::error_code ec;
    if (out.filename().empty()) return "Choose a new folder or a .zip file.";
    if (fs::symlink_status(out, ec).type() != fs::file_type::not_found)
        return "The output exists. Choose a new name.";
    auto work = out;
    work += ".part";
    if (fs::symlink_status(work, ec).type() != fs::file_type::not_found)
        return "An unfinished package is in the way: " + utf8(work.filename());
    if (!zip && !fs::create_directory(work, ec)) return "Cannot create the output folder.";
    if (zip ? write_zip(package, work) : write_folder(package, work)) {
        fs::rename(work, out, ec);
        if (!ec) return {};
    }
    fs::remove_all(work, ec);
    return "Cannot write the package. Check free space and permissions.";
}

} // namespace fe10::campaign
