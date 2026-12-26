// The portrait of a character: its pictures, where its mouth and eyes stand, and how it moves.
#include "ui.hpp"
#include "formats.hpp"

#include <algorithm>

namespace fe10::editor {
using namespace ui;

namespace {
constexpr int steps = 60; // of the game, in a second
bool is_mouth(campaign::Frames Character::*part) { return part == &Character::mouth; }
}

bool Studio::part_field(Character& who, campaign::Frames Character::*part) {
    auto& frames = who.*part;
    const bool mouth = is_mouth(part), kept = !doc.root().empty() && !doc.example;
    prop(mouth ? "Mouth" : "Eyes");
    BeginDisabled(!kept);
    if (button(mouth ? "mouth" : "eyes",frames.picture.empty() ? "Choose a PNG..." : frames.picture.c_str(),Icon::Folder,-1)) {
        sitter = {Table::Characters,who.id};
        limb = part;
        backed = -1;
        requested = Picker::Picture;
    }
    EndDisabled();
    if (frames.picture.empty()) {
        wrap(mouth ? "6 frames, one below the other: open, half open, closed, then the same with a smile." :
                     "3 frames, one below the other: open, half open, closed. Both eyes in one frame.",faint);
        return false;
    }
    const auto& cut = mouth ? sitting.mouth : sitting.eyes;
    const int width = cut.frames.empty() ? 0 : cut.frames[0].width, height = cut.frames.empty() ? 0 : cut.frames[0].height;
    number(mouth ? "Mouth X" : "Eyes X",frames.at.x,0,std::max(frames.at.x,sitting.still.width-width));
    number(mouth ? "Mouth Y" : "Eyes Y",frames.at.y,0,std::max(frames.at.y,sitting.still.height-height));
    if (button(mouth ? "no mouth" : "no eyes",mouth ? "Keep the mouth still" : "Keep the eyes still",Icon::Cross,-1,Look::Flat)) {
        doc.before_change();
        frames = {};
    }
    return true;
}

void Studio::face_view(Character& who) {
    // The files, again when one of them changes: somebody may be drawing them.
    string key = who.portrait;
    const auto folder = doc.root() / "art";
    for (auto* path : {&who.portrait,&who.mouth.picture,&who.eyes.picture}) {
        std::error_code ec;
        const auto file = folder / fs::path(std::u8string(path->begin(),path->end()));
        key += "|"+*path;
        if (path->empty()) continue;
        const auto when = static_cast<long long>(fs::last_write_time(file,ec).time_since_epoch().count());
        key += ":"+to_string(ec ? 0LL : when)+":"+to_string(fs::file_size(file,ec));
    }
    auto& s = sitting;
    if (key != s.key) {
        s = {};
        s.key = key;
        const auto art = rd::disc_folder(folder);
        auto read = [&](const string& name, rd::Picture& to) {
            rd::Bytes file;
            return art(name,file) ? rd::png_read(file,to) : string("it cannot be read");
        };
        if (!read(who.portrait,s.still).empty()) s.still = {};
        for (auto part : {&Character::mouth,&Character::eyes}) {
            const auto& frames = who.*part;
            if (frames.picture.empty() || s.still.rgba.empty()) continue;
            rd::Picture sheet;
            auto why = read(frames.picture,sheet);
            // The place is checked below: it changes with every drag.
            if (why.empty()) why = rd::cut(sheet,is_mouth(part) ? 6 : 3,s.still,{0,0},is_mouth(part) ? s.mouth : s.eyes);
            if (!why.empty()) s.wrong += (s.wrong.empty() ? "" : "\n")+string(is_mouth(part) ? "Mouth: " : "Eyes: ")+why+".";
        }
        const float scale = std::min(1.f*Gallery::large/float(std::max(1,s.still.width)),1.f*Gallery::large/float(std::max(1,s.still.height)));
        s.size = {std::max(1.f,std::round(float(s.still.width)*scale)),std::max(1.f,std::round(float(s.still.height)*scale))};
    }
    if (s.still.rgba.empty()) return wrap("This picture cannot be shown.",gold);
    for (auto part : {&Character::mouth,&Character::eyes}) {
        auto& cut = is_mouth(part) ? s.mouth : s.eyes;
        const auto& at = (who.*part).at;
        if (cut.at.x == at.x && cut.at.y == at.y) continue;
        cut.at = {at.x,at.y};
        s.drawn.clear();
        s.shown.reset();
    }

    const auto now = int64_t(GetTime()*steps);
    if (now-acted > steps || now < acted) acted = now-1; // it was not on the screen
    for (; acted < now; ++acted) if (!held_part) pose = acting.step(speaks,smiles);
    if (!s.shown || !(*s.shown == pose)) {
        auto [at,fresh] = s.drawn.try_emplace({pose.mouth,pose.eyes});
        if (fresh) at->second = rd::stand(rd::posed(s.still,s.mouth,s.eyes,pose),int(s.size.x),int(s.size.y));
        gallery.pose(at->second);
        s.shown = pose;
    }

    const float shrink = std::min(1.f,space()/s.size.x);
    const ImVec2 size = s.size*shrink, top = GetCursorScreenPos();
    const float scale = size.x/float(s.still.width);
    InvisibleButton("face",size);
    note("face");
    const bool over = IsItemHovered(), active = IsItemActive();
    const auto group = GetItemID();
    auto* draw = GetWindowDrawList();
    draw->AddRectFilled(top,top+size,raised,3);
    if (const auto texture = gallery.texture(0)) {
        constexpr float page = Gallery::page_size;
        const ImVec2 from{(Gallery::large+.5f)/page,.5f/page};
        draw->AddImage(ImTextureID(texture),top,top+size,from,from+(s.size-ImVec2(1,1))*(1/page));
    }

    // Where they stand. A drag moves the closest one under the pointer.
    struct Box { campaign::Frames Character::*part; ImVec2 low, high; };
    std::vector<Box> boxes;
    for (auto part : {&Character::mouth,&Character::eyes}) {
        const auto& cut = is_mouth(part) ? s.mouth : s.eyes;
        if (cut.frames.empty()) continue;
        const ImVec2 low = top+ImVec2(float(cut.at.x),float(cut.at.y))*scale;
        boxes.push_back({part,low,low+ImVec2(float(cut.frames[0].width),float(cut.frames[0].height))*scale});
        note(is_mouth(part) ? "face/mouth" : "face/eyes",boxes.back().low,boxes.back().high);
    }
    const auto mouse = GetIO().MousePos;
    const Box* under = nullptr;
    float closest = 0;
    for (auto& b : boxes) {
        if (mouse.x < b.low.x || mouse.y < b.low.y || mouse.x >= b.high.x || mouse.y >= b.high.y) continue;
        const auto away = (b.low+b.high)*.5f-mouse;
        const float far = away.x*away.x+away.y*away.y;
        if (!under || far < closest) under = &b, closest = far;
    }
    if (IsItemActivated() && under) {
        held_part = under->part;
        held_at = mouse-under->low;
    }
    if (held_part) { // also when the button goes up in the frame of the last move
        const auto& cut = is_mouth(held_part) ? s.mouth : s.eyes;
        const auto to = (mouse-held_at-top)*(1/scale);
        auto& at = (who.*held_part).at;
        if (!cut.frames.empty()) {
            const int x = std::clamp(int(std::lround(to.x)),0,s.still.width-cut.frames[0].width);
            const int y = std::clamp(int(std::lround(to.y)),0,s.still.height-cut.frames[0].height);
            if (x != at.x || y != at.y) {
                doc.before_change(group);
                at = {x,y};
            }
        }
    }
    if (IsItemDeactivated()) doc.end_group();
    if (!active) held_part = nullptr;
    if ((over && under) || held_part) SetMouseCursor(ImGuiMouseCursor_ResizeAll);
    if (over || active)
        for (auto& b : boxes) {
            const bool chosen = held_part ? held_part == b.part : under && under->part == b.part;
            draw->AddRect(b.low,b.high,chosen ? white : gold,0,0,chosen ? 2.f : 1.f);
        }

    if (!s.wrong.empty()) wrap(s.wrong,gold);
    for (auto& b : boxes) {
        const auto& cut = is_mouth(b.part) ? s.mouth : s.eyes;
        if (cut.at.x+cut.frames[0].width > s.still.width || cut.at.y+cut.frames[0].height > s.still.height)
            wrap(string(is_mouth(b.part) ? "The mouth" : "The eyes")+" do not fit in the portrait there.",gold);
    }
    if (boxes.empty()) return;
    if (!s.mouth.frames.empty()) {
        Checkbox("Speaks",&speaks); note("speaks");
        SameLine(0,14);
        Checkbox("Smiles",&smiles); note("smiles");
    }
    wrap("Drag the mouth or the eyes to place them.",faint);
}

void Studio::portrait_field(Character& who) {
    prop("Portrait");
    const bool there = picture_field(Table::Characters,who.id,who.portrait,"portrait","Without one, the face of the disc's person this character copies.");
    if (who.portrait.empty()) { // they move over a portrait only: gone in the same step
        if (there) who.mouth = who.eyes = {};
        return;
    }
    face_view(who);
    wrap("192 x 128 is the size in the game. Another size is made to fit, on the bottom edge. Clear parts stay clear.",faint);
    part_field(who,&Character::mouth);
    part_field(who,&Character::eyes);
}
} // namespace fe10::editor
