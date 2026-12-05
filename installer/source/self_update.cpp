#include "self_update.hpp"

#include <curl/curl.h>
#include <json-c/json.h>
#include <stdio.h>
#include <string.h>
#include <switch.h>

#include "old_copies.hpp"
#include "release_notes.hpp"
#include "version.hpp"
#include "versions.hpp"

namespace app {

namespace {

constexpr const char* kLatestRelease =
    "https://api.github.com/repos/gowithme-club/switch-playtime-tracker/releases/latest";
// The changelog as a release's tag holds it, the tag after the last slash.
constexpr const char* kChangelogAt = "https://raw.githubusercontent.com/gowithme-club/switch-playtime-tracker/";

// The NRO header's magic, at this offset into the file.
constexpr size_t kMagicOffset = 0x10;
constexpr char kMagic[] = "NRO0";

size_t collect(char* data, size_t size, size_t count, void* user) {
    std::string* body = static_cast<std::string*>(user);
    // A release is a few kilobytes of JSON, its notes included, and the
    // changelog a few more.
    if (body->size() + size * count > 256 * 1024) return 0;
    body->append(data, size * count);
    return size * count;
}

// GitHub's certificates are not checked. The console checks them against the
// authorities its firmware trusts, a list that changes only with the
// firmware, and GitHub's files come from authorities an older firmware may
// not know: such a console would never update. The file is checked instead,
// against the size and SHA-256 its release gives and for the NRO header.
// Those come over the same unchecked connection, so they catch a download cut
// short or garbled, not a file swapped on the way.
void prepare(CURL* curl, const char* url) {
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "switch-installer/" INSTALLER_VERSION);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 5L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5L);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
}

bool isHex(const std::string& text) {
    for (char c : text) {
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false;
    }
    return true;
}

std::string lowercase(std::string text) {
    for (char& c : text) {
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
    }
    return text;
}

const char* stringField(json_object* object, const char* key) {
    json_object* field = NULL;
    if (!json_object_object_get_ex(object, key, &field) || !json_object_is_type(field, json_type_string)) return NULL;
    return json_object_get_string(field);
}

// GitHub's answer for the latest release (docs.github.com, "Get the latest
// release"): its tag, "v1.5.0", and its files.
bool readRelease(const std::string& body, const std::string& ownVersion, Release* release) {
    json_object* root = json_tokener_parse(body.c_str());
    if (root == NULL) return false;
    bool found = false;
    const char* tag = stringField(root, "tag_name");
    json_object* assets = NULL;
    std::string version = tag != NULL ? tag : "";
    if (!version.empty() && (version[0] == 'v' || version[0] == 'V')) version.erase(0, 1);
    if (isVersion(version) && compareVersions(version, ownVersion) > 0 &&
        json_object_object_get_ex(root, "assets", &assets) && json_object_is_type(assets, json_type_array)) {
        const std::string name = installerFileName(version);
        for (size_t i = 0; i < json_object_array_length(assets) && !found; i++) {
            json_object* asset = json_object_array_get_idx(assets, i);
            const char* assetName = stringField(asset, "name");
            const char* url = stringField(asset, "browser_download_url");
            json_object* size = NULL;
            if (assetName == NULL || name != assetName || url == NULL || strncmp(url, "https://", 8) != 0 ||
                !json_object_object_get_ex(asset, "size", &size) || !json_object_is_type(size, json_type_int)) {
                continue;
            }
            const long long bytes = json_object_get_int64(size);
            if (bytes <= (long long)(kMagicOffset + 4) || bytes > 64LL * 1024 * 1024) continue;
            release->version = version;
            release->tag = tag;
            release->url = url;
            release->size = bytes;
            release->sha256.clear();
            const char* digest = stringField(asset, "digest");
            if (digest != NULL && strncmp(digest, "sha256:", 7) == 0) {
                const std::string hex = lowercase(digest + 7);
                if (hex.size() == SHA256_HASH_SIZE * 2 && isHex(hex)) release->sha256 = hex;
            }
            found = true;
        }
    }
    json_object_put(root);
    return found;
}

struct Download {
    FILE* file = NULL;
    Sha256Context hash;
    long long expected = 0;
    long long written = 0;
    char head[kMagicOffset + 4] = {};
    const std::function<void(float)>* progress = NULL;
    u64 toldAtMs = 0;
};

u64 nowMs() { return armTicksToNs(armGetSystemTick()) / 1'000'000ULL; }

size_t store(char* data, size_t size, size_t count, void* user) {
    Download* download = static_cast<Download*>(user);
    const size_t length = size * count;
    // More than the release says it has: not its file.
    if (download->written + (long long)length > download->expected) return 0;
    if (fwrite(data, 1, length, download->file) != length) return 0;
    for (size_t i = 0; i < length && download->written + (long long)i < (long long)sizeof(download->head); i++) {
        download->head[download->written + i] = data[i];
    }
    sha256ContextUpdate(&download->hash, data, length);
    download->written += (long long)length;
    const u64 now = nowMs();
    if (now - download->toldAtMs >= 100 || download->written == download->expected) {
        download->toldAtMs = now;
        (*download->progress)((float)download->written / (float)download->expected);
    }
    return length;
}

// A small text file at `url` into `body`; false unless it came whole.
bool fetch(const std::string& url, const char* accept, std::string* body) {
    CURL* curl = curl_easy_init();
    if (curl == NULL) return false;
    curl_slist* headers = accept != NULL ? curl_slist_append(NULL, accept) : NULL;
    prepare(curl, url.c_str());
    if (headers != NULL) curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, collect);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, body);
    long status = 0;
    const CURLcode code = curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);
    return code == CURLE_OK && status == 200;
}

}  // namespace

bool findNewerRelease(const std::string& ownVersion, Release* release) {
    std::string body;
    if (!fetch(kLatestRelease, "Accept: application/vnd.github+json", &body) ||
        !readRelease(body, ownVersion, release)) {
        return false;
    }
    // What changed since this copy, from the changelog as the new release
    // holds it: one file covers every release skipped. The offer stands
    // without it.
    std::string changelog;
    release->notes.clear();
    if (fetch(kChangelogAt + release->tag + "/CHANGELOG.md", NULL, &changelog)) {
        release->notes = changesSince(changelog, ownVersion, release->version);
    }
    return true;
}

std::string downloadRelease(const Release& release, const std::string& folder,
                            const std::function<void(float)>& progress) {
    if (folder.empty()) return "";
    const std::string path = folder + (folder.back() == '/' ? "" : "/") + installerFileName(release.version);
    // Under another extension until it is whole, so that the homebrew menu
    // never lists half a file and old_copies.hpp never takes one for a copy.
    const std::string part = path + ".part";
    CURL* curl = curl_easy_init();
    if (curl == NULL) return "";
    Download download;
    download.file = fopen(part.c_str(), "wb");
    if (download.file == NULL) {
        curl_easy_cleanup(curl);
        return "";
    }
    sha256ContextCreate(&download.hash);
    download.expected = release.size;
    download.progress = &progress;
    prepare(curl, release.url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, store);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &download);
    // A stalled connection gives up instead of holding the screen.
    curl_easy_setopt(curl, CURLOPT_LOW_SPEED_LIMIT, 512L);
    curl_easy_setopt(curl, CURLOPT_LOW_SPEED_TIME, 20L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 300L);
    long status = 0;
    const CURLcode code = curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
    curl_easy_cleanup(curl);
    const bool flushed = fclose(download.file) == 0;

    bool whole = flushed && code == CURLE_OK && status == 200 && download.written == release.size &&
                 memcmp(download.head + kMagicOffset, kMagic, 4) == 0;
    if (whole && !release.sha256.empty()) {
        unsigned char digest[SHA256_HASH_SIZE];
        sha256ContextGetHash(&download.hash, digest);
        char hex[SHA256_HASH_SIZE * 2 + 1];
        for (size_t i = 0; i < SHA256_HASH_SIZE; i++) snprintf(hex + i * 2, 3, "%02x", digest[i]);
        whole = release.sha256 == hex;
    }
    if (!whole) {
        remove(part.c_str());
        return "";
    }
    remove(path.c_str());
    if (rename(part.c_str(), path.c_str()) != 0) {
        remove(part.c_str());
        return "";
    }
    return path;
}

}  // namespace app
