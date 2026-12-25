#ifndef FE10_UI_MOD_INSTALL_HPP
#define FE10_UI_MOD_INSTALL_HPP

#include <string>

namespace fe10::ui {

struct ModInstall {
    std::string error;    // empty on success
    std::string existing; // folder ID already installed, when that is why a plain install stopped
    bool replaced = false;
    bool campaign = false; // a campaign package, installed to <user dir>/campaigns/<id>/package
};

// Install a folder or ZIP containing one mod, or one campaign package (docs/formats/campaign.md). Without replace, an installed
// mod with the same folder ID is left alone and named in the result. With replace, the
// new package is copied and checked first, then swapped with the installed folder. If the
// swap fails, the installed folder is put back.
ModInstall installModPackage(const std::string& utf8Path, bool replace);

// A plain install. An empty result means success.
std::string installMod(const std::string& utf8Path);

} // namespace fe10::ui

#endif
