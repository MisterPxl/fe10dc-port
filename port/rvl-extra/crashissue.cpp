/* "Report on GitHub" of the crash alert (docs/port/CRASH.md).

   Runs in the alert process, never in the crash handler. Takes the useful parts of report.txt
   (what happened, build, system, game state, call chain, the newest log lines) and puts them into
   the address of GitHub's "new issue" form. An issue is public, so
     - a line is cut where a file path begins (paths hold user and folder names);
     - the user name and the computer name are replaced by "<user>" and "<computer>";
     - registers, the memory dump, the saves and settings.ini stay out. */
#include "crashissue.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <sys/utsname.h>
#include <unistd.h>
#ifdef __APPLE__
#include <sys/sysctl.h>
#endif
#endif

#ifndef FE10_BUILD_ID
#define FE10_BUILD_ID "unknown"
#endif

namespace {
const char* const kNewIssue = "https://github.com/Cenzo239/fe10dc-port/issues/new";
/* Windows opens addresses of up to 2,081 characters. Elsewhere GitHub is the limit (about 8,000),
   and a player who is not signed in gets there through a sign-in page that encodes the address
   once more. */
#ifdef _WIN32
constexpr size_t kMaxUrl = 2000;
#else
constexpr size_t kMaxUrl = 4500;
#endif

std::string encode(const std::string& s) {
    static const char hex[] = "0123456789ABCDEF";
    std::string o;
    for (unsigned char c : s) {
        if (isalnum(c) || strchr("-_.~", c)) o += (char)c;
        else if (c == ' ') o += '+';
        else { o += '%'; o += hex[c >> 4]; o += hex[c & 15]; }
    }
    return o;
}

bool startsWith(const std::string& s, const char* p) { return s.compare(0, strlen(p), p) == 0; }

/* where a file path begins in the line, or npos */
size_t pathStart(const std::string& s) {
    auto at = [&](size_t i) { return i < s.size() ? (unsigned char)s[i] : 0; };
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char prev = i ? (unsigned char)s[i - 1] : ' ';
        bool wordBefore = isalnum(prev) || strchr("/\\._-)", prev);
        if (s[i] == '/' && !wordBefore && at(i + 1) && !isspace(at(i + 1)) && at(i + 1) != '/') return i;   /* /Users/... */
        if (s[i] == '~' && (at(i + 1) == '/' || at(i + 1) == '\\')) return i;
        if (isalpha(at(i)) && !isalnum(prev) && at(i + 1) == ':' && (at(i + 2) == '\\' || at(i + 2) == '/') && at(i + 3) != '/')
            return i;                                                                                        /* C:\... */
        if (s[i] == '\\' && at(i + 1) == '\\') return i;                                                  /* \\server\... */
        for (const char* p : {"/Users/", "/home/", "/Volumes/", "/media/", "/mnt/", "\\Users\\"})          /* glued to a word */
            if (s.compare(i, strlen(p), p) == 0) return i;
    }
    return std::string::npos;
}

void maskWord(std::string& s, const std::string& word, const char* with) {
    if (word.size() < 3) return;
    auto same = [&](size_t i) {
        for (size_t k = 0; k < word.size(); k++)
            if (tolower((unsigned char)s[i + k]) != tolower((unsigned char)word[k])) return false;
        return true;
    };
    for (size_t i = 0; i + word.size() <= s.size(); i++) {
        size_t e = i + word.size();
        if ((i && isalnum((unsigned char)s[i - 1])) || (e < s.size() && isalnum((unsigned char)s[e])) || !same(i)) continue;
        s.replace(i, word.size(), with);
        i += strlen(with) - 1;
    }
}

struct Names { std::vector<std::string> user; std::string computer; };
Names names() {
    Names n;
    for (const char* v : {"USER", "LOGNAME", "USERNAME", "HOME", "USERPROFILE"})
        if (const char* e = getenv(v); e && *e) {
            std::string s = e;
            while (s.size() > 1 && (s.back() == '/' || s.back() == '\\')) s.pop_back();
            size_t p = s.find_last_of("/\\");
            n.user.push_back(p == std::string::npos ? s : s.substr(p + 1));
        }
#ifdef _WIN32
    if (const char* e = getenv("COMPUTERNAME")) n.computer = e;
#else
    char h[256] = "";
    if (gethostname(h, sizeof h - 1) == 0) n.computer = h;
    n.computer = n.computer.substr(0, n.computer.find('.'));
#endif
    return n;
}

/* one line as it may go public */
std::string clean(std::string s, const Names& n) {
    size_t p = pathStart(s);
    if (p != std::string::npos) s = s.substr(0, p) + "<path removed>";
    for (const std::string& u : n.user) maskWord(s, u, "<user>");
    maskWord(s, n.computer, "<computer>");
    for (char& c : s)
        if ((unsigned char)c >= 0x7F || (unsigned char)c < 0x20) c = c == '\t' ? ' ' : '?';
        else if (c == '`') c = '\'';   /* the text stands in ``` blocks */
    if (s.size() > 300) s = s.substr(0, 300) + "...";
    return s;
}

std::string systemName() {
    std::string s;
#if defined(_WIN32)
    struct { ULONG size, major, minor, build, platform; WCHAR csd[128]; } v = {};
    v.size = sizeof v;
    if (HMODULE nt = GetModuleHandleA("ntdll.dll"))
        if (auto f = (LONG(WINAPI*)(void*))(void*)GetProcAddress(nt, "RtlGetVersion")) f(&v);
    char b[80];
    snprintf(b, sizeof b, "Windows %lu.%lu build %lu", v.major, v.minor, v.build);
    s = b;
#elif defined(__APPLE__)
    char v[64] = "", m[64] = "";
    size_t n = sizeof v - 1;
    sysctlbyname("kern.osproductversion", v, &n, nullptr, 0);
    n = sizeof m - 1;
    sysctlbyname("hw.model", m, &n, nullptr, 0);
    s = std::string("macOS ") + v + ", " + m;
#else
    s = "Linux";
    if (FILE* f = fopen("/etc/os-release", "r")) {
        char b[256];
        while (fgets(b, sizeof b, f))
            if (!strncmp(b, "PRETTY_NAME=", 12)) {
                s = b + 12;
                while (!s.empty() && strchr("\"\r\n", s.back())) s.pop_back();
                if (!s.empty() && s[0] == '"') s.erase(0, 1);
            }
        fclose(f);
    }
    struct utsname u;
    if (uname(&u) == 0) s += std::string(", kernel ") + u.release;
    if (const char* d = getenv("XDG_CURRENT_DESKTOP"); d && *d) s += std::string(", ") + d;
#endif
    return s;
}

/* report.txt: lines before the first section, then sections "Title" + "-----" */
struct Section { std::string title; std::vector<std::string> lines; };
std::vector<Section> readReport(const char* dir) {
    std::vector<Section> out(1);
    FILE* f = fopen((std::string(dir) + "/report.txt").c_str(), "rb");
    if (!f) return out;
    std::string all;
    char b[4096];
    for (size_t n; (n = fread(b, 1, sizeof b, f)) > 0;) all.append(b, n);
    fclose(f);
    for (size_t p = 0; p < all.size();) {
        size_t e = all.find('\n', p);
        if (e == std::string::npos) e = all.size();
        std::string l = all.substr(p, e - p);
        p = e + 1;
        if (!l.empty() && l.back() == '\r') l.pop_back();
        auto& cur = out.back().lines;
        if (l.size() >= 5 && l.find_first_not_of('-') == std::string::npos && !cur.empty() && out.back().title != "Last log lines") {
            std::string t = cur.back();
            cur.pop_back();
            out.push_back({t, {}});
        } else if (!l.empty())
            cur.push_back(l);
    }
    return out;
}
}  // namespace

std::string fe10_crash_issue_url(const char* reportDir) {
    const Names who = names();
    const std::vector<Section> rep = readReport(reportDir);
    auto section = [&](const char* title) -> const std::vector<std::string>* {
        for (const Section& s : rep)
            if (!s.title.empty() && startsWith(s.title, title)) return &s.lines;
        return nullptr;
    };

    std::string title = "Crash";
    std::string facts = "Build:         " FE10_BUILD_ID "\nSystem:        " + clean(systemName(), who) + "\n";
    for (const std::string& l : rep[0].lines) {
        bool what = startsWith(l, "What happened:");
        if (!what && !startsWith(l, "Outcome:") && !startsWith(l, "Signal") && !startsWith(l, "Code site:") &&
            !startsWith(l, "Return addr:") && !startsWith(l, "PC:"))
            continue;
        std::string c = clean(l, who);
        facts += c + "\n";
        if (!what) continue;
        /* "What happened: a NULL pointer access (address 0x8) at fn_800A7528+0xac": without the brackets */
        std::string t;
        int depth = 0;
        for (char ch : c.substr(strlen("What happened:"))) {
            if (ch == '(') { depth++; if (!t.empty() && t.back() == ' ') t.pop_back(); }
            else if (ch == ')' && depth) depth--;
            else if (!depth) t += ch;
        }
        title += ":" + t.substr(0, 140);
    }
    if (auto* s = section("Game state"))
        for (const std::string& l : *s) facts += clean(l, who) + "\n";

    std::string head = "**What were you doing when it crashed? Does it happen again?**\n\n\n\n"
                       "**Crash report** (filled in by the game, file paths removed)\n```\n" + facts + "```\n";
    const std::string foot = "\nPlease do not attach `mem1.bin`: it holds game data.\n";
    std::string url = std::string(kNewIssue) + "?title=" + encode(title) + "&body=" + encode(head);
    const std::string footEnc = encode(foot);

    /* a ``` block with as many lines as fit below LIMIT; newest: the last lines instead of the first */
    auto block = [&](const char* name, const std::vector<std::string>* lines, size_t limit, bool newest) {
        if (!lines) return;
        std::string open = encode("\n**" + std::string(name) + "**\n```\n"), close = encode("```\n"), text;
        size_t used = url.size() + open.size() + close.size() + footEnc.size();
        for (size_t i = 0; i < lines->size(); i++) {
            std::string l = encode(clean((*lines)[newest ? lines->size() - 1 - i : i], who) + "\n");
            if (used + text.size() + l.size() > limit) break;
            text = newest ? l + text : text + l;
        }
        if (!text.empty()) url += open + text + close;
    };
    const std::vector<std::string>* chain = section("Call chain");
    if (!chain) chain = section("Handler backtrace");   /* Windows */
    block("Call chain", chain, url.size() + (kMaxUrl > url.size() ? (kMaxUrl - url.size()) * 6 / 10 : 0), false);
    if (const std::vector<std::string>* s = section("Last log lines")) {
        /* the crash handler's own output (backtrace, registers) is no news: only its first line and
           what came before it */
        std::vector<std::string> log = *s;
        for (size_t i = log.size(); i-- > 0;)
            if (startsWith(log[i], "fe10: signal ") || startsWith(log[i], "fe10: exception ")) { log.resize(i + 1); break; }
        block("Last log lines", &log, kMaxUrl, true);
    }
    return url + footEnc;
}
