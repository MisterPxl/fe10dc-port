#include "art.hpp"

#include <cmath>

namespace fe10::editor::art {
using namespace ImGui;

void icon(Icon kind, ImVec2 center, Color color, float size) {
    auto* d = GetWindowDrawList();
    const float s = size / 20;
    auto p = [&](float x, float y) { return center + ImVec2(x-10, y-10)*s; };
    auto line = [&](int x, int y, int a, int b) { d->AddLine(p(x,y), p(a,b), color, 1.65f*s); };
    auto box = [&](int x, int y, int a, int b) { d->AddRect(p(x,y), p(a,b), color, 1.8f*s, 0, 1.55f*s); };
    auto head = [&] {
        d->AddCircle(p(10,6), 3.3f*s, color, 16, 1.6f*s);
        d->AddBezierCubic(p(3,18),p(3,9),p(17,9),p(17,18),color,1.6f*s);
    };
    switch (kind) {
    case Icon::None: break;
    case Icon::Boat:
        d->AddTriangleFilled(p(10,0),p(10,12),p(1,12),color);
        d->AddTriangleFilled(p(12,4),p(12,12),p(19,12),gold);
        d->AddQuadFilled(p(0,14),p(20,14),p(15,18),p(5,18),color);
        break;
    case Icon::File: box(2,6,18,17); line(2,7,2,3); line(2,3,8,3); line(8,3,11,6); break;
    case Icon::Save: box(2,2,18,18); box(6,2,13,7); box(6,11,14,18); break;
    case Icon::Play: d->AddTriangleFilled(p(5,2),p(17,10),p(5,18),color); break;
    case Icon::Stop: d->AddRectFilled(p(4,4),p(16,16),color,1.5f); break;
    case Icon::Left: line(13,4,7,10); line(7,10,13,16); break;
    case Icon::Right: line(7,4,13,10); line(13,10,7,16); break;
    case Icon::Down: line(4,7,10,13); line(10,13,16,7); break;
    case Icon::Up: line(4,13,10,7); line(10,7,16,13); break;
    case Icon::Plus: line(10,3,10,17); [[fallthrough]];
    case Icon::Minus: line(3,10,17,10); break;
    case Icon::Cross: line(4,4,16,16); line(4,16,16,4); break;
    case Icon::Check: line(3,10,8,15); line(8,15,17,5); break;
    case Icon::User: head(); break;
    case Icon::Class:
        line(3,4,10,2); line(10,2,17,4); line(10,6,10,15);
        d->AddBezierCubic(p(3,4),p(3,13),p(4,15),p(10,18),color,1.6f*s);
        d->AddBezierCubic(p(17,4),p(17,13),p(16,15),p(10,18),color,1.6f*s); break;
    case Icon::Item: box(3,7,17,17); box(7,3,13,7); line(3,11,17,11); line(10,11,10,14); break;
    case Icon::Terrain:
        line(1,16,8,4); line(8,4,15,16); line(1,16,19,16); line(12,10,15,6); line(15,6,19,16); break;
    case Icon::Map:
        for (int i = 0; i < 4; ++i) line(1+i*6,2+3*(i%2),1+i*6,15+3*(i%2));
        for (int y : {2,15}) { line(1,y,7,y+3); line(7,y+3,13,y); line(13,y,19,y+3); }
        break;
    case Icon::Bubble:
        box(2,3,18,15); line(5,15,5,19); line(5,19,10,15);
        for (int x : {6,10,14}) d->AddCircleFilled(p(x,9),s,color);
        break;
    case Icon::Flag: line(4,18,4,2); line(4,3,17,3); line(17,3,14,7); line(14,7,17,11); line(17,11,4,11); break;
    case Icon::Pointer: line(4,2,8,17); line(8,17,11,12); line(11,12,17,10); line(17,10,4,2); line(11,12,16,18); break;
    case Icon::Brush:
        line(6,11,16,2); line(16,2,18,4); line(18,4,10,14);
        d->AddBezierCubic(p(2,17),p(5,14),p(3,9),p(8,12),color,1.6f*s);
        d->AddBezierCubic(p(8,12),p(14,16),p(6,18),p(2,17),color,1.6f*s); break;
    case Icon::Place: head(); line(15,7,21,7); line(18,4,18,10); break;
    case Icon::Gear:
        d->AddCircle(p(10,10),6*s,color,12,1.6f*s);
        d->AddCircle(p(10,10),2*s,color,12,1.5f*s);
        for (int k = 0; k < 8; ++k) {
            ImVec2 v{std::cos(k*0.785398f),std::sin(k*0.785398f)};
            d->AddLine(center+v*5*s,center+v*9*s,color,2*s);
        }
        break;
    case Icon::Undo: case Icon::Redo: {
        float a = kind == Icon::Undo ? 1.f : -1.f;
        d->AddBezierCubic(p(10-7*a,7),p(10+5*a,6),p(10+10*a,8),p(10+5*a,16),color,1.8f*s);
        for (int y : {2,12}) d->AddLine(p(10-7*a,7),p(10-2*a,float(y)),color,1.8f*s);
        break;
    }
    case Icon::Grid: box(2,2,18,18); line(10,2,10,18); line(2,10,18,10); break;
    case Icon::Copy: box(7,7,18,18); line(3,13,3,3); line(3,3,13,3); break;
    case Icon::Folder: line(2,16,2,4); line(2,4,8,4); line(8,4,10,7); line(10,7,18,7); line(18,7,18,16); line(18,16,2,16); break;
    case Icon::Box:
        line(10,2,18,6); line(18,6,18,14); line(18,14,10,18); line(10,18,2,14); line(2,14,2,6); line(2,6,10,2);
        line(2,6,10,10); line(18,6,10,10); line(10,10,10,18); break;
    case Icon::Door: box(5,2,15,18); line(2,18,18,18); line(12,9,12,11); break;
    case Icon::Bin: box(5,5,15,18); line(2,5,18,5); line(7,2,13,2); line(10,8,10,15); break;
    }
}

Icon place_icon(const string& kind) { return kind == "chest" ? Icon::Box : kind == "door" || kind == "wall" ? Icon::Door : kind == "tree" ? Icon::Terrain :
                                                       kind == "armory" || kind == "vendor" || kind == "secret" || kind == "arena" || kind == "ballista" ? Icon::Item : Icon::Bubble; }

Color side_color(const string& side) {
    if (side == "player") return blue;
    if (side == "enemy") return red;
    return side == "ally" ? mint : gold;
}

// Schematic placement symbols. Game visuals only come from the RD viewport.
void marker(ImVec2 center, float size, const string& side, bool faded) {
    auto* d = GetWindowDrawList();
    Color tint = side_color(side);
    d->AddCircleFilled(center,size*.46f,ink);
    d->AddCircle(center,size*.46f,tint,0,std::clamp(size*.045f,1.f,3.f));
    if (size >= 14) icon(Icon::User,center,tint,size*.63f);
    if (faded) d->AddCircleFilled(center,size*.46f,rgb(0x1c1c1c,125));
}

namespace {
Color swatch(const string& id) {
    if (id == "path") return rgb(0x695945);
    if (id == "bank") return rgb(0x334d48);
    if (id == "ford") return rgb(0x29516a);
    unsigned hash = 0;
    for (unsigned char c : id) hash = hash*31+c;
    return ImColor::HSV(float(hash%360)/360,.47f,.4f);
}
} // namespace

void ground(ImVec2 top, float size, const string& id) {
    GetWindowDrawList()->AddRectFilled(top,top+ImVec2(size,size),swatch(id));
}

void flag(ImVec2 center, float size) {
    icon(Icon::Flag,center,gold,size*.8f);
}

void corners(ImVec2 top, float size, Color color) {
    auto* d = GetWindowDrawList();
    float inset = std::min(3.f,size*.08f), length = std::min(18.f,size*.23f);
    d->AddRect(top+ImVec2(inset,inset),top+ImVec2(size-inset,size-inset),rgb(0x101010,160),2,0,2);
    for (int x : {-1,1}) for (int y : {-1,1}) {
        auto corner = top+ImVec2(x<0 ? inset : size-inset,y<0 ? inset : size-inset);
        d->AddLine(corner,corner-ImVec2(x*length,0),color,3);
        d->AddLine(corner,corner-ImVec2(0,y*length),color,3);
    }
}
} // namespace fe10::editor::art
