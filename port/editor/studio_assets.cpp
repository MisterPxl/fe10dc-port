// The assets of the disc as cards: a picture of the model with its name below. Units go to studio_units.cpp,
// scenery is here.
#include "ui.hpp"

#include <fstream>

namespace fe10::editor {
using namespace ui;
namespace {
constexpr float card_sizes[] = {0,72,88,118,160}; // 0: a list without pictures
constexpr size_t most_recent = 24;

const std::vector<Record> families = {
    {"","All kinds"},{"building","Buildings"},{"nature","Nature"},{"wall","Walls and fences"},{"object","Objects"},
    {"interior","Interiors"},{"ruin","Ruins"},{"bridge","Bridges and stairs"},{"figure","Figures"},{"effect","Effects"},
    {"ground","Ground"}};
}

void Studio::remember(const string& id) {
    recent.erase(std::remove(recent.begin(),recent.end(),id),recent.end());
    recent.insert(recent.begin(),id);
    if (recent.size() > most_recent) recent.pop_back();
    keep_marks();
}

// One line each: the size of the cards, then favourites and recent ones, by the key of the asset.
void Studio::use_marks(fs::path file) {
    marks = std::move(file);
    std::ifstream in(marks);
    for (string line; std::getline(in,line);) {
        if (line.size() < 3 || line[1] != ' ') continue;
        const auto value = line.substr(2);
        if (line[0] == '*') favourites.insert(value);
        else if (line[0] == '-' && recent.size() < most_recent) recent.push_back(value);
        else if (line[0] == '#' && value[0] >= '0' && value[0] <= '4') card_size = value[0]-'0';
    }
}

void Studio::keep_marks() const {
    if (marks.empty()) return;
    std::ofstream out(marks,std::ios::trunc);
    out << "# " << card_size << '\n';
    for (auto& id : favourites) out << "* " << id << '\n';
    for (auto& id : recent) out << "- " << id << '\n';
}

bool Studio::marked(const string& id) const {
    if (shelf == "chapter") {
        const auto& c = doc.current();
        if (std::any_of(c.props.begin(),c.props.end(),[&](auto& p) { return p.model == id; })) return true;
        return std::any_of(c.units.begin(),c.units.end(),[&](auto& u) {
            const int i = find_id(doc.project.characters,u.character);
            if (u.character == id) return true;
            if (i < 0) return false;
            const auto& who = doc.project.characters[size_t(i)];
            const int role = find_id(doc.project.classes,who.class_id);
            return who.base == id || (role >= 0 && doc.project.classes[size_t(role)].base == id);
        });
    }
    return shelf.empty() || (shelf == "favourites" ? favourites.count(id) != 0
                                                   : std::find(recent.begin(),recent.end(),id) != recent.end());
}

// The row above the cards: which of them, and how large.
void Studio::shelf_controls() {
    combo("shelf",shelf,{{"","All"},{"favourites","Favourites"},{"recent","Recent"},{"chapter","In this chapter"}},(space()-GetStyle().ItemSpacing.x)/2);
    SameLine();
    size_control();
}

void Studio::size_control() {
    static const char* const names[] = {"List","Small","Medium","Large","Very large"};
    SetNextItemWidth(-1);
    if (SliderInt("##card size",&card_size,0,int(std::size(card_sizes))-1,names[std::clamp(card_size,0,4)],ImGuiSliderFlags_NoInput))
        keep_marks();
    tip("Size of the pictures");
}

// The cards, and what is done with them: a click returns the ID, a drag carries it as `kind`.
string Studio::cards(const char* kind, const std::vector<Card>& all, const string& chosen, const string& nothing) {
    if (all.empty()) {
        wrap(nothing,faint);
        return {};
    }
    string clicked, toggled;
    BeginChild("cards");
    const float gap = 6, whole = space(), wish = card_sizes[std::clamp(card_size,0,4)];
    const bool list = wish == 0;
    const int across = list ? 1 : std::max(1,int((whole+gap)/(wish+gap)));
    const float width = std::floor((whole-gap*(across-1))/across), picture = width-8;
    const float height = list ? 44 : picture+50;
    PushStyleVar(ImGuiStyleVar_ItemSpacing,{gap,gap});
    ImGuiListClipper clipper;
    clipper.Begin((int(all.size())+across-1)/across,height+gap);
    while (clipper.Step())
        for (int i = clipper.DisplayStart*across; i < std::min(clipper.DisplayEnd*across,int(all.size())); ++i) {
            const auto& e = all[size_t(i)];
            if (i%across) SameLine();
            PushID(e.id.c_str());
            const auto top = GetCursorScreenPos();
            const bool hit = InvisibleButton("card",{width,height},ImGuiButtonFlags_EnableNav);
            const bool over = IsItemHovered(), active = e.id == chosen, usable = e.why.empty();
            if (over && IsMouseClicked(ImGuiMouseButton_Right)) toggled = e.id;
            else if (hit && usable) clicked = e.id;
            if (usable && BeginDragDropSource()) {
                SetDragDropPayload(kind,e.id.c_str(),e.id.size()+1);
                TextUnformatted(e.name.c_str());
                EndDragDropSource();
            }
            if (over && IsItemHovered(ImGuiHoveredFlags_DelayShort) && BeginTooltip()) {
                // The model turns while the pointer rests on its card.
                if (!list && gallery.turn(e.look,float(std::fmod(GetTime()*60,360)))) {
                    constexpr float edge = .5f/Gallery::page_size, far = float(Gallery::large)/Gallery::page_size-edge;
                    Image(ImTextureID(gallery.texture(0)),{Gallery::large,Gallery::large},{edge,edge},{far,far});
                }
                PushTextWrapPos(300);
                TextUnformatted(e.name.c_str());
                PushStyleColor(ImGuiCol_Text,muted);
                TextUnformatted(e.about.c_str());
                PopStyleColor();
                if (!usable) TextColored(ColorConvertU32ToFloat4(gold),"%s",e.why.c_str());
                TextDisabled("%s",favourites.count(e.id) ? "Right-click: not a favourite" : "Right-click: favourite");
                PopTextWrapPos();
                EndTooltip();
            }
            auto* d = GetWindowDrawList();
            const auto end = top+ImVec2(width,height);
            const Color ink_name = usable ? active ? mint : text : faint;
            if (!list || active || over) d->AddRectFilled(top,end,active ? pine : over ? hover : raised,6);
            if (active) d->AddRect(top,end,mint,6);
            if (list) {
                label(top+ImVec2(8,5),e.name,ink_name,bold,width-30);
                label(top+ImVec2(8,24),e.detail,muted,small,width-14);
            } else {
                const auto at = top+ImVec2(4,4), to = at+ImVec2(picture,picture);
                const auto shown = gallery.look(e.look);
                if (shown.state == Gallery::Ready) {
                    // Half a texel inside, or the neighbour in the page shows at the edge.
                    constexpr float page = Gallery::page_size, cell = Gallery::size;
                    const ImVec2 from{(shown.column*cell+.5f)/page,(shown.row*cell+.5f)/page};
                    d->AddImage(ImTextureID(gallery.texture(shown.page)),at,to,from,from+ImVec2(1,1)*((cell-1)/page),
                                usable ? IM_COL32_WHITE : IM_COL32(255,255,255,90));
                } else if (shown.state == Gallery::Missing)
                    icon(e.symbol,(at+to)*.5f,faint,std::min(34.f,picture*.4f));
                // The name in the middle, or its start when it is too long.
                auto line = [&](const string& value, float y, Color color, ImFont* font) {
                    const float w = font->CalcTextSizeA(font->FontSize,10000,0,value.c_str()).x;
                    label({top.x+std::max(5.f,(width-w)/2),y},value,color,font,width-10);
                };
                // On two lines when it takes them, cut at a space.
                auto cut = string::npos;
                if (small->CalcTextSizeA(small->FontSize,10000,0,e.name.c_str()).x > width-10)
                    for (auto at = e.name.find(' '); at != string::npos; at = e.name.find(' ',at+1))
                        if (cut == string::npos || small->CalcTextSizeA(small->FontSize,10000,0,e.name.c_str(),
                                                                        e.name.c_str()+at).x <= width-10) cut = at;
                line(e.name.substr(0,cut),end.y-(cut == string::npos ? 40 : 46),ink_name,small);
                if (cut != string::npos) line(e.name.substr(cut+1),end.y-32,ink_name,small);
                line(e.detail,end.y-18,muted,small);
            }
            if (favourites.count(e.id)) d->AddCircleFilled({end.x-9,top.y+9},4,gold);
            PopID();
        }
    PopStyleVar();
    EndChild();
    if (!toggled.empty()) {
        if (!favourites.erase(toggled)) favourites.insert(toggled);
        keep_marks();
    }
    return clicked;
}

void Studio::take_disc() {
    if (preview.files != catalog_from) {
        catalog_from = preview.files;
        catalog = {};
        pieces.clear();
        catalog_error.clear();
        pieces_error.clear();
        if (!catalog_from.empty()) {
            const auto disc = rd::disc_folder(catalog_from);
            catalog_error = rd::read_catalog(disc,catalog);
            rd::learn(disc,doc.project); // the others come from the gallery's thread
        }
        gallery.open(catalog_from);
        doc.recheck();
    }
    if (gallery.take_pieces(pieces,pieces_error)) {
        rd::learn(pieces);
        doc.recheck();
    }
}

// Scenery to choose: all models of the disc, or our presets without one.
void Studio::scenery_palette() {
    if (pieces.empty()) {
        std::vector<Card> list;
        for (auto& s : rd::sceneries)
            list.push_back({s.key,s.label,to_string(s.width)+" × "+to_string(s.depth),s.model,
                            {Gallery::Subject::Scenery,s.map,s.model},Icon::Terrain});
        if (catalog_from.empty()) {
            wrap("Choose your RFEE01 folder to see the models and all others of the disc.",gold);
            if (button("scenery disc","Choose RFEE01 folder",Icon::File,-1)) requested = Picker::Disc;
        } else if (!pieces_error.empty()) wrap(pieces_error,gold);
        if (auto id = cards("scenery",list,piece.model,""); !id.empty()) choose(id);
        return;
    }
    SetNextItemWidth(-1);
    InputTextWithHint("##find scenery","Search by name or model",&scenery_search);
    const float half = (space()-GetStyle().ItemSpacing.x)/2;
    combo("family",scenery_family,families,half);
    SameLine();
    combo("order",scenery_order,{{"","By name"},{"size","By size"},{"height","By height"},{"uses","Most used"},{"map","By map"}},half);
    combo("space",scenery_rule,{{"","Any size and rule"},{"tile","One tile"},{"small","Up to 2 × 2"},{"large","Larger"},
                                {"closed","Closed on foot"},{"open","Can be crossed"},{"moving","Animated"},
                                {"no","Cannot be placed"}});
    shelf_controls();

    std::vector<const rd::Piece*> list;
    for (auto& p : pieces) {
        const int most = std::max(p.width,p.depth);
        const bool rule = scenery_rule.empty() ? p.why.empty() : scenery_rule == "no" ? !p.why.empty()
            : p.why.empty() && (scenery_rule == "tile" ? most == 1 : scenery_rule == "small" ? most <= 2
            : scenery_rule == "large" ? most > 2 : scenery_rule == "closed" ? p.closed()
            : scenery_rule == "open" ? !p.closed() : p.animated());
        // The families of the combo follow rd::Family after "all".
        if (rule && (scenery_family.empty() || families[1+size_t(p.family)].id == scenery_family) && marked(p.key) &&
            matches(scenery_search,p.label+" "+p.key+" "+p.model)) list.push_back(&p);
    }
    auto by = [&](auto value) { std::stable_sort(list.begin(),list.end(),[&](auto* a, auto* b) { return value(*a) < value(*b); }); };
    if (scenery_order == "size") by([](auto& p) { return p.width*p.depth; });
    else if (scenery_order == "height") by([](auto& p) { return p.top; });
    else if (scenery_order == "uses") by([](auto& p) { return -p.uses; });
    else if (scenery_order == "map") by([](auto& p) { return p.map; });
    else if (shelf == "recent") by([&](auto& p) { return std::find(recent.begin(),recent.end(),p.key)-recent.begin(); });
    caption(to_string(list.size())+" of "+to_string(pieces.size()),faint,small);

    std::vector<Card> shown;
    for (auto* p : list) {
        const auto tiles = to_string(p->width)+" × "+to_string(p->depth);
        char tall[16];
        std::snprintf(tall,sizeof tall,"%.1f",p->top/100.);
        shown.push_back({p->key,p->label,tiles,
                         tiles+" tiles, "+tall+" tiles high\n"+(p->deck ? "Units walk on it" : p->closed() ? "Nobody on foot enters" : "Units can cross it")+
                         (p->animated() ? "\nAnimated" : "")+"\nOn the disc "+to_string(p->uses)+" times, first in "+p->map+"\n"+p->model,
                         {Gallery::Subject::Scenery,p->map,p->model},Icon::Terrain,p->why});
    }
    if (auto id = cards("scenery",shown,piece.model,"Nothing matches."); !id.empty()) choose(id);
}
} // namespace fe10::editor
