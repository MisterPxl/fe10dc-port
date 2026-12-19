#include "mod_installer.hpp"

#include "ui_markup.hpp"

#include <chrono>
#include <utility>

namespace fe10::ui {

std::string ModInstaller::html() const {
    if (!offered_.empty()) return confirmationMarkup("Install this package?\n" + offered_, "install", "Install");
    if (!conflict_.empty() && campaign_)
        return confirmationMarkup(conflictId_ + " is already installed. Replace it with this package?\n" + conflict_ +
            "\nSaves made with another version do not load in the new one. They are kept, and load again if you "
            "install that version again.", "replace-mod", "Replace campaign");
    if (!conflict_.empty())
        return confirmationMarkup("A mod named " + conflictId_ + " is already installed. Replace it with this "
            "package?\n" + conflict_ + "\nThe installed folder is deleted once the new package has been "
            "checked and put in its place. Your settings for the mod are kept.", "replace-mod", "Replace mod");
    return busy() ? "Installing..." : "";
}

bool ModInstaller::action(const std::string& id) {
    if (id == "install") {
        if (!offered_.empty()) start(std::exchange(offered_, {}), false);
        return true;
    }
    if (id == "replace-mod") {
        conflictId_.clear();
        if (!conflict_.empty()) start(std::exchange(conflict_, {}), true);
        return true;
    }
    return false;
}

bool ModInstaller::cancel() {
    if (!confirming()) return false;
    offered_.clear();
    conflict_.clear();
    conflictId_.clear();
    return true;
}

std::optional<ModInstaller::Outcome> ModInstaller::poll() {
    if (!busy() || job_.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return std::nullopt;
    auto result = job_.get();
    auto package = std::exchange(package_, {});
    if (!result.existing.empty()) {
        // Ask before touching the installed mod.
        conflict_ = std::move(package);
        conflictId_ = std::move(result.existing);
        campaign_ = result.campaign;
        return Outcome{{}, false, result.campaign};
    }
    if (!result.error.empty()) return Outcome{std::move(result.error), false, result.campaign};
    return Outcome{std::string(result.campaign ? "Campaign " : "Mod ") + (result.replaced ? "replaced." : "installed."), true,
                   result.campaign};
}

void ModInstaller::start(std::string package, bool replace) {
    package_ = std::move(package);
    job_ = std::async(std::launch::async, installModPackage, package_, replace);
}

} // namespace fe10::ui
