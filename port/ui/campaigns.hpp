#pragma once

#include <string>
#include <vector>

namespace fe10::ui {

// The launcher's list of installed campaigns, <user dir>/campaigns/<id>/package. Their saves are beside the
// package (port/editor/campaign_host.hpp) and are never touched here.
class Campaigns {
public:
    void refresh();
    std::string html(bool ready); // ready: the player's game files are set up
    void action(const std::string& id);
    bool back(); // true when it cancelled a removal
    bool confirming() const { return !removing_.empty(); }

    // "campaign-play-<n>" buttons start a campaign.
    static bool plays(const std::string& id);
    // Remember the campaign of this button, for path() and name().
    void choose(const std::string& id);
    const std::string& path() const { return path_; } // host text, for the game's command line
    const std::string& name() const { return name_; }

private:
    struct Row { std::string id, name, info, error; };
    std::vector<Row> rows_;
    std::string removing_, status_, path_, name_;
};

} // namespace fe10::ui
