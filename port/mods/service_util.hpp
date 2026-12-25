// Checks and file helpers shared by the generic services (services.cpp, save_service.cpp,
// texture_service.cpp, ui_service.cpp). Built without exceptions: no throwing calls here.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <vector>

namespace fe10::script::util {

inline bool has_control(const char* text) {
    for (const char* c = text; *c; ++c)
        if (static_cast<unsigned char>(*c) < 0x20 || *c == 0x7F) return true;
    return false;
}

// 1 to maxLength of A-Z a-z 0-9 and the characters of `extra`.
inline bool word(const char* name, const char* extra, size_t maxLength) {
    if (!name) return false;
    const size_t length = strlen(name);
    if (length < 1 || length > maxLength) return false;
    for (const char* c = name; *c; ++c)
        if (!((*c >= 'a' && *c <= 'z') || (*c >= 'A' && *c <= 'Z') || (*c >= '0' && *c <= '9') || strchr(extra, *c)))
            return false;
    return true;
}

// A file name a script may choose: 1 to 64 of A-Z a-z 0-9 . _ -, not starting or ending with
// '.', and not a Windows device name (NUL, COM1.txt, ...), judged on the part before the first dot.
inline bool file_name(const char* name) {
    if (!word(name, "._-", 64) || name[0] == '.' || name[strlen(name) - 1] == '.') return false;
    std::string stem(name, strcspn(name, "."));
    for (char& c : stem)
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    if (stem == "CON" || stem == "PRN" || stem == "AUX" || stem == "NUL") return false;
    const bool port = stem.size() == 4 && (stem.compare(0, 3, "COM") == 0 || stem.compare(0, 3, "LPT") == 0);
    return !(port && stem[3] >= '1' && stem[3] <= '9');
}

// Whether `text` (length bytes) is well-formed UTF-8 (no overlong forms, no surrogates).
inline bool utf8(const char* text, size_t length) {
    const auto* s = reinterpret_cast<const unsigned char*>(text);
    size_t i = 0;
    while (i < length) {
        const unsigned c = s[i];
        if (c < 0x80) {
            ++i;
            continue;
        }
        size_t n;
        uint32_t cp, least;
        if ((c & 0xE0) == 0xC0) n = 1, cp = c & 0x1F, least = 0x80;
        else if ((c & 0xF0) == 0xE0) n = 2, cp = c & 0x0F, least = 0x800;
        else if ((c & 0xF8) == 0xF0) n = 3, cp = c & 0x07, least = 0x10000;
        else return false;
        if (length - i <= n) return false;
        for (size_t k = 1; k <= n; ++k) {
            if ((s[i + k] & 0xC0) != 0x80) return false;
            cp = (cp << 6) | (s[i + k] & 0x3F);
        }
        if (cp < least || cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) return false;
        i += n + 1;
    }
    return true;
}

inline bool read_file(const std::filesystem::path& path, size_t limit, std::vector<uint8_t>& out) {
    std::error_code ec;
    if (!std::filesystem::is_regular_file(path, ec)) return false;
    const auto size = std::filesystem::file_size(path, ec);
    if (ec || size > limit) return false;
    std::ifstream file(path, std::ios::binary);
    out.resize(static_cast<size_t>(size));
    if (size) file.read(reinterpret_cast<char*>(out.data()), static_cast<std::streamsize>(size));
    return file.good() || (file.eof() && static_cast<size_t>(file.gcount()) == out.size());
}

// Writes through "<dir>/.<name>.tmp" and a rename, so a crash leaves the old file or the new
// one. `name` must not start with '.' (the temporary file would collide).
inline bool write_file(const std::filesystem::path& dir, const std::string& name, const uint8_t* data, size_t size) {
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    if (ec) return false;
    const auto temporary = dir / ("." + name + ".tmp");
    {
        std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
        if (size) out.write(reinterpret_cast<const char*>(data), static_cast<std::streamsize>(size));
        out.flush();
        if (!out.good()) {
            out.close();
            std::filesystem::remove(temporary, ec);
            return false;
        }
    }
    std::filesystem::rename(temporary, dir / name, ec);
    if (ec) {
        std::filesystem::remove(temporary, ec);
        return false;
    }
    return true;
}

} // namespace fe10::script::util
