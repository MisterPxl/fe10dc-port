// Desktop fe10_host only. All entry points are inert outside an editor
// session. Keep the launcher, normal disc sessions and game code independent.
#pragma once
#include <cstdint>

namespace fe10::editor::host {
void mount(const char* files);
void frame(int number, bool drawn);
void event_end(const void* header, int result);
uint32_t buttons(int number);
bool active();
bool booting();
} // namespace fe10::editor::host
