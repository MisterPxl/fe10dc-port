// Generic services of the mod platform: log, host, config, vfs, storage (fe10/svc.h).
// Everything a script passes in is untrusted: names, paths, sizes and text are checked here,
// not in the script runtime.
#include "script_mod.hpp"

#include "fe10/mods.h"
#include "fe10/vfs.hpp"

#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <system_error>
#include <vector>

namespace {
namespace fs = std::filesystem;
using fe10::mods::host_path;
using fe10::mods::path_from_text;

constexpr size_t maxFileBytes = size_t(256) << 20;
constexpr size_t maxResourceBytes = size_t(64) << 20;
constexpr size_t maxStorageBytes = size_t(16) << 20;
constexpr int maxStorageFiles = 64;
constexpr size_t maxStringBytes = 1024;

std::map<std::string, Fe10Mod*> gBufferOwner; // fe10::vfs::key -> the mod whose buffer is current
bool gSettingsDirty;

bool has_control(const char* text) {
    for (const char* c = text; *c; ++c)
        if (static_cast<unsigned char>(*c) < 0x20 || *c == 0x7F) return true;
    return false;
}

bool word(const char* name, const char* extra, size_t maxLength) {
    if (!name) return false;
    const size_t length = strlen(name);
    if (length < 1 || length > maxLength) return false;
    for (const char* c = name; *c; ++c)
        if (!((*c >= 'a' && *c <= 'z') || (*c >= 'A' && *c <= 'Z') || (*c >= '0' && *c <= '9') || strchr(extra, *c)))
            return false;
    return true;
}

bool read_file(const fs::path& path, size_t limit, std::vector<uint8_t>& out) {
    std::error_code ec;
    if (!fs::is_regular_file(path, ec)) return false;
    const auto size = fs::file_size(path, ec);
    if (ec || size > limit) return false;
    std::ifstream file(path, std::ios::binary);
    out.resize(static_cast<size_t>(size));
    if (size) file.read(reinterpret_cast<char*>(out.data()), static_cast<std::streamsize>(size));
    return file.good() || (file.eof() && static_cast<size_t>(file.gcount()) == out.size());
}

/* ---------------------------------------------------------------- log */
void log_write(Fe10Mod* mod, int level, const char* text) {
    static const char* const names[] = {"debug", "info", "warn", "error"};
    if (level < FE10_LOG_DEBUG) level = FE10_LOG_DEBUG;
    if (level > FE10_LOG_ERROR) level = FE10_LOG_ERROR;
    std::string line(text ? text : "");
    if (line.size() > 4096) line.resize(4096);
    // One line per call: a script cannot forge other log lines.
    for (char& c : line)
        if (static_cast<unsigned char>(c) < 0x20 || c == 0x7F) c = ' ';
    fprintf(stderr, "fe10: mod '%s' %s: %s\n", mod ? mod->manifest.id.c_str() : "?", names[level], line.c_str());
}

/* ---------------------------------------------------------------- host */
const char* host_port_version(void) { return fe10::mods::portVersion; }
const char* host_mod_folder(Fe10Mod* mod) { return mod ? mod->manifest.id.c_str() : ""; }
const char* host_mod_id(Fe10Mod* mod) { return mod ? mod->manifest.packageId.c_str() : ""; }
const char* host_mod_name(Fe10Mod* mod) { return mod ? mod->manifest.name.c_str() : ""; }
const char* host_mod_version(Fe10Mod* mod) { return mod ? mod->manifest.version.c_str() : ""; }
void host_fail(Fe10Mod* mod, const char* message) {
    if (mod) fe10::script::fail(*mod, message ? message : "");
}

/* ---------------------------------------------------------------- config */
// The folder name becomes part of an INI key: refuse the ones that would break the line.
bool key_part(const std::string& folder) {
    if (folder.empty() || folder.front() == ' ' || folder.back() == ' ' || has_control(folder.c_str())) return false;
    return folder.find_first_of("=[];#") == std::string::npos;
}

std::string config_key(const Fe10Mod& mod, const char* name) { return "mod-config." + mod.manifest.id + "." + name; }

bool config_string(const char* text) { return text && strlen(text) <= maxStringBytes && !has_control(text); }

// A value in the form settings.ini stores, or false when it is not valid for its type.
bool config_format(const Fe10ConfigValue& value, std::string& out) {
    char number[40];
    switch (value.type) {
    case FE10_CONFIG_BOOL: out = value.boolean ? "on" : "off"; return true;
    case FE10_CONFIG_INT: out = std::to_string(static_cast<long long>(value.integer)); return true;
    case FE10_CONFIG_FLOAT:
        if (!std::isfinite(value.number)) return false;
        snprintf(number, sizeof number, "%.17g", value.number);
        out = number;
        return true;
    case FE10_CONFIG_STRING:
        if (!config_string(value.string)) return false;
        out = value.string;
        // settings.ini trims the value and starts a comment at " ;": such text would not
        // read back the same
        if (out.find(" ;") != std::string::npos) return false;
        return out.empty() || (out.front() != ' ' && out.back() != ' ');
    default: return false;
    }
}

bool config_parse(int type, const std::string& text, Fe10ConfigValue& out) {
    out = {};
    out.type = type;
    switch (type) {
    case FE10_CONFIG_BOOL:
        if (text == "on" || text == "true" || text == "1" || text == "yes") out.boolean = 1;
        else if (text != "off" && text != "false" && text != "0" && text != "no") return false;
        return true;
    case FE10_CONFIG_INT: {
        long long parsed = 0;
        const auto result = std::from_chars(text.data(), text.data() + text.size(), parsed);
        if (result.ec != std::errc{} || result.ptr != text.data() + text.size()) return false;
        out.integer = parsed;
        return true;
    }
    case FE10_CONFIG_FLOAT: {
        if (text.empty()) return false;
        char* end = nullptr;
        out.number = strtod(text.c_str(), &end);
        return end == text.c_str() + text.size() && std::isfinite(out.number);
    }
    case FE10_CONFIG_STRING: return true; // the caller points out.string at its own copy
    default: return false;
    }
}

const fe10::mods::Manifest::Setting* manifest_setting(const Fe10Mod& mod, const char* name) {
    for (const auto& setting : mod.manifest.settings)
        if (setting.name == name) return &setting;
    return nullptr;
}

Fe10Result config_declare(Fe10Mod* mod, const char* name, const Fe10ConfigValue* fallback) {
    if (!mod || !fallback || !word(name, "_-", 64)) return FE10_INVALID_ARGUMENT;
    if (!key_part(mod->manifest.id)) return FE10_UNAVAILABLE;
    std::string stored;
    if (!config_format(*fallback, stored)) return FE10_INVALID_ARGUMENT;
    const auto existing = mod->config.find(name);
    if (existing != mod->config.end() && existing->second.type != fallback->type) return FE10_INVALID_ARGUMENT;
    // A setting of the manifest keeps the manifest's default: the launcher shows that one.
    if (manifest_setting(*mod, name)) return FE10_OK;
    mod->config[name] = {fallback->type, std::move(stored)};
    return FE10_OK;
}

Fe10Result config_get(Fe10Mod* mod, const char* name, Fe10ConfigValue* out) {
    if (!mod || !out || !name) return FE10_INVALID_ARGUMENT;
    const auto setting = mod->config.find(name);
    if (setting == mod->config.end()) return FE10_NOT_FOUND;
    thread_local std::string text;
    const char* stored = fe10_setting(config_key(*mod, name).c_str(), nullptr);
    text = stored ? stored : setting->second.fallback;
    // Same rule as the launcher: a stored value outside the manifest's range or options
    // counts as unset.
    if (const auto* declared = manifest_setting(*mod, name)) text = fe10::mods::setting_value(mod->manifest, *declared);
    if (!config_parse(setting->second.type, text, *out)) {
        text = setting->second.fallback;
        config_parse(setting->second.type, text, *out);
    }
    if (setting->second.type == FE10_CONFIG_STRING) out->string = text.c_str();
    return FE10_OK;
}

Fe10Result config_set(Fe10Mod* mod, const char* name, const Fe10ConfigValue* value) {
    if (!mod || !value || !name) return FE10_INVALID_ARGUMENT;
    const auto setting = mod->config.find(name);
    if (setting == mod->config.end()) return FE10_NOT_FOUND;
    std::string stored;
    if (value->type != setting->second.type || !config_format(*value, stored)) return FE10_INVALID_ARGUMENT;
    fe10_setting_set(config_key(*mod, name).c_str(), stored.c_str());
    gSettingsDirty = true;
    return FE10_OK;
}

/* ---------------------------------------------------------------- vfs */
bool disc_path(const char* path) { return path && *path && strlen(path) <= 512 && !has_control(path); }

int vfs_exists(Fe10Mod*, const char* path) { return disc_path(path) && fe10::vfs::exists(path); }

Fe10Result vfs_read(Fe10Mod* mod, const char* path, int original, Fe10ByteSink sink, void* user) {
    if (!mod || !sink || !disc_path(path)) return FE10_INVALID_ARGUMENT;
    fe10::vfs::Source source;
    if (!fe10::vfs::resolve(path, source)) return FE10_NOT_FOUND;
    if (source.length > maxFileBytes) return FE10_INVALID_ARGUMENT;
    std::vector<uint8_t> data;
    if (original ? !fe10::vfs::read_original(path, data) : !fe10::vfs::read(path, data))
        return original ? FE10_NOT_FOUND : FE10_ERROR;
    sink(user, data.data(), data.size());
    return FE10_OK;
}

Fe10Result vfs_add_buffer(Fe10Mod* mod, const char* path, const uint8_t* data, size_t size) {
    if (!mod || !disc_path(path) || (size && !data) || size > maxFileBytes) return FE10_INVALID_ARGUMENT;
    if (mod->failed) return FE10_UNAVAILABLE; // a stopped mod owns nothing
    const std::string key = fe10::vfs::key(path);
    if (key.empty()) return FE10_INVALID_ARGUMENT;
    if (!fe10::vfs::add_buffer(path, std::vector<uint8_t>(data, data + size))) return FE10_ERROR;
    auto& owner = gBufferOwner[key];
    if (owner && owner != mod) {
        owner->buffers.erase(key);
        fprintf(stderr, "fe10: mod '%s' replaces the buffer of mod '%s' on %s\n", mod->manifest.id.c_str(),
                owner->manifest.id.c_str(), key.c_str());
    }
    owner = mod;
    mod->buffers.insert(key);
    return FE10_OK;
}

Fe10Result vfs_remove_buffer(Fe10Mod* mod, const char* path) {
    if (!mod || !disc_path(path)) return FE10_INVALID_ARGUMENT;
    const std::string key = fe10::vfs::key(path);
    if (!mod->buffers.erase(key)) return FE10_NOT_FOUND;
    gBufferOwner.erase(key);
    fe10::vfs::remove_buffer(key);
    return FE10_OK;
}

// A relative path with '/' separators and plain names only.
bool resource_path(const char* path) {
    if (!path || !*path || strlen(path) > 512 || has_control(path)) return false;
    const std::string text(path);
    if (text.find_first_of("\\:") != std::string::npos) return false;
    for (size_t start = 0; start <= text.size();) {
        size_t end = text.find('/', start);
        if (end == std::string::npos) end = text.size();
        const std::string part = text.substr(start, end - start);
        if (part.empty() || part == "." || part == "..") return false;
        start = end + 1;
    }
    return true;
}

Fe10Result vfs_read_resource(Fe10Mod* mod, const char* path, Fe10ByteSink sink, void* user) {
    if (!mod || !sink || !resource_path(path)) return FE10_INVALID_ARGUMENT;
    const fs::path base = host_path(mod->root) / "res";
    const fs::path file = base / path_from_text(path);
    // A link inside res/ must not lead out of it.
    std::error_code ec;
    const auto real = fs::weakly_canonical(file, ec);
    const auto realBase = ec ? fs::path() : fs::weakly_canonical(base, ec);
    if (ec) return FE10_NOT_FOUND;
    const auto relative = real.lexically_relative(realBase);
    if (relative.empty() || *relative.begin() == "..") return FE10_INVALID_ARGUMENT;
    std::vector<uint8_t> data;
    if (!fs::is_regular_file(real, ec)) return FE10_NOT_FOUND;
    if (!read_file(real, maxResourceBytes, data)) return FE10_ERROR;
    sink(user, data.data(), data.size());
    return FE10_OK;
}

/* ---------------------------------------------------------------- storage */
fs::path storage_dir(const Fe10Mod& mod) {
    return host_path(fe10_user_dir()) / "mod-data" / host_path(mod.manifest.id);
}

// Also valid as a file name on Windows: no trailing dot, no device name (NUL, COM1.txt, ...).
bool storage_name(const char* name) {
    if (!word(name, "._-", 64) || name[0] == '.' || name[strlen(name) - 1] == '.') return false;
    std::string stem(name, strcspn(name, "."));
    for (char& c : stem)
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    if (stem == "CON" || stem == "PRN" || stem == "AUX" || stem == "NUL") return false;
    const bool port = stem.size() == 4 && (stem.compare(0, 3, "COM") == 0 || stem.compare(0, 3, "LPT") == 0);
    return !(port && stem[3] >= '1' && stem[3] <= '9');
}

Fe10Result storage_read(Fe10Mod* mod, const char* name, Fe10ByteSink sink, void* user) {
    if (!mod || !sink || !storage_name(name)) return FE10_INVALID_ARGUMENT;
    const fs::path file = storage_dir(*mod) / name;
    std::error_code ec;
    if (!fs::is_regular_file(file, ec)) return FE10_NOT_FOUND;
    std::vector<uint8_t> data;
    if (!read_file(file, maxStorageBytes, data)) return FE10_ERROR;
    sink(user, data.data(), data.size());
    return FE10_OK;
}

Fe10Result storage_write(Fe10Mod* mod, const char* name, const uint8_t* data, size_t size) {
    if (!mod || !storage_name(name) || (size && !data) || size > maxStorageBytes) return FE10_INVALID_ARGUMENT;
    if (mod->failed) return FE10_UNAVAILABLE;
    const fs::path dir = storage_dir(*mod);
    const fs::path file = dir / name;
    std::error_code ec;
    fs::create_directories(dir, ec);
    if (ec) return FE10_ERROR;
    if (!fs::exists(file, ec)) {
        int count = 0; // stored files only: a temporary file left by a crash starts with '.'
        for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec))
            count += it->path().filename().native().front() != '.';
        if (ec || count >= maxStorageFiles) return FE10_ERROR;
    }
    // Names cannot start with '.', so the temporary file never collides with a stored one.
    const fs::path temporary = dir / (std::string(".") + name + ".tmp");
    {
        std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
        if (size) out.write(reinterpret_cast<const char*>(data), static_cast<std::streamsize>(size));
        out.flush();
        if (!out.good()) {
            out.close();
            fs::remove(temporary, ec);
            return FE10_ERROR;
        }
    }
    fs::rename(temporary, file, ec);
    if (ec) {
        fs::remove(temporary, ec);
        return FE10_ERROR;
    }
    return FE10_OK;
}

Fe10Result storage_remove(Fe10Mod* mod, const char* name) {
    if (!mod || !storage_name(name)) return FE10_INVALID_ARGUMENT;
    std::error_code ec;
    const bool removed = fs::remove(storage_dir(*mod) / name, ec);
    return ec ? FE10_ERROR : removed ? FE10_OK : FE10_NOT_FOUND;
}

const Fe10LogService gLog = {FE10_SERVICE_HEADER(Fe10LogService, 1, 0), log_write};
const Fe10HostService gHost = {FE10_SERVICE_HEADER(Fe10HostService, 1, 0), host_port_version, host_mod_folder,
                               host_mod_id, host_mod_name, host_mod_version, host_fail};
const Fe10ConfigService gConfig = {FE10_SERVICE_HEADER(Fe10ConfigService, 1, 0), config_declare, config_get, config_set};
const Fe10VfsService gVfs = {FE10_SERVICE_HEADER(Fe10VfsService, 1, 0), vfs_exists, vfs_read, vfs_add_buffer,
                             vfs_remove_buffer, vfs_read_resource};
const Fe10StorageService gStorage = {FE10_SERVICE_HEADER(Fe10StorageService, 1, 0), storage_read, storage_write,
                                     storage_remove};
} // namespace

namespace fe10::script {

void release(Fe10Mod& mod) {
    for (const auto& key : mod.buffers) {
        const auto owner = gBufferOwner.find(key);
        if (owner == gBufferOwner.end() || owner->second != &mod) continue;
        gBufferOwner.erase(owner);
        fe10::vfs::remove_buffer(key);
    }
    mod.buffers.clear();
}

void fail(Fe10Mod& mod, const std::string& message) {
    if (mod.failed) return;
    mod.failed = true;
    mod.error = message;
    log_write(&mod, FE10_LOG_ERROR, ("stopped: " + message).c_str());
    release(mod);
}

void declare_manifest_settings(Fe10Mod& mod) {
    if (!key_part(mod.manifest.id)) return;
    for (const auto& setting : mod.manifest.settings)
        if (word(setting.name.c_str(), "_-", 64) && setting.type >= FE10_CONFIG_BOOL && setting.type <= FE10_CONFIG_STRING)
            mod.config[setting.name] = {setting.type, setting.fallback};
}

void flush_settings() {
    if (!gSettingsDirty) return;
    gSettingsDirty = false;
    fe10_settings_save();
}

} // namespace fe10::script

extern "C" void fe10_services_init(void) {
    static bool done;
    if (done) return;
    done = true;
    fe10_service_register(FE10_LOG_SERVICE, &gLog.header);
    fe10_service_register(FE10_HOST_SERVICE, &gHost.header);
    fe10_service_register(FE10_CONFIG_SERVICE, &gConfig.header);
    fe10_service_register(FE10_VFS_SERVICE, &gVfs.header);
    fe10_service_register(FE10_STORAGE_SERVICE, &gStorage.header);
}
