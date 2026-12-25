// What an author shares: the declared sources of a format 2 project, and nothing else. A package never
// holds data of the disc; the game builds that part on the player's machine. See docs/formats/campaign.md.
#pragma once

#include "campaign.hpp"

#include <map>
#include <string_view>

namespace fe10::campaign {

struct Package {
    Project project;
    std::map<std::string, std::string> files; // by path in the package: JSON, files/..., res/..., art/...
    std::string content; // SHA-256 of the sorted list of files. It names this exact version of the campaign
};

// From a project folder. The JSON is written again in the writer's own layout; assets keep their bytes.
std::optional<Package> pack(const std::filesystem::path& project, std::string& error);
// The same from a project in memory. `root` has its assets; it may be empty when there are none.
std::optional<Package> pack(Project project, const std::filesystem::path& root, std::string& error);

// From an installed or unzipped package. Refuses links and any file the manifest does not declare.
// The hash comes from the files, so a package cannot claim one.
std::optional<Package> read_package(const std::filesystem::path& folder, std::string& error);

// Writes a new folder, or a new ZIP when the name ends with .zip (the files are then inside a folder named
// after the campaign). The same package gives the same bytes on every machine. Never overwrites.
std::string write_package(const Package& package, const std::filesystem::path& out);

std::string sha256(std::string_view bytes); // lowercase hex

} // namespace fe10::campaign
