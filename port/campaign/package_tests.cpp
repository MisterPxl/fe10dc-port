// fe10_campaign_package_tests PROJECT OUT: packages a project without a disc and prints its hash.
// package_tests.py drives it. Authors use fe10_campaign_pack, which checks against a disc.
#include "package.hpp"

#include <cstdio>

using namespace fe10::campaign;

#ifdef _WIN32
int wmain(int argc, wchar_t** argv) {
#else
int main(int argc, char** argv) {
#endif
    if (argc == 1) { // the published test vectors, and one size on each side of the padding limits
        std::printf("%s\n%s\n", sha256("").c_str(), sha256("abc").c_str());
        for (size_t size : {55, 56, 63, 64, 119, 120, 1000})
            std::printf("%s\n", sha256(std::string(size, 'a')).c_str());
        return 0;
    }
    if (argc != 3) return 2;
    std::string error;
    auto package = pack(argv[1], error);
    if (package) error = write_package(*package, argv[2]);
    if (!error.empty()) {
        std::fprintf(stderr, "%s\n", error.c_str());
        return 1;
    }
    std::puts(package->content.c_str());
    return 0;
}
