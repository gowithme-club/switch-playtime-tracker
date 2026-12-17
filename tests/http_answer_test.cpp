// The module's reading of an HTTP answer, fed the way a socket hands it over:
// in pieces of any size.

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include <string>

#include "http_answer.hpp"

struct Collected : HttpBodyReader {
    std::string body;
    size_t limit = 1 << 20;
    bool take(const char* data, size_t length) override {
        if (body.size() + length > limit) return false;
        body.append(data, length);
        return true;
    }
};

struct Result {
    bool fed;
    bool complete;
    int status;
    int64_t date;
    std::string body;
};

// Feeds `answer` in pieces of `piece` bytes, then ends the connection.
static Result readAnswer(const std::string& answer, size_t piece, size_t limit = 1 << 20) {
    Collected collected;
    collected.limit = limit;
    HttpAnswerParser parser(&collected);
    bool fed = true;
    for (size_t at = 0; at < answer.size() && fed; at += piece) {
        const size_t length = answer.size() - at < piece ? answer.size() - at : piece;
        fed = parser.feed(answer.data() + at, length);
    }
    const bool complete = fed && (parser.complete() || parser.finish());
    return Result{fed, complete, parser.status(), parser.date(), collected.body};
}

static void expectEveryway(const std::string& answer, int status, const std::string& body) {
    for (size_t piece = 1; piece <= answer.size(); piece++) {
        const Result result = readAnswer(answer, piece);
        assert(result.fed && result.complete);
        assert(result.status == status);
        assert(result.body == body);
    }
}

int main() {
    int64_t date = 0;
    assert(parseHttpDate("Thu, 17 Dec 2026 16:02:11 GMT", &date) && date == 1797523331);
    assert(parseHttpDate("Thu, 01 Jan 1970 00:00:00 GMT", &date) && date == 0);
    assert(parseHttpDate("Thu, 29 Feb 2024 23:59:60 GMT", &date) && date == 1709251200);
    assert(parseHttpDate("Wed, 01 Mar 2000 00:00:00 GMT", &date) && date == 951868800);
    assert(!parseHttpDate("Thursday, 17-Dec-26 16:02:11 GMT", &date));
    assert(!parseHttpDate("Thu, 17 Dez 2026 16:02:11 GMT", &date));
    assert(!parseHttpDate("Thu, 17 Dec 2026 16:02:11 CET", &date));
    assert(!parseHttpDate("", &date));

    const std::string json = "{\"accepted\":2,\"sessionsWatermark\":\"2024-02-15T19:15:37.000Z\"}";

    // Straight from the server: a Content-Length.
    expectEveryway("HTTP/1.1 200 OK\r\n"
                   "Content-Type: application/json; charset=utf-8\r\n"
                   "Content-Length: " +
                       std::to_string(json.size()) +
                       "\r\n"
                       "Date: Thu, 17 Dec 2026 16:02:11 GMT\r\n"
                       "Connection: close\r\n"
                       "\r\n" +
                       json,
                   200, json);
    assert(readAnswer("HTTP/1.1 200 OK\r\nDate: Thu, 17 Dec 2026 16:02:11 GMT\r\nContent-Length: 2\r\n\r\n{}", 5).date ==
           1797523331);

    // Through a proxy: chunked, with a header longer than the parser keeps,
    // a chunk extension and a trailer.
    const std::string longHeader = "content-security-policy: " + std::string(600, 'x') + "\r\n";
    expectEveryway("HTTP/1.1 401 Unauthorized\r\n"
                   "Date: Thu, 17 Dec 2026 16:02:11 GMT\r\n"
                   "Content-Type: application/json; charset=utf-8\r\n"
                   "Transfer-Encoding: chunked\r\n" +
                       longHeader +
                       "Server: cloudflare\r\n"
                       "\r\n"
                       "a\r\n{\"accepted\r\n"
                       "3;ext=1\r\n\":2\r\n" +
                       [&] {
                           char size[16];
                           snprintf(size, sizeof(size), "%zx", json.size() - 13);
                           return std::string(size);
                       }() +
                       "\r\n" + json.substr(13) +
                       "\r\n"
                       "0\r\n"
                       "X-Trailer: 1\r\n"
                       "\r\n",
                   401, json);

    // No length at all: the body runs to the close.
    expectEveryway("HTTP/1.0 200 OK\r\n\r\n" + json, 200, json);

    // A body cut short is no answer.
    assert(!readAnswer("HTTP/1.1 200 OK\r\nContent-Length: 100\r\n\r\n" + json, 7).complete);
    assert(!readAnswer("HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n40\r\n" + json, 7).complete);
    assert(!readAnswer("HTTP/1.1 200 OK\r\nContent-Length: 2\r\n", 7).complete);

    // What follows a complete answer is ignored.
    const Result extra = readAnswer("HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\n{}garbage", 3);
    assert(extra.complete && extra.body == "{}");

    // An interim answer, then the real one; and answers without a body.
    expectEveryway("HTTP/1.1 100 Continue\r\n\r\nHTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\n{}", 200, "{}");
    expectEveryway("HTTP/1.1 204 No Content\r\n\r\n", 204, "");
    expectEveryway("HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n", 200, "");

    // Not HTTP, or malformed framing.
    assert(!readAnswer("SSH-2.0-OpenSSH_9.6\r\n", 4).fed);
    assert(!readAnswer("HTTP/1.1 2xx OK\r\n\r\n", 4).fed);
    assert(!readAnswer("HTTP/1.1 200 OK\r\nContent-Length: -1\r\n\r\n", 4).fed);
    assert(!readAnswer("HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\nzz\r\n", 4).fed);
    assert(!readAnswer("HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n2\r\n{}xx\r\n0\r\n\r\n", 4).fed);

    // The body's reader can refuse it, and the answer then fails.
    const Result refused = readAnswer("HTTP/1.1 200 OK\r\nContent-Length: " + std::to_string(json.size()) +
                                          "\r\n\r\n" + json,
                                      9, 10);
    assert(!refused.fed && !refused.complete);

    printf("http_answer_test: ok\n");
    return 0;
}
