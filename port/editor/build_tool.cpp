// fe10_campaign_build CAMPAIGN DISC_FILES NEW_FOLDER: writes the files that the game process makes in
// memory, for checks (tools/port/script_checks/campaign/). They mix in data of the player's disc: this
// folder is not a package and must never be shared.
#include "pack.hpp"

#include <cstdio>
#include <fstream>

namespace fs = std::filesystem;
using namespace fe10::editor::rd;

static int run(const fs::path& campaign, const fs::path& disc, const fs::path& out) {
    auto fail = [](const std::string& why) {
        std::fprintf(stderr, "%s\n", why.c_str());
        return 1;
    };
    std::error_code ec;
    if (fs::exists(out, ec)) return fail("The output folder exists. Choose a new one.");
    std::string error;
    auto project = fe10::campaign::load(campaign, error);
    if (!project) return fail(error);
    const auto read = disc_folder(disc), art = disc_folder(campaign / "art");
    Built built, again;
    if (auto why = build(*project, read, art, built); !why.empty()) return fail(why);
    if (!build(*project, read, art, again).empty() || built.files != again.files) return fail("Two builds differ.");
    for (auto& [name, bytes] : built.files) {
        const auto path = out / "files" / fs::u8path(name);
        fs::create_directories(path.parent_path(), ec);
        std::ofstream file(path, std::ios::binary);
        file.write(reinterpret_cast<const char*>(bytes.data()), std::streamsize(bytes.size()));
        if (!file.flush()) return fail("Cannot write " + name);
        std::printf("%9zu  %s\n", bytes.size(), name.c_str());
    }
    for (auto& use : built.effects) std::printf("effect     %s like %s\n", use.item.c_str(), use.effect.c_str());
    std::puts("This folder holds data of your own disc. Do not share it.");
    return 0;
}

#ifdef _WIN32
int wmain(int argc, wchar_t** argv) {
#else
int main(int argc, char** argv) {
#endif
    if (argc != 4) {
        std::fprintf(stderr, "Usage: fe10_campaign_build CAMPAIGN DISC_FILES NEW_FOLDER\n");
        return 2;
    }
    return run(argv[1], argv[2], argv[3]);
}
