#pragma once

#include "fe10/interpolation_settings.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace fe10::ui {

struct Choice {
    std::string value;
    std::string label;
};

struct Option {
    const char* key;
    const char* label;
    const char* hint;
    std::vector<Choice> choices;
    int defaultIndex = 0;
    const char* (*unavailable)() = nullptr;
    bool slider = false; // Drawn as a slider over the choice indices; Confirm leaves it unchanged.
    const char* whenPrevious = nullptr; // Only shown for this value of the preceding option.
};

inline Option slider(Option option, const char* whenPrevious = nullptr) {
    option.slider = true;
    option.whenPrevious = whenPrevious;
    return option;
}

inline std::vector<Choice> interpolationChoices() {
    std::vector<Choice> choices;
    for (auto mode : interpolation::modes) choices.push_back({mode.value, mode.label});
    return choices;
}

inline std::vector<Choice> frameRates() {
    std::vector<Choice> choices;
    for (int hz = interpolation::minHz; hz <= interpolation::maxHz; ++hz)
        choices.push_back({std::to_string(hz), std::to_string(hz) + " FPS"});
    return choices;
}

inline std::vector<Choice> percentChoices() {
    std::vector<Choice> choices;
    for (int percent = 0; percent <= 100; ++percent)
        choices.push_back({std::to_string(percent), std::to_string(percent) + "%"});
    return choices;
}

struct Page {
    const char* title;
    std::vector<Option> options;
};

// Match the runtime defaults. Keep numeric steps in ascending order.
inline const std::vector<Page> pages = {
    {"Graphics", {
        {"graphics.resolution", "Internal resolution", "Higher scales sharpen 3D rendering and cost GPU time.",
         {{"window", "Window"}, {"1", "1x"}, {"2", "2x"}, {"3", "3x"}, {"4", "4x"}, {"6", "6x"}, {"8", "8x"}}},
        {"graphics.aspect", "Aspect ratio", "16:9 uses the game's widescreen mode when play begins.",
         {{"16:9", "16:9"}, {"4:3", "4:3"}, {"stretch", "Fill window"}}},
        {"graphics.fullscreen", "Start in fullscreen", "Takes effect the next time you open the app.",
         {{"on", "On"}, {"off", "Off"}}},
        {"graphics.msaa", "Anti-aliasing", "Smooths jagged model edges. Restart the app to apply.",
         {{"1", "Off"}, {"4", "4x MSAA"}}},
        {"graphics.anisotropy", "Texture filtering", "Sharpens textures at shallow angles. Restart the app to apply.",
         {{"1", "Bilinear"}, {"4", "4x anisotropic"}, {"16", "16x anisotropic"}}, 2},
        {"graphics.vsync", "VSync", "Reduces screen tearing. Turbo temporarily disables it.",
         {{"off", "Off"}, {"on", "On"}}},
        {"map.battle_models_on_map", "Battle models on the map", "Use detailed battle models on the map when play begins.",
         {{"on", "On"}, {"off", "Off"}}},
        {interpolation::modeKey, interpolation::modeLabel, interpolation::help(interpolation::modeHelp), interpolationChoices()},
        slider({interpolation::rateKey, interpolation::rateLabel, interpolation::help(interpolation::rateHelp), frameRates(),
                interpolation::defaultHz - interpolation::minHz}, "custom"),
    }},
    {"Audio", {
        slider({"audio.volume", "Master volume", "Adjust the overall volume of music, effects, and dialogue.",
                percentChoices(), 100}),
        {"audio.mute", "Mute audio", "Silence the game while keeping your master volume setting.",
         {{"off", "Off"}, {"on", "On"}}},
    }},
    {"Controls", {
        {"input.layer", "Custom bindings", "Use your bindings in game. Off keeps the default mapping.",
         {{"on", "On"}, {"off", "Off"}}},
        {"input.mouse", "Mouse points at tiles and menus", "Left click moves the cursor under the mouse and confirms.",
         {{"on", "On"}, {"off", "Off"}}},
        {"input.mouse_hover", "Cursor follows the mouse", "The map cursor and menu hand follow without clicking.",
         {{"on", "On"}, {"off", "Off"}}},
        {"input.pointer", "Gauntlet mouse pointer", "Use the game's gauntlet as the mouse pointer.",
         {{"gauntlet", "On"}, {"system", "Off"}}},
        {"input.dpad", "Directions", "How screen directions map onto the Wii Remote's D-pad.",
         {{"sideways", "Sideways"}, {"upright", "Upright"}}},
        {"input.pad_labels", "Nintendo controllers", "By label: A confirms, as printed. By position: the bottom button.",
         {{"label", "By label"}, {"position", "By position"}}},
    }},
    {"Gameplay", {
        {"battle.anims", "Battle animations", "Map only shows short map animations. Off shows the result.",
         {{"game", "Game option"}, {"map", "Map only"}, {"off", "Off"}}},
        {"text.instant", "Instant text", "Show the entire dialogue page at once.",
         {{"off", "Off"}, {"on", "On"}}},
        {"text.auto", "Auto-advance dialogue", "Advance pages after a reading pause based on page length.",
         {{"off", "Off"}, {"slow", "Slow"}, {"normal", "Normal"}, {"fast", "Fast"}}},
        {"text.skip_read", "Skip read dialogue", "Skip conversations you have already seen in full.",
         {{"off", "Off"}, {"on", "On"}}},
        {"ui.prep_portraits", "Portraits in base panels", "Use portraits in the base Items and Skills panels.",
         {{"on", "On"}, {"off", "Off"}}},
    }},
    {"Rules", {
        {"rules.casual", "Casual", "Fallen units return for the next chapter. Losing a lord still ends the game.",
         {{"off", "Off"}, {"on", "On"}}},
        {"rules.ironman", "Ironman", "For games you start now: no rewind, checkpoints or restart, and the fallen stay fallen in every save.",
         {{"off", "Off"}, {"on", "On"}}},
        {"rules.levelups", "Level-up growth", "Choose random rolls, average growth, maximum gains, half growth rates, or no gains.",
         {{"original", "Random"}, {"fixed", "Average"}, {"max", "Maximum"}, {"half", "Halved"}, {"none", "None"}}},
        {"rules.exp", "EXP", "Multiply the EXP your units gain from fights and staves.",
         {{"1", "1x"}, {"2", "2x"}, {"3", "3x"}, {"5", "5x"}, {"10", "10x"}}},
        {"rules.weapon_exp", "Weapon EXP", "Multiply how fast your units' weapon ranks rise.",
         {{"1", "1x"}, {"2", "2x"}, {"3", "3x"}, {"5", "5x"}, {"10", "10x"}}},
        {"rules.weapon_uses", "Weapon uses", "Unlimited stops your weapons from wearing out. Staves and items still do.",
         {{"original", "Original"}, {"unlimited", "Unlimited"}}},
        {"rules.bow_range", "Bow range penalty", "Bows lose 30 hit for each tile away from range 2, for every army.",
         {{"original", "Original"}, {"half", "Halved"}, {"none", "None"}}},
    }},
    {"Enemies", {
        {"rules.enemy_level", "Levels", "Extra levels for ordinary enemies on maps you enter from now on.",
         {{"0", "Original"}, {"1", "+1"}, {"2", "+2"}, {"3", "+3"}, {"5", "+5"}, {"10", "+10"}}},
        {"rules.enemy_hp", "HP growth", "Change how much HP ordinary enemies gain with each level.",
         {{"-30", "-30%"}, {"-20", "-20%"}, {"-10", "-10%"}, {"0", "Original"}, {"10", "+10%"}, {"20", "+20%"}, {"30", "+30%"}, {"50", "+50%"}}, 3},
        {"rules.enemy_power", "Power growth", "Change how much strength and magic ordinary enemies gain with each level.",
         {{"-30", "-30%"}, {"-20", "-20%"}, {"-10", "-10%"}, {"0", "Original"}, {"10", "+10%"}, {"20", "+20%"}, {"30", "+30%"}, {"50", "+50%"}}, 3},
        {"rules.enemy_speed", "Speed growth", "Change how much skill, speed and luck ordinary enemies gain with each level.",
         {{"-30", "-30%"}, {"-20", "-20%"}, {"-10", "-10%"}, {"0", "Original"}, {"10", "+10%"}, {"20", "+20%"}, {"30", "+30%"}, {"50", "+50%"}}, 3},
        {"rules.enemy_defence", "Defence growth", "Change how much defence and resistance ordinary enemies gain with each level.",
         {{"-30", "-30%"}, {"-20", "-20%"}, {"-10", "-10%"}, {"0", "Original"}, {"10", "+10%"}, {"20", "+20%"}, {"30", "+30%"}, {"50", "+50%"}}, 3},
        {"rules.boss_hp", "Boss HP", "Give bosses more HP.",
         {{"0", "Original"}, {"5", "+5"}, {"10", "+10"}, {"20", "+20"}}},
        {"rules.boss_stats", "Boss stats", "Raise every other stat of bosses.",
         {{"0", "Original"}, {"1", "+1"}, {"2", "+2"}, {"3", "+3"}, {"5", "+5"}}},
    }},
    {"Hard", {
        {"rules.unlock_hard", "Unlock Hard on new game", "Make Hard difficulty available when starting a new game.",
         {{"on", "On"}, {"off", "Off"}}},
        {"rules.hard_triangle", "Weapon triangle", "Keep the weapon triangle, which Hard removes.",
         {{"off", "Off"}, {"on", "On"}}},
        {"rules.hard_affinity", "Chapter affinity", "Keep the bonus of the chapter's affinity, which Hard removes.",
         {{"off", "Off"}, {"on", "On"}}},
        {"rules.hard_ranges", "Enemy ranges", "Show and mark the ranges of enemies, which Hard hides.",
         {{"off", "Off"}, {"on", "On"}}},
    }},
    {"Speed", {
        {"speed.map", "Units on the map", "Fast makes units always move at the game's faster speed.",
         {{"original", "Game option"}, {"fast", "Fast"}}},
        {"speed.battle", "Battle scenes", "Sets the speed of full battle scenes outside dialogue.",
         {{"1", "1x"}, {"1.5", "1.5x"}, {"2", "2x"}, {"3", "3x"}}},
        {"speed.enemy", "Enemy and allied phases", "Sets the speed of other armies' turns, including their battles.",
         {{"1", "1x"}, {"2", "2x"}, {"3", "3x"}, {"5", "5x"}}},
        {"speed.windows", "EXP and level-ups", "Sets the speed of the EXP bar and the level-up window.",
         {{"1", "1x"}, {"2", "2x"}, {"3", "3x"}}},
        {"speed.turbo_factor", "Turbo speed", "Max runs as fast as your computer can go and mutes audio.",
         {{"1.5", "1.5x"}, {"2", "2x"}, {"3", "3x"}, {"4", "4x"}, {"max", "Max"}}, 2},
        {"speed.turbo_mode", "Turbo activation", "Hold the turbo button or press it to toggle turbo.",
         {{"hold", "Hold"}, {"toggle", "Toggle"}}, 1},
    }},
    {"Map", {
        {"input.arrows", "Arrow keys", "Move the camera or the cursor on the map. In menus they always move the cursor.",
         {{"camera", "Camera"}, {"cursor", "Cursor"}}},
        {"map.danger_zone", "Danger zone", "Show tiles enemies can attack on their next turn.",
         {{"off", "Off"}, {"on", "On"}}},
        {"map.danger_color", "Danger zone colour", "Set the colour used for the combined enemy attack range.",
         {{"original", "Orange"}, {"yellow", "Yellow"}, {"green", "Green"}, {"pink", "Pink"}, {"white", "White"}}},
        {"map.hidden_items", "Show hidden items", "Mark tiles with buried treasure.",
         {{"off", "Off"}, {"on", "On"}}},
        {"map.treasure_sure", "Always find treasure", "Guarantee that a unit waiting on buried treasure finds it.",
         {{"off", "Off"}, {"on", "On"}}},
    }},
    {"Rewind", {
        {"rewind.enabled", "Enable rewind", "Undo actions during the player phase, including previous turns.",
         {{"off", "Off"}, {"on", "On"}}},
        slider({"rewind.per_chapter", "Uses per chapter", "Set how often you can rewind in a chapter.",
                {{"1", "1"}, {"2", "2"}, {"3", "3"}, {"4", "4"}, {"5", "5"}, {"6", "6"},
                 {"7", "7"}, {"8", "8"}, {"9", "9"}, {"10", "10"}, {"0", "Unlimited"}}, 2}),
        {"rewind.rng", "Random rolls after rewind", "Choose Keep to repeat the same rolls for the same actions.",
         {{"new", "Reroll"}, {"same", "Keep"}}, 1},
        {"rewind.gameover", "Rewind on Game Over", "Choose a moment to go back to when a lord falls, if you have uses left.",
         {{"on", "On"}, {"off", "Off"}}},
    }},
    {"Textures", {
        {"textures.portraits", "Portraits", "Use installed HD portraits for character artwork.",
         {{"hd", "HD"}, {"original", "Original"}}},
        {"textures.illustrations", "Illustrations", "Use installed HD illustrations for story artwork.",
         {{"hd", "HD"}, {"original", "Original"}}},
        {"textures.fonts", "Fonts", "Use installed high-resolution font sheets.",
         {{"hd", "HD"}, {"original", "Original"}}},
        {"textures.other", "Maps, models and effects", "Use installed HD textures for maps, menus, models and effects.",
         {{"hd", "HD"}, {"original", "Original"}}},
        {"textures.icons", "Icons", "Use installed replacements for item, weapon, skill and affinity icons.",
         {{"hd", "HD"}, {"original", "Original"}}},
        {"textures.labels", "Image labels", "Use installed replacements for labels drawn as pictures.",
         {{"hd", "HD"}, {"original", "Original"}}},
    }},
};

inline int pageIndex(std::string_view title) {
    for (int i = 0; i < (int)pages.size(); ++i)
        if (title == pages[i].title) return i;
    return -1;
}

} // namespace fe10::ui
