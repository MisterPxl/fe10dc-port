#pragma once

#include <functional>
#include <string>

namespace fe10::disc {
inline constexpr char gameSessionArgument[] = "--fe10-game-session";
inline constexpr char unmoddedSessionArgument[] = "--fe10-game-session-without-mods";
inline constexpr char campaignArgument[] = "--campaign"; // PACKAGE [FILES], port/editor/campaign_host.hpp
inline constexpr int campaignRefused = 3; // its exit code when the campaign cannot start
bool interactive();
int runSession(const std::string& executable, const std::string& files, const std::function<void()>& poll,
               bool withoutMods = false);
int runCampaign(const std::string& executable, const std::string& package, const std::string& files,
                const std::function<void()>& poll);
// An empty root with no error means the player has not selected a disc yet.
std::string installed(std::string& root);
int revision(const std::string& root);
// Revision of the disc the native tables were generated from, or -1 when unknown.
int buildRevision();
// installed() and prepare() refuse a disc whose revision differs from the build.
// With FE10_ALLOW_REVISION_MISMATCH=1 they accept it and this returns a warning.
std::string revisionNotice(const std::string& root);
// The originally selected image or folder, as UTF-8 for display.
std::string source();
std::string partialPath();
// Validate an SDL path on a worker thread. On success, source and root are
// in the host filesystem encoding and can be saved on the main thread.
std::string prepare(std::string& source, bool folder, const std::string& exeDir, std::string& root,
                    const std::function<void()>& poll = {});
// Stop the extraction started by prepare(). It then returns an error.
void cancelPrepare();
// On success, also removes the managed extraction this choice replaced.
std::string save(const std::string& root, const std::string& source);
void discardPrepared(const std::string& root, bool folder);
}

// Only a session entered through Play can return to this launcher.
extern "C" bool fe10_launcher_available();
extern "C" void fe10_launcher_request();
extern "C" bool fe10_launcher_requested();
inline constexpr int fe10_return_to_launcher = 42;

namespace fe10::ui {
// Run between Aurora initialization and the first game frame. Empty on quit.
std::string prelaunch(const std::string& exeDir, const std::string& executable = {}, bool bypassDirectLaunch = false);
}
