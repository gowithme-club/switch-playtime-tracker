#pragma once

// Comparing "1.2.3" versions. Free of libnx, so the host tests use it too.

#include <string>

namespace app {

namespace versions_detail {

inline int parsePart(const std::string& value, size_t* index) {
    int number = 0;
    bool any = false;
    while (*index < value.size() && value[*index] >= '0' && value[*index] <= '9') {
        number = number * 10 + (value[*index] - '0');
        (*index)++;
        any = true;
    }
    if (*index < value.size() && value[*index] == '.') (*index)++;
    return any ? number : -1;
}

}  // namespace versions_detail

/// Compares "1.2.3" strings by number; a missing or malformed one sorts first.
inline int compareVersions(const std::string& a, const std::string& b) {
    size_t i = 0, j = 0;
    for (int part = 0; part < 3; part++) {
        int x = versions_detail::parsePart(a, &i), y = versions_detail::parsePart(b, &j);
        if (x != y) return x < y ? -1 : 1;
    }
    return 0;
}

}  // namespace app
