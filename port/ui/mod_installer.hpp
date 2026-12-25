#pragma once

#include "mod_install.hpp"

#include <future>
#include <optional>
#include <string>
#include <utility>

namespace fe10::ui {

// The questions around installModPackage(), for a mod or a campaign: one package waits for Install, is being
// installed on a worker thread, or waits for Replace. Other mod actions pause meanwhile.
class ModInstaller {
public:
    struct Outcome {
        std::string notice; // Empty when html() now asks to replace a mod.
        bool installed = false;
        bool campaign = false; // The package is a campaign, installed or not.
    };

    void offer(std::string package) { offered_ = std::move(package); }
    bool confirming() const { return !offered_.empty() || !conflict_.empty(); }
    bool busy() const { return job_.valid(); }
    bool active() const { return confirming() || busy(); }

    // The confirmation or the job state, while active().
    std::string html() const;
    // Returns whether the ID is one of html()'s buttons.
    bool action(const std::string& id);
    // Withdraws the question of html(). Returns whether there was one.
    bool cancel();
    // Moves a finished job on.
    std::optional<Outcome> poll();

private:
    void start(std::string package, bool replace);

    std::string offered_, package_;
    std::string conflict_, conflictId_; // The package and the installed folder ID it would replace.
    bool campaign_ = false;             // It would replace a campaign, and conflictId_ is its name.
    std::future<ModInstall> job_;
};

} // namespace fe10::ui
