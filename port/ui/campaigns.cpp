#include "campaigns.hpp"

#include "campaign.hpp"
#include "fe10/mod_catalog.hpp"
#include "fe10/mods.h"
#include "ui_markup.hpp"

#include <algorithm>
#include <cstdlib>
#include <filesystem>

namespace fe10::ui {
namespace {
namespace fs = std::filesystem;
constexpr std::string_view play = "campaign-play-", removal = "campaign-remove-";

fs::path folder() { return mods::host_path(fe10_user_dir()) / "campaigns"; }

size_t row(const std::string& id, std::string_view prefix) {
    return std::strtoul(id.c_str() + prefix.size(), nullptr, 10);
}
} // namespace

void Campaigns::refresh() {
    rows_.clear();
    removing_.clear();
    status_.clear();
    std::error_code ec, none;
    fs::directory_iterator item(folder(), ec), end;
    for (; !ec && item != end; item.increment(ec)) {
        const auto package = item->path() / "package";
        if (!fs::is_directory(package, none)) continue; // only the saves of a removed campaign
        Row row{mods::path_text(item->path().filename()), {}, {}, {}};
        if (const auto project = campaign::load(package, row.error)) {
            const auto chapters = project->chapters.size();
            row.name = project->name;
            row.info = "Revision " + std::to_string(project->revision) + " \xC2\xB7 " + std::to_string(chapters) +
                       (chapters == 1 ? " chapter" : " chapters");
            if (project->id != row.id) row.error = "This folder holds another campaign.";
        } else {
            row.name = row.id;
        }
        rows_.push_back(std::move(row));
    }
    std::sort(rows_.begin(), rows_.end(), [](const Row& a, const Row& b) { return a.id < b.id; });
}

std::string Campaigns::html(bool ready) {
    if (confirming()) {
        const auto found = std::find_if(rows_.begin(), rows_.end(), [&](const Row& row) { return row.id == removing_; });
        if (found != rows_.end())
            return confirmationMarkup("Remove " + found->name + "?\nIts saves are kept. They load again if you install "
                                      "this same version later.", "campaign-confirm", "Remove campaign");
        removing_.clear();
    }
    std::string html;
    if (!status_.empty()) html += "<p class='mod-conflict'>" + escapeMarkup(status_) + "</p>";
    if (rows_.empty()) return html + "<p>No campaigns installed.</p>";
    if (!ready) html += "<p>Set up your own copy of the game to play a campaign.</p>";
    for (size_t i = 0; i < rows_.size(); ++i) {
        const auto& row = rows_[i];
        const auto index = std::to_string(i);
        html += "<div class='mod-row'><strong>" + escapeMarkup(row.name) + "</strong>";
        if (row.error.empty()) html += "<p>" + escapeMarkup(row.info) + "</p>";
        else html += "<p class='mod-conflict'>" + escapeMarkup(row.error) + "</p>";
        html += "<div class='mod-options'>";
        if (ready && row.error.empty()) html += managerButton(std::string(play) + index, "Play");
        html += managerButton(std::string(removal) + index, "Remove") + "</div></div>";
    }
    return html;
}

void Campaigns::action(const std::string& id) {
    status_.clear();
    if (id.starts_with(removal)) {
        if (const auto i = row(id, removal); i < rows_.size()) removing_ = rows_[i].id;
    } else if (id == "campaign-confirm" && confirming()) {
        // Under another name first: a half-deleted package must not stay in the list.
        const auto home = folder() / mods::path_from_text(removing_);
        std::error_code ec;
        fs::remove_all(home / ".removing", ec);
        ec.clear();
        fs::rename(home / "package", home / ".removing", ec);
        const bool failed = bool(ec);
        if (!failed) {
            fs::remove_all(home / ".removing", ec);
            fs::remove(home, ec); // only when it is empty: it may hold saves
        }
        refresh();
        if (failed) status_ = "Could not remove this campaign. Check that none of its files are open.";
    }
}

bool Campaigns::back() {
    const bool confirmed = confirming();
    removing_.clear();
    return confirmed;
}

bool Campaigns::plays(const std::string& id) { return id.starts_with(play); }

void Campaigns::choose(const std::string& id) {
    const auto i = row(id, play);
    if (!plays(id) || i >= rows_.size()) return;
    name_ = rows_[i].name;
    path_ = mods::host_text(folder() / mods::path_from_text(rows_[i].id) / "package");
}

} // namespace fe10::ui
