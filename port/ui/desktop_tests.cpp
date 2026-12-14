#include "desktop.hpp"
#include "fe10/mods.h"
#include "fe10/prelaunch.hpp"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

namespace fs = std::filesystem;
namespace disc = fe10::disc;
using namespace fe10::ui;

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "Desktop test failed on line %d: %s\n", __LINE__, #condition); \
    return false; \
} } while (false)

static void environment(const char* key, const std::string& value) {
#ifdef _WIN32
    _putenv_s(key, value.c_str());
#else
    if (value.empty()) unsetenv(key);
    else setenv(key, value.c_str(), 1);
#endif
}

static std::string read(const fs::path& path) {
    std::ifstream input(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
}

// desktopFolderPath() returns UTF-8, a narrow fs::path on Windows reads the code page.
static fs::path folder(DesktopFolder which) {
    const auto text = desktopFolderPath(which, {});
    return fs::path(std::u8string(text.begin(), text.end())).lexically_normal();
}

static bool cacheAndFolders(const fs::path& scratch) {
    const auto cache = scratch / "cache";
    const auto saves = scratch / "sandbox NAND" / "title/00010000/52464545/data";
    environment("FE10_NAND_DIR", (scratch / "sandbox NAND").string());
    environment("FE10_MODS_DIR", (scratch / "mods override").string());
    environment("FE10_TEX_DUMP", {});
    CHECK(folder(DesktopFolder::Saves) == saves);
    CHECK(folder(DesktopFolder::Mods) == scratch / "mods override");
    CHECK(folder(DesktopFolder::Profile) == scratch);
    CHECK(openDesktopFolder(DesktopFolder::Saves, {}).find("created when the game first needs it") != std::string::npos);
    CHECK(!fs::exists(saves));
    CHECK(!openDesktopFolder(DesktopFolder::Mods, {}).empty());
    CHECK(!openDesktopFolder(DesktopFolder::GameFiles, {}).empty());

    CHECK(!directLaunchEnabled());
    fe10_setting_set(directLaunchKey, "on");
    CHECK(fe10_settings_save());
    fe10_settings_load();
    CHECK(directLaunchEnabled());
    const auto settings = read(scratch / "settings.ini");

    fs::create_directories(saves);
    std::ofstream(saves / "FE10_US.dat") << "fictional save";
    fs::create_directories(cache / "texture_dumps");
    std::ofstream(cache / "texture_dumps/example") << "kept";
    std::ofstream(cache / "pipeline_cache.db") << "00000";
    std::ofstream(cache / "dawn_cache.db") << "111";
    std::ofstream(cache / "dawn_cache.db-wal") << "22";
    CHECK(shaderCache().bytes == 10);
    CHECK(!shaderCache().clearPending);
    CHECK(scheduleShaderCacheClear().empty());
    CHECK(scheduleShaderCacheClear().empty());
    CHECK(shaderCache().clearPending);
    CHECK(shaderCache().bytes == 10);
    CHECK(consumeShaderCacheClear().empty());
    CHECK(!shaderCache().clearPending);
    CHECK(shaderCache().bytes == 0);
    CHECK(read(cache / "texture_dumps/example") == "kept");
    CHECK(read(saves / "FE10_US.dat") == "fictional save");
    CHECK(read(scratch / "settings.ini") == settings);

    CHECK(fs::create_directory(cache / "dawn_cache.db"));
    CHECK(scheduleShaderCacheClear().empty());
    CHECK(!consumeShaderCacheClear().empty());
    CHECK(shaderCache().clearPending);
    CHECK(fs::is_directory(cache / "dawn_cache.db"));
    CHECK(fs::remove(cache / "dawn_cache.db"));
    CHECK(consumeShaderCacheClear().empty());
    CHECK(!shaderCache().clearPending);
    return true;
}

// prepare() takes the UTF-8 path of the native picker.
static std::string pickerPath(const fs::path& path) {
    const auto text = path.u8string();
    return {text.begin(), text.end()};
}

static bool discSelection(const fs::path& scratch, const fs::path& localDisc) {
    std::string installed;
    CHECK(disc::installed(installed).empty() && installed.empty());
    const auto invalid = scratch / "invalid";
    fs::create_directories(invalid / "files");
    fs::create_directories(invalid / "sys");
    std::ofstream(invalid / "sys/boot.bin", std::ios::binary).write("RFEP01\0\0", 8);
    std::ofstream(invalid / "sys/fst.bin");
    std::ofstream(invalid / "sys/main.dol");
    auto invalidSource = pickerPath(invalid);
    std::string prepared;
    CHECK(disc::prepare(invalidSource, true, {}, prepared).find("European version") != std::string::npos);
    CHECK(prepared.empty());

    if (localDisc.empty()) {
        fe10_setting_set("game.root", invalid.string().c_str());
        CHECK(!disc::installed(installed).empty() && installed.empty());
        return true;
    }

    auto first = pickerPath(fs::absolute(localDisc).lexically_normal());
    CHECK(disc::prepare(first, true, {}, prepared).empty());
    const int revision = disc::revision(prepared);
    CHECK(revision == 0 || revision == 1);
    CHECK(disc::save(prepared, first).empty());
    CHECK(disc::installed(installed).empty() && installed == prepared);
    const auto savedRoot = installed;
    const auto savedSource = disc::source();
    CHECK(!savedSource.empty());
    const auto settings = read(scratch / "settings.ini");

    CHECK(!disc::prepare(invalidSource, true, {}, prepared).empty() && prepared.empty());
    CHECK(disc::installed(installed).empty() && installed == savedRoot);
    CHECK(disc::source() == savedSource);

    const auto alternate = scratch / "alternate" / "DATA";
    fs::create_directories(alternate / "files");
    fs::create_directories(alternate / "sys");
    for (const auto* name : {"boot.bin", "fst.bin", "main.dol"})
        fs::copy_file(fs::path(savedRoot) / "sys" / name, alternate / "sys" / name);
    auto second = pickerPath(alternate.parent_path());
    CHECK(disc::prepare(second, true, {}, prepared).empty());
    disc::discardPrepared(prepared, true); // Cancelling leaves the selected root alone.
    CHECK(fs::exists(alternate / "sys/main.dol"));
    CHECK(disc::installed(installed).empty() && installed == savedRoot);
    CHECK(read(scratch / "settings.ini") == settings);

    CHECK(fs::create_directory(scratch / "settings.ini.tmp"));
    CHECK(!disc::save(prepared, second).empty());
    CHECK(disc::installed(installed).empty() && installed == savedRoot);
    CHECK(disc::source() == savedSource);
    CHECK(read(scratch / "settings.ini") == settings);
    CHECK(fs::remove(scratch / "settings.ini.tmp"));
    CHECK(disc::save(prepared, second).empty());
    fe10_settings_load();
    CHECK(disc::installed(installed).empty() && fs::equivalent(installed, alternate));
    CHECK(disc::revision(installed) == revision);
    CHECK(disc::source() != savedSource);
    CHECK(fs::is_regular_file(fs::path(savedRoot) / "sys/main.dol"));
    return true;
}

int main(int argc, char** argv) {
    const auto timestamp = std::chrono::system_clock::now().time_since_epoch().count();
    const auto scratch = fs::temp_directory_path() / ("fe10-desktop-tests-" + std::to_string(timestamp));
    if (!fs::create_directory(scratch)) return 1;
    environment("FE10_USER_DIR", scratch.string());
    const bool success = cacheAndFolders(scratch) && discSelection(scratch, argc > 1 ? argv[1] : "");
    fs::remove_all(scratch);
    return success ? 0 : 1;
}
