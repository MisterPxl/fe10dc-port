// The launcher preview and its tests link gamesetup.cpp without the game's disc
// reader (rvl-extra/disc_image.cpp). They import an image with dtk and never play from it.
#include "fe10/disc_image.h"

std::string fe10_disc_check(const std::string&) {
    return "This program does not play from a disc image. Import it with the launcher.";
}
