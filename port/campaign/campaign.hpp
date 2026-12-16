// Source format for hand-authored projects. No runtime handles or game table indices.
#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace fe10::campaign {

struct Record {
    std::string id, name;
};
struct Class : Record {
    int move;
    std::string radiant{}; // Optional projection preset, never a game pointer.
};
struct Character : Record {
    std::string class_id;
    int hp;
};
struct Item : Record {
    int uses;
    std::string radiant{};
};

struct Tile { int x, y; };
struct Unit {
    std::string id, character, side;
    Tile position;
    std::vector<std::string> items;
};
struct Reach {
    std::string unit;
    Tile target;
};
struct Dialogue {
    std::string trigger, speaker, text;
};
struct Scene {
    std::string map;
    Tile origin;
};
struct Chapter : Record {
    std::vector<std::vector<std::string>> map;
    std::vector<Unit> units;
    std::optional<Reach> reach; // absent for rout
    std::string lose_if_lost;
    std::vector<Dialogue> events;
    std::optional<Scene> radiant{};
};

struct Project : Record {
    int revision;
    std::vector<Class> classes;
    std::vector<Character> characters;
    std::vector<Item> items;
    std::vector<Record> terrain;
    std::vector<Chapter> chapters; // play order
    std::vector<std::string> overlays; // relative to files/
    std::vector<std::string> modules;  // relative to res/, empty or fe10.luau@1 with main.luau
};

// Validates all declared sources in a local project. No script execution or VFS mounts.
std::optional<Project> load(const std::filesystem::path& root, std::string& error);

// Known representation limits only. Passing these checks does not imply playability.
std::vector<std::string> fe10_limits(const Project& project);

} // namespace fe10::campaign
