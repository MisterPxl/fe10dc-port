#include "fe10/mods.h"
#include "fe10/prelaunch.hpp"
#include "launcher_runtime.hpp"

#include <RmlUi/Core.h>
#include <SDL3/SDL.h>

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string_view>
#include <thread>

namespace {
namespace fs = std::filesystem;
using namespace std::string_view_literals;

constexpr char oldReport[] = "2026-01-01_00-00-00_1";
constexpr char newReport[] = "2026-01-01_00-01-00_1";
constexpr char reportText[] = "Synthetic report from the current session.";
constexpr char logText[] = "Synthetic log from the failed session.";

enum Session { ReturnToLauncher, FailWithReport, FailWithoutReport, QuitGame, Done };

// RmlUi still builds and updates the actual document, with a renderer that needs no GPU.
class NoRenderer final : public Rml::RenderInterface {
    Rml::CompiledGeometryHandle CompileGeometry(Rml::Span<const Rml::Vertex>, Rml::Span<const int>) override {
        return 0;
    }
    void RenderGeometry(Rml::CompiledGeometryHandle, Rml::Vector2f, Rml::TextureHandle) override {}
    void ReleaseGeometry(Rml::CompiledGeometryHandle) override {}
    Rml::TextureHandle LoadTexture(Rml::Vector2i&, const Rml::String&) override { return 0; }
    Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte>, Rml::Vector2i) override { return 0; }
    void ReleaseTexture(Rml::TextureHandle) override {}
    void EnableScissorRegion(bool) override {}
    void SetScissorRegion(Rml::Rectanglei) override {}
};

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void write(const fs::path& path, std::string_view text) {
    std::ofstream file(path);
    file << text;
    file.close();
    require(static_cast<bool>(file), "Could not write the session fixture.");
}

std::string read(const fs::path& path) {
    std::ifstream file(path);
    return {std::istreambuf_iterator<char>(file), {}};
}

fs::path gameRoot(const fs::path& profile) { return profile / "empty game folder"; }

int runFakeGame(const char* files) {
    const fs::path profile(fe10_user_dir());
    require(fs::path(files).lexically_normal() == gameRoot(profile) / "files",
            "The launcher passed the wrong game directory.");
    int session = -1;
    std::ifstream(profile / "session-case") >> session;
    require(session >= ReturnToLauncher && session < Done, "Unknown child fixture.");
    auto log = read(profile / "session-history");
    log += std::to_string(session) + "\n";
    write(profile / "session-history", log);
    // Let the parent poll the hidden window even on hosts that spawn the child quickly.
    std::this_thread::sleep_for(std::chrono::milliseconds(175));

    switch (session) {
    case ReturnToLauncher:
        write(profile / "settings.ini", "[audio]\nvolume = 70\n");
        return fe10_return_to_launcher;
    case FailWithReport: {
        const auto report = profile / "crash_reports" / newReport;
        fs::create_directory(report);
        write(report / "report.txt", reportText);
        return 86;
    }
    case FailWithoutReport:
        write(profile / "last_run.log", logText);
        return 87;
    case QuitGame:
        return 0;
    default:
        throw std::runtime_error("Unhandled child fixture.");
    }
}

void runTest(SDL_Window& window, Rml::ElementDocument& document, const fs::path& profile,
             const fs::path& executable) {
    auto element = [&](const char* id) -> Rml::Element& {
        auto* node = document.GetElementById(id);
        require(node != nullptr, id);
        return *node;
    };
    auto visible = [&](const char* id) { return !element(id).IsClassSet("hidden"); };
    auto contains = [&](const char* id, const char* text) {
        return element(id).GetInnerRML().find(text) != Rml::String::npos;
    };
    auto windowIsShown = [&] { return !(SDL_GetWindowFlags(&window) & SDL_WINDOW_HIDDEN); };
    auto checkHome = [&] {
        require(visible("menu") && !visible("manager") && visible("play"), "Expected the launcher home screen.");
    };
    auto checkDiagnostics = [&] {
        require(!visible("menu") && visible("manager") && contains("manager-title", "Diagnostics"),
                "Expected the launcher Diagnostics screen.");
    };

    int step = 0;
    const AuroraEvent quit{.type = AURORA_EXIT};
    const fe10::ui::LauncherRuntime runtime{
        .window = &window,
        .installedDisc = [&](std::string& root) {
            root = gameRoot(profile).string();
            return std::string{};
        },
        .pollEvents = [&]() -> const AuroraEvent* {
            require(windowIsShown(), "The launcher window was not restored.");
            switch (step++) {
            case 0:
                checkHome();
                require(fe10_setting_int("audio.volume", -1) == 40, "Unexpected initial settings.");
                write(profile / "session-case", std::to_string(ReturnToLauncher));
                {
                    SDL_Event key{};
                    key.key.type = SDL_EVENT_KEY_DOWN;
                    key.key.scancode = SDL_SCANCODE_RETURN;
                    key.key.windowID = SDL_GetWindowID(&window);
                    key.key.down = true;
                    require(SDL_PushEvent(&key), "Could not queue the stale input fixture.");
                }
                element("play").Click();
                break;
            case 1:
                checkHome();
                require(!SDL_HasEvent(SDL_EVENT_KEY_DOWN), "Stale input survived the hidden session.");
                require(fe10_setting_int("audio.volume", -1) == 70, "Settings were not reloaded after return.");
                write(profile / "session-case", std::to_string(FailWithReport));
                element("play").Click();
                break;
            case 2:
                checkDiagnostics();
                require(contains("manager-notice", newReport) && contains("manager-content", reportText),
                        "The new report did not open after failure.");
                element("manager-back").Click();
                break;
            case 3:
                checkDiagnostics();
                require(contains("manager-content", oldReport) && contains("manager-content", newReport),
                        "Expected both reports in the history.");
                element("manager-back").Click();
                break;
            case 4:
                checkHome();
                write(profile / "session-case", std::to_string(FailWithoutReport));
                element("play").Click();
                break;
            case 5:
                checkDiagnostics();
                require(contains("manager-notice", "No new crash report was found") &&
                        contains("manager-content", newReport) && !contains("manager-content", reportText),
                        "A past report was opened for a failure without a new report.");
                element("diagnostics-log").Click();
                break;
            case 6:
                checkDiagnostics();
                require(contains("manager-content", logText), "The failed session's log was unavailable.");
                element("manager-back").Click();
                break;
            case 7:
                checkDiagnostics();
                element("manager-back").Click();
                break;
            case 8:
                checkHome();
                write(profile / "session-case", std::to_string(QuitGame));
                element("play").Click();
                break;
            default:
                return &quit;
            }
            return nullptr;
        },
        .present = [] {},
    };

    require(fe10::ui::runLauncher(document, runtime, executable.parent_path().string(), executable.string()).empty(),
            "The launcher returned a game directory instead of running the sessions.");
    require(step == 9 && !windowIsShown(), "A clean game exit should close the launcher.");
    require(read(profile / "session-history") == "0\n1\n2\n3\n", "Not all four game sessions ran.");
}

void launcherSessionTest(const fs::path& profile, const fs::path& executable) {
    fs::create_directories(profile / "crash_reports" / oldReport);
    fs::create_directories(gameRoot(profile) / "files");
    write(profile / "crash_reports" / oldReport / "report.txt", "Report from a prior session.");
    write(profile / "settings.ini", "[audio]\nvolume = 40\n");

#ifdef _WIN32
    require(_putenv_s("FE10_USER_DIR", profile.string().c_str()) == 0, "Could not set the fixture profile.");
#else
    require(setenv("FE10_USER_DIR", profile.c_str(), 1) == 0, "Could not set the fixture profile.");
#endif
    SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
    require(SDL_Init(SDL_INIT_VIDEO), SDL_GetError());
    auto* window = SDL_CreateWindow("Launcher session test", 760, 680, 0);
    require(window != nullptr, SDL_GetError());

    NoRenderer renderer;
    Rml::SetRenderInterface(&renderer);
    require(Rml::Initialise(), "Could not initialize RmlUi.");
    auto* context = Rml::CreateContext("launcher-test", {760, 680});
    require(context != nullptr, "Could not create the RmlUi context.");
    auto* document = fe10::ui::loadLauncherDocument(*context);
    require(document != nullptr, "Could not load the launcher document.");

    try {
        runTest(*window, *document, profile, executable);
    } catch (...) {
        Rml::Shutdown();
        SDL_DestroyWindow(window);
        SDL_Quit();
        throw;
    }
    Rml::Shutdown();
    SDL_DestroyWindow(window);
    SDL_Quit();
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 3 && argv[1] == "--fe10-game-session"sv) {
        try {
            return runFakeGame(argv[2]);
        } catch (const std::exception& e) {
            std::fprintf(stderr, "Fake game: %s\n", e.what());
            return 125;
        }
    }

    const auto profile = fs::temp_directory_path() /
        ("fe10-launcher-session-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    int status = 0;
    try {
        launcherSessionTest(profile, fs::absolute(argv[0]));
        std::puts("Launcher session return, crash with report, crash without report, and clean quit passed.");
    } catch (const std::exception& e) {
        std::fprintf(stderr, "Launcher session test: %s\n", e.what());
        status = 1;
    }
    std::error_code error;
    fs::remove_all(profile, error);
    return status;
}
