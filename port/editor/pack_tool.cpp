// fe10_campaign_pack CAMPAIGN DISC_FILES OUT: checks a format 2 project against the author's own disc, then
// writes the package to share, a .zip or a new folder. The package holds no data of the disc.
#include "pack.hpp"

#include <cstdio>

#ifdef _WIN32
int wmain(int argc, wchar_t** argv) {
#else
int main(int argc, char** argv) {
#endif
    if (argc != 4) {
        std::fprintf(stderr, "Usage: fe10_campaign_pack CAMPAIGN DISC_FILES NEW_FOLDER_OR_ZIP\n");
        return 2;
    }
    std::string error;
    auto package = fe10::campaign::pack(argv[1], error);
    if (package) error = fe10::editor::rd::check_package(*package, argv[2]);
    if (error.empty()) error = fe10::campaign::write_package(*package, argv[3]);
    if (!error.empty()) {
        std::fprintf(stderr, "%s\n", error.c_str());
        return 1;
    }
    for (auto& [name, bytes] : package->files) std::printf("%9zu  %s\n", bytes.size(), name.c_str());
    std::printf("Package %s, revision %d.\ncontent %s\n", package->project.id.c_str(), package->project.revision,
                package->content.c_str());
    return 0;
}
