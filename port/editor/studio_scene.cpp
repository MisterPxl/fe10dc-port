#include "ui.hpp"
#include "radiant.hpp"
#include "pick.hpp"

#include <cmath>
#include <cstring>

namespace fe10::editor {
using namespace ui;

// The edit session stays up on the map pages: an edit there reloads the scene in about 50 ms, a new
// session takes seconds. Play (F5) always starts afresh.
void Studio::sync_scene() {
    const bool map = page == Page::Scene || (page == Page::Map && doc.current().radiant);
    if (!test && !map) {
        if (preview.state != Preview::Idle) preview.stop();
        return;
    }
    // A session that could not start because of the project tries again once that has changed.
    const string wrong = doc.problem+unshown();
    if (!test && preview.state == Preview::Error && !blocked.empty() && wrong != blocked) preview.stop();
    if (preview.state == Preview::Idle && requested == Picker::None) {
        blocked = wrong;
        if (test) preview.start(doc.project,doc.chapter,true);
        else preview.edit(doc.project,doc.chapter);
        reframe = true; // a new session starts from the game's camera
    } else if (!test && preview.state == Preview::Live && !preview.reload(doc.project,doc.chapter))
        preview.stop();
    // Give a new session the designer's view again.
    if (reframe && !test && preview.state == Preview::Live) {
        reframe = false;
        if (steered) {
            home = preview.frame.camera;
            preview.look(view);
        }
    }
    if (!test || requested != Picker::None || dialog != Dialog::None || GetIO().AppFocusLost)
        held = taps = 0;
    preview.input(held,taps);
}

// Right drag turns the view about its target, middle drag moves the target along the ground, the wheel
// zooms. The world grabbed follows the pointer. The left button, and a right click that does not
// drag, belong to the tools. Reads the button of the picture, the last item.
void Studio::steer(ImVec2 size) {
    const auto& f = preview.frame;
    if (f.camera.distance <= 0) return;
    const auto& io = GetIO();
    const bool orbit = IsItemActive() && IsMouseDragging(ImGuiMouseButton_Right);
    const bool move = IsItemActive() && IsMouseDown(ImGuiMouseButton_Middle);
    const float wheel = IsItemHovered() ? io.MouseWheel : 0.f;
    const ImVec2 delta = io.MouseDelta;
    const bool dragged = (orbit || move) && (delta.x != 0.f || delta.y != 0.f);
    if (!dragged && wheel == 0.f) return;
    if (!steered) {
        home = view = f.camera;
        steered = true;
    }
    constexpr float degrees = .3f, radians = .017453292f;
    if (orbit) {
        view.yaw = std::remainder(view.yaw+delta.x*degrees,360.f);
        view.pitch = std::clamp(view.pitch-delta.y*degrees,0.f,85.f);
    }
    if (move) {
        // World units per picture pixel at the target; projection[1][1] is cot(fovy/2).
        const float cot = f.projection[1][1] > 0 ? f.projection[1][1] : 1.f;
        const float unit = 2*view.distance/(cot*size.y);
        const float yaw = view.yaw*radians;
        const float tilt = 1/std::max(.2f,std::cos(view.pitch*radians));
        const float right[2] = {std::cos(yaw),std::sin(yaw)}, ahead[2] = {std::sin(yaw),-std::cos(yaw)};
        for (int i = 0; i < 2; ++i) view.target[i] += (-right[i]*delta.x+ahead[i]*delta.y*tilt)*unit;
    }
    if (wheel != 0.f) view.distance = std::clamp(view.distance*std::pow(.9f,wheel),4.f,80.f);
    preview.look(view);
}

// The tools on the game's picture. The editor turns the pointer into a tile, does there what the grid
// does, and draws its marks over the picture. Reads the button of the picture, the last item.
// `elsewhere`: the grid holds the pointer, so a gesture ends in the view where it began.
void Studio::point_at(ImVec2 origin, ImVec2 size, ImVec2 readout, bool elsewhere) {
    const auto& f = preview.frame;
    const auto& c = doc.current();
    if (!c.radiant) return;
    const auto& io = GetIO();
    const Tile margin = c.radiant->origin;
    const bool active = IsItemActive(), clicked = active && IsMouseClicked(ImGuiMouseButton_Left);
    const bool over = !elsewhere && (IsItemHovered() || active) && IsMouseHoveringRect(origin,origin+size);
    const auto slid = GetMouseDragDelta(ImGuiMouseButton_Right,0);
    const bool sampled = IsItemDeactivated() && IsMouseReleased(ImGuiMouseButton_Right) &&
                         std::hypot(slid.x,slid.y) < io.MouseDragThreshold;
    const bool picked_up = IsItemDeactivated() && IsMouseReleased(ImGuiMouseButton_Left) &&
                           std::hypot(GetMouseDragDelta(0,0).x,GetMouseDragDelta(0,0).y) < io.MouseDragThreshold;
    bool let_go = false;
    bool scenery = false;
    const string carried = carried_unit(let_go,scenery);
    // The corners of a tile of the chapter in the picture, in the order of rd::corner_point.
    auto quad = [&](Tile tile, ImVec2 (&at)[4]) {
        const int x = margin.x+tile.x, y = margin.y+tile.y;
        if (!inside(c,tile) || x >= f.map_width || y >= f.map_height) return false;
        for (int i = 0; i < 4; ++i) {
            float p[3], u, v;
            rd::corner_point(f,x,y,i,p);
            if (!rd::on_picture(f,p,u,v)) return false;
            at[i] = origin+ImVec2(u*size.x,v*size.y);
        }
        return true;
    };

    // What stands on the ground and the tool can grab by its model, not only by its tile.
    struct Standing { Tile at, size; int unit, prop; };
    std::vector<rd::Box> boxes;
    std::vector<Standing> standing;
    auto stands = [&](Tile tile, Tile across, float high, float inset, int unit, int prop) {
        boxes.push_back(rd::stand(f,margin.x+tile.x,margin.y+tile.y,across.x,across.y,high,inset));
        standing.push_back({tile,across,unit,prop});
    };
    if (tool == Tool::Select || tool == Tool::Place)
        for (int i = 0; i < int(c.units.size()); ++i) stands(c.units[i].position,{1,1},1.3f,.2f,i,-1);
    if (tool == Tool::Select || tool == Tool::Scenery)
        for (int i = 0; i < int(c.props.size()); ++i)
            if (const auto* kind = rd::scenery(c.props[i].model))
                stands(c.props[i].position,footprint(c.props[i]),kind->top/100.f,0,-1,i);
    // The corners of a box in the picture: bit 0 of the index is east, bit 1 south, bit 2 down.
    auto corners_of = [&](const rd::Box& box, ImVec2 (&at)[8]) {
        for (int i = 0; i < 8; ++i) {
            const float p[3] = {(i&1 ? box.high : box.low)[0],(i&2 ? box.high : box.low)[1],
                                (i&4 ? box.high : box.low)[2]};
            float u, v;
            if (!rd::on_picture(f,p,u,v)) return false;
            at[i] = origin+ImVec2(u*size.x,v*size.y);
        }
        return true;
    };

    // The turn handle floats above the selected piece.
    const int chosen = tool == Tool::Scenery && held_prop < 0 ? prop_at(c,selected) : -1;
    ImVec2 handle{}, at[4];
    bool turnable = false;
    for (int i = 0; i < int(boxes.size()); ++i) {
        ImVec2 q[8];
        if (chosen < 0 || standing[i].prop != chosen || !corners_of(boxes[i],q)) continue;
        ImVec2 low = q[0], high = q[0];
        for (auto& corner : q) {
            low = {std::min(low.x,corner.x),std::min(low.y,corner.y)};
            high.x = std::max(high.x,corner.x);
        }
        handle = {(low.x+high.x)*.5f,low.y-18};
        turnable = true;
    }
    const bool on_handle = turnable && over && (clicked || !IsMouseDown(ImGuiMouseButton_Left)) &&
                           std::hypot(io.MousePos.x-handle.x,io.MousePos.y-handle.y) <= 12;

    if (clicked) std::memcpy(pressed,f.ground,sizeof pressed);
    if (!IsMouseDown(ImGuiMouseButton_Left) && !IsMouseReleased(ImGuiMouseButton_Left)) grab.reset();
    const float u = (io.MousePos.x-origin.x)/size.x, v = (io.MousePos.y-origin.y)/size.y;
    int under = -1; // the box under the pointer
    if (on_handle) {
        SetTooltip("Turn a quarter");
        if (clicked) turn_prop(chosen);
    } else if (grab) {
        // A model slides level with the point it was taken by, so it follows the pointer.
        if (const auto now = rd::pick_level(f,u,v,grab->hit.point[2])) {
            const Tile tile{grab->tile.x+now->x-grab->hit.x,grab->tile.y+now->y-grab->hit.y};
            if (inside(c,tile)) {
                hover_tile = tile;
                label(readout,"Tile   "+coord(tile),text);
            }
        }
    } else if (over || scenery || !carried.empty()) {
        // While the button is held, pick on the ground as it was at the press: else a raised tile
        // comes under the pointer and the stroke climbs towards the camera by itself.
        auto seen = f;
        if (active && IsMouseDown(ImGuiMouseButton_Left)) std::memcpy(seen.ground,pressed,sizeof pressed);
        if (const auto hit = rd::pick(seen,u,v,boxes)) {
            Tile tile{hit->x-margin.x,hit->y-margin.y};
            under = hit->box;
            if (under >= 0) { // the tile of its footprint that was pointed at
                const auto& what = standing[under];
                tile = {std::clamp(tile.x,what.at.x,what.at.x+what.size.x-1),
                        std::clamp(tile.y,what.at.y,what.at.y+what.size.y-1)};
            }
            if (inside(c,tile)) { // a flat map's margin has no ground to show
                hover_tile = tile;
                if (let_go && scenery) put_piece(c,tile);
                else if (let_go) dropped = {carried,tile};
                if (sampled) take(c,tile);
                if (clicked && under >= 0) {
                    if (tool == Tool::Select && standing[under].prop >= 0) change_tool(Tool::Scenery);
                    auto level = *hit;
                    level.x = int(std::floor(hit->point[0]));
                    level.y = int(std::floor(hit->point[1]));
                    grab = Grab{level,tile};
                }
                press(c,tile,active);
                if (under >= 0) {
                    const auto& what = standing[under];
                    const string who = what.unit >= 0 ? unit_name(doc.project,c.units[what.unit])
                                                      : rd::scenery(c.props[what.prop].model)->label;
                    label(readout,who+"   /   "+coord(tile),text);
                } else {
                    const int tenths = int(std::lround(-hit->point[2]*10));
                    label(readout,"Tile   "+coord(tile)+"   /   height "+to_string(tenths),text);
                }
            }
        }
    }

    auto* d = GetWindowDrawList();
    d->PushClipRect(origin,origin+size,true);
    // A line of the scene, fainter where the game drew something in front of it.
    auto line = [&](const float (&a)[3], const float (&b)[3], Color color, float thickness) {
        auto along = [&](float t, float (&p)[3], ImVec2& to) {
            for (int k = 0; k < 3; ++k) p[k] = a[k]+(b[k]-a[k])*t;
            float u, v;
            if (!rd::on_picture(f,p,u,v)) return false;
            to = origin+ImVec2(u*size.x,v*size.y);
            return true;
        };
        const Color faint_color = (color & ~IM_COL32_A_MASK) | Color((color >> IM_COL32_A_SHIFT)/4) << IM_COL32_A_SHIFT;
        float p[3];
        ImVec2 start, end;
        if (!along(0,p,start) || !along(1,p,end)) return;
        const int steps = preview.depth.empty() ? 1 : std::clamp(int(std::hypot(end.x-start.x,end.y-start.y)/4),1,256);
        bool behind = false;
        for (int i = 0; i < steps; ++i) {
            ImVec2 at;
            if (!along((i+.5f)/steps,p,at)) return;
            const bool now = rd::hidden(f,preview.depth,p);
            if (i && now != behind) { // draw the run that ends here
                if (!along(float(i)/steps,p,at)) return;
                d->AddLine(start,at,behind ? faint_color : color,thickness);
                start = at;
            }
            behind = now;
        }
        d->AddLine(start,end,behind ? faint_color : color,thickness);
    };
    // Sides of a tile, as bits: north, west, east, south.
    auto mark = [&](Tile tile, Color edge, Color fill = 0, float thickness = 1.5f, int sides = 15) {
        ImVec2 q[4];
        if (!quad(tile,q)) return;
        if (fill) d->AddQuadFilled(q[0],q[1],q[3],q[2],fill);
        float p[4][3];
        for (int i = 0; i < 4; ++i) rd::corner_point(f,margin.x+tile.x,margin.y+tile.y,i,p[i]);
        constexpr int ends[4][2] = {{0,1},{0,2},{1,3},{2,3}};
        for (int i = 0; i < 4; ++i)
            if (sides >> i & 1) line(p[ends[i][0]],p[ends[i][1]],edge,thickness);
    };
    auto unit_ghost = [&](Tile tile, const string& who) {
        ImVec2 q[4];
        if (quad(tile,q)) marker((q[0]+q[3])*.5f,std::hypot(q[1].x-q[0].x,q[1].y-q[0].y)*.5f,who,true);
    };
    auto piece_marks = [&](const Prop& p, Color edge, Color fill) {
        const Tile across = footprint(p);
        for (int y = 0; y < across.y; ++y)
            for (int x = 0; x < across.x; ++x) // each line once, or two faint ones would add up
                mark({p.position.x+x,p.position.y+y},edge,fill,1.5f,3|(x == across.x-1 ? 4 : 0)|(y == across.y-1 ? 8 : 0));
    };
    // A free place that nobody takes: the game shows nothing there.
    for (int i = 0; i < int(c.units.size()) && i < int(std::size(f.units)); ++i)
        if (c.units[i].character.empty() && f.units[i].x < 0 && i != dragged) unit_ghost(c.units[i].position,c.units[i].side);
    if (c.reach) {
        mark(c.reach->target,gold,rgb(0xffcc37,60));
        if (occupant(c,c.reach->target) < 0 && quad(c.reach->target,at))
            flag((at[0]+at[3])*.5f,std::hypot(at[1].x-at[0].x,at[1].y-at[0].y)*.6f);
    }
    for (auto& place : c.places) {
        mark(place.position,blue,rgb(0x5aa9ff,60));
        if (occupant(c,place.position) < 0 && quad(place.position,at)) icon(Icon::Bubble,(at[0]+at[3])*.5f,IM_COL32_WHITE);
    }
    if (tool == Tool::Select) mark(selected,IM_COL32_WHITE,0,2);
    if (tool == Tool::Scenery) {
        const int index = prop_at(c,selected);
        for (int i = 0; i < int(c.props.size()); ++i)
            piece_marks(c.props[i],i == index ? IM_COL32_WHITE : rgb(0xc8a877),0);
        if (auto shown = ghost(c)) {
            const bool room = fits(c,*shown,held_prop);
            piece_marks(*shown,room ? mint : red,room ? rgb(0x2f7d5b,90) : rgb(0xa03030,90));
        }
    }
    if (inside(c,hover_tile)) {
        Color fill = 0;
        const int painted = tool == Tool::Paint ? find_id(doc.project.terrain,brush) : -1;
        if (painted >= 0)
            for (const auto& g : rd::grounds)
                if (*g.key && doc.project.terrain[painted].radiant == g.key) fill = IM_COL32(g.high[0],g.high[1],g.high[2],110);
        mark(hover_tile,gold,fill,2);
        if (!carried.empty()) unit_ghost(hover_tile,occupant(c,hover_tile) < 0 ? side : c.units[occupant(c,hover_tile)].side);
        else if (dragged >= 0 && dragged < int(c.units.size())) unit_ghost(hover_tile,c.units[dragged].side);
        else if (tool == Tool::Place && occupant(c,hover_tile) < 0) unit_ghost(hover_tile,side);
        if (tool == Tool::Height && quad(hover_tile,at))
            for (int i = 0; i < 4; ++i) {
                const int value = height_at(c,hover_tile.x+i%2,hover_tile.y+i/2);
                label(at[i]-ImVec2(5,6),to_string(value),value == level ? mint : text,small);
            }
    }
    // Frames around the selected model and the one under the pointer.
    auto frame_box = [&](const rd::Box& box, Color color) {
        float p[8][3];
        for (int i = 0; i < 8; ++i)
            for (int k = 0; k < 3; ++k) p[i][k] = (i >> k & 1 ? box.high : box.low)[k];
        for (int i = 0; i < 8; ++i)
            for (int bit : {1,2,4})
                if (!(i&bit)) line(p[i],p[i|bit],color,1.5f);
    };
    for (int i = 0; i < int(boxes.size()); ++i) {
        const auto& what = standing[i];
        if (i == under) frame_box(boxes[i],gold);
        else if (what.prop >= 0 ? what.prop == chosen
                                : tool == Tool::Select && same(what.at,selected)) frame_box(boxes[i],IM_COL32_WHITE);
    }
    if (turnable) {
        d->AddCircleFilled(handle,11,on_handle ? hover : panel);
        d->AddCircle(handle,11,IM_COL32_WHITE);
        icon(Icon::Redo,handle,IM_COL32_WHITE,13);
    }
    d->PopClipRect();
    if (picked_up && tool == Tool::Select && occupant(c,selected) >= 0 && same(hover_tile,selected)) inspecting = true;
}

void Studio::game_keys() {
    if (preview.state != Preview::Live || GetIO().WantTextInput) return;
    auto bind = [&](ImGuiKey key, uint32_t mask) {
        if (IsKeyDown(key)) held |= mask;
        if (IsKeyPressed(key,false)) taps |= mask;
    };
    bind(ImGuiKey_UpArrow,rd::Up);
    bind(ImGuiKey_DownArrow,rd::Down);
    bind(ImGuiKey_LeftArrow,rd::Left);
    bind(ImGuiKey_RightArrow,rd::Right);
    if (!test) return;
    bind(ImGuiKey_Enter,rd::Confirm);
    bind(ImGuiKey_Space,rd::Confirm);
    bind(ImGuiKey_Z,rd::Confirm);
    bind(ImGuiKey_Backspace,rd::Cancel);
    bind(ImGuiKey_X,rd::Cancel);
    bind(ImGuiKey_A,rd::A);
    bind(ImGuiKey_B,rd::B);
    bind(ImGuiKey_Minus,rd::Minus);
    bind(ImGuiKey_Equal,rd::Plus);
}

void Studio::scene() {
    auto& c = doc.current();
    float width = space();
    if (!test) toolbar(width);
    auto top = GetCursorScreenPos();
    auto* d = GetWindowDrawList();
    const auto& f = preview.frame;
    const bool live = preview.state == Preview::Live;
    const bool failed = preview.state == Preview::Error;
    const bool ended = preview.state == Preview::Victory || preview.state == Preview::Defeat;
    auto status = failed ? "SETUP" : live ? "LIVE" : ended ? "FINISHED" : "STARTING";
    auto tint = failed ? gold : live ? mint : muted;
    d->AddCircleFilled(top+ImVec2(6,15),4,tint);
    label(top+ImVec2(17,8),status,tint,small);
    label(top+ImVec2(94,8),"RADIANT DAWN   /   fe10_host",muted,small);
    if (live && test) label(top+ImVec2(width-116,8),"Cursor   "+coord({f.x,f.y}),text);
    const ImVec2 head = top;
    Dummy({width,29});
    top = GetCursorScreenPos();
    ImVec2 area{width,std::max(80.f,GetContentRegionAvail().y-88)};
    float ratio = f.height ? float(f.width)/f.height : 1280.f/733;
    // The grid takes the room the picture leaves, or a strip of it. It comes first, so that the picture
    // marks the tile pointed at on the grid in the same frame.
    const bool split = beside && !test;
    const float strip = split ? std::max(std::min(170.f,area.y*.45f),area.y-8-area.x/ratio) : 0;
    bool elsewhere = false;
    if (split) {
        area.y -= strip+8;
        SetCursorScreenPos(top+ImVec2(0,area.y+8));
        elsewhere = canvas(strip);
        SetCursorScreenPos(top);
    }
    const Tile on_grid = hover_tile;
    float w = std::min(area.x,area.y*ratio);
    ImVec2 size{w,w/ratio};
    auto origin = top+(area-size)*.5f;
    d->AddRectFilled(top,top+area,rgb(0x090d14),5);
    if (preview.image) {
        d->AddImage(ImTextureID(preview.image),origin,origin+size);
        if (live && !test) {
            const auto back = GetCursorScreenPos();
            SetCursorScreenPos(origin);
            InvisibleButton("view",size,ImGuiButtonFlags_MouseButtonLeft|ImGuiButtonFlags_MouseButtonRight|
                                        ImGuiButtonFlags_MouseButtonMiddle);
            SetCursorScreenPos(back);
            steer(size);
            point_at(origin,size,head+ImVec2(width-190,8),elsewhere);
            if (const string why = unshown().empty() ? preview.behind : unshown(); !why.empty()) { // the picture is older than the project
                d->AddRectFilled(origin,origin+ImVec2(size.x,46),rgb(0x060b14,215));
                icon(Icon::Cross,origin+ImVec2(17,23),gold,15);
                label(origin+ImVec2(34,5),"The game still shows the last map it could play",gold,bold,size.x-44);
                label(origin+ImVec2(34,24),why,text,nullptr,size.x-44);
            }
        }
        if (ended) {
            d->AddRectFilled(origin,origin+size,rgb(0x060b14,156));
            const bool won = preview.state == Preview::Victory;
            const char* message = !won ? "Defeat" : doc.chapter+1 == int(doc.project.chapters.size())
                ? "Campaign complete" : "Chapter complete";
            auto extent = title->CalcTextSizeA(title->FontSize,area.x,0,message);
            label(origin+(size-extent)*.5f,message,won ? gold : red,title);
        }
    } else {
        auto p = top+ImVec2(26,std::max(8.f,area.y*.5f-54));
        icon(failed ? Icon::Gear : Icon::Play,p+ImVec2(11,10),tint,22);
        label(p+ImVec2(32,-2),failed ? "RD setup" : "Starting Radiant Dawn",text,brand,width-70);
        ImVec4 clip{top.x+20,top.y+4,top.x+area.x-20,top.y+area.y-5};
        if (failed)
            d->AddText(GetFont(),GetFontSize(),p+ImVec2(0,37),muted,preview.error.c_str(),nullptr,width-52,&clip);
        else {
            label(p+ImVec2(0,37),"Loading a private test session from your local game files.",muted,nullptr,width-45);
            float progress = std::clamp(preview.boot/1200.f,.02f,1.f);
            d->AddRectFilled(p+ImVec2(0,70),p+ImVec2(width-52,73),border);
            d->AddRectFilled(p+ImVec2(0,70),p+ImVec2((width-52)*progress,73),tint);
        }
    }
    scene_tile = same(hover_tile,on_grid) ? Tile{-1,-1} : hover_tile;
    if (!test) release(c); // also while a new session starts, after a click that needed one
    Dummy(split ? area+ImVec2(0,strip+8) : area);
    auto goal = GetCursorScreenPos();
    string objective = "Rout all enemies";
    const string goal_verb = !c.reach ? "" : c.reach->kind == "seize" ? "Seize " : c.reach->kind == "arrive" ? "Arrive at " : "Reach ";
    if (c.reach && c.radiant && preview.image) {
        Tile target{c.radiant->origin.x+c.reach->target.x, c.radiant->origin.y+c.reach->target.y};
        objective = goal_verb+"("+coord(target)+")"+(c.reach->kind == "reach" ? " and choose Wait" : "");
    } else if (c.reach) objective = goal_verb+"the marked tile";
    icon(Icon::Flag,goal+ImVec2(10,15),gold);
    label(goal+ImVec2(26,7),objective,text,bold,width-35);
    Dummy({width,26});
    caption(test ? "Enter   Confirm     /     X   Cancel     /     R   Restart" :
            "Right drag turns, middle drag moves, the wheel zooms. The tools work on the ground.",muted);
}

// The scene's inspector is the grid's: the same tool, the same selection.
void Studio::scene_controls() {
    if (preview.state == Preview::Error) {
        if (button("disc","Choose RFEE01 folder",Icon::File,-1)) requested = Picker::Disc;
        if (button("retry","Retry",Icon::Redo,-1)) preview.stop();
        rule();
    }
    if (tool == Tool::Select) {
        const auto& c = doc.current();
        if (const int place = place_at(c,selected); place >= 0) {
            caption("Tile   "+coord(selected),text,brand);
            return place_properties(place);
        }
        if (occupant(c,selected) < 0) { // beside the title of the units: nothing below it moves
            const auto at = GetCursorPos();
            SetCursorPosX(at.x+space()-130);
            const bool added = add_visit(130,28);
            SetCursorPos(at);
            if (added) return;
        }
    }
    if (tool == Tool::Select || tool == Tool::Place) return unit_palette();
    map_properties();
}

void Studio::play_controls() {
    auto& f = preview.frame;
    caption("Radiant Dawn",text,brand);
    caption("Isolated test session",mint);
    rule();
    if (preview.state == Preview::Victory) {
        bool more = doc.chapter+1 < int(doc.project.chapters.size());
        if (button("continue",more ? "Next chapter" : "Back to editor",Icon::Right,-1,Look::Primary))
            return next_test();
    } else if (preview.state == Preview::Error) {
        if (button("disc","Choose RFEE01 folder",Icon::File,-1)) requested = Picker::Disc;
    } else if (preview.state == Preview::Live) {
        section("TURN "+to_string(f.turn)+"   /   "+(f.phase == 0 ? "PLAYER" : f.phase == 1 ? "ENEMY" : "OTHER"));
        auto& p = doc.project;
        auto& c = doc.current();
        for (size_t i=0; i<c.units.size() && i<std::size(f.units); ++i) {
            auto& u = f.units[i];
            auto& entry = c.units[i];
            auto pos = GetCursorScreenPos();
            string name = unit_name(p,entry);
            label(pos+ImVec2(0,3),name,side_color(entry.side),bold,space()-81);
            string health = u.hp <= 0 ? entry.turn > int(f.turn) ? "turn "+to_string(entry.turn) : "—" : to_string(u.hp)+" / "+to_string(u.maximum);
            label(pos+ImVec2(space()-70,3),health,text);
            Dummy({1,21});
        }
        rule();
        section("GAME CONTROLS");
        auto key = [&](const char* id, const char* name, Icon symbol, uint32_t mask, float w) {
            if (button(id,name,symbol,w)) taps |= mask;
            if (IsItemActive()) held |= mask;
        };
        float size = (space()-18)/4;
        key("left","",Icon::Left,rd::Left,size); SameLine(0,6);
        key("up","",Icon::Up,rd::Up,size); SameLine(0,6);
        key("down","",Icon::Down,rd::Down,size); SameLine(0,6);
        key("right","",Icon::Right,rd::Right,size);
        key("accept","Confirm",Icon::Check,rd::Confirm,(space()-8)*.5f);
        SameLine(0,8);
        key("back","Back",Icon::Left,rd::Cancel,-1);
        wrap("Arrows move. Enter confirms. X cancels. A and B send the Wii Remote buttons. Use + or - for the other controls.",faint);
    }
    rule();
    if (button("restart","Restart chapter",Icon::Redo,-1)) preview.stop();
    if (button("leave","Return to editor",Icon::Stop,-1,Look::Flat)) toggle_test();
}
} // namespace fe10::editor
