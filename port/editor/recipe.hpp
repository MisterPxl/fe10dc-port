// Battle models of a campaign's own characters: a recipe names parts of the disc's models and holds only what is
// new. docs/formats/campaign.md, "Battle models"; tools/mods/model_recipe.py writes recipes and explains the bytes.
#pragma once

#include "radiant.hpp"

namespace fe10::editor::rd {

struct Recipe {
    struct Source { string path; uint32_t size = 0, crc = 0; }; // a pack.cmp stands for its body.gs
    std::vector<Source> sources; // the first two: the pack and the pictures of the model to change
    Bytes steps;                 // what follows them
    string folder() const { return sources[0].path.substr(0, sources[0].path.rfind('/')); } // zu/swoUw
};
bool recipe_read(const Bytes& file, Recipe& out); // whether it is one. `out` is unchanged on failure

struct BattleModel { Bytes pack, pictures; }; // pack.cmp and the .tpl
// Returns an error for the designer, or nothing. `other_disc` tells that the recipe is for other files than these.
string make_model(const Recipe& recipe, const Disc& disc, BattleModel& out, bool& other_disc);

// What a recipe says is new, and for each of its sources what it must not hold: the bytes, and the pixels of pictures.
struct RecipeParts { Bytes own; std::vector<Bytes> drawn, disc; };
bool recipe_parts(const Recipe& recipe, const Disc& disc, RecipeParts& out);

} // namespace fe10::editor::rd
