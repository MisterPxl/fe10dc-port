#include "project_io.hpp"

#include <algorithm>
#include <fstream>
#include <set>

namespace fe10::campaign {
namespace {
namespace fs = std::filesystem;
using std::string;

struct Stage {
    fs::path dir;
    bool keep = false;
    ~Stage() {
        std::error_code ec;
        if (!keep) fs::remove_all(dir, ec);
    }
};

bool write_json(const fs::path& dir, const Documents& files) {
    std::error_code ec;
    if (!fs::create_directories(dir / "chapters", ec)) return false;
    for (const auto& [name, data] : files) {
        std::ofstream out(dir / name, std::ios::binary);
        out.write(data.data(), static_cast<std::streamsize>(data.size()));
        out.close();
        if (!out) return false;
    }
    return true;
}

bool absent(const fs::path& p) {
    std::error_code ec;
    return fs::symlink_status(p, ec).type() == fs::file_type::not_found;
}

bool copy_assets(const fs::path& from, const fs::path& to, const std::vector<string>& paths) {
    std::error_code ec;
    for (const auto& name : paths) {
        fs::create_directories((to / name).parent_path(), ec);
        if (ec || !fs::copy_file(from / name, to / name, ec)) return false;
    }
    return true;
}
} // namespace

string ProjectFiles::save(const Project& project) {
    if (directory.empty()) return "Choose a project folder with Save as first.";
    return write(project, directory, false);
}

string ProjectFiles::save_as(const Project& project, const fs::path& path) {
    if (path.empty()) return "Choose an empty folder.";
    return write(project, path, true);
}

std::optional<string> ProjectFiles::on_disk(const string& name) const {
    std::ifstream in(directory / name, std::ios::binary);
    if (!in) return {};
    string bytes{std::istreambuf_iterator<char>(in), {}};
    if (in.bad()) return {};
    return bytes;
}

string ProjectFiles::stamp() const {
    string out;
    for (const auto& [name, data] : originals) {
        std::error_code ec;
        const auto size = fs::file_size(directory / name, ec);
        const auto date = fs::last_write_time(directory / name, ec);
        out += name + (ec ? " -" : " " + std::to_string(size) + " " + std::to_string(static_cast<long long>(date.time_since_epoch().count()))) + "\n";
    }
    return out;
}

std::vector<string> ProjectFiles::changed() const {
    std::vector<string> names;
    for (const auto& [name, data] : originals)
        if (on_disk(name) != data) names.push_back(name);
    return names;
}

void ProjectFiles::overrule() {
    for (const auto& name : changed()) {
        if (auto bytes = on_disk(name)) originals[name] = std::move(*bytes);
        else originals.erase(name);
    }
}

string ProjectFiles::write(const Project& project, const fs::path& path, bool copy) {
    // IDs and asset paths become filesystem paths only after validation.
    if (auto error = validate(project, directory); !error.empty()) return error;
    auto output = encode(project);
    std::error_code ec;
    if (copy) {
        fs::create_directories(path, ec);
        if (ec || !fs::is_directory(path, ec)) return "Cannot create the selected project folder.";
        for (fs::directory_iterator it(path, ec), end; !ec && it != end; it.increment(ec))
            if (it->path().filename() != ".DS_Store") return "Save as needs a new, empty folder.";
        if (ec) return "Cannot inspect the selected folder.";
    }
    const auto work = path / ".fe10-save";
    if (!fs::create_directory(work, ec))
        return "Cannot start save. Check write access and any unfinished .fe10-save folder.";
    Stage stage{work};
    const auto next = work / "next";
    const auto previous = work / "previous";
    if (!write_json(next, output)) return "Cannot stage the project JSON. Check free space and permissions.";
    std::vector<string> changes;
    string error;
    if (copy) {
        if (!copy_assets(directory / "files", next / "files", project.overlays) ||
            !copy_assets(directory / "res", next / "res", project.modules) ||
            !copy_assets(directory / "art", next / "art", art_files(project)))
            return "Could not copy the declared assets.";
        auto verified = load(next, error);
        if (!verified || encode(*verified) != output) return "Staged project verification failed. " + error;
        if (!project.overlays.empty()) changes.push_back("files");
        if (!project.modules.empty()) changes.push_back("res");
        if (!art_files(project).empty()) changes.push_back("art");
        changes.insert(changes.end(), {"chapters", "database.json", "campaign.json"});
    } else {
        // Only replace documents that this instance opened. Unlisted drafts,
        // unrelated files and asset directories must survive a save untouched.
        if (!changed().empty()) return "Project changed on disk. Reload it or use Save as to keep your edits.";
        for (const auto& [name, data] : output) {
            if (name == "campaign.json") continue;
            const auto prior = originals.find(name);
            if (prior == originals.end() || prior->second != data) changes.push_back(name);
        }
        const auto manifest = originals.find("campaign.json");
        if (manifest == originals.end() || manifest->second != output.at("campaign.json")) changes.push_back("campaign.json");
        // Remove retired chapter documents only after publishing the manifest.
        for (const auto& [name, data] : originals)
            if (!output.count(name)) changes.push_back(name);
        if (!write_json(previous, originals)) return "Could not prepare a rollback copy.";
    }

    for (const auto& name : changes)
        if ((copy || !originals.count(name)) && !absent(path / name))
            return "Another file already uses " + name + ". Choose another ID or use Save as.";

    // Rename within the same filesystem. An interrupted save leaves a complete
    // JSON snapshot in .fe10-save/previous. Never clean up an unfamiliar stage.
    size_t done = 0;
    for (const auto& name : changes) {
        if (copy || output.count(name)) fs::rename(next / name, path / name, ec);
        else fs::remove(path / name, ec);
        if (ec) {
            error = "Could not publish " + name + ".";
            break;
        }
        ++done;
    }
    ProjectFiles verified;
    if (error.empty() && (!verified.open(path, error) || verified.originals != output))
        error = "Saved project verification failed. " + error;
    if (!error.empty()) {
        while (done > 0) {
            const auto& name = changes[--done];
            if (copy || !originals.count(name)) fs::rename(path / name, next / name, ec);
            else fs::rename(previous / name, path / name, ec);
            if (ec) stage.keep = true;
        }
        if (stage.keep) return error + " Recovery needed. Check .fe10-save before editing again.";
        return error + " Changes rolled back.";
    }
    *this = std::move(verified);
    return {};
}
} // namespace fe10::campaign
