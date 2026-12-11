#include "pairing.hpp"

#include <curl/curl.h>
#include <json-c/json.h>
#include <stdio.h>

#include "version.hpp"

namespace app {

namespace {

size_t collect(char* data, size_t size, size_t count, void* user) {
    std::string* body = static_cast<std::string*>(user);
    if (body->size() < 16 * 1024) body->append(data, size * count);
    return size * count;
}

HttpAnswer postJson(const std::string& url, json_object* payload) {
    return postText(url, json_object_to_json_string_ext(payload, JSON_C_TO_STRING_PLAIN), "", 12);
}

std::string field(json_object* root, const char* key) {
    json_object* value = NULL;
    if (root != NULL && json_object_object_get_ex(root, key, &value) && json_object_is_type(value, json_type_string)) {
        return json_object_get_string(value);
    }
    return "";
}

}  // namespace

HttpAnswer postText(const std::string& url, const std::string& body, const std::string& token, long timeoutSeconds) {
    HttpAnswer answer;
    CURL* curl = curl_easy_init();
    if (curl == NULL) {
        answer.curlCode = CURLE_FAILED_INIT;
        return answer;
    }
    curl_slist* headers = curl_slist_append(NULL, "Content-Type: application/json");
    // The version the pairing row records; the module sends the same one.
    headers = curl_slist_append(headers, "X-Client-Version: " INSTALLER_VERSION);
    // A large body goes at once, without asking the server first.
    headers = curl_slist_append(headers, "Expect:");
    const std::string authorization = "Authorization: Bearer " + token;
    if (!token.empty()) headers = curl_slist_append(headers, authorization.c_str());
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.data());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE_LARGE, (curl_off_t)body.size());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "switch-installer/" INSTALLER_VERSION);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 6L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, timeoutSeconds);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, collect);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &answer.body);
    answer.curlCode = curl_easy_perform(curl);
    if (answer.curlCode == CURLE_OK) curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &answer.status);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    return answer;
}

std::string describeFailure(const HttpAnswer& answer) {
    char text[32];
    if (answer.curlCode != 0) {
        snprintf(text, sizeof(text), "curl %d", answer.curlCode);
    } else {
        snprintf(text, sizeof(text), "HTTP %ld", answer.status);
    }
    return text;
}

PairingStart startPairing(const std::string& ingestUrl, const std::string& deviceName, const std::string& consoleId,
                          const std::string& profile) {
    json_object* payload = json_object_new_object();
    json_object_object_add(payload, "platform", json_object_new_string("switch"));
    if (!deviceName.empty()) json_object_object_add(payload, "device", json_object_new_string(deviceName.c_str()));
    if (!consoleId.empty()) json_object_object_add(payload, "consoleId", json_object_new_string(consoleId.c_str()));
    if (!profile.empty()) json_object_object_add(payload, "profile", json_object_new_string(profile.c_str()));

    PairingStart start;
    start.answer = postJson(ingestUrl + "/ingest/v1/pair", payload);
    json_object_put(payload);
    if (start.answer.status != 200) return start;

    json_object* root = json_tokener_parse(start.answer.body.c_str());
    start.code = field(root, "code");
    start.secret = field(root, "secret");
    json_object* interval = NULL;
    if (root != NULL && json_object_object_get_ex(root, "interval", &interval)) {
        int seconds = json_object_get_int(interval);
        if (seconds >= 2 && seconds <= 60) start.intervalSeconds = seconds;
    }
    if (root != NULL) json_object_put(root);
    if (start.secret.empty()) start.code.clear();
    return start;
}

PollResult pollPairing(const std::string& ingestUrl, const std::string& secret) {
    json_object* payload = json_object_new_object();
    json_object_object_add(payload, "secret", json_object_new_string(secret.c_str()));
    HttpAnswer answer = postJson(ingestUrl + "/ingest/v1/pair/poll", payload);
    json_object_put(payload);

    if (answer.status == 410 || answer.status == 404) return PollResult::Expired;
    if (answer.status != 200) return PollResult::Unreachable;
    json_object* root = json_tokener_parse(answer.body.c_str());
    std::string status = field(root, "status");
    if (root != NULL) json_object_put(root);
    return status == "paired" ? PollResult::Paired : PollResult::Pending;
}

}  // namespace app
