/* Files that another program may hold for a moment (Windows: virus scanner, sync program). There nobody
   else can open, move or delete a file that is held without sharing, so each step is tried again for up
   to a second. Elsewhere a held file is no obstacle and every step is done once. */
#pragma once
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <string>
#include <system_error>
#include <thread>

namespace fe10 {
#ifdef _WIN32
constexpr int kFileTries = 20;
#else
constexpr int kFileTries = 0;
#endif
inline void fileWait() { std::this_thread::sleep_for(std::chrono::milliseconds(50)); }

/* fopen; a sharing violation arrives as EACCES */
inline FILE* openFile(const std::string& path, const char* mode) {
    for (int k = 0;; k++) {
        FILE* f = fopen(path.c_str(), mode);
        if (f || errno != EACCES || k == kFileTries) return f;
        fileWait();
    }
}

/* a std::filesystem step that reports into an error_code: fn(ec); returns the last error. A missing file
   is final. */
template <class F> std::error_code fileStep(F fn) {
    for (int k = 0;; k++) {
        std::error_code ec;
        fn(ec);
        if (!ec || ec == std::errc::no_such_file_or_directory || k == kFileTries) return ec;
        fileWait();
    }
}

/* the finished temporary file takes the place of the old one (C's rename() does not replace a file on
   Windows, std::filesystem's does) */
inline std::error_code replaceFile(const std::filesystem::path& from, const std::filesystem::path& to) {
    return fileStep([&](std::error_code& ec) { std::filesystem::rename(from, to, ec); });
}
/* no error when there is no such file */
inline std::error_code removeFile(const std::filesystem::path& p) {
    return fileStep([&](std::error_code& ec) { std::filesystem::remove(p, ec); });
}
/* std::filesystem::copy_file copies "read-only" too, and Windows neither writes, replaces nor deletes such a
   file: for copies that are ours */
inline void makeWritable(const std::filesystem::path& p) {
    std::error_code ec;
    std::filesystem::permissions(p, std::filesystem::perms::owner_write, std::filesystem::perm_options::add, ec);
}
}  // namespace fe10
