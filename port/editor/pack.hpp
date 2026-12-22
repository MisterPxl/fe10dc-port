// Checks a package against the author's own disc before it is written. See docs/formats/campaign.md.
#pragma once

#include "build.hpp"
#include "package.hpp"

namespace fe10::editor::rd {

// A disc folder (orig/RFEE01/files) as the builder reads it.
Disc disc_folder(const std::filesystem::path& files);
// The pictures of a package, for the builder. The package must outlive it.
Disc art_of(const fe10::campaign::Package& package);

// An error when an overlay is a file of the disc, or a changed copy of the disc file it replaces: one that
// still shares 64 bytes in a row with it, packed or not. Nothing here can tell where a picture comes from.
string copied_from_disc(const fe10::campaign::Package& package, const std::filesystem::path& disc_files);

// All checks: the campaign builds with this disc, no overlay takes the place of a file the builder makes,
// and no overlay is a copy.
string check_package(const fe10::campaign::Package& package, const std::filesystem::path& disc_files);

} // namespace fe10::editor::rd
