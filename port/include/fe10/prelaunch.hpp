#pragma once

#include <functional>
#include <string>

namespace fe10::disc {
bool interactive();
int runSession(const std::string& executable, const std::string& files, const std::function<void()>& poll);
// An empty root with no error means the player has not selected a disc yet.
std::string installed(std::string& root);
// Validate an SDL path on a worker thread. On success, source and root are
// in the host filesystem encoding and can be saved on the main thread.
std::string prepare(std::string& source, bool folder, const std::string& exeDir, std::string& root,
                    const std::function<void()>& poll = {});
void save(const std::string& root, const std::string& source);
}

// Only a session entered through Play can return to this launcher.
extern "C" bool fe10_launcher_available();
extern "C" void fe10_launcher_request();
extern "C" bool fe10_launcher_requested();
inline constexpr int fe10_return_to_launcher = 42;

namespace fe10::ui {
// Run between Aurora initialization and the first game frame. Empty on quit.
std::string prelaunch(const std::string& exeDir, const std::string& executable = {});
}
