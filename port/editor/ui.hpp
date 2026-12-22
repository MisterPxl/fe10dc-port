#pragma once
#include "studio.hpp"
#include "radiant.hpp"

#include <misc/cpp/imgui_stdlib.h>
#include <cmath>

namespace fe10::editor::ui {
using namespace art;
using namespace ImGui;
using std::to_string;

constexpr float head = 64, foot = 33;
constexpr auto plain = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings |
                       ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoDocking;
constexpr ImGuiChildFlags padded = ImGuiChildFlags_AlwaysUseWindowPadding;

inline ImFont *bold, *small, *title, *brand;
inline float space() { return GetContentRegionAvail().x; }
inline void gap(float h = 4) { Dummy({1,h}); }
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
inline void section(const string& value) { caption(value, faint, small); }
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
                   Look look = Look::Normal, const string& hint = {}, float height = 34) {
    bool named = *name != 0;
    float tw = bold->CalcTextSizeA(bold->FontSize,1000,0,name).x;
    float iw = kind == Icon::None ? 0 : (named ? 24 : 18);
    if (!width) width = named ? tw+iw+24 : height;
    if (width < 0) width = std::max(1.f,space());
    auto pos = GetCursorScreenPos();
    auto* d = GetWindowDrawList();
    bool clicked = InvisibleButton(id,{width,height},ImGuiButtonFlags_EnableNav);
    bool over = IsItemHovered(), held = IsItemActive();
    Color bg = look == Look::Primary ? (over ? rgb(0x9ff1d6) : mint)
             : look == Look::Active ? (over ? rgb(0x285654) : pine)
             : over ? hover : look == Look::Flat ? 0 : raised;
    Color fg = look == Look::Primary ? dark : look == Look::Active ? mint : look == Look::Delete ? red
             : look == Look::Flat && !over ? muted : text;
    if (held) bg = look == Look::Primary ? rgb(0x53c7a6) : border;
    d->AddRectFilled(pos,pos+ImVec2(width,height),GetColorU32(bg),6);
    auto start = pos+ImVec2(std::max(0.f,(width-tw-iw)/2),height/2);
    if (kind != Icon::None) icon(kind,start+ImVec2(9,0),GetColorU32(fg));
    if (named) label(start+ImVec2(iw,-bold->FontSize/2),name,GetColorU32(fg),bold,width-iw);
    tip(hint);
    return clicked;
}

inline bool row(const char* id, float h, bool selected) {
    ImVec2 top = GetCursorScreenPos(), size{std::max(space(),1.f),h};
    bool clicked = InvisibleButton(id,size,ImGuiButtonFlags_EnableNav);
    if (selected || IsItemHovered())
        GetWindowDrawList()->AddRectFilled(top,top+size,selected ? pine : raised,6);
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
    if (BeginCombo((string("##")+id).c_str(),name_of(options,value).c_str())) {
        for (auto& choice : options) {
            PushID(choice.id.c_str());
            bool current = value == choice.id;
            auto p = GetCursorScreenPos();
            if (Selectable("##choice",current,0,{0,GetFontSize()+6}) && !current) {
                value = choice.id;
                changed = true;
            }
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
