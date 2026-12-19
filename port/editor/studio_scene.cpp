#include "ui.hpp"
#include "radiant.hpp"

namespace fe10::editor {
using namespace ui;

void Studio::sync_scene() {
    if (!test && page != Page::Scene) {
        if (preview.state != Preview::Idle) preview.stop();
        return;
    }
    if (preview.state == Preview::Idle && requested == Picker::None)
        preview.start(doc.project,doc.chapter,test);
    if (requested != Picker::None || dialog != Dialog::None || GetIO().AppFocusLost)
        held = taps = 0;
    preview.input(held,taps);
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
    if (live) label(top+ImVec2(width-116,8),"Cursor   "+coord({f.x,f.y}),text);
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
            "Use the arrow keys to position the RD cursor.",muted);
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
    if (preview.state != Preview::Live || !c.radiant) return;
    Tile at{f.x-c.radiant->origin.x,f.y-c.radiant->origin.y};
    rule();
    section("RD CURSOR   /   "+coord({f.x,f.y}));
    if (!inside(c,at)) {
        wrap("Move the cursor inside this chapter's footprint to place a unit or goal.");
        return;
    }
    BeginDisabled(occupant(c,at) >= 0);
    if (button("move","Move unit to cursor",Icon::Place,-1,Look::Active)) {
        doc.before_change();
        move_unit(c,index,at);
        selected = at;
        preview.stop();
    }
    EndDisabled();
    if (button("goal","Set goal at cursor",Icon::Flag,-1)) {
        doc.before_change();
        c.reach = Reach{c.lose_if_lost,at};
        preview.stop();
    }
    wrap("Changes reload the scene. The Layout tab shows the chapter footprint.",faint);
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
