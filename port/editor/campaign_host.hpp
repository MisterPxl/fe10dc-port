// fe10_host --campaign PACKAGE [FILES]: plays a packaged campaign (docs/formats/campaign.md) in this process.
// Everything is inert in a normal session. Desktop fe10_host only.
#pragma once

#include <filesystem>
#include <string>
#include <utility>
#include <vector>

namespace fe10::editor::rd { struct ClassLook; struct Promotion; struct Weapon; struct ItemUse; struct OwnModel; struct Members; struct Arena; }
namespace fe10::campaign::host {

// Call before anything reads a setting. Checks the package, builds its files from the disc in `files`, then
// moves this process to the campaign's own profile. An error means that nothing may start.
std::string prepare(const std::filesystem::path& package, const std::string& files);
void show_error(const std::string& error); // on stderr, and in a window when a person started the game
bool active();
const char* title(); // the campaign's name, UTF-8

void mount(); // once the disc's file table is read, before scripts start
void frame(); // game thread
void share_effects(const std::vector<editor::rd::ItemUse>& effects); // items that work like another one, from then on
const char* keep(const std::string& text); // a copy where the game can point to it, for good. Null without memory
void serve_shops(); // adds the commands that open one from a script. campaign_shop.cpp
void share_members(const std::vector<editor::rd::Members>& shops); // who may enter a shop. campaign_shop.cpp
// A command that the host adds to those of the scripts.
struct Command { const char* name; unsigned char arguments; int (*run)(const int*); };
const std::vector<Command>& arena_commands(); // campaign_arena.cpp
void share_arenas(const std::vector<editor::rd::Arena>& arenas);
int arena_takes(void* unit); // whether it can fight in the arena on its tile, or -1 without one
void share_looks(const std::vector<editor::rd::ClassLook>& looks);
void share_promotion(const editor::rd::Promotion& promotion);
void share_weapons(const std::vector<editor::rd::Weapon>& weapons); // what they do beside their numbers
// Each character of a campaign, and the one of the disc that it copies.
void share_people(const std::vector<std::pair<std::string, std::string>>& people);

void share_models(const std::vector<editor::rd::OwnModel>& models); // battle models of their own

// The profile of this exact version of a campaign: its saves never meet those of another one.
std::filesystem::path profile(const std::filesystem::path& user, const std::string& id, const std::string& content);

} // namespace fe10::campaign::host
