// Music of chapters: what the disc holds, and WAV files of the project as streams. Formats: docs/formats/sound.md.
#pragma once

#include "build.hpp"

namespace fe10::editor::rd {

// A stream of Sound/strm/ from a WAV file: PCM of 16 or 24 bits, mono or stereo. It repeats from the loop of the file's
// `smpl` chunk, from the start without one. Returns what is wrong with the file, or nothing.
string wav_stream(const Bytes& wav, Bytes& out);

// Gives each chapter with `music` its theme: Sound/sound_data_en.cms, and a stream for each file of the project.
string add_music(const Project& project, const std::vector<Slot>& slots, const Disc& disc, const Disc& art, Files& out);

// The pieces of the Sound Room, in its order: BGM_* and title. `names` are the texts of Mess/e_common.m. Empty when the
// disc cannot be read.
std::vector<Record> pieces(const Disc& disc, const std::map<string, string>& names);

} // namespace fe10::editor::rd
