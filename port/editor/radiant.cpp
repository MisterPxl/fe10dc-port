#include "radiant.hpp"
#include "document.hpp"

#include <algorithm>
#include <string_view>

namespace fe10::editor::rd {
namespace {
struct Model {
    const char* key;
    const char* pid;
    const char* jid;
    const char* equipment;
    const char* person_label;
    const char* job_label;
};

constexpr Model models[]{
    {"myrmidon", "PID_TUT_SW_B", "JID_BLADE", "IID_IRONSWORD", "MPID_TUT_1", "MJID_BLADE"},
    {"bandit", "PID_GOON", "JID_BANDIT", "IID_BRONZEAXE", "MPID_SCOUNDREL", "MJID_BANDIT"},
};

// Text is data, never an escape into the message interpreter. The US font
// supports ASCII. Fold common smart punctuation but refuse markup and controls.
bool plain(string& s, bool multiline) {
    for (const auto& pair : {std::pair{"’", "'"}, {"‘", "'"}, {"“", "\""}, {"”", "\""},
                             {"—", "-"}, {"–", "-"}, {"…", "..."}}) {
        size_t pos = 0;
        while ((pos = s.find(pair.first, pos)) != string::npos)
            s.replace(pos++, std::char_traits<char>::length(pair.first), pair.second);
    }
    for (unsigned char ch : s)
        if (!(multiline && ch == '\n') && (ch < 32 || ch > 126 || ch == '#' || ch == '|')) return false;
    return true;
}

std::vector<string> pages(string line) {
    std::vector<string> result;
    size_t pos = 0;
    while (pos < line.size()) {
        // RID_ダイアログ会話. Three short rows per native parchment window.
        string page = "\x04R\x83_\x83\x43\x83\x41\x83\x8d\x83\x4f\x89\xef\x98\x62|\x02sd";
        for (int row = 0; row < 3 && pos < line.size(); ++row) {
            if (row) page += '\n';
            auto end = std::min(line.find('\n', pos), line.size());
            if (end - pos > 29) {
                end = pos + 29;
                auto space = line.rfind(' ', end);
                if (space != string::npos && space > pos) end = space;
            }
            page.append(line, pos, end - pos);
            pos = end;
            if (pos < line.size() && (line[pos] == ' ' || line[pos] == '\n')) ++pos;
        }
        result.push_back(page + "\x11");
    }
    return result;
}
} // namespace

string plan(const Project& p, int index, Plan& out) {
    out = {};
    if (index < 0 || size_t(index) >= p.chapters.size()) return "Select a chapter.";
    const auto& c = p.chapters[index];
    if (!c.radiant || c.radiant->map != "bmap0101")
        return "Choose the bmap0101 scene in Chapter settings.";
    out.map = c.radiant->map;
    auto origin = c.radiant->origin;
    if (origin.x < 0 || origin.y < 0 || c.map.empty() ||
        size_t(origin.x) + c.map.front().size() > 32 || size_t(origin.y) + c.map.size() > 30)
        return "The chapter footprint must fit in the 32 x 30 scene. Check its origin.";
    auto absolute = [&](Tile pos) { return Tile{pos.x + origin.x, pos.y + origin.y}; };
    if (c.units.size() > 32) return "The RD preview supports up to 32 deployments.";
    int players = 0;
    std::map<string, string> owners;
    string item_id;
    for (const auto& u : c.units) {
        bool player = u.side == "player";
        if (!player && u.side != "enemy") return u.id + " needs a player or enemy side for RD.";
        players += player;
        if (!inside(c, u.position)) return u.id + " is outside the chapter.";
        auto person = find_id(p.characters, u.character);
        if (person < 0) return u.id + " needs a character.";
        const auto& who = p.characters[person];
        auto job = find_id(p.classes, who.class_id);
        if (job < 0) return who.name + " needs a class.";
        const auto& role = p.classes[job];
        const Model* model = nullptr;
        for (auto& m : models) if (role.radiant == m.key) model = &m;
        if (!model) return "Choose an RD preset for " + role.name + " in Classes.";
        auto& owner = owners[model->key];
        if (!owner.empty() && owner != who.id)
            return "Each RD preset has one name slot. Choose distinct presets for different characters.";
        owner = who.id;
        if (role.move < 1 || role.move > 15) return role.name + " needs 1 to 15 movement for this scene.";
        if (who.hp < 1 || who.hp > 60) return who.name + " needs 1 to 60 HP for this preset.";
        out.common[model->person_label] = who.name;
        out.common[model->job_label] = role.name;
        Deployment d{u.id, model->pid, model->jid, absolute(u.position), player, who.hp,
                     role.move, {model->equipment}, {}};
        if (u.items.size() > 6) return u.id + " needs one free slot for the preset's equipment.";
        for (const auto& id : u.items) {
            auto slot = find_id(p.items, id);
            if (slot < 0 || p.items[slot].radiant != "herb") return "Choose an RD preset for " + id + " in Items.";
            const auto& item = p.items[slot];
            if (!item_id.empty() && item_id != id) return "Only one Herb item definition fits this RD preset.";
            item_id = id;
            if (item.uses < 1 || item.uses > 255) return item.name + " needs 1 to 255 uses.";
            out.common["MIID_HERB"] = item.name;
            d.inventory.push_back("IID_HERB");
            d.uses.push_back(item.uses);
        }
        out.units.push_back(std::move(d));
    }
    if (players != 1) return "Deploy one player unit for the RD preview.";
    if (c.reach) {
        if (!inside(c, c.reach->target)) return "The objective is outside the chapter.";
        auto t = absolute(c.reach->target);
        out.goal = t;
        // MW_全滅, the objective text used by the prologue HUD.
        out.common["MW_\x91S\x96\xc5"] = "Reach " + std::to_string(t.x) + "," + std::to_string(t.y);
    }
    for (auto& entry : out.common)
        if (entry.second.size() > 18 || !plain(entry.second, false))
            return "Use up to 18 plain ASCII characters per RD name, excluding # and |.";
    for (const auto& e : c.events) {
        auto speaker = find_id(p.characters, e.speaker);
        if (speaker < 0) return "Choose a dialogue speaker.";
        auto text = p.characters[speaker].name + ": " + e.text;
        if (text.size() > 4096 || !plain(text, true))
            return "RD dialogue needs plain English text without controls, # or | (up to 4096 bytes).";
        for (auto& page : pages(text)) {
            if (out.dialogue.size() >= 64) return "The RD preview can show up to 64 dialogue pages.";
            auto label = "MS_STUDIO_" + std::to_string(out.dialogue.size());
            out.cues[e.trigger].push_back(label);
            out.dialogue.emplace(std::move(label), std::move(page));
        }
    }
    return {};
}
} // namespace fe10::editor::rd
