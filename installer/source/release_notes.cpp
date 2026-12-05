#include "release_notes.hpp"

#include <string.h>

#include <algorithm>

#include "versions.hpp"

namespace app {

namespace {

bool startsWith(const std::string& text, const char* prefix) { return text.compare(0, strlen(prefix), prefix) == 0; }

std::string trimmed(const std::string& text) {
    size_t start = 0, end = text.size();
    while (start < end && (text[start] == ' ' || text[start] == '\t')) start++;
    while (end > start && (text[end - 1] == ' ' || text[end - 1] == '\t' || text[end - 1] == '\r')) end--;
    return text.substr(start, end - start);
}

// A link, "[text](url)", as its text; any other bracket stays.
std::string unlinked(const std::string& text) {
    std::string out;
    size_t i = 0;
    while (i < text.size()) {
        const size_t middle = text[i] == '[' ? text.find("](", i + 1) : std::string::npos;
        const size_t close = middle != std::string::npos ? text.find(')', middle + 2) : std::string::npos;
        if (close != std::string::npos && text.find('[', i + 1) > middle) {
            out += text.substr(i + 1, middle - i - 1);
            i = close + 1;
        } else {
            out += text[i++];
        }
    }
    return out;
}

// The item as it reads, without the marks Markdown sets it with: code and
// bold marks go, a link keeps its text.
std::string plain(const std::string& item) {
    const std::string text = unlinked(item);
    std::string out;
    for (size_t i = 0; i < text.size(); i++) {
        const char c = text[i];
        if (c == '`') continue;
        if (c == '*' && i + 1 < text.size() && text[i + 1] == '*') {
            i++;
            continue;
        }
        if (c == ' ' && !out.empty() && out.back() == ' ') continue;
        out += c;
    }
    return trimmed(out);
}

}  // namespace

std::vector<ReleaseNotes> changesSince(const std::string& changelog, const std::string& ownVersion,
                                       const std::string& newVersion) {
    std::vector<ReleaseNotes> releases;
    bool wanted = false;  // the section being read is one to list
    std::string item;
    auto finishItem = [&]() {
        const std::string text = plain(item);
        if (wanted && !text.empty()) releases.back().items.push_back(text);
        item.clear();
    };
    size_t start = 0;
    while (start <= changelog.size()) {
        size_t end = changelog.find('\n', start);
        if (end == std::string::npos) end = changelog.size();
        const std::string line = changelog.substr(start, end - start);
        start = end + 1;

        const std::string bare = trimmed(line);
        if (startsWith(line, "## ")) {
            finishItem();
            const std::string version = trimmed(line.substr(3));
            wanted = isVersion(version) && compareVersions(version, ownVersion) > 0 &&
                     compareVersions(version, newVersion) <= 0;
            for (const ReleaseNotes& seen : releases) wanted = wanted && seen.version != version;
            if (wanted) releases.push_back(ReleaseNotes{version, {}});
        } else if (startsWith(line, "- ") || startsWith(line, "* ")) {
            finishItem();
            item = line.substr(2);
        } else if (!bare.empty() && !item.empty() && (line[0] == ' ' || line[0] == '\t')) {
            item += " " + bare;
        } else {
            finishItem();
        }
    }
    finishItem();

    releases.erase(std::remove_if(releases.begin(), releases.end(),
                                  [](const ReleaseNotes& release) { return release.items.empty(); }),
                   releases.end());
    std::stable_sort(releases.begin(), releases.end(), [](const ReleaseNotes& a, const ReleaseNotes& b) {
        return compareVersions(a.version, b.version) > 0;
    });
    return releases;
}

}  // namespace app
