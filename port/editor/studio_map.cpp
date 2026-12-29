#include "ui.hpp"
#include "radiant.hpp"

#include <cmath>

namespace fe10::editor {
using namespace ui;

void Studio::map_keys() {
    const auto& c = doc.current();
    Tile from = selected;
    int dx = int(IsKeyPressed(ImGuiKey_D)) - int(IsKeyPressed(ImGuiKey_A));
    int dy = int(IsKeyPressed(ImGuiKey_S)) - int(IsKeyPressed(ImGuiKey_W));
    bool use = IsKeyPressed(ImGuiKey_F,false);
    if (!dx && !dy && !use) return;
    if (!inside(c,cursor)) cursor = from;
    cursor.x = std::clamp(cursor.x+dx,0,int(c.map.front().size())-1);
    cursor.y = std::clamp(cursor.y+dy,0,int(c.map.size())-1);
    if (!use) return;
    if (tool == Tool::Select && occupant(c,from) >= 0 && occupant(c,cursor) < 0) {
        carry_unit(occupant(c,from,foremost),cursor);
    } else {
        edit_tile(c,cursor,true);
        dragged = held_prop = -1;
        stroke = {-1,-1};
        doc.end_group();
    }
}

void Studio::change_tool(Tool to) {
    doc.end_group();
    if (page != Page::Scene) page = Page::Map; // the scene has the same tools
    view_of_map = page;
    tool = to;
    if (tool == Tool::Scenery) source = Source::Scenery;
    else if (tool == Tool::Place && source == Source::Scenery) source = Source::People;
    dragged = held_prop = -1;
    stroke = {-1,-1};
    carried_record.clear();
    if (tool == Tool::Goal) {
        width = int(doc.current().map.front().size());
        height = int(doc.current().map.size());
    }
}

void Studio::workspace() {
    if (!test && page == Page::Database) return database_list();
    if (!test && page == Page::Project) return project_properties();
    if (!test && page == Page::Dialogue) return event_list();
    if (test || page == Page::Scene) return scene();
    const auto top = GetCursorScreenPos();
    const ImVec2 area{space(),std::max(70.f,GetContentRegionAvail().y)};
    canvas(area.y);
    release(doc.current());
    overlay(top,area);
}

// The buttons that float over the picture or the grid, and what the view is about.
void Studio::overlay(ImVec2 top, ImVec2 area) {
    auto* d = GetWindowDrawList();
    const auto back = GetCursorScreenPos();
    d->PushClipRect(top,top+area,true);
    auto pill = [&](ImVec2 at, float width) { d->AddRectFilled(at,at+ImVec2(width,28),rgb(0x181818,225),4); };
    if (!test) {
        ImVec2 at = top+ImVec2(8,8);
        pill(at,163);
        SetCursorScreenPos(at+ImVec2(3,3));
        if (button("scene","Scene",Icon::Play,76,page == Page::Scene ? Look::Active : Look::Flat,"The chapter as the game draws it",22))
            page = view_of_map = Page::Scene;
        SameLine(0,3);
        if (button("map","Layout",Icon::Grid,78,page == Page::Map ? Look::Active : Look::Flat,"The grid of tiles",22))
            page = view_of_map = Page::Map;
        if (page == Page::Scene) {
            const bool turned = steered && preview.state == Preview::Live;
            const float width = turned ? 219 : 117;
            at = top+ImVec2(area.x-width-8,8);
            pill(at,width);
            SetCursorScreenPos(at+ImVec2(3,3));
            if (turned) {
                if (button("home","Reset view",Icon::Redo,99,Look::Flat,"The camera the game starts with",22)) {
                    view = home;
                    preview.look(view);
                    steered = false;
                }
                SameLine(0,3);
            }
            if (button("beside","Grid beside",Icon::Grid,111,beside ? Look::Active : Look::Flat,"Grid under the scene  ·  G",22)) beside = !beside;
        } else {
            at = top+ImVec2(area.x-197,8);
            pill(at,189);
            SetCursorScreenPos(at+ImVec2(3,3));
            if (button("grid","",Icon::Grid,26,grid ? Look::Active : Look::Flat,"Lines between the tiles",22)) grid = !grid;
            SameLine(0,6);
            if (button("zoom out","",Icon::Minus,24,Look::Flat,"Zoom out",22)) zoom = std::max(.25f,zoom/1.2f);
            SameLine(0,0);
            if (button("zoom",(to_string(int(std::round(zoom*100)))+"%").c_str(),Icon::None,54,Look::Flat,"Reset zoom",22)) {
                zoom = 1; pan = {};
            }
            SameLine(0,0);
            if (button("zoom in","",Icon::Plus,24,Look::Flat,"Zoom in",22)) zoom = std::min(16.f,zoom*1.2f);
            SameLine(0,6);
            if (button("fit","Fit",Icon::None,40,Look::Flat,"Fit the whole map",22)) { zoom = 1; pan = {}; }
        }
    }
    auto length = [](const string& value) { return GetFont()->CalcTextSizeA(GetFont()->FontSize,10000,0,value.c_str()).x; };
    const float foot_y = top.y+area.y-36;
    float left = top.x+8;
    if (test || page == Page::Scene) {
        const bool live = preview.state == Preview::Live, failed = preview.state == Preview::Error;
        const string state = failed ? "Setup needed" : live ? test ? "Turn "+to_string(preview.frame.turn) : "Live"
                           : preview.state == Preview::Victory || preview.state == Preview::Defeat ? "Finished" : "Starting";
        const float width = length(state)+30;
        pill({left,foot_y},width);
        d->AddCircleFilled({left+13,foot_y+14},4,failed ? gold : live ? mint : muted);
        label({left+22,foot_y+7},state,text);
        left += width+6;
    }
    const auto& c = doc.current();
    auto called = [&](const string& id) {
        const auto i = find_id(c.units,id);
        return i >= 0 ? unit_label(doc.project,c,c.units[size_t(i)]) : id;
    };
    string goal = !c.boss.empty() ? "Defeat "+called(c.boss) :
                  c.survive ? "Survive "+to_string(c.survive)+(c.survive == 1 ? " turn" : " turns") : "Rout all enemies";
    if (c.reach) {
        goal = called(c.reach->unit)+(c.reach->kind == "escape" ? " escapes (" : c.reach->kind == "seize" ? " seizes (" : c.reach->kind == "arrive" ? " arrives at (" : " reaches (")+
               coord(c.reach->target)+")"+(c.reach->kind == "reach" && test ? " and chooses Wait" : "");
    }
    if (c.limit) goal += "   ·   "+to_string(c.limit)+(c.limit == 1 ? " turn" : " turns")+" at most";
    const float width = std::min(length(goal)+36,top.x+area.x-8-left);
    if (width > 60) {
        pill({top.x+area.x-8-width,foot_y},width);
        icon(Icon::Flag,{top.x+area.x+7-width,foot_y+14},gold,14);
        label({top.x+area.x+20-width,foot_y+7},goal,text,nullptr,width-32);
    }
    d->PopClipRect();
    SetCursorScreenPos(back);
    Dummy({0,0});
}

void Studio::edit_tile(const Chapter& c, Tile tile, bool down) {
    auto& edit = doc.current();
    int unit = occupant(c,tile,foremost);
    selected = tile;
    if (tool == Tool::Paint || tool == Tool::Height) {
        // Fill the gaps between input samples at high pointer speeds.
        int dx = tile.x-stroke.x, dy = tile.y-stroke.y;
        int n = inside(c,stroke) ? std::max(1,std::max(std::abs(dx),std::abs(dy))) : 1;
        for (int i=1; i<=n; ++i) {
            Tile p{stroke.x+int(std::round(double(dx)*i/n)),stroke.y+int(std::round(double(dy)*i/n))};
            if (tool == Tool::Height) {
                bool same = true;
                for (int k=0; k<4; ++k) same &= height_at(c,p.x+k%2,p.y+k/2) == level;
                if (same) continue;
                doc.before_change(GetID("height stroke"));
                set_height(edit,p,level);
                continue;
            }
            auto& target = edit.map[p.y][p.x];
            if (target != brush) { doc.before_change(GetID("paint stroke")); target = brush; }
        }
        stroke = tile;
    } else if (tool == Tool::Place && unit < 0 && down && !carried_record.empty()) {
        dropped = {carried_record,tile};
    } else if (tool == Tool::Place && unit < 0 && down) {
        // Refused when it breaks a rule of the format, or stops a scene that works.
        proposed = Proposal{doc.project,tile};
        auto& next = proposed->project;
        auto& units = next.chapters[doc.chapter].units;
        units.push_back({unique_id(units,"unit"),actor,side,tile,{}});
        deploy_unit(next,doc.chapter,int(units.size())-1,side,vacant && side == "player" ? "free" : "");
    } else if (tool == Tool::Scenery && down) {
        held_prop = prop_at(c,tile);
        if (held_prop >= 0) grip = {tile.x-c.props[held_prop].position.x,tile.y-c.props[held_prop].position.y};
        else put_piece(c,tile);
    } else if (tool == Tool::Goal && down) {
        if (c.reach && same(c.reach->target,tile)) return;
        proposed = Proposal{doc.project,tile};
        auto& next = proposed->project.chapters[doc.chapter];
        if (next.reach) next.reach->target = tile;
        else set_victory(next,doc.army() ? "arrive" : "reach",tile);
    } else if (down) {
        if (unit >= 0) change_tool(Tool::Select);
        dragged = unit;
    }
}

void Studio::put_piece(const Chapter& c, Tile tile) {
    selected = piece.position = tile;
    if (!fits(c,piece)) return tell("It does not fit here");
    doc.before_change();
    doc.current().props.push_back(piece);
    remember(piece.model);
}

void Studio::press(const Chapter& c, Tile tile, bool active) {
    if (!active || !IsMouseDown(ImGuiMouseButton_Left)) return;
    const bool clicked = IsMouseClicked(ImGuiMouseButton_Left);
    if (clicked || tool == Tool::Paint || tool == Tool::Height) edit_tile(c,tile,clicked);
}

// Right click: take the height, the scenery or the terrain of a tile into the tool.
void Studio::take(const Chapter& c, Tile tile) {
    if (tool == Tool::Height) level = height_at(c,tile.x,tile.y);
    else if (int i = tool == Tool::Scenery ? prop_at(c,tile) : -1; i >= 0) piece = c.props[i];
    else {
        brush = c.map[tile.y][tile.x];
        change_tool(Tool::Paint);
    }
}

// Ends a stroke, and drops what is dragged on the tile under the pointer.
void Studio::release(const Chapter& c) {
    if (!inside(c,hover_tile)) stroke = {-1,-1};
    if (!IsMouseReleased(ImGuiMouseButton_Left)) return;
    if (dragged >= 0 && inside(c,hover_tile) && can_move(c,dragged,hover_tile)) carry_unit(dragged,hover_tile);
    if (held_prop >= 0 && held_prop < int(c.props.size()) && inside(c,hover_tile)) {
        auto moved = c.props[held_prop];
        moved.position = {hover_tile.x-grip.x,hover_tile.y-grip.y};
        if (!same(moved.position,c.props[held_prop].position) && fits(c,moved,held_prop)) {
            doc.before_change();
            doc.current().props[held_prop] = moved;
            selected = hover_tile;
        }
    }
    held_prop = -1;
    if (stroke.x >= 0 || tool == Tool::Paint || tool == Tool::Height) doc.end_group();
    dragged = -1;
    stroke = {-1,-1};
}

// Nothing is recorded for a tile that takes no unit.
void Studio::carry_unit(int index, Tile to) {
    Proposal next{doc.project,to};
    if (move_unit(next.project.chapters[doc.chapter],index,to)) {
        foremost = doc.current().units[size_t(index)].id;
        proposed = std::move(next);
    }
    else tell("A unit cannot stand on this tile");
}

// The piece the Scenery tool would put down at the pointer, or the one being dragged there.
std::optional<Prop> Studio::ghost(const Chapter& c) const {
    if (tool != Tool::Scenery || !inside(c,hover_tile)) return std::nullopt;
    if (held_prop >= 0 && held_prop < int(c.props.size())) {
        Prop moved = c.props[held_prop];
        moved.position = {hover_tile.x-grip.x,hover_tile.y-grip.y};
        return moved;
    }
    if (prop_at(c,hover_tile) >= 0) return std::nullopt;
    Prop put = piece;
    put.position = hover_tile;
    return put;
}

void Studio::turn_prop(int index) {
    const auto& c = doc.current();
    auto turned = c.props[index];
    turned.turn = (turned.turn+1)%4;
    if (!fits(c,turned,index)) return;
    doc.before_change();
    selected = turned.position; // in the footprint however it is turned
    doc.current().props[index] = std::move(turned);
}

// The grid: all of Layout, or a strip under the scene. The caller ends the gesture with release().
bool Studio::canvas(float height) {
    const auto& c = doc.current();
    auto* d = GetWindowDrawList();
    auto& io = GetIO();
    auto top = GetCursorScreenPos();
    ImVec2 area{std::max(1.f,space()),height};
    SetNextItemAllowOverlap();
    InvisibleButton("canvas",area,ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonMiddle |
                                  ImGuiButtonFlags_MouseButtonRight);
    bool over = IsItemHovered();
    bool active = IsItemActive();
    const bool holds = active || IsItemDeactivated();
    bool let_go = false;
    bool scenery = false;
    const string carried = carried_unit(let_go,scenery);
    int cols = int(c.map.front().size()), rows = int(c.map.size());
    ImVec2 counts{float(cols),float(rows)};
    const float bars = page == Page::Map ? 72.f : 0.f; // the floating buttons above and below
    float fit = std::clamp(std::floor(std::min((area.x-50)/cols,(area.y-54-bars)/rows)),3.f,156.f);
    if (fit < 26) // too small for the numbers along the edges: give their room to the tiles
        fit = std::clamp(std::floor(std::min((area.x-20)/cols,(area.y-20-bars)/rows)),fit,25.f);
    if (over && io.MouseWheel != 0) {
        float old = zoom;
        zoom = std::clamp(zoom*std::pow(1.15f,io.MouseWheel),.25f,16.f);
        pan = pan*(zoom/old)+(io.MousePos-top-area*.5f)*(1-zoom/old);
    }
    if (active && IsMouseDragging(ImGuiMouseButton_Middle,0)) {
        pan += io.MouseDelta;
        SetMouseCursor(ImGuiMouseCursor_ResizeAll);
    }
    float cell = std::clamp(std::round(fit*zoom),2.f,512.f);
    ImVec2 size = counts*cell;
    auto bound = [&](float& pos, float extent, float window) {
        float limit = std::max(0.f,(extent-window)*.5f+28);
        pos = std::clamp(pos,-limit,limit);
    };
    if (IsMouseClicked(0) || IsMouseClicked(1) || IsMouseClicked(2) || io.MouseWheel != 0)
        cursor = {-1,-1};
    if (inside(c,cursor)) {
        ImVec2 offset = pan + ImVec2(cursor.x+.5f,cursor.y+.5f)*cell - size*.5f;
        auto follow = [](float delta,float extent) {
            float margin = std::max(0.f,extent*.5f-24);
            return std::clamp(delta,-margin,margin)-delta;
        };
        pan += ImVec2(follow(offset.x,area.x),follow(offset.y,area.y));
    }
    bound(pan.x,size.x,area.x); bound(pan.y,size.y,area.y);
    ImVec2 origin = top+(area-size)*.5f+pan+ImVec2(5,4);
    origin = {std::round(origin.x),std::round(origin.y)};
    auto point = [&](Tile at) { return origin+ImVec2(float(at.x),float(at.y))*cell; };
    auto center = [&](Tile at) { return point(at)+ImVec2(.5f,.5f)*cell; };
    if (inside(c,cursor)) hover_tile = cursor;
    else if (over || scenery || !carried.empty()) {
        ImVec2 rel = (io.MousePos-origin)/cell;
        Tile tile{int(std::floor(rel.x)),int(std::floor(rel.y))};
        if (inside(c,tile)) {
            hover_tile = tile;
            if (over && IsMouseClicked(ImGuiMouseButton_Right)) take(c,tile);
            if (let_go && scenery) put_piece(c,tile);
            else if (let_go) dropped = {carried,tile};
            press(c,tile,active);
        }
    }
    d->PushClipRect(top,top+area,true);
    note("cells",origin,origin+size);
    if (inside(c,hover_tile)) {
        const int i = occupant(c,hover_tile,foremost);
        pointed = (i >= 0 ? unit_name(doc.project,c.units[size_t(i)]) : name_of(doc.project.terrain,c.map[size_t(hover_tile.y)][size_t(hover_tile.x)]))+
                  "   ·   Tile "+coord(hover_tile);
    }
    d->AddRectFilled(top,top+area,rgb(0x141414));
    for (float y=top.y+12; y<top.y+area.y; y+=22)
        for (float x=top.x+12; x<top.x+area.x; x+=22)
            d->AddRectFilled({x,y},{x+1.5f,y+1.5f},rgb(0x242424));
    d->AddRectFilled(origin-ImVec2(6,5),origin+size+ImVec2(6,12),rgb(0x000000,150),5);
    d->AddRectFilled(origin-ImVec2(3,3),origin+size+ImVec2(3,6),border,4);
    int x0 = std::max(0,int((top.x-origin.x)/cell));
    int y0 = std::max(0,int((top.y-origin.y)/cell));
    int x1 = std::min(cols,int((top.x+area.x-origin.x)/cell)+1);
    int y1 = std::min(rows,int((top.y+area.y-origin.y)/cell)+1);
    for (int y=y0; y<y1; ++y) {
        if (cell >= 26) label({origin.x-23,center({0,y}).y-6},to_string(y),faint,small);
        for (int x=x0; x<x1; ++x) {
            Tile tile{x,y};
            auto pos = point(tile);
            auto end = pos+ImVec2(cell,cell);
            if (cell >= 26 && y == y0) label({pos.x+cell/2-5,origin.y-23},to_string(x),faint,small);
            ground(pos,cell,c.map[y][x]);
            if (!c.heights.empty()) { // lit from the top left, as a relief map
                const int a = height_at(c,x,y), b = height_at(c,x+1,y), e = height_at(c,x,y+1), f = height_at(c,x+1,y+1);
                const int lean = (f-a)*2;
                const int up = (a+b+e+f)/4-ground_level;
                const int shade = std::clamp(lean*7+up*3,-150,150);
                if (shade) d->AddRectFilled(pos,end,shade > 0 ? rgb(0xffffff,shade) : rgb(0x000000,-shade));
            }
            if (grid && cell >= 6) {
                d->AddRect(pos,end,rgb(0x101010,110));
                d->AddLine(pos+ImVec2(1,1),pos+ImVec2(cell-1,1),rgb(0xfaffdf,58));
            }
        }
    }
    auto piece_box = [&](const Prop& p, Color fill, Color edge) {
        auto* kind = rd::scenery(p.model);
        const Tile across = footprint(p);
        auto from = point(p.position);
        auto to = from+ImVec2(float(across.x),float(across.y))*cell;
        d->AddRectFilled(from+ImVec2(2,2),to-ImVec2(2,2),fill,3);
        d->AddRect(from+ImVec2(2,2),to-ImVec2(2,2),edge,3,0,1.5f);
        if (cell >= 26) label(from+ImVec2(6,5),kind ? kind->label : p.model,text,small,to.x-from.x-10);
    };
    for (auto& p : c.props) piece_box(p,rgb(0x4a3a2c,215),rgb(0xc8a877));
    if (auto shown = ghost(c)) {
        const bool room = fits(c,*shown,held_prop);
        piece_box(*shown,room ? rgb(0x2f7d5b,120) : rgb(0xa03030,120),room ? mint : red);
    }
    if (tool == Tool::Height && cell >= 26) {
        for (int y=y0; y<=y1; ++y)
            for (int x=x0; x<=x1; ++x) {
                auto value = to_string(height_at(c,x,y));
                auto at = point({x,y})-ImVec2(3.5f*value.size(),6);
                d->AddRectFilled(at-ImVec2(3,0),at+ImVec2(7.f*value.size()+3,13),rgb(0x141414,200),3);
                label(at,value,height_at(c,x,y) == level ? mint : text,small);
            }
    }
    if (c.reach) {
        auto tile = c.reach->target;
        d->AddRectFilled(point(tile),point(tile)+ImVec2(cell,cell),rgb(0xffcc37,74));
        bool occupied = occupant(c,tile) >= 0;
        flag(center(tile)+(occupied ? ImVec2(.28f,-.21f)*cell : ImVec2{}),cell*(occupied ? .38f : .63f));
        corners(point(tile),cell,gold);
    }
    if (const int unit = occupant(c,selected,foremost); unit >= 0 && c.units[unit].to) {
        const auto from = point(*c.units[unit].to);
        d->AddRectFilled(from,from+ImVec2(cell,cell),rgb(0x2f7d5b,90));
        corners(from,cell,mint);
    }
    if (const int unit = occupant(c,selected,foremost); unit >= 0)
        for (auto& e : c.events) for (auto& w : e.walks) if (w.unit == c.units[unit].id) corners(point(w.to),cell,violet);
    for (auto& place : c.places) {
        const auto from = point(place.position);
        d->AddRectFilled(from,from+ImVec2(cell,cell),rgb(0x5aa9ff,70));
        corners(from,cell,blue);
        const bool occupied = occupant(c,place.position) >= 0;
        if (cell >= 14) icon(place_icon(place.kind),center(place.position)+(occupied ? ImVec2(.28f,-.21f)*cell : ImVec2{}),IM_COL32_WHITE,
                             std::min(26.f,cell*(occupied ? .35f : .5f)));
        if (place.fells()) {
            d->AddLine(center(place.position),center(place.to),blue,std::max(1.5f,cell*.08f));
            corners(point(place.to),cell,blue);
        }
    }
    for (size_t i=0; i<c.units.size(); ++i) {
        const auto& u = c.units[i];
        auto at = center(u.position);
        if (at.x+cell < top.x || at.y+cell < top.y || at.x-cell > top.x+area.x || at.y-cell > top.y+area.y)
            continue;
        if (occupant(c,u.position,foremost) != int(i)) continue; // one of several on its tile
        const auto here = std::count_if(c.units.begin(),c.units.end(),[&](auto& other) { return same(other.position,u.position); });
        marker(at-ImVec2(0,cell*.06f),cell*.48f,u.side,u.character.empty());
        if (cell >= 62) {
            auto name = unit_name(doc.project,u);
            auto length = small->CalcTextSizeA(small->FontSize,cell-6,0,name.c_str()).x;
            label(at+ImVec2(-length/2,cell*.22f),name,text,small,(length+cell)/2-2);
        }
        if (here > 1 && cell >= 26) label(at+ImVec2(cell*.5f-20,-cell*.5f+2),"x"+to_string(here),gold,small);
    }
    if (tool == Tool::Select) corners(point(selected),cell,IM_COL32_WHITE);
    if (inside(c,hover_tile)) {
        auto p = point(hover_tile);
        int i = occupant(c,hover_tile);
        d->AddRectFilled(p,p+ImVec2(cell,cell),rgb(0xffffff,35));
        d->AddRect(p,p+ImVec2(cell,cell),IM_COL32_WHITE,1,0,1.8f);
        if (!carried.empty()) marker(center(hover_tile),cell*.48f,i < 0 ? side : c.units[i].side,true);
        else if (dragged >= 0 ? can_move(c,dragged,hover_tile) : i < 0 && tool == Tool::Place)
            marker(center(hover_tile),cell*.48f,dragged < 0 ? side : c.units[dragged].side,true);
        if (cursor.x < 0 && IsItemHovered(ImGuiHoveredFlags_DelayNormal) && !active) {
            string hint = name_of(doc.project.terrain,c.map[hover_tile.y][hover_tile.x]);
            for (auto& u : c.units) {
                if (!same(u.position,hover_tile)) continue;
                hint += "\n"+unit_name(doc.project,u)+"  ·  "+u.side;
                if (c.bringer(u.id) >= 0) hint += "  ·  comes with a visit";
                if (c.recruits(u.id)) hint += "  ·  joins in a talk";
                if (u.turn) hint += "  ·  "+arrival_name(u);
            }
            if (const int place = place_at(c,hover_tile); place >= 0) {
                const auto& gift = c.places[place].item;
                hint += string("\n")+kind_name(c.places[place])+(gift.empty() ? "" : "  ·  "+name_of(doc.project.items,gift));
                if (c.places[place].gold) hint += "  ·  "+to_string(c.places[place].gold)+" gold";
                for (auto& sold : c.places[place].stock) hint += (&sold == &c.places[place].stock.front() ? "  ·  " : ", ")+name_of(doc.project.items,sold);
            }
            SetTooltip("%s",hint.c_str());
        }
    }
    if (page == Page::Scene && !inside(c,hover_tile) && inside(c,scene_tile))
        d->AddRect(point(scene_tile),point(scene_tile)+ImVec2(cell,cell),gold,1,0,1.8f);
    d->PopClipRect();
    return holds;
}
} // namespace fe10::editor
