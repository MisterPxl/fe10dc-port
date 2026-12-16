#include "campaign.hpp"

#include <cstdio>
#include <string_view>

#ifdef _WIN32
int wmain(int argc, wchar_t** argv) {
    const auto first = argc > 1 ? std::wstring_view(argv[1]) : std::wstring_view{};
    const bool target = first == L"--fe10-limits";
    const bool option = first.substr(0, 2) == L"--";
#else
int main(int argc, char** argv) {
    const auto first = argc > 1 ? std::string_view(argv[1]) : std::string_view{};
    const bool target = first == "--fe10-limits";
    const bool option = first.substr(0, 2) == "--";
#endif
    if (target ? argc != 3 : option || argc != 2) {
        std::fprintf(stderr, "Usage: fe10_campaign_check [--fe10-limits] PROJECT_DIRECTORY\n");
        return 2;
    }
    std::string error;
    auto project = fe10::campaign::load(argv[argc - 1], error);
    if (!project) {
        std::fprintf(stderr, "%s\n", error.c_str());
        return 1;
    }
    std::printf("Valid campaign source for %s, revision %d. Chapters %zu, overlays %zu, modules %zu.\n",
                project->id.c_str(), project->revision, project->chapters.size(),
                project->overlays.size(), project->modules.size());
    if (target) {
        auto issues = fe10::campaign::fe10_limits(*project);
        for (const auto& issue : issues) std::fprintf(stderr, "FE10: %s\n", issue.c_str());
        if (!issues.empty()) return 1;
        std::puts("Within checked FE10 limits. Runtime support and playability are untested.");
    }
    return 0;
}
