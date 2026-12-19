#include "mod_installer.hpp"
#include "package.hpp"

#include "fe10/mods.h"

#include <zlib.h>

#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string_view>
#include <thread>
#include <vector>

namespace fs = std::filesystem;
using fe10::ui::installMod;
using fe10::ui::installModPackage;
using fe10::ui::ModInstaller;

static std::string modsDir;
extern "C" const char* fe10_mods_dir() { return modsDir.c_str(); }
// The campaigns go to <user dir>/campaigns.
static std::string userDir;
extern "C" const char* fe10_user_dir() { return userDir.c_str(); }

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "Mod install test failed on line %d: %s\n", __LINE__, #condition); \
    return false; \
} } while (false)

static void write(const fs::path& path, std::string_view contents) {
    std::ofstream(path, std::ios::binary).write(contents.data(), contents.size());
}

static std::string read(const fs::path& path) {
    std::ifstream file(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), {}};
}

static std::string pathArgument(const fs::path& path) {
    const auto bytes = path.u8string();
    return {bytes.begin(), bytes.end()};
}

static void word(std::string& bytes, uint16_t value) {
    bytes += char(value & 255);
    bytes += char(value >> 8);
}

static void dword(std::string& bytes, uint32_t value) {
    word(bytes, uint16_t(value));
    word(bytes, uint16_t(value >> 16));
}

struct Entry {
    std::string_view name, contents;
    uint32_t attributes = 0;
    bool deflate = false;
    bool descriptor = false;
    bool badCrc = false;
    std::string_view localName{};
};

static bool makeZip(const fs::path& path, const std::vector<Entry>& entries) {
    std::string payload, index;
    for (const auto& entry : entries) {
        const auto start = uint32_t(payload.size());
        auto contents = std::string(entry.contents);
        auto crc = uint32_t(crc32(0, reinterpret_cast<const Bytef*>(contents.data()), contents.size()));
        if (entry.badCrc) crc ^= 1;
        if (entry.deflate) {
            z_stream stream{};
            CHECK(deflateInit2(&stream, Z_DEFAULT_COMPRESSION, Z_DEFLATED, -MAX_WBITS, 8,
                               Z_DEFAULT_STRATEGY) == Z_OK);
            std::string compressed(deflateBound(&stream, contents.size()), '\0');
            stream.next_in = reinterpret_cast<Bytef*>(contents.data());
            stream.avail_in = contents.size();
            stream.next_out = reinterpret_cast<Bytef*>(compressed.data());
            stream.avail_out = compressed.size();
            const auto result = deflate(&stream, Z_FINISH);
            compressed.resize(stream.total_out);
            deflateEnd(&stream);
            CHECK(result == Z_STREAM_END);
            contents = std::move(compressed);
        }

        const auto localName = entry.localName.empty() ? entry.name : entry.localName;
        const unsigned flags = entry.descriptor ? 8 : 0;
        const unsigned method = entry.deflate ? 8 : 0;
        dword(payload, 0x04034b50);
        word(payload, 20);
        word(payload, flags);
        word(payload, method);
        dword(payload, 0);
        dword(payload, entry.descriptor ? 0 : crc);
        dword(payload, entry.descriptor ? 0 : contents.size());
        dword(payload, entry.descriptor ? 0 : entry.contents.size());
        word(payload, localName.size());
        word(payload, 0);
        payload += localName;
        payload += contents;
        if (entry.descriptor) {
            dword(payload, 0x08074b50);
            dword(payload, crc);
            dword(payload, contents.size());
            dword(payload, entry.contents.size());
        }

        dword(index, 0x02014b50);
        word(index, 0x0314);
        word(index, 20);
        word(index, flags);
        word(index, method);
        dword(index, 0);
        dword(index, crc);
        dword(index, contents.size());
        dword(index, entry.contents.size());
        word(index, entry.name.size());
        index.append(8, '\0');
        dword(index, entry.attributes);
        dword(index, start);
        index += entry.name;
    }

    const auto indexStart = uint32_t(payload.size());
    payload += index;
    dword(payload, 0x06054b50);
    dword(payload, 0);
    word(payload, entries.size());
    word(payload, entries.size());
    dword(payload, index.size());
    dword(payload, indexStart);
    word(payload, 7);
    payload += "comment";
    write(path, payload);
    return true;
}

static bool testInstall(const fs::path& sandbox) {
    const auto mods = fs::path(modsDir);
    const auto folder = sandbox / "Folder Mod";
    fs::create_directories(folder / "Style A/files");
    write(folder / "mod.ini", "[mod]\r\nname = Folder display name\r\nvariants = Style A");
    write(folder / "Style A/files/payload.bin", "overlay");
    CHECK(installMod(pathArgument(folder) + "/").empty());
    CHECK(read(mods / "Folder-Mod/mod.ini") == read(folder / "mod.ini"));
    CHECK(read(mods / "Folder-Mod/Style A/files/payload.bin") == "overlay");
    write(folder / "Style A/files/payload.bin", "updated bytes");
    CHECK(!installMod(pathArgument(folder)).empty());
    CHECK(read(mods / "Folder-Mod/Style A/files/payload.bin") == "overlay");
    CHECK(!installMod(pathArgument(sandbox)).empty());

    const auto zip = sandbox / fs::path(u8"Über CRC.ZIP");
    // More than one input and output chunk, with readily reproducible data.
    std::string data(300000, '\0');
    uint32_t bits = 1;
    for (auto& ch : data) {
        bits = bits * 1664525u + 1013904223u;
        ch = char(bits >> 24);
    }
    CHECK(makeZip(zip, {{"__MACOSX/._wrapped", "metadata"}, {"wrapped/", "", 0x10, true},
                        {"wrapped/mod.ini", "[mod]\nname = Wrapped\n"},
                        {"wrapped/textures/payload.png", data, 0, true, true},
                        {"wrapped/README", "hello"}}));
    CHECK(installMod(pathArgument(zip)).empty());
    CHECK(read(mods / "wrapped/textures/payload.png") == data);
    CHECK(read(mods / "wrapped/README") == "hello");
    CHECK(!fs::exists(mods / "wrapped/__MACOSX"));

    // A plain install names the installed mod. A replacement swaps in the new folder.
    const auto conflict = installModPackage(pathArgument(folder), false);
    CHECK(!conflict.error.empty() && conflict.existing == "Folder-Mod" && !conflict.replaced);
    write(mods / "Folder-Mod/stale.txt", "from the old version");
    const auto swapped = installModPackage(pathArgument(folder), true);
    CHECK(swapped.error.empty() && swapped.replaced && swapped.existing.empty());
    CHECK(read(mods / "Folder-Mod/Style A/files/payload.bin") == "updated bytes");
    CHECK(!fs::exists(mods / "Folder-Mod/stale.txt"));
    // A package that fails its checks never touches the installed mod.
    const auto update = sandbox / "Folder-Mod.zip";
    CHECK(makeZip(update, {{"mod.ini", "[mod]\nvariants = ../unsafe\n"}}));
    const auto refused = installModPackage(pathArgument(update), true);
    CHECK(!refused.error.empty() && !refused.replaced && refused.existing.empty());
    CHECK(read(mods / "Folder-Mod/Style A/files/payload.bin") == "updated bytes");
    CHECK(makeZip(update, {{"mod.ini", "[mod]\nname = From ZIP\n"}, {"files/new.bin", "v2"}}));
    CHECK(installModPackage(pathArgument(update), false).existing == "Folder-Mod");
    CHECK(installModPackage(pathArgument(update), true).replaced);
    CHECK(read(mods / "Folder-Mod/files/new.bin") == "v2" && !fs::exists(mods / "Folder-Mod/Style A"));
    // Replacing a mod that is not installed is an ordinary install.
    CHECK(fs::remove_all(mods / "Folder-Mod") > 0);
    const auto fresh = installModPackage(pathArgument(update), true);
    CHECK(fresh.error.empty() && !fresh.replaced && read(mods / "Folder-Mod/files/new.bin") == "v2");

    const auto bad = sandbox / "broken.zip";
    const auto reject = [&](const Entry& entry) {
        return makeZip(bad, {{"mod.ini", "[mod]\nname = Test\n"}, entry}) &&
               !installMod(pathArgument(bad)).empty() && !fs::exists(mods / "broken");
    };
    for (auto name : {"../escaped", "/escape", "files\\..\\escaped", "C:/escaped",
                      "files/COM1.bin", "files/payload:stream", "files//payload", "files/sub/..",
                      "MOD.INI"}) {
        CHECK(reject({name, "payload"}));
    }
    CHECK(reject({"files/link", "../escaped", 0120777u << 16}));
    CHECK(reject({"files/bad-crc", "damage", 0, true, false, true}));
    CHECK(reject({"good-name", "payload", 0, false, false, false, "../escape"}));
    CHECK(!fs::exists(mods / "escaped"));
    CHECK(!fs::exists(sandbox / "escaped"));
    CHECK(makeZip(bad, {{"mod.ini", "[mod]\nvariants = Good, ../unsafe\n"}}));
    CHECK(!installMod(pathArgument(bad)).empty());
    CHECK(makeZip(bad, {{"readme", "no mod.ini here"}}));
    CHECK(!installMod(pathArgument(bad)).empty());

    const auto linked = sandbox / "linked";
    fs::create_directory(linked);
    write(linked / "mod.ini", "[mod]\n");
    std::error_code ec;
    fs::create_symlink(folder / "mod.ini", linked / "link", ec);
    if (!ec) CHECK(!installMod(pathArgument(linked)).empty());
#ifndef _WIN32
    CHECK(!ec);
#endif

    CHECK(std::distance(fs::directory_iterator(mods), fs::directory_iterator()) == 2);
    return true;
}

// `count` valid settings named s0, s1, ...
static std::string manySettings(int count) {
    std::string list;
    for (int i = 0; i < count; ++i)
        list += std::string(i ? "," : "") + R"({"name": "s)" + std::to_string(i) + R"(", "type": "bool", "default": true})";
    return list;
}

// `count` valid panel headings.
static std::string manyPanelItems(int count) {
    std::string list;
    for (int i = 0; i < count; ++i) list += std::string(i ? "," : "") + R"({"type": "heading", "text": "h"})";
    return list;
}

static bool testJsonManifest(const fs::path& sandbox) {
    const auto mods = fs::path(modsDir);
    const auto count = [&] { return std::distance(fs::directory_iterator(mods), fs::directory_iterator()); };
    const auto json = sandbox / "json-only";
    fs::create_directories(json / "files");
    write(json / "mod.json", R"({"id": "json-mod", "name": "J", "priority": 3, "default": true,
        "dependencies": ["a", {"id": "b"}], "conflicts": [], "future": {"x": [1]},
        "variants": ["Style A", {"folder": "Style B", "label": "B"}]})");
    write(json / "files/payload.bin", "json");
    CHECK(installMod(pathArgument(json)).empty());
    CHECK(read(mods / "json-only/files/payload.bin") == "json");

    const auto zip = sandbox / "json-wrapped.zip";
    CHECK(makeZip(zip, {{"wrapped/", "", 0x10, true}, {"wrapped/mod.json", "{}"}, {"wrapped/a.bin", "z"}}));
    CHECK(installMod(pathArgument(zip)).empty());
    CHECK(read(mods / "wrapped/a.bin") == "z");

    // Both manifests: each must pass its own check.
    const auto both = sandbox / "both";
    fs::create_directories(both);
    write(both / "mod.json", "{}");
    write(both / "mod.ini", "[mod]\nname = Both\n");
    CHECK(installMod(pathArgument(both)).empty());
    const auto bad = sandbox / "bad.zip";
    CHECK(makeZip(bad, {{"mod.json", "{}"}, {"mod.ini", "[mod]\nvariants = ../unsafe\n"}}));
    CHECK(installMod(pathArgument(bad)) == "The package contains an invalid mod.ini file.");
    CHECK(makeZip(bad, {{"mod.json", "[]"}, {"mod.ini", "[mod]\nname = Fine\n"}}));
    CHECK(installMod(pathArgument(bad)) == "The package contains an invalid mod.json file.");

    const std::string big = R"({"description": ")" + std::string(1 << 20, 'a') + R"("})";
    const std::string invalid[] = {
        "{", "", "[]", "\"text\"", "42", big,
        R"({"id": 5})", R"({"id": ""})", R"({"id": "Upper"})", R"({"id": "-lead"})", R"({"id": ".lead"})",
        R"({"id": "a b"})", R"({"id": "a/b"})", R"({"id": ")" + std::string(65, 'a') + R"("})",
        R"({"name": 1})", R"({"version": null})", R"({"author": []})", R"({"description": {}})",
        R"({"min_port_version": 2})", R"({"update_url": false})",
        R"({"default": "yes"})", R"({"default": 1})", R"({"priority": "1"})", R"({"priority": 1.5})",
        R"({"dependencies": "a"})", R"({"dependencies": [1]})", R"({"dependencies": [{"id": 1}]})",
        R"({"dependencies": [{}]})", R"({"conflicts": {"id": "a"}})", R"({"conflicts": [["a"]]})",
        R"({"variants": "A"})", R"({"variants": [1]})", R"({"variants": [{}]})",
        R"({"variants": [{"folder": 1}]})", R"({"variants": [{"folder": "A", "label": 2}]})",
        R"({"variants": ["../unsafe"]})", R"({"variants": [{"folder": "a/b"}]})",
        R"({"variants": ["Good", "COM1"]})", R"({"variants": [""]})",
        R"({"settings": {}})", R"({"settings": "a"})", R"({"settings": [1]})", R"({"settings": [{}]})",
        R"({"settings": [{"name": "", "type": "bool", "default": true}]})",
        R"({"settings": [{"name": "a b", "type": "bool", "default": true}]})",
        R"({"settings": [{"name": "a.b", "type": "bool", "default": true}]})",
        R"({"settings": [{"name": ")" + std::string(65, 'a') + R"(", "type": "bool", "default": true}]})",
        R"({"settings": [{"name": "a", "type": "color", "default": true}]})",
        R"({"settings": [{"name": "a", "default": true}]})",
        R"({"settings": [{"name": "a", "type": "bool"}]})",
        R"({"settings": [{"name": "a", "type": "bool", "default": 1}]})",
        R"({"settings": [{"name": "a", "type": "int", "default": 1.5}]})",
        R"({"settings": [{"name": "a", "type": "int", "default": "1"}]})",
        R"({"settings": [{"name": "a", "type": "float", "default": true}]})",
        R"({"settings": [{"name": "a", "type": "string", "default": 5}]})",
        R"({"settings": [{"name": "a", "type": "string", "default": " x"}]})",
        R"({"settings": [{"name": "a", "type": "string", "default": "x ;y"}]})",
        R"({"settings": [{"name": "a", "type": "string", "default": "x\ny"}]})",
        R"({"settings": [{"name": "a", "type": "string", "default": ")" + std::string(1025, 'a') + R"("}]})",
        R"({"settings": [{"name": "a", "type": "bool", "default": true, "label": 1}]})",
        R"({"settings": [{"name": "a", "type": "bool", "default": true, "description": []}]})",
        R"({"settings": [{"name": "a", "type": "bool", "default": true, "min": 0}]})",
        R"({"settings": [{"name": "a", "type": "string", "default": "x", "max": 3}]})",
        R"({"settings": [{"name": "a", "type": "int", "default": 1, "min": "0"}]})",
        R"({"settings": [{"name": "a", "type": "int", "default": 1, "min": 5, "max": 2}]})",
        R"({"settings": [{"name": "a", "type": "int", "default": 9, "max": 5}]})",
        R"({"settings": [{"name": "a", "type": "float", "default": -1, "min": 0}]})",
        R"({"settings": [{"name": "a", "type": "int", "default": 1, "options": 1}]})",
        R"({"settings": [{"name": "a", "type": "float", "default": 1, "options": [1]}]})",
        R"({"settings": [{"name": "a", "type": "bool", "default": true, "options": [true]}]})",
        R"({"settings": [{"name": "a", "type": "int", "default": 1, "options": [1, 2.5]}]})",
        R"({"settings": [{"name": "a", "type": "int", "default": 1, "options": [1, 1]}]})",
        R"({"settings": [{"name": "a", "type": "int", "default": 3, "options": [1, 2]}]})",
        R"({"settings": [{"name": "a", "type": "int", "default": 1, "options": [{"label": "x"}]}]})",
        R"({"settings": [{"name": "a", "type": "int", "default": 1, "options": [{"value": 1, "label": 2}]}]})",
        R"({"settings": [{"name": "a", "type": "string", "default": "x", "options": ["x", 5]}]})",
        R"({"settings": [{"name": "a", "type": "bool", "default": true}, {"name": "a", "type": "int", "default": 1}]})",
        R"({"settings": [{"name": "a", "type": "bool", "default": true}, 3]})",
        "{\"settings\": [" + manySettings(33) + "]}",
        R"({"panel": 1})", R"({"panel": []})", R"({"panel": {"title": 5}})",
        R"({"panel": {"title": ")" + std::string(65, 't') + R"("}})", R"({"panel": {"items": {}}})",
        R"({"panel": {"items": [{"type": "picture"}]}})", R"({"panel": {"items": [1]}})",
        R"({"panel": {"items": [{"type": "heading", "text": "a\nb"}]}})",
        R"({"panel": {"items": [{"type": "text", "text": ")" + std::string(1025, 'a') + R"("}]}})",
        R"({"panel": {"items": [{"type": "setting", "name": "seed"}]}})",
        R"({"settings": [{"name": "seed", "type": "int", "default": 1}],
            "panel": {"items": [{"type": "setting", "name": "other"}]}})",
        R"({"panel": {"items": [{"type": "status", "key": "a b"}]}})",
        R"({"panel": {"items": [{"type": "status", "key": "k", "fallback": 3}]}})",
        "{\"panel\": {\"items\": [" + manyPanelItems(65) + "]}}",
    };
    for (const auto& manifest : invalid) {
        CHECK(makeZip(bad, {{"mod.json", manifest}, {"files/x.bin", "x"}}));
        CHECK(installMod(pathArgument(bad)) == "The package contains an invalid mod.json file.");
        CHECK(!fs::exists(mods / "bad"));
    }
    CHECK(count() == 3);

    // Settings: valid declarations install, including the limits.
    const std::string valid[] = {
        R"({"settings": []})",
        R"({"settings": [{"name": "A_b-9", "type": "bool", "default": false},
            {"name": "speed", "type": "int", "default": 2, "min": 0, "max": 5, "label": "Speed", "description": "d",
             "options": [1, {"value": 2, "label": "Two"}, 5]},
            {"name": "gain", "type": "float", "default": 0.5, "min": 0, "max": 1},
            {"name": "name", "type": "string", "default": "", "options": ["", "a b", {"value": "c"}]},
            {"name": "free", "type": "string", "default": "plain text"}], "future": 1})",
        "{\"settings\": [" + manySettings(32) + "]}",
        R"({"settings": [{"name": ")" + std::string(64, 'a') + R"(", "type": "string", "default": ")" +
            std::string(1024, 'a') + R"("}]})",
        R"({"panel": {}})",
        R"({"settings": [{"name": "seed", "type": "int", "default": 1}], "panel": {"title": ")" + std::string(64, 't') +
            R"(", "items": [{"type": "heading", "text": "Seed"}, {"type": "text", "text": "a\nb <c>"},
            {"type": "setting", "name": "seed"}, {"type": "status", "key": "last_seed", "label": "Last", "fallback": "-"},
            {"type": "status", "key": "k", "future": 1}], "future": 1}})",
        "{\"panel\": {\"items\": [" + manyPanelItems(64) + "]}}",
    };
    for (const auto& manifest : valid) {
        const auto good = sandbox / "settings-ok";
        fs::remove_all(good);
        fs::create_directories(good);
        write(good / "mod.json", manifest);
        CHECK(installMod(pathArgument(good)).empty());
        CHECK(count() == 4);
        fs::remove_all(mods / "settings-ok");
    }
    CHECK(count() == 3);

    // Replacing with a mod.json package; an invalid one leaves the installed mod alone.
    CHECK(makeZip(bad, {{"mod.json", "{}"}, {"files/v2.bin", "v2"}}));
    CHECK(installModPackage(pathArgument(bad), false).error.empty());
    CHECK(count() == 4);
    CHECK(installModPackage(pathArgument(bad), false).existing == "bad");
    CHECK(makeZip(bad, {{"mod.json", "{"}, {"files/v3.bin", "v3"}}));
    const auto refused = installModPackage(pathArgument(bad), true);
    CHECK(!refused.error.empty() && !refused.replaced && !fs::exists(mods / "bad/files/v3.bin"));
    CHECK(read(mods / "bad/files/v2.bin") == "v2");
    CHECK(makeZip(bad, {{"mod.json", R"({"name": "v4"})"}, {"files/v4.bin", "v4"}}));
    const auto swapped = installModPackage(pathArgument(bad), true);
    CHECK(swapped.error.empty() && swapped.replaced);
    CHECK(read(mods / "bad/files/v4.bin") == "v4" && !fs::exists(mods / "bad/files/v2.bin"));

    CHECK(makeZip(bad, {{"readme", "neither manifest"}}));
    CHECK(installMod(pathArgument(bad)) == "The package must contain a mod.json, mod.ini or campaign.json file at its root.");
    CHECK(count() == 4);
    return true;
}

// The sample campaign (format 2), from its folder and as the ZIP an author shares.
static bool testCampaign(const fs::path& sandbox) {
    const fs::path sample = FE10_SAMPLE_CAMPAIGN;
    const auto home = fs::path(userDir) / "campaigns/river-post", package = home / "package";
    std::string error;
    const auto source = fe10::campaign::read_package(sample, error);
    CHECK(source && !source->files.empty());
    const auto installed = installModPackage(pathArgument(sample), false);
    CHECK(installed.error.empty() && installed.campaign && !installed.replaced);
    const auto same = [&](const fe10::campaign::Package& expected) {
        const auto now = fe10::campaign::read_package(package, error);
        return now && now->content == expected.content;
    };
    CHECK(same(*source));
    write(home / "saves.txt", "never touched");

    const auto zip = sandbox / "any name.zip";
    auto archive = [&](const std::string& extra, bool damaged) {
        std::vector<std::string> names;
        names.reserve(source->files.size());
        std::vector<Entry> entries;
        for (const auto& [name, bytes] : source->files) {
            names.push_back("river-post/" + name);
            entries.push_back({names.back(), bytes, 0, true});
        }
        if (damaged) entries.back().badCrc = true;
        if (!extra.empty()) entries.push_back({extra, "x"});
        return makeZip(zip, entries);
    };
    // Refused packages leave the installed one alone, replace or not.
    for (auto [extra, damaged] : {std::pair{"river-post/FE10Data.cms", false}, std::pair{"", true}}) {
        CHECK(archive(extra, damaged));
        const auto refused = installModPackage(pathArgument(zip), true);
        CHECK(!refused.error.empty() && !refused.replaced && same(*source));
    }
    CHECK(archive("", false));
    const auto again = installModPackage(pathArgument(zip), false);
    CHECK(again.campaign && again.existing == "The River Post" && same(*source));
    write(package / "stale.txt", "from the old version");
    CHECK(!same(*source));
    CHECK(installModPackage(pathArgument(zip), true).replaced && same(*source));
    // The launcher's questions say that it is a campaign, so it can show the right screen.
    ModInstaller installer;
    installer.offer(pathArgument(zip));
    CHECK(installer.action("install"));
    for (bool replace : {false, true}) {
        std::optional<ModInstaller::Outcome> outcome;
        while (!(outcome = installer.poll())) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        CHECK(outcome->campaign && outcome->installed == replace && installer.confirming() == !replace);
        if (replace) CHECK(outcome->notice == "Campaign replaced.");
        else CHECK(installer.html().find("Replace campaign") != std::string::npos && installer.action("replace-mod"));
    }
    CHECK(read(home / "saves.txt") == "never touched");
    for (const auto& item : fs::directory_iterator(home)) // no staging folder left behind
        CHECK(item.path().filename() == "package" || item.path().filename() == "saves.txt");
    CHECK(!fs::exists(fs::path(modsDir) / "river-post"));
    return true;
}

// The launcher's questions around an installation: Install, then Replace for a known folder ID.
static bool testInstaller(const fs::path& sandbox) {
    const fs::path mods = modsDir;
    const auto package = sandbox / "asked.zip";
    const auto finish = [](ModInstaller& installer) {
        for (;;) {
            if (auto outcome = installer.poll()) return *outcome;
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    };
    ModInstaller installer;
    CHECK(!installer.active() && installer.html().empty() && !installer.cancel() && !installer.poll());
    CHECK(!installer.action("mod-toggle-0"));
    CHECK(makeZip(package, {{"mod.json", "{}"}, {"files/v1.bin", "v1"}}));

    installer.offer(pathArgument(package));
    CHECK(installer.confirming() && !installer.busy() && installer.html().find("id='install'") != std::string::npos);
    CHECK(installer.cancel() && !installer.active() && !fs::exists(mods / "asked"));

    installer.offer(pathArgument(package));
    CHECK(installer.action("install") && installer.busy() && !installer.confirming());
    auto outcome = finish(installer);
    CHECK(outcome.installed && outcome.notice == "Mod installed." && !installer.active());
    CHECK(read(mods / "asked/files/v1.bin") == "v1");

    // Cancelling the replacement keeps the installed mod; confirming it swaps the files.
    CHECK(makeZip(package, {{"mod.json", "{}"}, {"files/v2.bin", "v2"}}));
    for (bool replace : {false, true}) {
        installer.offer(pathArgument(package));
        CHECK(installer.action("install"));
        outcome = finish(installer);
        CHECK(!outcome.installed && outcome.notice.empty() && installer.confirming());
        CHECK(installer.html().find("id='replace-mod'") != std::string::npos);
        if (!replace) {
            CHECK(installer.cancel() && !installer.active() && fs::exists(mods / "asked/files/v1.bin"));
            continue;
        }
        CHECK(installer.action("replace-mod"));
        outcome = finish(installer);
        CHECK(outcome.installed && outcome.notice == "Mod replaced.");
        CHECK(!fs::exists(mods / "asked/files/v1.bin") && read(mods / "asked/files/v2.bin") == "v2");
    }

    CHECK(makeZip(package, {{"readme", "no manifest"}}));
    installer.offer(pathArgument(package));
    CHECK(installer.action("install"));
    outcome = finish(installer);
    CHECK(!outcome.installed && !outcome.notice.empty() && !installer.active());
    return true;
}

int main() {
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto sandbox = fs::temp_directory_path() / ("fe10-mod-install-" + std::to_string(stamp));
    if (!fs::create_directory(sandbox)) return 1;
    modsDir = (sandbox / "mods").string();
    bool ok = testInstall(sandbox);
    if (ok) {
        modsDir = (sandbox / "json-mods").string();
        ok = testJsonManifest(sandbox);
    }
    if (ok) {
        modsDir = (sandbox / "asked-mods").string();
        ok = testInstaller(sandbox);
    }
    if (ok) {
        userDir = (sandbox / "User Dir").string();
        ok = testCampaign(sandbox);
    }
    fs::remove_all(sandbox);
    if (!ok) return 1;
    std::puts("Mod folder and ZIP installation tests passed.");
    return 0;
}
