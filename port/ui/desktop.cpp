#include "desktop.hpp"

#include "fe10/mod_catalog.hpp"
#include "fe10/mods.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <system_error>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shellapi.h>
#elif defined(__APPLE__)
#include <ApplicationServices/ApplicationServices.h>
#include <spawn.h>
#include <sys/wait.h>
extern char** environ;
#endif

extern "C" const char* fe10_nand_local_data_dir(void);

namespace fe10::ui {
namespace {
namespace fs = std::filesystem;

fs::path nativePath(const std::string& text) {
#ifdef _WIN32
    // The host's CRT paths (environment and picked disc settings) use its code page.
    const int size = MultiByteToWideChar(CP_ACP, 0, text.c_str(), -1, nullptr, 0);
    if (!size) return {};
    std::wstring wide(size, L'\0');
    if (!MultiByteToWideChar(CP_ACP, 0, text.c_str(), -1, wide.data(), size)) return {};
    wide.pop_back();
    return fs::path(wide);
#else
    return fs::path(text);
#endif
}

fs::path folderPath(DesktopFolder folder, const std::string& root) {
    switch (folder) {
    case DesktopFolder::GameFiles:
        return root.empty() ? fs::path{} : nativePath(root) / "files";
    case DesktopFolder::Mods:
        return nativePath(fe10_mods_dir());
    case DesktopFolder::Saves:
        return nativePath(fe10_nand_local_data_dir());
    case DesktopFolder::Profile:
        return nativePath(fe10_user_dir());
    }
    return {};
}

fs::path clearRequest() {
    return nativePath(fe10_user_dir()) / "clear-shader-cache";
}

fs::path cachePath() {
    if (const char* path = std::getenv("FE10_TEX_DUMP"); path && *path)
        return fe10::mods::path_from_text(path); // Aurora expects UTF-8.
    return nativePath(fe10_user_dir()) / "cache";
}

// Aurora's SQLite databases and their sidecars. Keep directories such as
// texture_dumps/ intact, even when they share this path.
constexpr const char* cacheFiles[] = {
    "pipeline_cache.db", "pipeline_cache.db-wal", "pipeline_cache.db-shm", "pipeline_cache.db-journal",
    "dawn_cache.db", "dawn_cache.db-wal", "dawn_cache.db-shm", "dawn_cache.db-journal",
};

fs::file_status fileStatus(const fs::path& path, std::error_code& error) {
    const auto status = fs::symlink_status(path, error);
    if (error == std::errc::no_such_file_or_directory) error.clear();
    return status;
}

std::string fileError(const std::string& message, const std::error_code& error) {
    return message + " (" + error.message() + ").";
}

} // namespace

std::string desktopFolderPath(DesktopFolder folder, const std::string& root) {
    return fe10::mods::path_text(folderPath(folder, root));
}

std::string openDesktopFolder(DesktopFolder folder, const std::string& root) {
    auto path = folderPath(folder, root);
    if (path.empty()) return "Choose your game files before opening this folder.";
    std::error_code error;
    path = fs::absolute(path, error);
    if (error) return fileError("Could not resolve the folder path", error);
    const auto status = fs::status(path, error);
    if (error == std::errc::no_such_file_or_directory || status.type() == fs::file_type::not_found)
        return folder == DesktopFolder::Saves ? "The saves folder is created when the game first needs it."
                                             : "This folder does not exist yet.";
    if (error) return fileError("Could not access the folder", error);
    if (!fs::is_directory(status)) return "The selected path is not a folder.";
    fs::directory_iterator(path, error);
    if (error) return fileError("Could not read the folder", error);
#ifdef _WIN32
    const auto shell = LoadLibraryW(L"shell32.dll");
    if (!shell) return "Could not open File Explorer.";
    using Open = HINSTANCE(WINAPI*)(HWND, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, INT);
    const auto open = reinterpret_cast<Open>(GetProcAddress(shell, "ShellExecuteW"));
    const auto result = open ? reinterpret_cast<INT_PTR>(open(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL)) : 0;
    FreeLibrary(shell);
    if (result == SE_ERR_ACCESSDENIED) return "File Explorer was denied access to the folder.";
    if (result <= 32) return "File Explorer could not open this folder (error " + std::to_string(result) + ").";
#elif defined(__APPLE__)
    char* const args[] = {const_cast<char*>("/usr/bin/open"), const_cast<char*>(path.c_str()), nullptr};
    pid_t pid;
    const int result = posix_spawn(&pid, args[0], nullptr, nullptr, args, environ);
    if (result != 0) return fileError("Could not open Finder", {result, std::generic_category()});
    int statusCode;
    pid_t waited;
    do { waited = waitpid(pid, &statusCode, 0); } while (waited < 0 && errno == EINTR);
    if (waited < 0 || !WIFEXITED(statusCode) || WEXITSTATUS(statusCode) != 0)
        return "Finder could not open this folder. Check that you have permission to access it.";
#else
    return "Opening folders is unavailable on this platform.";
#endif
    return {};
}

std::string desktopShaderCachePath() {
    return fe10::mods::path_text(cachePath());
}

ShaderCache shaderCache() {
    ShaderCache cache;
    std::error_code error;
    cache.clearPending = fs::is_regular_file(fileStatus(clearRequest(), error));
    if (error) cache.error = fileError("Could not check the scheduled shader cache clear", error);
    for (const auto* name : cacheFiles) {
        const auto file = cachePath() / name;
        const auto status = fileStatus(file, error);
        if (!error && fs::is_regular_file(status)) {
            const auto size = fs::file_size(file, error);
            if (!error) cache.bytes += size;
        }
        if (error && cache.error.empty()) cache.error = fileError("Could not read the shader cache size", error);
    }
    return cache;
}

std::string shaderCacheLabel(const ShaderCache& cache) {
    if (!cache.error.empty()) return "Unavailable";
    if (cache.clearPending) return "Clear scheduled";
    if (cache.bytes < 1024) return std::to_string(cache.bytes) + " B";
    if (cache.bytes < 1024 * 1024) return std::to_string(cache.bytes / 1024) + " KiB";
    char size[48];
    std::snprintf(size, sizeof(size), "%.1f MiB", cache.bytes / 1048576.);
    return size;
}

std::string scheduleShaderCacheClear() {
    const auto marker = clearRequest();
    std::error_code error;
    fs::create_directories(marker.parent_path(), error);
    if (error) return fileError("Could not create the profile folder", error);
    const auto status = fileStatus(marker, error);
    if (error) return fileError("Could not check the shader cache clear request", error);
    if (fs::is_regular_file(status)) return {};
    if (fs::exists(status)) return "The shader cache clear request path is occupied.";
    std::ofstream request(marker, std::ios::out);
    request.close();
    if (!request) return "Could not write the shader cache clear request. Check the profile folder permissions.";
    return {};
}

std::string consumeShaderCacheClear() {
    const auto marker = clearRequest();
    std::error_code error;
    const auto request = fileStatus(marker, error);
    if (error) return fileError("Could not check the shader cache clear request", error);
    if (!fs::exists(request)) return {};
    if (!fs::is_regular_file(request)) return "The shader cache clear request is not a file.";
    const auto folder = cachePath();
    for (const auto* name : cacheFiles) {
        const auto path = folder / name;
        const auto status = fileStatus(path, error);
        if (error) return fileError(std::string("Could not access ") + name, error);
        if (!fs::exists(status)) continue;
        if (!fs::is_regular_file(status) && !fs::is_symlink(status))
            return std::string("Could not clear the shader cache because ") + name + " is not a file.";
        fs::remove(path, error);
        if (error) return fileError(std::string("Could not remove ") + name, error);
    }
    fs::remove(marker, error);
    if (error) return fileError("Could not remove the shader cache clear request", error);
    return {};
}

bool directLaunchEnabled() {
    return fe10_setting_bool(directLaunchKey, 0) != 0;
}

bool startupShiftHeld() {
#ifdef _WIN32
    return (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
#elif defined(__APPLE__)
    constexpr CGKeyCode leftShift = 0x38, rightShift = 0x3c;
    return CGEventSourceKeyState(kCGEventSourceStateCombinedSessionState, leftShift) ||
           CGEventSourceKeyState(kCGEventSourceStateCombinedSessionState, rightShift);
#else
    return false;
#endif
}

void showInDock(bool shown) {
#ifdef __APPLE__
    ProcessSerialNumber self{0, kCurrentProcess};
    TransformProcessType(&self, shown ? kProcessTransformToForegroundApplication : kProcessTransformToUIElementApplication);
#else
    (void)shown;
#endif
}

} // namespace fe10::ui
