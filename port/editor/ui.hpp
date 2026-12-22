#pragma once
#include "studio.hpp"
#include "radiant.hpp"

#include <misc/cpp/imgui_stdlib.h>
#include <cmath>
#include <map>

namespace fe10::editor::ui {
using namespace art;
using namespace ImGui;
using std::to_string;

constexpr float foot = 25;
constexpr auto plain = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings |
                       ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoDocking;
constexpr ImGuiChildFlags padded = ImGuiChildFlags_AlwaysUseWindowPadding;

inline ImFont *bold, *small, *title, *brand;
inline float space() { return GetContentRegionAvail().x; }
inline void gap(float h = 4) { Dummy({1,h}); }

// Where the widgets of the last frame are, by name. Only for the tests, which click on names and not on pixels.
struct Spot { ImVec2 low, high; };
inline std::map<string,Spot>* spots = nullptr;
inline void note(const string& name, ImVec2 low, ImVec2 high) { if (spots) (*spots)[name] = {low,high}; }
inline void note(const string& name) { note(name,GetItemRectMin(),GetItemRectMax()); }
inline void rule() { gap(1); Separator(); gap(1); }
inline void absolute(float x, float y) { SetCursorPos({x,y}); }

inline void label(ImVec2 pos, const string& value, Color color, ImFont* font = nullptr, float width = 10000) {
    if (width <= 0) return;
    if (!font) font = GetFont();
    pos = {std::round(pos.x),std::round(pos.y)};
    ImVec4 clip{pos.x,pos.y,pos.x+width,pos.y+font->FontSize+4};
    GetWindowDrawList()->AddText(font,font->FontSize,pos,color,value.c_str(),nullptr,0,&clip);
}

inline void caption(const string& value, Color color = muted, ImFont* font = nullptr, float offset = 0) {
    if (!font) font = GetFont();
    label(GetCursorScreenPos()+ImVec2(offset,0),value,color,font,space()-offset);
    Dummy({1,font->FontSize});
}
inline void wrap(const string& value, Color color = muted) {
    PushStyleColor(ImGuiCol_Text,color);
    PushTextWrapPos(0); TextUnformatted(value.c_str()); PopTextWrapPos();
    PopStyleColor();
}
inline void tip(const string& text) {
    if (!text.empty() && IsItemHovered(ImGuiHoveredFlags_DelayShort | ImGuiHoveredFlags_AllowWhenDisabled))
        SetTooltip("%s", text.c_str());
}
// The title of a group inside a panel.
inline void section(const string& value) { gap(1); caption(value, muted, bold); }

// A property: its name on the left, and the cursor where its field starts. The field takes the rest of the line.
inline void prop(const string& name, Color color = text) {
    const float left = GetCursorPosX(), column = std::clamp(std::round(space()*.36f),70.f,150.f);
    const auto top = GetCursorScreenPos();
    label(top+ImVec2(0,GetStyle().FramePadding.y),name,color,nullptr,column-6);
    SetCursorPosX(left+column);
}
// A band across the panel that folds what follows. True while it is open.
inline bool category(const string& name) {
    const auto id = GetID(name.c_str());
    bool* open = GetStateStorage()->GetBoolRef(id,true);
    gap(1);
    const auto top = GetCursorScreenPos();
    if (InvisibleButton(name.c_str(),{std::max(1.f,space()),24},ImGuiButtonFlags_EnableNav)) *open = !*open;
    note(name);
    const ImVec2 low{GetWindowPos().x,top.y}, high{GetWindowPos().x+GetWindowWidth(),top.y+24};
    GetWindowDrawList()->AddRectFilled(low,high,IsItemHovered() ? raised : band);
    icon(*open ? Icon::Down : Icon::Right,{top.x+4,top.y+12},muted,11);
    label(top+ImVec2(15,5),name,white,bold);
    return *open;
}
inline string coord(Tile t) { return to_string(t.x)+", "+to_string(t.y); }
// Tiles a piece of scenery takes, across and down. An unknown model counts as one.
inline Tile footprint(const Prop& p) {
    const auto* kind = rd::scenery(p.model);
    if (!kind) return {1,1};
    const rd::Placed put{kind,p.position,p.turn};
    return {put.width(),put.depth()};
}
inline string dimensions(const Chapter& c) {
    return to_string(c.map.front().size())+" × "+to_string(c.map.size());
}
inline string nth(int i) { return (i < 9 ? "0" : "") + to_string(i+1); }

enum class Look { Normal, Flat, Active, Primary, Delete };
inline bool button(const char* id, const char* name, Icon kind = Icon::None, float width = 0,
                   Look look = Look::Normal, const string& hint = {}, float height = 26) {
    bool named = *name != 0;
    float tw = bold->CalcTextSizeA(bold->FontSize,1000,0,name).x;
    float iw = kind == Icon::None ? 0 : (named ? 21 : 16);
    if (!width) width = named ? tw+iw+20 : height;
    if (width < 0) width = std::max(1.f,space());
    auto pos = GetCursorScreenPos();
    auto* d = GetWindowDrawList();
    bool clicked = InvisibleButton(id,{width,height},ImGuiButtonFlags_EnableNav);
    note(id);
    bool over = IsItemHovered(), held = IsItemActive();
    Color bg = look == Look::Primary ? (over ? rgb(0x4a93f0) : accent)
             : look == Look::Active ? (over ? rgb(0x3f8bec) : accent)
             : over ? hover : look == Look::Flat ? 0 : raised;
    Color fg = look == Look::Primary || look == Look::Active ? white : look == Look::Delete ? red : text;
    if (held) bg = look == Look::Primary ? rgb(0x2468c0) : border;
    d->AddRectFilled(pos,pos+ImVec2(width,height),GetColorU32(bg),3);
    auto start = pos+ImVec2(std::max(0.f,(width-tw-iw)/2),height/2);
    if (kind != Icon::None) icon(kind,start+ImVec2(8,0),GetColorU32(fg),14);
    if (named) label(start+ImVec2(iw,-bold->FontSize/2),name,GetColorU32(fg),bold,width-iw);
    tip(hint);
    return clicked;
}

inline bool row(const char* id, float h, bool selected) {
    ImVec2 top = GetCursorScreenPos(), size{std::max(space(),1.f),h};
    bool clicked = InvisibleButton(id,size,ImGuiButtonFlags_EnableNav);
    note(id);
    if (selected || IsItemHovered())
        GetWindowDrawList()->AddRectFilled(top,top+size,selected ? chosen : raised,3);
    return clicked;
}

template<class T> std::vector<Record> records(const std::vector<T>& list) {
    return {list.begin(),list.end()};
}
inline std::vector<Record> entries(const Project& p, Table tab) {
    switch (tab) {
    case Table::Characters: return records(p.characters);
    case Table::Classes: return records(p.classes);
    case Table::Items: return records(p.items);
    case Table::Terrain: return records(p.terrain);
    }
    return {};
}
inline const char* tables[] = {"Characters","Classes","Items","Terrain"};
inline Icon symbols[] = {Icon::User,Icon::Class,Icon::Item,Icon::Terrain};
inline string name_of(const auto& list, const string& id) {
    int i = find_id(list,id);
    return i < 0 ? id : list[i].name;
}

// A free place of format 2 has no character of its own.
inline string unit_name(const Project& p, const Unit& u) {
    return u.character.empty() ? "Free place" : name_of(p.characters,u.character);
}

// Whether `text` holds what was typed, whatever the case.
inline bool matches(const string& typed, const string& value) {
    const auto lower = [](char a, char b) { return std::tolower((unsigned char)a) == std::tolower((unsigned char)b); };
    return std::search(value.begin(),value.end(),typed.begin(),typed.end(),lower) != value.end() || typed.empty();
}

// Never use project text as the ImGui label or widget ID.
inline bool combo(const char* id, string& value, const std::vector<Record>& options, float width = -1) {
    bool changed = false;
    SetNextItemWidth(width);
    const bool open = BeginCombo((string("##")+id).c_str(),name_of(options,value).c_str());
    if (!open) note(id);
    if (open) {
        for (auto& choice : options) {
            PushID(choice.id.c_str());
            bool current = value == choice.id;
            auto p = GetCursorScreenPos();
            if (Selectable("##choice",current,0,{0,GetFontSize()+6}) && !current) {
                value = choice.id;
                changed = true;
            }
            note(string(id)+"/"+choice.id);
            if (current) SetItemDefaultFocus();
            label(p+ImVec2(3,3),choice.name,text,nullptr,space()-4);
            tip(choice.id);
            PopID();
        }
        EndCombo();
    }
    return changed;
}
} // namespace fe10::editor::ui
