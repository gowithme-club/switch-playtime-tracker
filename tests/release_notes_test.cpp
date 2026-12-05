// What the update offer lists from CHANGELOG.md: which releases, in which
// order, and each item as plain text. Also the repository's own CHANGELOG.md,
// which every installer already on a card reads at a newer release's tag.
//
//   make test

#include <stdio.h>

#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "release_notes.hpp"
#include "versions.hpp"

using namespace app;

static int failures = 0;
static int checks = 0;

#define CHECK(cond, ...)                           \
    do {                                           \
        checks++;                                  \
        if (!(cond)) {                             \
            fprintf(stderr, "FAIL: " __VA_ARGS__); \
            fputc('\n', stderr);                   \
            failures++;                            \
        }                                          \
    } while (0)

static std::string versions(const std::vector<ReleaseNotes>& releases) {
    std::string out;
    for (const ReleaseNotes& release : releases) out += (out.empty() ? "" : " ") + release.version;
    return out;
}

static const char* kChangelog =
    "# Changelog\n"
    "\n"
    "What changed for a player in each version.\n"
    "\n"
    "## 1.7.0\n"
    "\n"
    "- The `switch` folder keeps one copy of the app.\n"
    "- A **bold** claim with a [link](https://example.com/x) in it, wrapped\n"
    "  onto a second line\n"
    "  and a third.\n"
    "\n"
    "### Fixed\n"
    "\n"
    "- Brackets that are no link stay: a[0], [sic].\n"
    "\n"
    "## Unreleased notes\n"
    "\n"
    "- Not a release.\n"
    "\n"
    "## 1.6.0\n"
    "\n"
    "* A star item.\n"
    "\n"
    "## 1.5.10\n"
    "\n"
    "Prose under a release, no items.\n"
    "\n"
    "## 1.5.2\n"
    "\r\n"
    "- Windows line ends.\r\n"
    "\n"
    "## 1.6.0\n"
    "\n"
    "- A second 1.6.0 section, ignored.\n"
    "\n"
    "## 1.5.0\n"
    "\n"
    "- The version installed.\n";

static void ranges() {
    std::vector<ReleaseNotes> got = changesSince(kChangelog, "1.5.0", "1.7.0");
    CHECK(versions(got) == "1.7.0 1.6.0 1.5.2", "1.5.0 -> 1.7.0 lists %s", versions(got).c_str());

    got = changesSince(kChangelog, "1.5.0", "1.6.0");
    CHECK(versions(got) == "1.6.0 1.5.2", "1.5.0 -> 1.6.0 lists %s", versions(got).c_str());

    got = changesSince(kChangelog, "1.6.0", "1.7.0");
    CHECK(versions(got) == "1.7.0", "1.6.0 -> 1.7.0 lists %s", versions(got).c_str());

    got = changesSince(kChangelog, "1.7.0", "1.7.0");
    CHECK(got.empty(), "the same version lists %s", versions(got).c_str());

    got = changesSince(kChangelog, "1.7.0", "1.6.0");
    CHECK(got.empty(), "an older version lists %s", versions(got).c_str());

    got = changesSince(kChangelog, "1.5.0", "1.9.0");
    CHECK(versions(got) == "1.7.0 1.6.0 1.5.2", "a release missing from the file lists %s", versions(got).c_str());

    got = changesSince("", "1.5.0", "1.7.0");
    CHECK(got.empty(), "an empty file lists %s", versions(got).c_str());

    got = changesSince("<html>Not Found</html>", "1.5.0", "1.7.0");
    CHECK(got.empty(), "a page that is not the changelog lists %s", versions(got).c_str());
}

static void items() {
    const std::vector<ReleaseNotes> got = changesSince(kChangelog, "1.5.0", "1.7.0");
    if (got.size() != 3) return;

    CHECK(got[0].items.size() == 3, "1.7.0 has %zu items", got[0].items.size());
    if (got[0].items.size() == 3) {
        CHECK(got[0].items[0] == "The switch folder keeps one copy of the app.", "code marks not removed: %s",
              got[0].items[0].c_str());
        CHECK(got[0].items[1] == "A bold claim with a link in it, wrapped onto a second line and a third.",
              "wrapped item reads: %s", got[0].items[1].c_str());
        CHECK(got[0].items[2] == "Brackets that are no link stay: a[0], [sic].",
              "an item under a subheading reads: %s", got[0].items[2].c_str());
    }

    CHECK(got[1].items.size() == 1 && got[1].items[0] == "A star item.", "the first 1.6.0 section wins");

    CHECK(got[2].items.size() == 1 && got[2].items[0] == "Windows line ends.", "1.5.2 reads: %s",
          got[2].items.empty() ? "(none)" : got[2].items[0].c_str());
}

// The file in the repository is what installers on cards read: every release
// in it parses, with items, and none is lost to the format.
static void repository() {
    std::ifstream file("CHANGELOG.md");
    CHECK(file.good(), "CHANGELOG.md opens (run from the repository root)");
    if (!file.good()) return;
    std::stringstream text;
    text << file.rdbuf();

    int headings = 0;
    std::string newest;
    std::istringstream lines(text.str());
    for (std::string line; std::getline(lines, line);) {
        // A heading other than the title and the releases would be passed over.
        CHECK(line.compare(0, 1, "#") != 0 || line == "# Changelog" || line.compare(0, 3, "## ") == 0,
              "CHANGELOG.md heading \"%s\" is not read", line.c_str());
        if (line.compare(0, 3, "## ") != 0) continue;
        const std::string version = line.substr(3);
        CHECK(isVersion(version), "CHANGELOG.md heading \"%s\" is a version", line.c_str());
        if (newest.empty() || compareVersions(version, newest) > 0) newest = version;
        headings++;
    }

    const std::vector<ReleaseNotes> got = changesSince(text.str(), "0.0.0", newest);
    CHECK((int)got.size() == headings, "CHANGELOG.md: %zu of %d releases read", got.size(), headings);
    for (const ReleaseNotes& release : got) {
        for (const std::string& item : release.items) {
            CHECK(item.find('`') == std::string::npos && item.find("**") == std::string::npos &&
                      item.find("](") == std::string::npos,
                  "%s item keeps Markdown: %s", release.version.c_str(), item.c_str());
        }
    }
}

int main() {
    ranges();
    items();
    repository();
    if (failures > 0) {
        fprintf(stderr, "release notes: %d of %d checks failed\n", failures, checks);
        return 1;
    }
    printf("release notes: %d checks OK\n", checks);
    return 0;
}
