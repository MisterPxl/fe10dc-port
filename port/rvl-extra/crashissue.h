/* crashissue.cpp: the prefilled GitHub issue of a crash report (docs/port/CRASH.md) */
#pragma once
#include <string>

/* The address of GitHub's "new issue" form with title and text filled in from
   REPORT_DIR/report.txt. Nothing is sent: the player reads, edits and submits it in the browser. */
std::string fe10_crash_issue_url(const char* reportDir);
