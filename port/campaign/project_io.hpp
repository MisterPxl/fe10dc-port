#pragma once

#include "campaign.hpp"
#include <map>

namespace fe10::campaign {

// Keys are project-relative JSON paths. Optional resources stay opaque on disk.
using Documents = std::map<std::string, std::string>;
Documents encode(const Project& project);
// The files of art/ that the project names, each once.
std::vector<std::string> art_files(const Project& project);
// The manifest of the script mod that runs the modules of a project, in a campaign and in Campaign Studio's test.
std::string rules_manifest(const Project& project);

// load(), and the exact bytes of every JSON document it read.
std::optional<Project> load(const std::filesystem::path& root, std::string& error, Documents& documents);

// Run the same reader on an in-memory edit. Check declared assets against root.
std::string validate(const Project& project, const std::filesystem::path& root);

// Keep the exact source bytes from open, so a save cannot silently overwrite
// another editor's changes. Open/save failures leave the current binding intact.
class ProjectFiles {
public:
    const std::filesystem::path& root() const { return directory; }

    std::optional<Project> open(const std::filesystem::path& path, std::string& error);
    std::string save(const Project& project);
    // Use a new or empty directory and include all declared assets.
    std::string save_as(const Project& project, const std::filesystem::path& path);
    // Dates and sizes of the documents: the same text as before means that nobody has written them since.
    std::string stamp() const;
    // The documents that another program has changed or deleted since open or save.
    std::vector<std::string> changed() const;
    // The next save replaces those too. It still leaves files alone that this instance never opened.
    void overrule();

private:
    std::filesystem::path directory;
    Documents originals;
    std::optional<std::string> on_disk(const std::string& name) const;
    std::string write(const Project&, const std::filesystem::path&, bool copy);
};

} // namespace fe10::campaign
