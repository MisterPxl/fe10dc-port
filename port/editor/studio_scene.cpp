#include "ui.hpp"
#include "radiant.hpp"
#include "pick.hpp"

#include <cmath>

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
    if (preview.state == Preview::Idle && requested == Picker::None) {
        if (test) preview.start(doc.project,doc.chapter,true);
        else preview.edit(doc.project,doc.chapter);
    } else if (!test && preview.state == Preview::Live && !preview.reload(doc.project,doc.chapter))
        preview.stop();
    if (preview.state != Preview::Live) steered = false; // a new session starts from the game's camera
    if (!test || requested != Picker::None || dialog != Dialog::None || GetIO().AppFocusLost)
        held = taps = 0;
    preview.input(held,taps);
}

// Right drag turns the view about its target, middle drag moves the target along the ground, the wheel
// zooms. The world grabbed follows the pointer. Left clicks stay free for the tools.
void Studio::steer(ImVec2 origin, ImVec2 size) {
    const auto& f = preview.frame;
    if (f.camera.distance <= 0) return;
    const auto back = GetCursorScreenPos();
    SetCursorScreenPos(origin);
    InvisibleButton("view",size,ImGuiButtonFlags_MouseButtonRight|ImGuiButtonFlags_MouseButtonMiddle);
    SetCursorScreenPos(back);
    const auto& io = GetIO();
    const bool orbit = IsItemActive() && IsMouseDown(ImGuiMouseButton_Right);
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

// The tile under the pointer, outlined on the ground, with its place in the chapter and the height there in
// tenths of a tile, as the Height tool counts.
void Studio::point_at(ImVec2 origin, ImVec2 size, ImVec2 readout) {
    const auto& f = preview.frame;
    const ImVec2 pointer = GetIO().MousePos;
    const auto& c = doc.current();
    if (!c.radiant || !IsWindowHovered() || !IsMouseHoveringRect(origin,origin+size)) return;
    const auto hit = rd::pick(f,(pointer.x-origin.x)/size.x,(pointer.y-origin.y)/size.y);
    if (!hit) return;
    const Tile tile{hit->x-c.radiant->origin.x,hit->y-c.radiant->origin.y};
    if (!inside(c,tile)) return; // a flat map's margin has no ground to show
    ImVec2 at[4];
    for (int i = 0; i < 4; ++i) {
        float p[3], u, v;
        rd::corner_point(f,hit->x,hit->y,i,p);
        if (!rd::on_picture(f,p,u,v)) return;
        at[i] = origin+ImVec2(u*size.x,v*size.y);
    }
    GetWindowDrawList()->AddQuad(at[0],at[1],at[3],at[2],gold,2);
    const int tenths = int(std::lround(-hit->point[2]*10));
    label(readout,"Tile   "+coord(tile)+"   /   height "+to_string(tenths),text);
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
    float w = std::min(area.x,area.y*ratio);
    ImVec2 size{w,w/ratio};
    auto origin = top+(area-size)*.5f;
    d->AddRectFilled(top,top+area,rgb(0x090d14),5);
    if (preview.image) {
        d->AddImage(ImTextureID(preview.image),origin,origin+size);
        if (live && !test) {
            steer(origin,size);
            point_at(origin,size,head+ImVec2(width-190,8));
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
    Dummy(area);
    auto goal = GetCursorScreenPos();
    string objective = "Rout all enemies";
    if (c.reach && c.radiant && preview.image) {
        Tile target{c.radiant->origin.x+c.reach->target.x, c.radiant->origin.y+c.reach->target.y};
        objective = "Reach ("+coord(target)+") and choose Wait";
    } else if (c.reach) objective = "Reach the marked tile";
    icon(Icon::Flag,goal+ImVec2(10,15),gold);
    label(goal+ImVec2(26,7),objective,text,bold,width-35);
    Dummy({width,26});
    caption(test ? "Enter   Confirm     /     X   Cancel     /     R   Restart" :
            "Edit mode: right drag turns, middle drag moves, the wheel zooms. Layout changes show at once.",muted);
}

void Studio::scene_controls() {
    auto& c = doc.current();
    auto& f = preview.frame;
    caption("Scene",text,brand);
    if (c.radiant) {
        const bool flat = c.radiant->map == rd::flat_scene;
        caption(c.radiant->map+"   ·   "+(flat ? "Margin " : "Origin ")+coord(c.radiant->origin),muted);
        wrap(flat ? "The ground follows your terrain presets. Terrain without a preset is plain."
                  : "The RD scene supplies the 3D ground, and the rules of terrain without a preset.",faint);
    }
    if (preview.state == Preview::Error) {
        if (button("disc","Choose RFEE01 folder",Icon::File,-1)) requested = Picker::Disc;
        if (button("retry","Retry",Icon::Redo,-1)) preview.stop();
    }
    if (steered && preview.state == Preview::Live && button("home","Reset view",Icon::Redo,-1)) {
        view = home;
        preview.look(view);
    }
    if (button("settings","Scene and objectives",Icon::Gear,-1)) {
        change_tool(Tool::Goal);
        return;
    }
    rule();
    section("DEPLOYMENT");
    if (c.units.empty()) return;
    int index = occupant(c,selected);
    if (index < 0) index = 0;
    for (int i = 0; i < int(c.units.size()); ++i) {
        auto& unit = c.units[i];
        auto top = GetCursorScreenPos();
        PushID(i);
        if (row("actor",49,index == i)) {
            index = i;
            selected = unit.position;
        }
        marker(top+ImVec2(22,24),29,unit.side);
        label(top+ImVec2(44,8),name_of(doc.project.characters,unit.character),text,bold,space()-48);
        string info = unit.id;
        if (preview.state == Preview::Live) {
            const auto& u = f.units[i];
            info = coord({u.x,u.y})+"   /   "+to_string(u.hp)+" HP   /   "+to_string(u.move)+" MOV";
        }
        label(top+ImVec2(44,28),info,muted,small,space()-48);
        PopID();
    }
    if (button("unit","Edit selected unit",Icon::User,-1)) {
        selected = c.units[index].position;
        change_tool(Tool::Select);
        return;
    }
    wrap("Paint, place, raise and furnish on the Layout tab: the scene follows each change.",faint);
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
        for (size_t i=0; i<c.units.size(); ++i) {
            auto& u = f.units[i];
            auto& entry = c.units[i];
            auto pos = GetCursorScreenPos();
            string name = name_of(p.characters,entry.character);
            label(pos+ImVec2(0,3),name,side_color(entry.side),bold,space()-81);
            string health = u.hp <= 0 ? "—" : to_string(u.hp)+" / "+to_string(u.maximum);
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
