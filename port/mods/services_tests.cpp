// Tests of the service registry and the generic services (fe10/svc.h, port/mods/services.cpp).
// The real virtual file system needs the whole game, so this file defines a fake of the
// non-inline fe10::vfs functions: a map of "disc" files with a buffer layer on top.
// Build: services_tests.cpp registry.cpp services.cpp save_service.cpp texture_service.cpp ui_service.cpp
// rvl-extra/settings.cpp (which also defines
// fe10::mods::host_path and path_from_text), -Iport/include -Iport/mods.
#include "script_mod.hpp"

#include "fe10/json.hpp"
#include "fe10/mods.h"
#include "fe10/nand_observer.h"
#include "fe10/texture_backend.h"
#include "fe10/vfs.hpp"

#include <cfloat>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <limits>
#include <map>
#include <set>
#include <string>
#include <vector>

#ifdef _WIN32
#include <stdlib.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif

namespace fs = std::filesystem;

static int gFailures;
// Logs the failing line and continues, so one run reports every failure.
#define CHECK(condition) do { if (!(condition)) { \
    ++gFailures; \
    std::fprintf(stderr, "services test failed on line %d: %s\n", __LINE__, #condition); \
} } while (false)

/* ------------------------------------------------------------ fake VFS */
namespace {
std::map<std::string, std::vector<uint8_t>> gDisc;    // key -> bytes
std::map<std::string, std::vector<uint8_t>> gBuffers; // key -> bytes, on top of the disc
std::set<std::string> gHuge;                          // keys reported as larger than 256 MiB
std::vector<std::string> gAddCalls, gRemoveCalls;
bool gFailAdd;

void reset_vfs() {
    gDisc.clear();
    gBuffers.clear();
    gHuge.clear();
    gAddCalls.clear();
    gRemoveCalls.clear();
    gFailAdd = false;
}
} // namespace

namespace fe10::vfs {
bool resolve(const std::string& path, Source& out) {
    const std::string k = key(path);
    if (k.empty()) return false;
    out = {};
    const auto buffer = gBuffers.find(k);
    if (buffer != gBuffers.end()) {
        out.memory = std::make_shared<const std::vector<uint8_t>>(buffer->second);
        out.length = static_cast<uint32_t>(buffer->second.size());
    } else {
        const auto disc = gDisc.find(k);
        if (disc == gDisc.end()) return false;
        out.host = "disc/" + k;
        out.length = static_cast<uint32_t>(disc->second.size());
    }
    if (gHuge.count(k)) out.length = 0x20000001u; // just above 256 MiB
    return true;
}
bool exists(const std::string& path) {
    Source source;
    return resolve(path, source);
}
bool read(const std::string& path, std::vector<uint8_t>& out) {
    const std::string k = key(path);
    const auto buffer = gBuffers.find(k);
    if (buffer != gBuffers.end()) { out = buffer->second; return true; }
    const auto disc = gDisc.find(k);
    if (disc == gDisc.end()) return false;
    out = disc->second;
    return true;
}
bool read_original(const std::string& path, std::vector<uint8_t>& out) {
    const auto disc = gDisc.find(key(path));
    if (disc == gDisc.end()) return false;
    out = disc->second;
    return true;
}
bool add_buffer(const std::string& path, std::vector<uint8_t>&& bytes) {
    const std::string k = key(path);
    if (k.empty() || gFailAdd) return false;
    gAddCalls.push_back(k);
    gBuffers[k] = std::move(bytes);
    return true;
}
bool remove_buffer(const std::string& path) {
    const std::string k = key(path);
    gRemoveCalls.push_back(k);
    return gBuffers.erase(k) > 0;
}
} // namespace fe10::vfs

/* ------------------------------------------------------------ helpers */
namespace {
struct TestMod : Fe10Mod {
    explicit TestMod(const std::string& folder, const std::string& rootDir = "") {
        manifest.id = folder;
        manifest.packageId = "pkg." + folder;
        manifest.name = "Name of " + folder;
        manifest.version = "1.2.3";
        root = rootDir;
    }
    ~TestMod() { fe10::script::release(*this); }
};

struct Bytes {
    int calls = 0;
    std::vector<uint8_t> data;
};
void sink(void* user, const uint8_t* data, size_t size) {
    auto* bytes = static_cast<Bytes*>(user);
    ++bytes->calls;
    bytes->data.assign(data, data + size);
}
using V = std::vector<uint8_t>;

void set_env(const char* name, const std::string& value) {
#ifdef _WIN32
    _putenv_s(name, value.c_str());
#else
    setenv(name, value.c_str(), 1);
#endif
}

void write_file(const fs::path& path, const std::string& contents) {
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    std::ofstream(path, std::ios::binary).write(contents.data(), static_cast<std::streamsize>(contents.size()));
}
std::string read_text(const fs::path& path) {
    std::ifstream file(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), {}};
}

const Fe10LogService* gLog;
const Fe10HostService* gHost;
const Fe10ConfigService* gConfig;
const Fe10VfsService* gVfs;
const Fe10StorageService* gStorage;
const Fe10TextureService* gTexture;
const Fe10SaveService* gSave;
const Fe10UiService* gUi;

fs::path gSandbox;
fs::path gUserDir;

/* ---- stderr capture (POSIX only; on Windows the log test only checks that nothing crashes) */
struct Capture {
#ifndef _WIN32
    int saved = -1;
    fs::path file;
#endif
    void begin(const fs::path& path) {
#ifndef _WIN32
        file = path;
        std::fflush(stderr);
        saved = dup(2);
        const int fd = open(path.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0600);
        if (fd >= 0) { dup2(fd, 2); close(fd); }
#else
        (void)path;
#endif
    }
    std::string end() {
#ifndef _WIN32
        std::fflush(stderr);
        if (saved >= 0) { dup2(saved, 2); close(saved); saved = -1; }
        return read_text(file);
#else
        return {};
#endif
    }
};
size_t count_of(const std::string& text, char c) {
    size_t n = 0;
    for (char x : text) n += x == c;
    return n;
}

/* ---- config helpers */
Fe10ConfigValue cb(bool v) { Fe10ConfigValue c{}; c.type = FE10_CONFIG_BOOL; c.boolean = v; return c; }
Fe10ConfigValue ci(int64_t v) { Fe10ConfigValue c{}; c.type = FE10_CONFIG_INT; c.integer = v; return c; }
Fe10ConfigValue cf(double v) { Fe10ConfigValue c{}; c.type = FE10_CONFIG_FLOAT; c.number = v; return c; }
Fe10ConfigValue cs(const char* v) { Fe10ConfigValue c{}; c.type = FE10_CONFIG_STRING; c.string = v; return c; }

struct Got {
    Fe10Result result;
    Fe10ConfigValue value;
    std::string text;
};
Got get(Fe10Mod* mod, const char* name) {
    Got got{};
    got.value = {};
    got.result = gConfig->get(mod, name, &got.value);
    if (got.result == FE10_OK && got.value.type == FE10_CONFIG_STRING && got.value.string) got.text = got.value.string;
    return got;
}
Fe10Result declare(Fe10Mod* mod, const char* name, const Fe10ConfigValue& v) { return gConfig->declare(mod, name, &v); }
Fe10Result set(Fe10Mod* mod, const char* name, const Fe10ConfigValue& v) { return gConfig->set(mod, name, &v); }

/* ------------------------------------------------------------ registry */
struct Extended {
    Fe10ServiceHeader header;
    void* first;
    void* second;
};
const Fe10ServiceHeader g1_0 = {sizeof(Fe10ServiceHeader), 1, 0};
const Fe10ServiceHeader g1_2 = {sizeof(Fe10ServiceHeader), 1, 2};
const Fe10ServiceHeader g2_0 = {sizeof(Fe10ServiceHeader), 2, 0};
const Extended gOlder = {{static_cast<uint32_t>(offsetof(Extended, second)), 1, 0}, nullptr, nullptr};
const Extended gFull = {{static_cast<uint32_t>(sizeof(Extended)), 1, 1}, nullptr, nullptr};
const Fe10ServiceHeader gSmall = {sizeof(Fe10ServiceHeader) - 1, 1, 0};

void test_registry() {
    CHECK(fe10_service_register("test.reg-a", &g1_2) == FE10_OK);
    CHECK(fe10_service_find("test.reg-a", 1, 0) == &g1_2);
    CHECK(fe10_service_find("test.reg-a", 1, 1) == &g1_2);  // minMinor lower than provided
    CHECK(fe10_service_find("test.reg-a", 1, 2) == &g1_2);  // equal
    CHECK(fe10_service_find("test.reg-a", 1, 3) == nullptr); // higher
    CHECK(fe10_service_find("test.reg-a", 2, 0) == nullptr); // exact major only
    CHECK(fe10_service_find("test.reg-a", 0, 0) == nullptr);
    CHECK(fe10_service_find("test.reg-missing", 1, 0) == nullptr);
    CHECK(fe10_service_find(nullptr, 1, 0) == nullptr);
    CHECK(fe10_service_find("", 1, 0) == nullptr);

    // two majors of one ID coexist
    CHECK(fe10_service_register("test.reg-a", &g2_0) == FE10_OK);
    CHECK(fe10_service_find("test.reg-a", 1, 0) == &g1_2);
    CHECK(fe10_service_find("test.reg-a", 2, 0) == &g2_0);
    CHECK(fe10_service_find("test.reg-a", 2, 1) == nullptr);

    // the same ID and major is refused, whatever the minor
    CHECK(fe10_service_register("test.reg-a", &g1_0) == FE10_ERROR);
    CHECK(fe10_service_register("test.reg-a", &g1_2) == FE10_ERROR);
    CHECK(fe10_service_find("test.reg-a", 1, 2) == &g1_2);

    // invalid IDs
    CHECK(fe10_service_register("", &g1_0) == FE10_INVALID_ARGUMENT);
    CHECK(fe10_service_register(nullptr, &g1_0) == FE10_INVALID_ARGUMENT);
    CHECK(fe10_service_register(std::string(64, 'a').c_str(), &g1_0) == FE10_INVALID_ARGUMENT);
    CHECK(fe10_service_register(std::string(63, 'a').c_str(), &g1_0) == FE10_OK);
    CHECK(fe10_service_register("test.Upper", &g1_0) == FE10_INVALID_ARGUMENT);
    CHECK(fe10_service_register("test space", &g1_0) == FE10_INVALID_ARGUMENT);
    CHECK(fe10_service_register("test/slash", &g1_0) == FE10_INVALID_ARGUMENT);
    CHECK(fe10_service_register("test.ok_id-1", &g1_0) == FE10_OK);
    CHECK(fe10_service_find("test.Upper", 1, 0) == nullptr);

    // a header smaller than itself, or no service
    CHECK(fe10_service_register("test.small", &gSmall) == FE10_INVALID_ARGUMENT);
    CHECK(fe10_service_find("test.small", 1, 0) == nullptr);
    CHECK(fe10_service_register("test.null", nullptr) == FE10_INVALID_ARGUMENT);

    // FE10_SERVICE_HAS against a provider that built an older struct
    CHECK(fe10_service_register("test.ext-old", &gOlder.header) == FE10_OK);
    CHECK(fe10_service_register("test.ext-new", &gFull.header) == FE10_OK);
    const auto* older = fe10_service_find("test.ext-old", 1, 0);
    const auto* full = fe10_service_find("test.ext-new", 1, 1);
    CHECK(older && full);
    CHECK(FE10_SERVICE_HAS(older, Extended, first));
    CHECK(!FE10_SERVICE_HAS(older, Extended, second));
    CHECK(FE10_SERVICE_HAS(full, Extended, first));
    CHECK(FE10_SERVICE_HAS(full, Extended, second));
    CHECK(!FE10_SERVICE_HAS(static_cast<const Fe10ServiceHeader*>(nullptr), Extended, first));
}

void test_services_init() {
    fe10_services_init();
    fe10_services_init(); // idempotent
    const char* ids[] = {FE10_LOG_SERVICE,     FE10_HOST_SERVICE,    FE10_CONFIG_SERVICE, FE10_VFS_SERVICE,
                         FE10_STORAGE_SERVICE, FE10_TEXTURE_SERVICE, FE10_SAVE_SERVICE,   FE10_UI_SERVICE};
    for (const char* id : ids) {
        const auto* service = fe10_service_find(id, 1, 0);
        CHECK(service != nullptr);
        CHECK(service && service->major == 1 && service->minor == 0);
        CHECK(fe10_service_find(id, 2, 0) == nullptr);
        CHECK(fe10_service_find(id, 1, 1) == nullptr);
        // each ID is registered exactly once
        CHECK(service && fe10_service_register(id, service) == FE10_ERROR);
    }
    gLog = reinterpret_cast<const Fe10LogService*>(fe10_service_find(FE10_LOG_SERVICE, 1, 0));
    gHost = reinterpret_cast<const Fe10HostService*>(fe10_service_find(FE10_HOST_SERVICE, 1, 0));
    gConfig = reinterpret_cast<const Fe10ConfigService*>(fe10_service_find(FE10_CONFIG_SERVICE, 1, 0));
    gVfs = reinterpret_cast<const Fe10VfsService*>(fe10_service_find(FE10_VFS_SERVICE, 1, 0));
    gStorage = reinterpret_cast<const Fe10StorageService*>(fe10_service_find(FE10_STORAGE_SERVICE, 1, 0));
    CHECK(gLog && gLog->header.size == sizeof(Fe10LogService) && gLog->write);
    CHECK(gHost && gHost->header.size == sizeof(Fe10HostService));
    CHECK(gConfig && gConfig->header.size == sizeof(Fe10ConfigService));
    CHECK(gVfs && gVfs->header.size == sizeof(Fe10VfsService));
    CHECK(gStorage && gStorage->header.size == sizeof(Fe10StorageService));
    gTexture = reinterpret_cast<const Fe10TextureService*>(fe10_service_find(FE10_TEXTURE_SERVICE, 1, 0));
    gSave = reinterpret_cast<const Fe10SaveService*>(fe10_service_find(FE10_SAVE_SERVICE, 1, 0));
    gUi = reinterpret_cast<const Fe10UiService*>(fe10_service_find(FE10_UI_SERVICE, 1, 0));
    CHECK(gTexture && gTexture->header.size == sizeof(Fe10TextureService));
    CHECK(gSave && gSave->header.size == sizeof(Fe10SaveService));
    CHECK(gUi && gUi->header.size == sizeof(Fe10UiService));
}

/* ------------------------------------------------------------ log */
void test_log() {
    TestMod mod("logmod");
    Capture capture;
    capture.begin(gSandbox / "stderr.txt");
    gLog->write(&mod, FE10_LOG_INFO, "hello");
    gLog->write(&mod, FE10_LOG_DEBUG, "dbg");
    gLog->write(&mod, FE10_LOG_WARN, "wrn");
    gLog->write(&mod, FE10_LOG_ERROR, "err");
    gLog->write(&mod, -5, "below");
    gLog->write(&mod, 99, "above");
    gLog->write(&mod, INT32_MIN, "min");
    gLog->write(&mod, INT32_MAX, "max");
    gLog->write(&mod, FE10_LOG_INFO, nullptr);
    gLog->write(nullptr, FE10_LOG_INFO, "no mod");
    gLog->write(nullptr, FE10_LOG_INFO, nullptr);
    const std::string head = capture.end();
    capture.begin(gSandbox / "stderr2.txt");
    gLog->write(&mod, FE10_LOG_INFO, "a\nb\r\nc\x01" "d");
    const std::string newlines = capture.end();
    capture.begin(gSandbox / "stderr3.txt");
    gLog->write(&mod, FE10_LOG_INFO, std::string(100000, 'A').c_str());
    const std::string longLine = capture.end();
#ifndef _WIN32
    CHECK(head.find("mod 'logmod' info: hello\n") != std::string::npos);
    CHECK(head.find("debug: dbg") != std::string::npos);
    CHECK(head.find("warn: wrn") != std::string::npos);
    CHECK(head.find("error: err") != std::string::npos);
    CHECK(head.find("debug: below") != std::string::npos);  // clamped
    CHECK(head.find("error: above") != std::string::npos);
    CHECK(head.find("mod '?'") != std::string::npos);
    CHECK(count_of(head, '\n') == 11); // one line per call
    CHECK(count_of(newlines, '\n') == 1);
    CHECK(newlines.find("a b  c d") != std::string::npos);
    CHECK(count_of(longLine, 'A') == 4096); // "Long text is cut"
    CHECK(count_of(longLine, '\n') == 1);
#else
    (void)head; (void)newlines; (void)longLine;
#endif
}

/* ------------------------------------------------------------ host */
void test_host() {
    reset_vfs();
    TestMod mod("folder-a");
    CHECK(gHost->port_version() && std::strcmp(gHost->port_version(), fe10::mods::portVersion) == 0);
    CHECK(std::strcmp(gHost->mod_folder(&mod), "folder-a") == 0);
    CHECK(std::strcmp(gHost->mod_id(&mod), "pkg.folder-a") == 0);
    CHECK(std::strcmp(gHost->mod_name(&mod), "Name of folder-a") == 0);
    CHECK(std::strcmp(gHost->mod_version(&mod), "1.2.3") == 0);
    CHECK(gHost->mod_folder(nullptr) != nullptr); // no crash on a null mod
    gHost->fail(nullptr, "x");

    const V data = {1, 2, 3};
    CHECK(gVfs->add_buffer(&mod, "Host/a.bin", data.data(), data.size()) == FE10_OK);
    CHECK(gVfs->add_buffer(&mod, "Host/b.bin", data.data(), data.size()) == FE10_OK);
    CHECK(gBuffers.size() == 2);
    Capture capture;
    capture.begin(gSandbox / "stderr4.txt");
    gHost->fail(&mod, "boom");
    gHost->fail(&mod, "second");
    capture.end();
    CHECK(mod.failed);
    CHECK(mod.error == "boom"); // the first message is kept
    CHECK(gBuffers.empty());
    CHECK(mod.buffers.empty());
    CHECK(gVfs->add_buffer(&mod, "Host/c.bin", data.data(), data.size()) == FE10_UNAVAILABLE); // a failed mod adds nothing
    CHECK(gBuffers.empty());

    TestMod other("folder-b");
    capture.begin(gSandbox / "stderr5.txt");
    gHost->fail(&other, nullptr);
    capture.end();
    CHECK(other.failed && other.error.empty());
}

/* ------------------------------------------------------------ config */
void test_config_names_and_types() {
    TestMod mod("cfg");
    // name validation
    const std::string long64(64, 'n'), long65(65, 'n');
    CHECK(declare(&mod, "", cb(true)) == FE10_INVALID_ARGUMENT);
    CHECK(declare(&mod, long65.c_str(), cb(true)) == FE10_INVALID_ARGUMENT);
    CHECK(declare(&mod, "has space", cb(true)) == FE10_INVALID_ARGUMENT);
    CHECK(declare(&mod, "has.dot", cb(true)) == FE10_INVALID_ARGUMENT);
    CHECK(declare(&mod, "a=b", cb(true)) == FE10_INVALID_ARGUMENT);
    CHECK(declare(&mod, "a\nb", cb(true)) == FE10_INVALID_ARGUMENT);
    CHECK(declare(&mod, "a/b", cb(true)) == FE10_INVALID_ARGUMENT);
    CHECK(declare(&mod, nullptr, cb(true)) == FE10_INVALID_ARGUMENT);
    CHECK(gConfig->declare(&mod, "x", nullptr) == FE10_INVALID_ARGUMENT);
    { const Fe10ConfigValue v = cb(true); CHECK(gConfig->declare(nullptr, "x", &v) == FE10_INVALID_ARGUMENT); }
    CHECK(declare(&mod, long64.c_str(), cb(true)) == FE10_OK);
    CHECK(declare(&mod, "Ok_name-9", cb(true)) == FE10_OK);
    Fe10ConfigValue badType{};
    badType.type = 9;
    CHECK(declare(&mod, "badtype", badType) == FE10_INVALID_ARGUMENT);

    // defaults of the four types
    CHECK(declare(&mod, "b", cb(true)) == FE10_OK);
    CHECK(declare(&mod, "i", ci(-7)) == FE10_OK);
    CHECK(declare(&mod, "f", cf(2.5)) == FE10_OK);
    CHECK(declare(&mod, "s", cs("dflt")) == FE10_OK);
    CHECK(declare(&mod, "e", cs("")) == FE10_OK);
    Got g = get(&mod, "b");
    CHECK(g.result == FE10_OK && g.value.type == FE10_CONFIG_BOOL && g.value.boolean == 1);
    g = get(&mod, "i");
    CHECK(g.result == FE10_OK && g.value.type == FE10_CONFIG_INT && g.value.integer == -7);
    g = get(&mod, "f");
    CHECK(g.result == FE10_OK && g.value.type == FE10_CONFIG_FLOAT && g.value.number == 2.5);
    g = get(&mod, "s");
    CHECK(g.result == FE10_OK && g.value.type == FE10_CONFIG_STRING && g.text == "dflt");
    g = get(&mod, "e");
    CHECK(g.result == FE10_OK && g.value.string && g.text.empty());

    // undeclared / bad arguments
    CHECK(get(&mod, "undeclared").result == FE10_NOT_FOUND);
    CHECK(set(&mod, "undeclared", cb(true)) == FE10_NOT_FOUND);
    CHECK(gConfig->get(&mod, nullptr, &g.value) == FE10_INVALID_ARGUMENT);
    CHECK(gConfig->get(&mod, "b", nullptr) == FE10_INVALID_ARGUMENT);
    CHECK(gConfig->get(nullptr, "b", &g.value) == FE10_INVALID_ARGUMENT);
    CHECK(gConfig->set(&mod, "b", nullptr) == FE10_INVALID_ARGUMENT);

    // round trips
    for (bool v : {false, true}) {
        CHECK(set(&mod, "b", cb(v)) == FE10_OK);
        g = get(&mod, "b");
        CHECK(g.result == FE10_OK && (g.value.boolean != 0) == v);
    }
    for (int64_t v : {INT64_MIN, INT64_MAX, int64_t(0), int64_t(-1), int64_t(1) << 40}) {
        CHECK(set(&mod, "i", ci(v)) == FE10_OK);
        g = get(&mod, "i");
        CHECK(g.result == FE10_OK && g.value.integer == v);
    }
    for (double v : {0.1, 1e300, -1e-300, 0.0, DBL_MAX, DBL_MIN, 5e-324, -3.141592653589793, 1.0 / 3.0}) {
        CHECK(set(&mod, "f", cf(v)) == FE10_OK);
        g = get(&mod, "f");
        CHECK(g.result == FE10_OK && g.value.number == v);
    }
    const std::string max(1024, 'x');
    for (const std::string& v : {std::string(""), std::string("plain"), std::string("with inner  spaces"),
                                 std::string("h\xC3\xA9llo"), max}) {
        CHECK(set(&mod, "s", cs(v.c_str())) == FE10_OK);
        g = get(&mod, "s");
        CHECK(g.result == FE10_OK && g.text == v);
    }

    // type mismatch refused, value unchanged
    CHECK(set(&mod, "s", cs("kept")) == FE10_OK);
    CHECK(set(&mod, "s", ci(1)) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "i", cs("1")) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "b", cf(1.0)) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "f", ci(1)) == FE10_INVALID_ARGUMENT);
    CHECK(get(&mod, "s").text == "kept");
    Fe10ConfigValue unknownType{};
    unknownType.type = 42;
    CHECK(set(&mod, "i", unknownType) == FE10_INVALID_ARGUMENT);

    // strings the service refuses
    const std::string over(1025, 'y');
    CHECK(set(&mod, "s", cs(over.c_str())) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "s", cs("a\x01" "b")) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "s", cs("a\tb")) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "s", cs("a\nb")) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "s", cs("a\rb")) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "s", cs("a\x7F" "b")) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "s", cs(" lead")) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "s", cs("trail ")) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "s", cs(" ")) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "s", cs(nullptr)) == FE10_INVALID_ARGUMENT);
    CHECK(declare(&mod, "bad-default", cs("x\ny")) == FE10_INVALID_ARGUMENT);
    CHECK(get(&mod, "bad-default").result == FE10_NOT_FOUND);
    CHECK(get(&mod, "s").text == "kept");

    // non-finite floats
    const double nan = std::numeric_limits<double>::quiet_NaN(), inf = std::numeric_limits<double>::infinity();
    CHECK(set(&mod, "f", cf(nan)) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "f", cf(inf)) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "f", cf(-inf)) == FE10_INVALID_ARGUMENT);
    CHECK(declare(&mod, "nan-default", cf(nan)) == FE10_INVALID_ARGUMENT);

    // redeclare: same type replaces the default, another type is refused
    CHECK(declare(&mod, "r", ci(1)) == FE10_OK);
    CHECK(get(&mod, "r").value.integer == 1);
    CHECK(declare(&mod, "r", ci(2)) == FE10_OK);
    CHECK(get(&mod, "r").value.integer == 2);
    CHECK(declare(&mod, "r", cs("two")) == FE10_INVALID_ARGUMENT);
    CHECK(declare(&mod, "r", cb(true)) == FE10_INVALID_ARGUMENT);
    CHECK(get(&mod, "r").value.type == FE10_CONFIG_INT && get(&mod, "r").value.integer == 2);
    CHECK(set(&mod, "r", ci(5)) == FE10_OK);
    CHECK(declare(&mod, "r", ci(9)) == FE10_OK);
    CHECK(get(&mod, "r").value.integer == 5); // a stored value still wins over the new default
}

void test_config_garbage_and_isolation() {
    TestMod mod("garb");
    CHECK(declare(&mod, "b", cb(true)) == FE10_OK);
    CHECK(declare(&mod, "i", ci(11)) == FE10_OK);
    CHECK(declare(&mod, "f", cf(1.5)) == FE10_OK);
    CHECK(declare(&mod, "s", cs("dflt")) == FE10_OK);
    const char* const badBool[] = {"maybe", "", "2", "ON "};
    for (const char* bad : badBool) {
        fe10_setting_set("mod-config.garb.b", bad);
        Got g = get(&mod, "b");
        CHECK(g.result == FE10_OK && g.value.boolean == 1);
    }
    const char* const badInt[] = {"abc", "", "12abc", "1.5", "+5", "99999999999999999999", " 7", "0x10"};
    for (const char* bad : badInt) {
        fe10_setting_set("mod-config.garb.i", bad);
        Got g = get(&mod, "i");
        CHECK(g.result == FE10_OK && g.value.integer == 11);
    }
    const char* const badFloat[] = {"abc", "", "nan", "inf", "-inf", "1.5x", "1e999"};
    for (const char* bad : badFloat) {
        fe10_setting_set("mod-config.garb.f", bad);
        Got g = get(&mod, "f");
        CHECK(g.result == FE10_OK && g.value.number == 1.5);
    }
    // a valid hand-edited value is accepted
    fe10_setting_set("mod-config.garb.i", "42");
    CHECK(get(&mod, "i").value.integer == 42);
    fe10_setting_set("mod-config.garb.b", "off");
    CHECK(get(&mod, "b").value.boolean == 0);
    fe10_setting_set("mod-config.garb.s", "edited");
    CHECK(get(&mod, "s").text == "edited");

    // two mods with the same setting name do not share values
    TestMod a("iso-a"), b("iso-b");
    CHECK(declare(&a, "volume", ci(1)) == FE10_OK);
    CHECK(declare(&b, "volume", ci(1)) == FE10_OK);
    CHECK(set(&a, "volume", ci(10)) == FE10_OK);
    CHECK(get(&a, "volume").value.integer == 10);
    CHECK(get(&b, "volume").value.integer == 1);
    CHECK(set(&b, "volume", ci(20)) == FE10_OK);
    CHECK(get(&a, "volume").value.integer == 10);
    CHECK(get(&b, "volume").value.integer == 20);
    CHECK(std::strcmp(fe10_setting("mod-config.iso-a.volume", "?"), "10") == 0); // key "mod-config.<folder>.<name>"

    // folder names that would break an INI line
    for (const char* folder : {"bad=name", "bad[x", "bad;x", "bad#x", "bad\nx", " lead", "trail ", ""}) {
        TestMod bad(folder);
        CHECK(declare(&bad, "x", cb(true)) == FE10_UNAVAILABLE);
        CHECK(get(&bad, "x").result == FE10_NOT_FOUND);
    }
    CHECK(fe10_setting("mod-config.bad.x", nullptr) == nullptr);
}

void test_config_injection_and_flush() {
    const fs::path ini = gUserDir / "settings.ini";
    // dirty flag: start clean, and show that nothing is written without a change
    fe10::script::flush_settings();
    std::error_code ec;
    fs::remove(ini, ec);
    fe10::script::flush_settings();
    CHECK(!fs::exists(ini));

    TestMod mod("inj");
    CHECK(declare(&mod, "s", cs("start")) == FE10_OK);
    CHECK(declare(&mod, "n", ci(3)) == FE10_OK);
    CHECK(declare(&mod, "f", cf(0.1)) == FE10_OK);
    CHECK(declare(&mod, "b", cb(false)) == FE10_OK);
    fe10::script::flush_settings();
    CHECK(!fs::exists(ini)); // declare changes nothing

    // refused values change nothing and do not mark settings as changed
    CHECK(set(&mod, "s", cs("x\n[graphics]\nvsync = off")) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "s", cs("x\r[graphics]\rvsync = off")) == FE10_INVALID_ARGUMENT);
    CHECK(set(&mod, "n", cs("1")) == FE10_INVALID_ARGUMENT);
    fe10::script::flush_settings();
    CHECK(!fs::exists(ini));

    // a legitimate change is written, once
    CHECK(set(&mod, "s", cs("kept value")) == FE10_OK);
    CHECK(set(&mod, "n", ci(INT64_MIN)) == FE10_OK);
    CHECK(set(&mod, "f", cf(0.1)) == FE10_OK);
    CHECK(set(&mod, "b", cb(true)) == FE10_OK);
    fe10::script::flush_settings();
    CHECK(fs::exists(ini));
    const std::string first = read_text(ini);
    fs::remove(ini, ec);
    fe10::script::flush_settings();
    CHECK(!fs::exists(ini)); // nothing changed since the last flush: not rewritten
    CHECK(set(&mod, "n", ci(4)) == FE10_OK);
    fe10::script::flush_settings();
    CHECK(fs::exists(ini));
    CHECK(read_text(ini) != first); // n = 4 now

    // the file holds no section but mod-config, and no injected key
    const std::string text = read_text(ini);
    size_t pos = 0;
    while (pos < text.size()) {
        size_t end = text.find('\n', pos);
        if (end == std::string::npos) end = text.size();
        std::string line = text.substr(pos, end - pos);
        if (!line.empty() && line.back() == '\r') line.pop_back(); // text mode on Windows
        if (!line.empty() && line[0] == '[') CHECK(line == "[mod-config]");
        pos = end + 1;
    }
    CHECK(text.find("vsync") == std::string::npos);
    CHECK(!fs::exists(gUserDir / "settings.ini.tmp"));
    fe10_settings_load();
    CHECK(std::strcmp(fe10_setting("graphics.vsync", "unset"), "unset") == 0);
    CHECK(std::strcmp(fe10_setting("vsync", "unset"), "unset") == 0);
    CHECK(get(&mod, "s").text == "kept value");
    CHECK(get(&mod, "n").value.integer == 4);

    // whatever the service accepts must read back unchanged from the file
    const char* const tricky[] = {"x=y", "[graphics]", ";comment", "#comment", "a;b", "a #b", "key = value", "a ;b", "q ; r", "'", "\"quoted\"", "%s%n", "\\n", "tab\\t"};
    for (const char* value : tricky) {
        const Fe10Result r = set(&mod, "s", cs(value));
        if (r != FE10_OK) continue; // refusing is allowed
        fe10::script::flush_settings();
        fe10_settings_load();
        const Got g = get(&mod, "s");
        if (g.text != value)
            std::fprintf(stderr, "round trip of accepted string '%s' through settings.ini gave '%s'\n", value, g.text.c_str());
        // A value accepted by set() must read back identically after a save and reload. settings.ini
        // cuts a value at " ;", so the service refuses such strings (found by this test).
        CHECK(g.result == FE10_OK && g.text == value);
        CHECK(std::strcmp(fe10_setting("graphics.vsync", "unset"), "unset") == 0);
    }
    // all values still round trip through the file
    CHECK(set(&mod, "s", cs("final")) == FE10_OK);
    CHECK(set(&mod, "n", ci(INT64_MAX)) == FE10_OK);
    CHECK(set(&mod, "f", cf(1e300)) == FE10_OK);
    CHECK(set(&mod, "b", cb(false)) == FE10_OK);
    fe10::script::flush_settings();
    fe10_settings_load();
    CHECK(get(&mod, "s").text == "final");
    CHECK(get(&mod, "n").value.integer == INT64_MAX);
    CHECK(get(&mod, "f").value.number == 1e300);
    CHECK(get(&mod, "b").value.boolean == 0);
}

/* ------------------------------------------------------------ vfs */
void test_vfs() {
    reset_vfs();
    gDisc["scripts/a.bin"] = {1, 2, 3};
    gDisc["big/huge.bin"] = {1};
    gHuge.insert("big/huge.bin");
    TestMod mod("vfs");

    // exists / read: current vs original, not found
    CHECK(gVfs->exists(&mod, "Scripts/a.bin") == 1);
    CHECK(gVfs->exists(&mod, "/SCRIPTS/A.BIN") == 1);
    CHECK(gVfs->exists(&mod, "Scripts/none.bin") == 0);
    Bytes out;
    CHECK(gVfs->read(&mod, "Scripts/a.bin", 0, sink, &out) == FE10_OK && out.calls == 1 && out.data == V({1, 2, 3}));
    out = {};
    CHECK(gVfs->read(&mod, "Scripts/a.bin", 1, sink, &out) == FE10_OK && out.data == V({1, 2, 3}));
    out = {};
    CHECK(gVfs->read(&mod, "Scripts/none.bin", 0, sink, &out) == FE10_NOT_FOUND && out.calls == 0);
    CHECK(gVfs->read(&mod, "Scripts/none.bin", 1, sink, &out) == FE10_NOT_FOUND && out.calls == 0);
    CHECK(gVfs->read(&mod, "big/huge.bin", 0, sink, &out) == FE10_INVALID_ARGUMENT && out.calls == 0);
    CHECK(gVfs->read(&mod, "Scripts/a.bin", 0, nullptr, nullptr) == FE10_INVALID_ARGUMENT);
    CHECK(gVfs->read(nullptr, "Scripts/a.bin", 0, sink, &out) == FE10_INVALID_ARGUMENT);

    // invalid paths
    const std::string p513(513, 'a'), p512(512, 'a');
    const V one = {7};
    for (const char* bad : {static_cast<const char*>(nullptr), "", "a\x01" "b", "a\nb", "a\x7F" "b"}) {
        CHECK(gVfs->exists(&mod, bad) == 0);
        CHECK(gVfs->read(&mod, bad, 0, sink, &out) == FE10_INVALID_ARGUMENT);
        CHECK(gVfs->add_buffer(&mod, bad, one.data(), one.size()) == FE10_INVALID_ARGUMENT);
        CHECK(gVfs->remove_buffer(&mod, bad) == FE10_INVALID_ARGUMENT);
    }
    CHECK(gVfs->exists(&mod, p513.c_str()) == 0);
    CHECK(gVfs->read(&mod, p513.c_str(), 0, sink, &out) == FE10_INVALID_ARGUMENT);
    CHECK(gVfs->add_buffer(&mod, p513.c_str(), one.data(), one.size()) == FE10_INVALID_ARGUMENT);
    CHECK(gVfs->remove_buffer(&mod, p513.c_str()) == FE10_INVALID_ARGUMENT);
    CHECK(gVfs->add_buffer(&mod, "/", one.data(), one.size()) == FE10_INVALID_ARGUMENT); // empty key
    CHECK(gAddCalls.empty());
    CHECK(gVfs->add_buffer(&mod, p512.c_str(), one.data(), one.size()) == FE10_OK);
    CHECK(gVfs->remove_buffer(&mod, p512.c_str()) == FE10_OK);
    gAddCalls.clear();
    gRemoveCalls.clear();

    // add_buffer replaces a disc file and adds a new one; the data is copied
    V source = {9, 8, 7, 6};
    CHECK(gVfs->add_buffer(&mod, "Scripts/a.bin", source.data(), source.size()) == FE10_OK);
    source[0] = 0xFF;
    source.assign(8, 0xEE);
    out = {};
    CHECK(gVfs->read(&mod, "scripts/a.bin", 0, sink, &out) == FE10_OK && out.data == V({9, 8, 7, 6}));
    out = {};
    CHECK(gVfs->read(&mod, "scripts/a.bin", 1, sink, &out) == FE10_OK && out.data == V({1, 2, 3}));
    CHECK(gBuffers["scripts/a.bin"] == V({9, 8, 7, 6}));
    CHECK(gAddCalls.size() == 1 && gAddCalls[0] == "scripts/a.bin");
    CHECK(gVfs->add_buffer(&mod, "New/File.bin", one.data(), one.size()) == FE10_OK);
    CHECK(gVfs->exists(&mod, "new/file.bin") == 1);
    out = {};
    CHECK(gVfs->read(&mod, "New/File.bin", 1, sink, &out) == FE10_NOT_FOUND && out.calls == 0); // not on the disc
    CHECK(gVfs->add_buffer(&mod, "New/Empty.bin", nullptr, 0) == FE10_OK);
    out = {};
    CHECK(gVfs->read(&mod, "New/Empty.bin", 0, sink, &out) == FE10_OK && out.calls == 1 && out.data.empty());
    CHECK(gVfs->add_buffer(&mod, "New/Null.bin", nullptr, 4) == FE10_INVALID_ARGUMENT);
    CHECK(gVfs->add_buffer(nullptr, "New/Mod.bin", one.data(), 1) == FE10_INVALID_ARGUMENT);
    CHECK(mod.buffers.size() == 3);

    // replacing its own buffer keeps it the mod's
    const V two = {5, 5};
    CHECK(gVfs->add_buffer(&mod, "Scripts/A.bin", two.data(), two.size()) == FE10_OK);
    CHECK(gBuffers["scripts/a.bin"] == two);
    CHECK(mod.buffers.size() == 3);

    // a failing VFS add is an error and records no ownership
    gFailAdd = true;
    CHECK(gVfs->add_buffer(&mod, "New/Fail.bin", one.data(), 1) == FE10_ERROR);
    gFailAdd = false;
    CHECK(mod.buffers.count("new/fail.bin") == 0);
    {
        TestMod thief("thief");
        // remove_buffer only for the mod's own buffers
        CHECK(gVfs->remove_buffer(&thief, "Scripts/a.bin") == FE10_NOT_FOUND);
        CHECK(gBuffers.count("scripts/a.bin") == 1);
    }

    // remove_buffer: the disc file returns, a buffer-only file disappears
    gRemoveCalls.clear();
    CHECK(gVfs->remove_buffer(&mod, "SCRIPTS/a.bin") == FE10_OK);
    out = {};
    CHECK(gVfs->read(&mod, "Scripts/a.bin", 0, sink, &out) == FE10_OK && out.data == V({1, 2, 3}));
    CHECK(gRemoveCalls.size() == 1 && gRemoveCalls[0] == "scripts/a.bin");
    CHECK(gVfs->remove_buffer(&mod, "Scripts/a.bin") == FE10_NOT_FOUND); // already removed
    CHECK(gVfs->remove_buffer(&mod, "Scripts/never.bin") == FE10_NOT_FOUND);
    CHECK(gVfs->remove_buffer(&mod, "New/File.bin") == FE10_OK);
    CHECK(gVfs->exists(&mod, "New/File.bin") == 0);
    CHECK(gVfs->remove_buffer(&mod, "Scripts/a.bin") == FE10_NOT_FOUND); // a disc file without a buffer
    CHECK(gDisc.count("scripts/a.bin") == 1);

    // takeover: a second mod buffering the same path (other letter case) owns it
    reset_vfs();
    gDisc["data/x.bin"] = {1};
    {
        TestMod first("own-a"), second("own-b");
        const V da = {0xA}, db = {0xB};
        CHECK(gVfs->add_buffer(&first, "Data/X.bin", da.data(), da.size()) == FE10_OK);
        CHECK(gVfs->add_buffer(&second, "data/x.BIN", db.data(), db.size()) == FE10_OK);
        CHECK(gBuffers["data/x.bin"] == db); // the later buffer wins
        CHECK(first.buffers.empty() && second.buffers.size() == 1);
        CHECK(gVfs->remove_buffer(&first, "Data/X.bin") == FE10_NOT_FOUND);
        CHECK(gBuffers.count("data/x.bin") == 1);
        fe10::script::release(first);
        CHECK(gBuffers.count("data/x.bin") == 1 && gBuffers["data/x.bin"] == db); // the first mod's release leaves it
        fe10::script::release(second);
        CHECK(gBuffers.count("data/x.bin") == 0);
        Bytes got;
        CHECK(gVfs->read(&first, "Data/X.bin", 0, sink, &got) == FE10_OK && got.data == V({1}));
        // the path can be taken again after a release
        CHECK(gVfs->add_buffer(&first, "Data/X.bin", da.data(), da.size()) == FE10_OK);
        CHECK(gVfs->remove_buffer(&first, "Data/X.bin") == FE10_OK);
        CHECK(gBuffers.empty());
    }
    // a mod stopping by fail() while another owns the path leaves that path alone
    {
        TestMod first("fail-a"), second("fail-b");
        const V da = {1}, db = {2};
        CHECK(gVfs->add_buffer(&first, "P/q.bin", da.data(), da.size()) == FE10_OK);
        CHECK(gVfs->add_buffer(&first, "P/r.bin", da.data(), da.size()) == FE10_OK);
        CHECK(gVfs->add_buffer(&second, "p/Q.bin", db.data(), db.size()) == FE10_OK);
        Capture capture;
        capture.begin(gSandbox / "stderr6.txt");
        fe10::script::fail(first, "stop");
        capture.end();
        CHECK(gBuffers.count("p/q.bin") == 1 && gBuffers.count("p/r.bin") == 0);
        CHECK(gVfs->add_buffer(&first, "P/s.bin", da.data(), da.size()) != FE10_OK);
        CHECK(gBuffers.count("p/s.bin") == 0);
    }
    CHECK(gBuffers.empty()); // every TestMod released what it owned
}

void test_vfs_resources() {
    const fs::path root = gSandbox / "modroot";
    write_file(root / "res" / "a.txt", "alpha");
    write_file(root / "res" / "sub" / "dir" / "b.bin", std::string("b\0b", 3));
    write_file(root / "res" / "empty.bin", "");
    write_file(root / "secret.txt", "secret");
    write_file(gSandbox / "outside" / "x.txt", "outside");
    TestMod mod("resmod", root.string());
    Bytes out;
    CHECK(gVfs->read_resource(&mod, "a.txt", sink, &out) == FE10_OK && out.calls == 1 &&
          std::string(out.data.begin(), out.data.end()) == "alpha");
    out = {};
    CHECK(gVfs->read_resource(&mod, "sub/dir/b.bin", sink, &out) == FE10_OK && out.data == V({'b', 0, 'b'}));
    out = {};
    CHECK(gVfs->read_resource(&mod, "empty.bin", sink, &out) == FE10_OK && out.calls == 1 && out.data.empty());

    for (const char* bad : {static_cast<const char*>(nullptr), "", "/a.txt", "/etc/passwd", "C:/a.txt", "C:a.txt", "a.txt:stream",
                            "../secret.txt", "sub/../a.txt", "..", ".", "./a.txt", "sub/./dir/b.bin", "sub//dir/b.bin",
                            "sub\\dir\\b.bin", "a.txt/", "sub/", "//a.txt", "a\x01.txt", "a\n.txt"}) {
        out = {};
        CHECK(gVfs->read_resource(&mod, bad, sink, &out) == FE10_INVALID_ARGUMENT);
        CHECK(out.calls == 0);
    }
    CHECK(gVfs->read_resource(&mod, std::string(513, 'a').c_str(), sink, &out) == FE10_INVALID_ARGUMENT);
    CHECK(gVfs->read_resource(&mod, "a.txt", nullptr, nullptr) == FE10_INVALID_ARGUMENT);
    CHECK(gVfs->read_resource(nullptr, "a.txt", sink, &out) == FE10_INVALID_ARGUMENT);
    out = {};
    CHECK(gVfs->read_resource(&mod, "missing.txt", sink, &out) == FE10_NOT_FOUND && out.calls == 0);
    CHECK(gVfs->read_resource(&mod, "sub/missing/x.txt", sink, &out) == FE10_NOT_FOUND);
    CHECK(gVfs->read_resource(&mod, "sub", sink, &out) == FE10_NOT_FOUND); // a directory is not a file
    CHECK(gVfs->read_resource(&mod, "secret.txt", sink, &out) == FE10_NOT_FOUND); // files beside res/ are not resources
    TestMod nores("nores", (gSandbox / "no-such-mod").string());
    CHECK(gVfs->read_resource(&nores, "a.txt", sink, &out) == FE10_NOT_FOUND);

#ifndef _WIN32
    std::error_code ec;
    fs::create_symlink("../secret.txt", root / "res" / "link.txt", ec);
    CHECK(!ec);
    fs::create_directory_symlink("../../outside", root / "res" / "dlink", ec);
    CHECK(!ec);
    fs::create_symlink("a.txt", root / "res" / "inlink.txt", ec);
    CHECK(!ec);
    out = {};
    CHECK(gVfs->read_resource(&mod, "link.txt", sink, &out) == FE10_INVALID_ARGUMENT && out.calls == 0);
    CHECK(gVfs->read_resource(&mod, "dlink/x.txt", sink, &out) == FE10_INVALID_ARGUMENT && out.calls == 0);
    CHECK(gVfs->read_resource(&mod, "dlink/none.txt", sink, &out) == FE10_INVALID_ARGUMENT && out.calls == 0);
    CHECK(gVfs->read_resource(&mod, "inlink.txt", sink, &out) == FE10_OK && out.calls == 1 &&
          std::string(out.data.begin(), out.data.end()) == "alpha"); // a link that stays inside res/ is fine
#endif
}

/* ------------------------------------------------------------ storage */
void test_storage() {
    TestMod mod("store"), other("store2");
    const fs::path dir = gUserDir / "mod-data" / "store";
    const V one = {1};

    // names
    for (const char* bad : {static_cast<const char*>(nullptr), "", ".hidden", ".", "..", "a/b", "../x", "a\\b", "a b", "a:b",
                            "a\n", "/abs", "trailing.", "NUL", "nul.txt", "Con", "COM1", "lpt9.dat", "AUX.a.b"}) {
        CHECK(gStorage->write(&mod, bad, one.data(), 1) == FE10_INVALID_ARGUMENT);
        Bytes out;
        CHECK(gStorage->read(&mod, bad, sink, &out) == FE10_INVALID_ARGUMENT && out.calls == 0);
        CHECK(gStorage->remove(&mod, bad) == FE10_INVALID_ARGUMENT);
    }
    const std::string n65(65, 'n'), n64(64, 'n');
    CHECK(gStorage->write(&mod, n65.c_str(), one.data(), 1) == FE10_INVALID_ARGUMENT);
    CHECK(gStorage->write(&mod, n64.c_str(), one.data(), 1) == FE10_OK);
    // device-like names that are ordinary files: only the part before the first dot matters
    for (const char* fine : {"CONSOLE", "COM0", "COM10", "nulls.bin", "a.NUL"}) {
        CHECK(gStorage->write(&mod, fine, one.data(), 1) == FE10_OK);
        CHECK(gStorage->remove(&mod, fine) == FE10_OK);
    }
    CHECK(gStorage->remove(&mod, n64.c_str()) == FE10_OK);
    CHECK(gStorage->write(nullptr, "x", one.data(), 1) == FE10_INVALID_ARGUMENT);
    CHECK(gStorage->write(&mod, "x", nullptr, 1) == FE10_INVALID_ARGUMENT);

    // write / read / overwrite / remove
    Bytes out;
    CHECK(gStorage->read(&mod, "save.dat", sink, &out) == FE10_NOT_FOUND && out.calls == 0);
    const V binary = {0, 1, 0, 0xFF, 0, 0x80, 0};
    CHECK(gStorage->write(&mod, "save.dat", binary.data(), binary.size()) == FE10_OK);
    CHECK(fs::exists(dir / "save.dat")); // <user dir>/mod-data/<folder>/<name>
    CHECK(gStorage->read(&mod, "save.dat", sink, &out) == FE10_OK && out.calls == 1 && out.data == binary);
    const V longer(5000, 0x5A);
    CHECK(gStorage->write(&mod, "save.dat", longer.data(), longer.size()) == FE10_OK);
    out = {};
    CHECK(gStorage->read(&mod, "save.dat", sink, &out) == FE10_OK && out.data == longer);
    CHECK(gStorage->write(&mod, "save.dat", one.data(), 1) == FE10_OK); // overwrite with less
    out = {};
    CHECK(gStorage->read(&mod, "save.dat", sink, &out) == FE10_OK && out.data == one);
    CHECK(gStorage->write(&mod, "empty.dat", nullptr, 0) == FE10_OK);
    out = {};
    CHECK(gStorage->read(&mod, "empty.dat", sink, &out) == FE10_OK && out.calls == 1 && out.data.empty());
    CHECK(fs::exists(dir / "empty.dat") && fs::file_size(dir / "empty.dat") == 0);

    // no temporary file is left behind
    for (const auto& entry : fs::directory_iterator(dir)) {
        const std::string name = entry.path().filename().string();
        CHECK(name == "save.dat" || name == "empty.dat");
    }

    // mods do not see each other's files
    CHECK(gStorage->read(&other, "save.dat", sink, &out) == FE10_NOT_FOUND);
    CHECK(gStorage->remove(&other, "save.dat") == FE10_NOT_FOUND);
    CHECK(gStorage->write(&other, "save.dat", binary.data(), binary.size()) == FE10_OK);
    out = {};
    CHECK(gStorage->read(&mod, "save.dat", sink, &out) == FE10_OK && out.data == one);
    CHECK(fs::exists(gUserDir / "mod-data" / "store2" / "save.dat"));

    // remove
    CHECK(gStorage->remove(&mod, "save.dat") == FE10_OK);
    CHECK(gStorage->read(&mod, "save.dat", sink, &out) == FE10_NOT_FOUND);
    CHECK(gStorage->remove(&mod, "save.dat") == FE10_NOT_FOUND);
    CHECK(!fs::exists(dir / "save.dat"));
    CHECK(gStorage->remove(&mod, "empty.dat") == FE10_OK);

    // 16 MiB is the limit
    {
        const size_t limit = size_t(16) << 20;
        std::vector<uint8_t> big(limit + 1, 0x42);
        CHECK(gStorage->write(&mod, "big.dat", big.data(), limit + 1) == FE10_INVALID_ARGUMENT);
        CHECK(!fs::exists(dir / "big.dat"));
        CHECK(gStorage->write(&mod, "big.dat", big.data(), limit) == FE10_OK);
        out = {};
        CHECK(gStorage->read(&mod, "big.dat", sink, &out) == FE10_OK && out.data.size() == limit);
        CHECK(gStorage->remove(&mod, "big.dat") == FE10_OK);
    }

    // 64 files per mod: the 65th distinct file is refused, overwriting still works
    for (int i = 0; i < 64; ++i)
        CHECK(gStorage->write(&mod, ("f" + std::to_string(i)).c_str(), one.data(), 1) == FE10_OK);
    CHECK(gStorage->write(&mod, "f64", one.data(), 1) == FE10_ERROR);
    CHECK(!fs::exists(dir / "f64"));
    const V changed = {2, 2};
    CHECK(gStorage->write(&mod, "f0", changed.data(), changed.size()) == FE10_OK);
    out = {};
    CHECK(gStorage->read(&mod, "f0", sink, &out) == FE10_OK && out.data == changed);
    CHECK(gStorage->write(&other, "f64", one.data(), 1) == FE10_OK); // the limit is per mod
    CHECK(gStorage->remove(&mod, "f1") == FE10_OK);
    CHECK(gStorage->write(&mod, "f64", one.data(), 1) == FE10_OK);
    size_t files = 0;
    for (const auto& entry : fs::directory_iterator(dir)) {
        ++files;
        CHECK(entry.path().filename().string()[0] != '.');
    }
    CHECK(files == 64);

    // a failed mod cannot write
    TestMod dead("dead");
    Capture capture;
    capture.begin(gSandbox / "stderr7.txt");
    fe10::script::fail(dead, "gone");
    capture.end();
    CHECK(gStorage->write(&dead, "x.dat", one.data(), 1) == FE10_UNAVAILABLE);
    CHECK(!fs::exists(gUserDir / "mod-data" / "dead" / "x.dat"));
}

/* ------------------------------------------------------------ fe10.texture */
struct FakeTextures {
    std::map<uint64_t, std::pair<std::string, V>> live;
    uint64_t next = 0;
    int adds = 0, removes = 0;
    bool failAdd = false;
} gFakeTex;
int fake_valid(void*, const char* name) { return strstr(name, "bad") == nullptr; }
uint64_t fake_add(void*, const char* path, const uint8_t* data, size_t size) {
    ++gFakeTex.adds;
    if (gFakeTex.failAdd) return 0;
    gFakeTex.live[++gFakeTex.next] = {path, V(data, data + size)};
    return gFakeTex.next;
}
void fake_remove(void*, uint64_t handle) {
    ++gFakeTex.removes;
    gFakeTex.live.erase(handle);
}
const Fe10TextureBackend gFakeBackend = {nullptr, fake_valid, fake_add, fake_remove};

V png(size_t size = 16) {
    V v(size, 0);
    const uint8_t magic[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    memcpy(v.data(), magic, 8);
    return v;
}

void test_texture() {
    const char* name = "tex1_32x32_0123456789abcdef_3.png";
    const V file = png();
    {
        TestMod mod("tex");
        // no backend yet: valid calls are unavailable, bad ones still refused
        CHECK(gTexture->replace(&mod, name, file.data(), file.size()) == FE10_UNAVAILABLE);
        CHECK(gTexture->replace(&mod, "x.png", file.data(), file.size()) == FE10_INVALID_ARGUMENT);
    }
    fe10_texture_set_backend(&gFakeBackend);
    TestMod mod("tex"), other("tex2");
    CHECK(gTexture->replace(&mod, name, file.data(), file.size()) == FE10_OK);
    CHECK(gFakeTex.live.size() == 1 && gFakeTex.live.begin()->second.first == std::string("tex/") + name &&
          gFakeTex.live.begin()->second.second == file);
    // the same name again replaces: new registration first, then the old one goes
    const V file2 = png(32);
    CHECK(gTexture->replace(&mod, name, file2.data(), file2.size()) == FE10_OK);
    CHECK(gFakeTex.live.size() == 1 && gFakeTex.live.begin()->second.second == file2 && gFakeTex.removes == 1);
    // names and data
    for (const char* bad : {static_cast<const char*>(nullptr), "", "x.png", "tex1_a.png.png", "tex1_32x32_ab_3.jpg",
                            "tex1/../a.png", "tex1_a b.png", "tex1_a\n.png", "tex1_bad_3.png", ".png"})
        CHECK(gTexture->replace(&mod, bad, file.data(), file.size()) == FE10_INVALID_ARGUMENT);
    CHECK(gTexture->replace(&mod, std::string(200, 'a').insert(0, "tex1_").append(".png").c_str(), file.data(), file.size()) ==
          FE10_INVALID_ARGUMENT);
    V dds(128, 0);
    memcpy(dds.data(), "DDS ", 4);
    CHECK(gTexture->replace(&mod, name, dds.data(), dds.size()) == FE10_INVALID_ARGUMENT); // .png name, DDS bytes
    CHECK(gTexture->replace(&mod, "tex1_8x8_00_14.dds", dds.data(), dds.size()) == FE10_OK);
    CHECK(gTexture->replace(&mod, "tex1_8x8_01_14.dds", dds.data(), 127) == FE10_INVALID_ARGUMENT);
    CHECK(gTexture->replace(&mod, name, nullptr, 0) == FE10_INVALID_ARGUMENT);
    CHECK(gTexture->replace(&mod, "tex1_8x8_$_14.png", file.data(), 7) == FE10_INVALID_ARGUMENT);
    // backend failure
    gFakeTex.failAdd = true;
    CHECK(gTexture->replace(&mod, "tex1_8x8_02_14.png", file.data(), file.size()) == FE10_ERROR);
    gFakeTex.failAdd = false;
    // remove and clear touch only the caller's textures
    CHECK(gTexture->replace(&other, name, file.data(), file.size()) == FE10_OK);
    CHECK(gTexture->remove(&other, "tex1_8x8_00_14.dds") == FE10_NOT_FOUND);
    CHECK(gTexture->remove(&mod, "tex1_8x8_00_14.dds") == FE10_OK);
    CHECK(gTexture->remove(&mod, "tex1_8x8_00_14.dds") == FE10_NOT_FOUND);
    CHECK(gTexture->remove(&mod, "x.png") == FE10_INVALID_ARGUMENT);
    CHECK(gTexture->clear(&mod) == FE10_OK && gFakeTex.live.size() == 1);
    // count limit
    for (int i = 0; i < 512; ++i) {
        const std::string n = "tex1_8x8_" + std::to_string(i) + "_14.png";
        CHECK(gTexture->replace(&mod, n.c_str(), file.data(), file.size()) == FE10_OK);
    }
    CHECK(gTexture->replace(&mod, "tex1_8x8_x_14.png", file.data(), file.size()) == FE10_ERROR);
    CHECK(gTexture->replace(&mod, "tex1_8x8_0_14.png", file2.data(), file2.size()) == FE10_OK); // a replacement still fits
    // a stopped mod loses its textures and cannot add more
    Capture capture;
    capture.begin(gSandbox / "stderr-tex.txt");
    fe10::script::fail(mod, "gone");
    capture.end();
    CHECK(gFakeTex.live.size() == 1);
    CHECK(gTexture->replace(&mod, name, file.data(), file.size()) == FE10_UNAVAILABLE);
    fe10::script::release(other);
    CHECK(gFakeTex.live.empty());
    fe10_texture_set_backend(nullptr);
}

/* ------------------------------------------------------------ fe10.save */
const char* kSavePath = "/nand/title/00010000/52464545/data/./FE10_US.dat";
const uint8_t* gLoadBuffer;
int probe(const void* data) { return data == gLoadBuffer; }

V slot_block(uint8_t playthrough, uint8_t crc) {
    V v(0x18000, 0);
    memcpy(v.data(), "FE10ADAT", 8);
    memset(v.data() + 0x10, playthrough, 8);
    memset(v.data() + 0x18, crc, 4);
    return v;
}
long slot_at(int index) { return 0x4000 + (index - 1) * 0x18000L; }
long suspend_at(int index) { return 0x94000 + (index - 1) * 0x18000L; }

int gFd = 100;
// The game writes one block and closes (committed or not).
void game_write(long offset, const V& block, bool commit = true) {
    const Fe10NandObserver* o = fe10_save_nand_observer();
    const int fd = ++gFd;
    o->write(fd, kSavePath, 0, block.data(), 0x4000); // the system block: ignored
    o->write(fd, kSavePath, offset, block.data(), block.size());
    o->close(fd, commit);
}
void game_load(long offset, const V& block) {
    const Fe10NandObserver* o = fe10_save_nand_observer();
    const int fd = ++gFd;
    gLoadBuffer = block.data();
    o->read(fd, kSavePath, offset, block.data(), block.size());
    o->close(fd, 0);
}
void menu_read(long offset, const V& block) {
    const Fe10NandObserver* o = fe10_save_nand_observer();
    const int fd = ++gFd;
    o->read(fd, kSavePath, offset, block.data(), block.size());
    o->close(fd, 0);
}
V get(Fe10Mod& mod, const char* name, Fe10Result want = FE10_OK) {
    Bytes out;
    CHECK(gSave->get(&mod, name, sink, &out) == want);
    return out.data;
}
bool event(Fe10Mod& mod, int type, int kind, int index, int fresh = 0) {
    Fe10SaveEvent ev{};
    return gSave->next_event(&mod, &ev) == FE10_OK && ev.type == type && ev.slot.kind == kind && ev.slot.index == index &&
           ev.newPlaythrough == fresh;
}

void test_save() {
    fe10_save_set_load_probe(probe);
    TestMod mod("sv"), keep("keep");
    const fs::path dir = gUserDir / "mod-saves" / "sv";
    Fe10SaveSlot slot{};
    CHECK(gSave->current(&mod, &slot) == FE10_NOT_FOUND);
    Fe10SaveEvent ev{};
    CHECK(gSave->next_event(&mod, &ev) == FE10_NOT_FOUND);

    // names, sizes
    const V one = {1};
    for (const char* bad : {static_cast<const char*>(nullptr), "", ".x", "a/b", "a b", "NUL", "x."})
        CHECK(gSave->set(&mod, bad, one.data(), 1) == FE10_INVALID_ARGUMENT);
    CHECK(gSave->set(&mod, "big", nullptr, 1) == FE10_INVALID_ARGUMENT);
    get(mod, "seed", FE10_NOT_FOUND);
    CHECK(gSave->set(&mod, "seed", one.data(), 1) == FE10_OK && get(mod, "seed") == one);
    CHECK(gSave->set(&keep, "k", one.data(), 1) == FE10_OK);

    // New game (nothing loaded): the data set during the session goes to save1
    const V p1a = slot_block(0x11, 0xA1);
    game_write(slot_at(1), p1a);
    CHECK(fs::exists(dir / "save1.bin") && fs::exists(gUserDir / "mod-saves" / "keep" / "save1.bin"));
    CHECK(gSave->current(&mod, &slot) == FE10_OK && slot.kind == FE10_SAVE_SLOT && slot.index == 1);
    CHECK(event(mod, FE10_SAVE_EVENT_SAVE, FE10_SAVE_SLOT, 1));
    CHECK(gSave->next_event(&mod, &ev) == FE10_NOT_FOUND);
    CHECK(event(keep, FE10_SAVE_EVENT_SAVE, FE10_SAVE_SLOT, 1)); // each mod reads its own events

    // an uncommitted write changes nothing on disk
    const V two = {2, 2};
    CHECK(gSave->set(&mod, "seed", two.data(), 2) == FE10_OK);
    const std::string before = read_text(dir / "save1.bin");
    game_write(slot_at(1), slot_block(0x11, 0xA2), false);
    CHECK(read_text(dir / "save1.bin") == before);

    // the file menu reads every slot: not a load
    menu_read(slot_at(1), p1a);
    CHECK(get(mod, "seed") == two);
    // a load brings back what was written with that slot
    game_load(slot_at(1), p1a);
    CHECK(get(mod, "seed") == one && get(keep, "k") == one);
    CHECK(event(mod, FE10_SAVE_EVENT_LOAD, FE10_SAVE_SLOT, 1));

    // a suspend save of the same playthrough keeps the data
    const V s1 = slot_block(0x11, 0xB1);
    game_write(suspend_at(2), s1);
    CHECK(fs::exists(dir / "suspend2.bin"));
    CHECK(event(mod, FE10_SAVE_EVENT_SAVE, FE10_SAVE_SUSPEND, 2));
    // a sidecar only counts for the slot bytes it was written with
    game_load(suspend_at(2), slot_block(0x11, 0xB9));
    get(mod, "seed", FE10_NOT_FOUND);
    get(keep, "k", FE10_NOT_FOUND);
    game_load(suspend_at(2), s1);
    CHECK(get(mod, "seed") == one && get(keep, "k") == one);

    // a mod that does not touch its data still keeps it through load and save
    const V p1b = slot_block(0x11, 0xA3);
    game_write(slot_at(3), p1b);
    CHECK(fs::exists(gUserDir / "mod-saves" / "keep" / "save3.bin"));

    // another playthrough: the data loaded before is not carried into it
    const V p2 = slot_block(0x22, 0xC1);
    game_write(slot_at(4), p2);
    CHECK(!fs::exists(dir / "save4.bin") && !fs::exists(gUserDir / "mod-saves" / "keep" / "save4.bin"));
    get(mod, "seed", FE10_NOT_FOUND);
    while (gSave->next_event(&mod, &ev) == FE10_OK && ev.type != FE10_SAVE_EVENT_SAVE) {}
    while (gSave->next_event(&mod, &ev) == FE10_OK) {}
    CHECK(ev.type == FE10_SAVE_EVENT_SAVE && ev.slot.index == 4 && ev.newPlaythrough == 1);
    // writing a slot whose data is now empty removes its old sidecar
    game_load(slot_at(1), p1a);
    CHECK(get(mod, "seed") == one);
    CHECK(gSave->clear(&mod) == FE10_OK);
    game_write(slot_at(1), slot_block(0x11, 0xA4));
    CHECK(!fs::exists(dir / "save1.bin") && fs::exists(gUserDir / "mod-saves" / "keep" / "save1.bin"));

    // copy: a block read into a buffer and that buffer written to another slot, one open
    {
        const Fe10NandObserver* o = fe10_save_nand_observer();
        V buffer = p1b;
        const int fd = ++gFd;
        o->read(fd, kSavePath, slot_at(3), buffer.data(), buffer.size());
        memset(buffer.data() + 0x18, 0xD5, 4); // the copy is sealed again
        o->write(fd, kSavePath, slot_at(5), buffer.data(), buffer.size());
        o->close(fd, 1);
        game_load(slot_at(5), buffer);
        CHECK(get(keep, "k") == one);
    }
    // erase: the block rewritten with 0xFF
    game_write(slot_at(5), V(0x18000, 0xFF));
    CHECK(!fs::exists(gUserDir / "mod-saves" / "keep" / "save5.bin"));
    // other files, short or partial writes, other offsets are ignored
    {
        const Fe10NandObserver* o = fe10_save_nand_observer();
        const V b = slot_block(0x11, 0xEE);
        o->write(++gFd, "/nand/data/banner.bin", slot_at(1), b.data(), b.size());
        o->write(gFd, kSavePath, slot_at(1) + 0x10, b.data(), b.size());
        o->write(gFd, kSavePath, slot_at(1), b.data(), 0x60);
        o->write(gFd, kSavePath, suspend_at(7), b.data(), b.size()); // past the last block
        o->close(gFd, 1);
        CHECK(fs::exists(gUserDir / "mod-saves" / "keep" / "save1.bin"));
    }

    // a damaged or foreign sidecar is ignored
    write_file(gUserDir / "mod-saves" / "keep" / "save6.bin", "FE10MSV1 garbage");
    write_file(gUserDir / "mod-saves" / "bad name" / "save6.bin", "x");
    const V p6 = slot_block(0x11, 0xF6);
    Capture capture;
    capture.begin(gSandbox / "stderr-save.txt");
    game_load(slot_at(6), p6);
    capture.end();
    get(keep, "k", FE10_NOT_FOUND);

    // limits
    V half(512 * 1024, 7);
    CHECK(gSave->set(&mod, "a", half.data(), half.size()) == FE10_OK);
    CHECK(gSave->set(&mod, "b", half.data(), half.size()) == FE10_ERROR); // names count too
    CHECK(gSave->set(&mod, "a", half.data(), half.size() - 1) == FE10_OK);  // replacing frees the old size
    V over((size_t(1) << 20) + 1, 0);
    CHECK(gSave->set(&mod, "c", over.data(), over.size()) == FE10_INVALID_ARGUMENT);
    CHECK(gSave->clear(&mod) == FE10_OK);
    for (int i = 0; i < 64; ++i) CHECK(gSave->set(&mod, ("n" + std::to_string(i)).c_str(), one.data(), 1) == FE10_OK);
    CHECK(gSave->set(&mod, "n64", one.data(), 1) == FE10_ERROR);
    CHECK(gSave->remove(&mod, "n3") == FE10_OK && gSave->remove(&mod, "n3") == FE10_NOT_FOUND);
    CHECK(gSave->set(&mod, "n64", one.data(), 1) == FE10_OK);
    // round trip of 64 names through a sidecar
    const V p6b = slot_block(0x11, 0xF7);
    game_write(slot_at(6), p6b);
    CHECK(gSave->clear(&mod) == FE10_OK);
    game_load(slot_at(6), p6b);
    CHECK(get(mod, "n63") == one && get(mod, "n64") == one);
    get(mod, "n3", FE10_NOT_FOUND);
    // a stopped mod keeps its data but cannot change it
    capture.begin(gSandbox / "stderr-save2.txt");
    fe10::script::fail(mod, "gone");
    capture.end();
    CHECK(gSave->set(&mod, "x", one.data(), 1) == FE10_UNAVAILABLE);
    CHECK(gSave->remove(&mod, "n1") == FE10_UNAVAILABLE && gSave->clear(&mod) == FE10_UNAVAILABLE);
    CHECK(get(mod, "n1") == one);
    fe10_save_set_load_probe(nullptr);
}

/* ------------------------------------------------------------ fe10.ui */
void test_ui() {
    TestMod mod("uim");
    const fs::path file = gUserDir / "mod-ui" / "uim.json";
    CHECK(gUi->set_status(&mod, "last_seed", "1234") == FE10_OK);
    CHECK(!fs::exists(file)); // written by flush, not by each call
    fe10::script::flush_settings();
    auto doc = fe10::json::parse(read_text(file));
    CHECK(doc && doc->number_or("version", 0) == 1 && doc->find("values") &&
          doc->find("values")->string_or("last_seed") == "1234");
    for (const char* bad : {static_cast<const char*>(nullptr), "", "a b", "a.b", "a/b"})
        CHECK(gUi->set_status(&mod, bad, "x") == FE10_INVALID_ARGUMENT);
    for (const char* bad : {static_cast<const char*>(nullptr), "a\nb", "\x7f", "\xff", "\xc0\xaf", "\xed\xa0\x80"})
        CHECK(gUi->set_status(&mod, "k", bad) == FE10_INVALID_ARGUMENT);
    CHECK(gUi->set_status(&mod, "k", std::string(257, 'a').c_str()) == FE10_INVALID_ARGUMENT);
    CHECK(gUi->set_status(&mod, "k", std::string(256, 'a').c_str()) == FE10_OK);
    CHECK(gUi->set_status(&mod, "accent", "\xc3\xa9t\xc3\xa9 \"quoted\" \\") == FE10_OK);
    CHECK(gUi->clear_status(&mod, "nope") == FE10_NOT_FOUND);
    CHECK(gUi->clear_status(&mod, "k") == FE10_OK);
    for (int i = 0; i < 30; ++i) CHECK(gUi->set_status(&mod, ("s" + std::to_string(i)).c_str(), "v") == FE10_OK);
    CHECK(gUi->set_status(&mod, "one_more", "v") == FE10_ERROR); // 32 keys
    CHECK(gUi->set_status(&mod, "s0", "changed") == FE10_OK);
    fe10::script::flush_settings();
    doc = fe10::json::parse(read_text(file));
    const auto* values = doc ? doc->find("values") : nullptr;
    CHECK(values && values->object.size() == 32 && values->string_or("accent") == "\xc3\xa9t\xc3\xa9 \"quoted\" \\" &&
          values->string_or("s0") == "changed" && !values->find("k"));

    // values of an earlier session are kept; bad entries of the file are dropped
    write_file(gUserDir / "mod-ui" / "uip.json",
               "{\"version\": 1, \"values\": {\"old\": \"kept\", \"bad key\": \"x\", \"num\": 3, \"ctl\": \"a\\u0001\"}}");
    TestMod prev("uip");
    CHECK(gUi->clear_status(&prev, "old") == FE10_OK);
    CHECK(gUi->clear_status(&prev, "num") == FE10_NOT_FOUND);
    CHECK(gUi->set_status(&prev, "old", "again") == FE10_OK && gUi->set_status(&prev, "new", "n") == FE10_OK);
    fe10::script::flush_settings();
    doc = fe10::json::parse(read_text(gUserDir / "mod-ui" / "uip.json"));
    values = doc ? doc->find("values") : nullptr;
    CHECK(values && values->object.size() == 2 && values->string_or("old") == "again");

    Capture capture;
    capture.begin(gSandbox / "stderr-ui.txt");
    fe10::script::fail(mod, "gone");
    capture.end();
    CHECK(gUi->set_status(&mod, "x", "y") == FE10_UNAVAILABLE && gUi->clear_status(&mod, "s0") == FE10_UNAVAILABLE);
}
} // namespace

int main() {
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    gSandbox = fs::temp_directory_path() / ("fe10-services-" + std::to_string(stamp));
    if (!fs::create_directory(gSandbox)) return 1;
    gUserDir = gSandbox / "user";
    fs::create_directory(gUserDir);
    set_env("FE10_USER_DIR", gUserDir.string()); // before the first settings call
    CHECK(gUserDir.string() == fe10_user_dir());

    test_registry();
    test_services_init();
    if (gLog && gHost && gConfig && gVfs && gStorage) {
        test_log();
        test_host();
        test_config_names_and_types();
        test_config_garbage_and_isolation();
        test_config_injection_and_flush();
        test_vfs();
        test_vfs_resources();
        test_storage();
    }
    if (gTexture && gSave && gUi) {
        test_texture();
        test_save();
        test_ui();
    }
    fs::remove_all(gSandbox);
    if (gFailures) {
        std::fprintf(stderr, "%d service check(s) failed.\n", gFailures);
        return 1;
    }
    std::puts("Service registry and generic service tests passed.");
    return 0;
}
