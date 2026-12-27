// fe10_host --campaign PACKAGE [FILES]: plays a packaged campaign (docs/formats/campaign.md) in this process.
// Everything is inert in a normal session. Desktop fe10_host only.
#pragma once

#include <filesystem>
#include <string>
#include <utility>
#include <vector>

namespace fe10::editor::rd { struct ClassLook; }
namespace fe10::campaign::host {

// Call before anything reads a setting. Checks the package, builds its files from the disc in `files`, then
// moves this process to the campaign's own profile. An error means that nothing may start.
std::string prepare(const std::filesystem::path& package, const std::string& files);
void show_error(const std::string& error); // on stderr, and in a window when a person started the game
bool active();
const char* title(); // the campaign's name, UTF-8

void mount(); // once the disc's file table is read, before scripts start
void frame(); // game thread
// Items that work like another one, from then on: new item ID, copied item ID.
void share_effects(const std::vector<std::pair<std::string, std::string>>& effects);
const char* keep(const std::string& text); // a copy where the game can point to it, for good. Null without memory
void serve_shops(); // adds the commands that open one from a script. campaign_shop.cpp
void share_looks(const std::vector<editor::rd::ClassLook>& looks);
// Each character of a campaign, and the one of the disc that it copies.
void share_people(const std::vector<std::pair<std::string, std::string>>& people);

// The profile of this exact version of a campaign: its saves never meet those of another one.
std::filesystem::path profile(const std::filesystem::path& user, const std::string& id, const std::string& content);

} // namespace fe10::campaign::host
