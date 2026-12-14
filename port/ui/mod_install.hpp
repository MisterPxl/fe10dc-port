#ifndef FE10_UI_MOD_INSTALL_HPP
#define FE10_UI_MOD_INSTALL_HPP

#include <string>

namespace fe10::ui {

// Install a folder or ZIP containing one mod.ini package. An empty result means success.
std::string installMod(const std::string& utf8Path);

} // namespace fe10::ui

#endif
