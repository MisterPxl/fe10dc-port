// Projection of one validated, engine-independent chapter onto the RD host.
// No disc bytes in a project. Only the game process supplies the two message tables.
#pragma once

#include "campaign.hpp"
#include <cstdint>
#include <map>

namespace fe10::editor::rd {
using namespace campaign;
using std::string;
using Bytes = std::vector<uint8_t>;
using Messages = std::map<string, string>;
using Files = std::map<string, Bytes>;

struct Deployment {
    string id, pid, jid;
    Tile tile;
    bool player;
    int hp, move;
    std::vector<string> inventory;
    std::vector<int> uses; // excludes the preset's equipped slot
};

struct Plan {
    string map;
    std::vector<Deployment> units;
    std::optional<Tile> goal;
    Messages common, dialogue;
    std::map<string, std::vector<string>> cues;
};

// One plan per run. Errors are for the designer, not warnings to ignore.
string plan(const Project& project, int chapter, Plan& out);
Files compile(const Plan& plan);
// Preserve all original names, order and data. Replace or add only known labels.
bool messages(Bytes& table, const Messages& edits, bool allow_new);

} // namespace fe10::editor::rd
