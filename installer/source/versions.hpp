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

/// Whether `value` is a version as releases are numbered, "1.5.0": three
/// numbers and nothing else, so it is safe in a file name.
inline bool isVersion(const std::string& value) {
    int parts = 0, digits = 0;
    for (char c : value) {
        if (c >= '0' && c <= '9') {
            if (++digits > 4) return false;
        } else if (c == '.' && digits > 0 && parts < 2) {
            parts++;
            digits = 0;
        } else {
            return false;
        }
    }
    return parts == 2 && digits > 0;
}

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
