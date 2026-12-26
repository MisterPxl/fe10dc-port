#include "prose.hpp"

#include <algorithm>
#include <cmath>
#include <imgui_internal.h>
#include <vector>

namespace fe10::editor::ui {
namespace {
using namespace ImGui;
using std::u32string;

struct Row { int from, to; }; // `to` is behind the space or the line break that ends the row

float advance(char32_t c) { return GetFont()->GetCharAdvance(ImWchar(c))*GetFontSize()/GetFont()->FontSize; }

std::vector<Row> rows_of(const u32string& text, float width) {
    std::vector<Row> rows;
    int from = 0, space = -1; // behind the last space of the row
    float x = 0;
    for (int i = 0; i < int(text.size()); ++i) {
        const auto c = text[size_t(i)];
        if (c == '\n') {
            rows.push_back({from,i+1});
            from = i+1, space = -1, x = 0;
            continue;
        }
        const float w = advance(c);
        if (c != ' ' && x+w > width && i > from) { // a space may hang over the edge
            const int to = space > from ? space : i;
            rows.push_back({from,to});
            from = to, space = -1, x = 0;
            for (int k = from; k < i; ++k) x += advance(text[size_t(k)]);
        }
        x += w;
        if (c == ' ') space = i+1;
    }
    rows.push_back({from,int(text.size())});
    return rows;
}

u32string decode(const std::string& utf8) {
    u32string out;
    const char* end = utf8.data()+utf8.size();
    for (const char* at = utf8.data(); at < end;) {
        unsigned c = 0;
        const int bytes = ImTextCharFromUtf8(&c,at,end);
        if (bytes <= 0) break;
        at += bytes;
        if (c && c != '\r') out += char32_t(c);
    }
    return out;
}
std::string encode(const u32string& text, int from, int to) {
    std::string out;
    for (int i = from; i < to; ++i) {
        char bytes[5];
        out += ImTextCharToUtf8(bytes,unsigned(text[size_t(i)]));
    }
    return out;
}
std::string encode(const u32string& text) { return encode(text,0,int(text.size())); }

bool word(char32_t c) { return c > 127 || c == '\'' || (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }

// The field somebody writes in. There is one at a time.
struct Writing {
    enum Edit { None, Type, Erase };
    struct State { u32string text; int caret; };
    ImGuiID id = 0;
    u32string text;
    std::string given;             // the value as this field last left it: another one comes from outside
    int caret = 0, anchor = 0;     // the selection is between them
    float column = -1;             // where up and down go back to, when a shorter row was in between
    std::vector<State> past, future;
    Edit last = None;              // one kind of typing in a row is one step
    double moved = 0;              // the caret does not blink just after that

    int size() const { return int(text.size()); }
    int low() const { return std::min(caret,anchor); }
    int high() const { return std::max(caret,anchor); }
    void begin(ImGuiID field, const std::string& value) {
        *this = {};
        id = field;
        given = value;
        text = decode(value);
        caret = anchor = size();
        moved = GetTime();
    }
    void go(int to, bool select) {
        caret = std::clamp(to,0,size());
        if (!select) anchor = caret;
        column = -1;
        last = None;
        moved = GetTime();
    }
    void replace(int from, int to, const u32string& with, Edit kind) {
        if (from == to && with.empty()) return;
        if (kind == None || kind != last || low() != high()) {
            past.push_back({text,caret});
            if (past.size() > 200) past.erase(past.begin());
        }
        future.clear();
        text.replace(size_t(from),size_t(to-from),with);
        go(from+int(with.size()),false);
        last = with == U" " ? None : kind; // undo goes back word by word
    }
    void insert(const u32string& with, Edit kind) { replace(low(),high(),with,kind); }
    bool travel(std::vector<State>& from, std::vector<State>& to) {
        if (from.empty()) return false;
        to.push_back({text,caret});
        text = std::move(from.back().text);
        const int at = from.back().caret;
        from.pop_back();
        go(at,false);
        return true;
    }
    int word_left(int i) const {
        while (i > 0 && !word(text[size_t(i-1)])) --i;
        while (i > 0 && word(text[size_t(i-1)])) --i;
        return i;
    }
    int word_right(int i) const {
        while (i < size() && !word(text[size_t(i)])) ++i;
        while (i < size() && word(text[size_t(i)])) ++i;
        return i;
    }
} writing;

int row_with(const std::vector<Row>& rows, int index) {
    int row = 0;
    while (row+1 < int(rows.size()) && index >= rows[size_t(row+1)].from) ++row;
    return row;
}
// The last place for the caret in a row: behind its end is the start of the next one.
int end_of(const std::vector<Row>& rows, int row) {
    return row+1 < int(rows.size()) ? rows[size_t(row)].to-1 : rows[size_t(row)].to;
}
float left_of(const u32string& text, const Row& row, int index) {
    float x = 0;
    for (int i = row.from; i < index; ++i) x += advance(text[size_t(i)]);
    return x;
}
int index_at(const u32string& text, const std::vector<Row>& rows, int row, float x) {
    row = std::clamp(row,0,int(rows.size())-1);
    int i = rows[size_t(row)].from;
    for (const int end = end_of(rows,row); i < end; ++i) {
        const float w = advance(text[size_t(i)]);
        if (x < w/2) break;
        x -= w;
    }
    return i;
}
} // namespace

Typed prose(const char* name, std::string& value, float least, bool flows, Caret take) {
    Typed out;
    auto& g = *GetCurrentContext();
    auto& io = g.IO;
    auto* window = GetCurrentWindow();
    const auto id = window->GetID(name);
    const auto pad = g.Style.FramePadding;
    const float width = std::max(20.f,GetContentRegionAvail().x), room = width-2*pad.x, step = GetFontSize()+1;
    auto& w = writing;
    bool active = g.ActiveId == id && w.id == id;
    if (active && take == Caret::Keep && value != w.given) {
        const int at = w.caret;
        w.begin(id,value);
        w.go(at,false);
    }
    auto rows = rows_of(active ? w.text : decode(value),room);
    const auto top = window->DC.CursorPos;
    const auto tall = [&] { return std::max(least,float(rows.size())*step+2*pad.y); };
    const ImRect box(top,{top.x+width,top.y+tall()});
    ItemSize(box);
    if (!ItemAdd(box,id,nullptr,ImGuiItemFlags_Inputable) && take == Caret::Keep && !active) return out;
    const bool hovered = ItemHoverable(box,id,g.LastItemData.ItemFlags);
    if (hovered) SetMouseCursor(ImGuiMouseCursor_TextInput);

    const bool pressed = hovered && io.MouseClicked[0];
    const bool starts = pressed || take != Caret::Keep || (g.ActiveId != id && g.NavActivateId == id);
    if (starts && (!active || take != Caret::Keep)) {
        w.begin(id,value);
        if (take == Caret::All) w.anchor = 0;
        rows = rows_of(w.text,room);
        SetActiveID(id,window);
        SetFocusID(id,window);
        FocusWindow(window);
        if (take != Caret::Keep) io.InputQueueCharacters.resize(0); // of the key that led here
    }
    const bool fresh = starts && !active;
    active = g.ActiveId == id;
    if (active && io.MouseClicked[0] && !hovered) {
        ClearActiveID();
        active = false;
    }
    const ImVec2 origin{box.Min.x+pad.x,box.Min.y+pad.y};
    if (active) {
        for (auto key : {ImGuiKey_LeftArrow,ImGuiKey_RightArrow,ImGuiKey_UpArrow,ImGuiKey_DownArrow,ImGuiKey_Enter,ImGuiKey_KeypadEnter,
                         ImGuiKey_Delete,ImGuiKey_Backspace,ImGuiKey_Home,ImGuiKey_End}) SetKeyOwner(key,id);
        if (flows) SetKeyOwner(ImGuiKey_Tab,id);
        if (pressed) SetKeyOwner(ImGuiKey_MouseLeft,id);
        g.ActiveIdUsingNavDirMask |= (1 << ImGuiDir_Left) | (1 << ImGuiDir_Right) | (1 << ImGuiDir_Up) | (1 << ImGuiDir_Down);
        g.ActiveIdAllowOverlap = !io.MouseDown[0];
        g.WantTextInputNextFrame = 1;

        const auto under = [&] {
            return index_at(w.text,rows,int(std::floor((io.MousePos.y-origin.y)/step)),io.MousePos.x-origin.x);
        };
        if (pressed && io.MouseClickedCount[0] == 2) {
            const int at = under();
            w.go(at < w.size() && word(w.text[size_t(at)]) ? w.word_left(at+1) : at,false);
            w.go(w.word_right(w.caret),true);
        } else if (pressed && io.MouseClickedCount[0] > 2) {
            w.go(0,false);
            w.go(w.size(),true);
        } else if (pressed) w.go(under(),io.KeyShift && !fresh);
        else if ((io.MouseDown[0] || io.MouseReleased[0]) && io.MouseDownOwned[0] && io.MouseClickedCount[0] < 2 && box.Contains(io.MouseClickedPos[0]) &&
                 (io.MouseDelta.x != 0 || io.MouseDelta.y != 0)) w.go(under(),true);

        const bool mac = io.ConfigMacOSXBehaviors;
        if (!(io.KeyCtrl && (mac || !io.KeyAlt)))
            for (const ImWchar c : io.InputQueueCharacters)
                if (c >= 32 && c != 127 && !(c >= 0xe000 && c <= 0xf8ff)) w.insert(u32string(1,char32_t(c)),Writing::Type); // the private ones are keys on macOS
        io.InputQueueCharacters.resize(0);

        if (!fresh && take == Caret::Keep) {
            const auto hit = [](ImGuiKey key) { return IsKeyPressed(key,true); };
            const bool shift = io.KeyShift, by_word = mac ? io.KeyAlt : io.KeyCtrl, by_line = mac && io.KeyCtrl;
            const auto lay = [&] { rows = rows_of(w.text,room); return row_with(rows,w.caret); };
            const auto vertical = [&](int by) {
                const int row = lay();
                const float x = w.column >= 0 ? w.column : left_of(w.text,rows[size_t(row)],w.caret);
                const int to = row+by;
                w.go(to < 0 ? 0 : to >= int(rows.size()) ? w.size() : index_at(w.text,rows,to,x),shift);
                w.column = x;
            };
            const bool chosen = w.low() != w.high();
            if (hit(ImGuiKey_LeftArrow)) {
                if (by_line) { const int row = lay(); w.go(rows[size_t(row)].from,shift); }
                else w.go(by_word ? w.word_left(w.caret) : chosen && !shift ? w.low() : w.caret-1,shift);
            } else if (hit(ImGuiKey_RightArrow)) {
                if (by_line) { const int row = lay(); w.go(end_of(rows,row),shift); }
                else w.go(by_word ? w.word_right(w.caret) : chosen && !shift ? w.high() : w.caret+1,shift);
            } else if (hit(ImGuiKey_UpArrow)) { if (by_line) w.go(0,shift); else vertical(-1); }
            else if (hit(ImGuiKey_DownArrow)) { if (by_line) w.go(w.size(),shift); else vertical(1); }
            else if (hit(ImGuiKey_Home)) { const int row = lay(); w.go(io.KeyCtrl ? 0 : rows[size_t(row)].from,shift); }
            else if (hit(ImGuiKey_End)) { const int row = lay(); w.go(io.KeyCtrl ? w.size() : end_of(rows,row),shift); }
            else if (hit(ImGuiKey_Backspace)) {
                if (w.text.empty()) out.back = flows && !io.KeyMods;
                else if (chosen) w.insert({},Writing::None);
                else if (by_line) { const int row = lay(); w.replace(rows[size_t(row)].from,w.caret,{},Writing::None); }
                else if (by_word) w.replace(w.word_left(w.caret),w.caret,{},Writing::None);
                else if (w.caret > 0) w.replace(w.caret-1,w.caret,{},Writing::Erase);
            } else if (hit(ImGuiKey_Delete)) {
                if (chosen) w.insert({},Writing::None);
                else if (by_word) w.replace(w.caret,w.word_right(w.caret),{},Writing::None);
                else if (w.caret < w.size()) w.replace(w.caret,w.caret+1,{},Writing::Erase);
            } else if (IsKeyPressed(ImGuiKey_Enter,!flows) || IsKeyPressed(ImGuiKey_KeypadEnter,!flows)) {
                if (flows && !shift && !io.KeyCtrl) out.next = true;
                else if (!flows && io.KeyCtrl) ClearActiveID(); // as in ImGui's field
                else w.insert(U"\n",Writing::None);
            } else if (flows && hit(ImGuiKey_Tab) && !io.KeyCtrl && !io.KeyAlt) out.turn = shift ? -1 : 1;

            const auto chord = [&](ImGuiKeyChord keys) { return Shortcut(ImGuiMod_Ctrl | keys,ImGuiInputFlags_Repeat,id); };
            if (chord(ImGuiKey_A)) { w.go(0,false); w.go(w.size(),true); }
            const bool cut = chord(ImGuiKey_X);
            if ((chord(ImGuiKey_C) || cut) && w.low() != w.high()) {
                SetClipboardText(encode(w.text,w.low(),w.high()).c_str());
                if (cut) w.insert({},Writing::None);
            }
            if (chord(ImGuiKey_V))
                if (const char* held = GetClipboardText()) w.insert(decode(held),Writing::None);
            if (chord(ImGuiKey_Z)) out.undo = !w.travel(w.past,w.future) && flows;
            if (chord(ImGuiKey_Y) || chord(ImGuiMod_Shift | ImGuiKey_Z)) w.travel(w.future,w.past);
        }
        if (auto now = encode(w.text); now != w.given) {
            value = w.given = std::move(now);
            out.changed = true;
            MarkItemEdited(id);
        }
        rows = rows_of(w.text,room);
    }

    // A row more or less moves the rest of the panel in the next frame.
    RenderNavCursor(box,id);
    const bool over = hovered && !active;
    RenderFrame(box.Min,box.Max,GetColorU32(over ? ImGuiCol_FrameBgHovered : ImGuiCol_FrameBg),true,g.Style.FrameRounding);
    auto* draw = window->DrawList;
    draw->PushClipRect(box.Min,box.Max,true);
    const auto text = active ? w.text : decode(value);
    for (int i = 0; i < int(rows.size()); ++i) {
        const auto& row = rows[size_t(i)];
        const ImVec2 at{origin.x,origin.y+float(i)*step};
        if (active && w.low() < w.high() && w.low() < row.to && w.high() > row.from) {
            const float from = left_of(text,row,std::max(row.from,w.low())), to = left_of(text,row,std::min(row.to,w.high()));
            draw->AddRectFilled({at.x+from,at.y},{at.x+std::max(to,from+3),at.y+step},GetColorU32(ImGuiCol_TextSelectedBg));
        }
        const int end = row.to > row.from && text[size_t(row.to-1)] == '\n' ? row.to-1 : row.to;
        const auto shown = encode(text,row.from,end);
        draw->AddText({std::round(at.x),std::round(at.y)},GetColorU32(ImGuiCol_Text),shown.c_str());
    }
    if (active) {
        const int row = row_with(rows,w.caret);
        const ImVec2 at{std::round(origin.x+left_of(text,rows[size_t(row)],w.caret)),std::round(origin.y+float(row)*step)};
        const double since = GetTime()-w.moved;
        if (!io.ConfigInputTextCursorBlink || std::fmod(since,1.2) < .8) draw->AddLine(at,{at.x,at.y+GetFontSize()},GetColorU32(ImGuiCol_Text));
        g.PlatformImeData.WantVisible = true; // the system's own window for accents and the like
        g.PlatformImeData.InputPos = {at.x-1,at.y};
        g.PlatformImeData.InputLineHeight = GetFontSize();
        g.PlatformImeViewport = window->Viewport->ID;
        if (since == 0) ScrollToRect(window,{at.x,at.y-pad.y,at.x+1,at.y+step+pad.y},ImGuiScrollFlags_KeepVisibleEdgeY);
    }
    draw->PopClipRect();
    return out;
}
} // namespace fe10::editor::ui
