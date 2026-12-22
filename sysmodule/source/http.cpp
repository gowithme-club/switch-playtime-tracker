#include "http.hpp"

#include <switch.h>

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include <atomic>
#include <string>

#include "logging.hpp"
#include "utilities.hpp"
#include "version.hpp"

// Connecting gets five seconds, and the whole request twelve.
#define CONNECT_TIMEOUT_MS 5000
#ifndef REQUEST_TIMEOUT_MS
#define REQUEST_TIMEOUT_MS 12000
#endif
// The longest answer kept whole. The heartbeat's is a few hundred bytes; the
// play-sessions answer, which grows with the batch, is never held whole
// (ingest.cpp).
#define MAX_HELD_ANSWER (8 * 1024)

static u64 nowMs() { return armTicksToNs(armGetSystemTick()) / 1000000; }

// Where a request goes: http://host[:port][/prefix].
struct Endpoint {
    std::string host;
    u16 port = 80;
    std::string prefix;
};

static bool parseUrl(const std::string& url, Endpoint* out) {
    if (url.compare(0, 7, "http://") != 0) return false;
    const size_t hostEnd = url.find_first_of(":/", 7);
    out->host = url.substr(7, hostEnd == std::string::npos ? std::string::npos : hostEnd - 7);
    if (out->host.empty()) return false;

    size_t at = hostEnd == std::string::npos ? url.size() : hostEnd;
    if (at < url.size() && url[at] == ':') {
        const size_t portEnd = url.find('/', at + 1);
        const std::string port =
            url.substr(at + 1, portEnd == std::string::npos ? std::string::npos : portEnd - at - 1);
        char* end = NULL;
        const long number = strtol(port.c_str(), &end, 10);
        if (port.empty() || *end != '\0' || number < 1 || number > 65535) return false;
        out->port = (u16)number;
        at = portEnd == std::string::npos ? url.size() : portEnd;
    }
    out->prefix = url.substr(at);
    return true;
}

// DNS needs the service manager, and this module closes it.
//
// libnx resolves names through sfdnsres, and sfdnsres has no init function:
// every single request opens the service for itself, with
// smGetServiceOriginal (libnx nx/source/services/sfdnsres.c). That needs a
// live sm session, and __appInit ends with smExit — every other service this
// module uses was opened while sm was still up. So a hostname in the config
// would fail no matter what the console or its DNS server does, while an IP
// address works, because an IP never reaches the resolver.
//
// sm is therefore held for the lookup and given back, the same way acc and
// pdm:qry are (see openUserServices). Both calls are reference counted, so
// this nests safely.
static bool resolve(const Endpoint& endpoint, struct sockaddr_in* address) {
    memset(address, 0, sizeof(*address));
    address->sin_family = AF_INET;
    address->sin_port = htons(endpoint.port);
    if (inet_pton(AF_INET, endpoint.host.c_str(), &address->sin_addr) == 1) return true;

    const bool smHeld = R_SUCCEEDED(smInitialize());
    if (!smHeld) writeToLog("[Http] smInitialize failed; a hostname will not resolve.");
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    struct addrinfo* found = NULL;
    const int error = getaddrinfo(endpoint.host.c_str(), NULL, &hints, &found);
    if (smHeld) smExit();
    if (error != 0 || found == NULL) {
        writeToLog("[Http] Could not resolve %s (%d).", endpoint.host.c_str(), error);
        return false;
    }
    address->sin_addr = reinterpret_cast<struct sockaddr_in*>(found->ai_addr)->sin_addr;
    freeaddrinfo(found);
    return true;
}

static std::atomic<bool> g_cancelled{false};
static std::atomic<unsigned> g_failures{0};

void httpCancel(bool cancelled) { g_cancelled = cancelled; }

unsigned httpFailures() { return g_failures; }

static HttpResult failed(const char* code, bool connected, int status = 0) {
    HttpResult result;
    result.connected = connected;
    result.status = status;
    snprintf(result.code, sizeof(result.code), "%s", code);
    return result;
}

// Waits until `fd` is ready for `events`: false once the deadline passes or
// the requests are cancelled, looked at a few times a second.
static bool waitFor(int fd, short events, u64 deadlineMs) {
    for (;;) {
        const u64 now = nowMs();
        if (now >= deadlineMs || g_cancelled) return false;
        struct pollfd entry;
        entry.fd = fd;
        entry.events = events;
        entry.revents = 0;
        const int ready = poll(&entry, 1, (int)(deadlineMs - now < 250 ? deadlineMs - now : 250));
        // An error or a hangup counts as ready: the next call reports it.
        if (ready > 0) return true;
        if (ready < 0 && errno != EINTR) return false;
    }
}

// The socket is non-blocking throughout: a blocking call is one no timeout
// can end, and a request must never hold up a console going to sleep.
static int connectTo(const struct sockaddr_in& address, u64 deadlineMs, const char* path) {
    const int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        writeToLog("[Http] %s: socket() failed: %s", path, strerror(errno));
        return -1;
    }
    fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) | O_NONBLOCK);

    if (connect(fd, reinterpret_cast<const struct sockaddr*>(&address), sizeof(address)) != 0) {
        int error = errno;
        if (error == EINPROGRESS) {
            if (!waitFor(fd, POLLOUT, deadlineMs)) {
                error = ETIMEDOUT;
            } else {
                socklen_t length = sizeof(error);
                if (getsockopt(fd, SOL_SOCKET, SO_ERROR, &error, &length) != 0) error = errno;
            }
        }
        if (error != 0) {
            writeToLog("[Http] %s: could not connect: %s", path, strerror(error));
            close(fd);
            return -1;
        }
    }
    return fd;
}

// 0 once all of it is sent, otherwise the error.
static int sendAll(int fd, const char* data, size_t length, u64 deadlineMs) {
    while (length > 0) {
        const ssize_t sent = send(fd, data, length, 0);
        if (sent > 0) {
            data += sent;
            length -= (size_t)sent;
        } else if (sent < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) {
            if (!waitFor(fd, POLLOUT, deadlineMs)) return ETIMEDOUT;
        } else {
            return sent < 0 ? errno : EPIPE;
        }
    }
    return 0;
}

// Sends what it is given a kilobyte at a time, the head and the body alike,
// so the request is never held whole anywhere.
class SocketWriter : public HttpBodyWriter {
public:
    SocketWriter(int fd, u64 deadlineMs) : fd_(fd), deadlineMs_(deadlineMs) {}

    void write(const char* data, size_t length) override {
        written_ += length;
        while (length > 0 && error_ == 0) {
            const size_t room = sizeof(buffer_) - used_;
            const size_t piece = length < room ? length : room;
            memcpy(buffer_ + used_, data, piece);
            used_ += piece;
            data += piece;
            length -= piece;
            if (used_ == sizeof(buffer_)) flush();
        }
    }

    // 0 once everything written so far has gone, otherwise the error.
    int flush() {
        if (error_ == 0 && used_ > 0) error_ = sendAll(fd_, buffer_, used_, deadlineMs_);
        used_ = 0;
        return error_;
    }

    size_t written() const { return written_; }

private:
    int fd_;
    u64 deadlineMs_;
    char buffer_[1024];
    size_t used_ = 0;
    size_t written_ = 0;
    int error_ = 0;
};

// Hands a reader the body of a 2xx alone. Any other answer's body is an error
// page, the server's or a proxy's, and the status says all there is to say.
class SuccessOnly : public HttpBodyReader {
public:
    explicit SuccessOnly(HttpBodyReader* reader) : reader_(reader) {}
    void watch(const HttpAnswerParser* parser) { parser_ = parser; }

    bool take(const char* data, size_t length) override {
        const int status = parser_->status();
        if (reader_ == NULL || status < 200 || status >= 300) return true;
        return reader_->take(data, length);
    }

private:
    HttpBodyReader* reader_;
    const HttpAnswerParser* parser_ = NULL;
};

// NULL once the answer is whole, otherwise the code of what went wrong.
static const char* receive(int fd, HttpAnswerParser* parser, u64 deadlineMs, const char* path) {
    char buffer[1024];
    for (;;) {
        const ssize_t got = recv(fd, buffer, sizeof(buffer), 0);
        if (got > 0) {
            if (!parser->feed(buffer, (size_t)got)) {
                writeToLog("[Http] %s: the answer could not be read.", path);
                return "unreadable";
            }
            if (parser->complete()) return NULL;
        } else if (got == 0) {
            if (parser->finish()) return NULL;
            writeToLog("[Http] %s: the connection closed before the answer was whole.", path);
            return "closed";
        } else if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR) {
            if (!waitFor(fd, POLLIN, deadlineMs)) {
                if (!g_cancelled) {
                    writeToLog("[Http] %s: no answer within %d seconds.", path, REQUEST_TIMEOUT_MS / 1000);
                }
                return "timeout";
            }
        } else {
            writeToLog("[Http] %s: receiving failed: %s", path, strerror(errno));
            return "closed";
        }
    }
}

static HttpResult exchange(const char* method, const std::string& url, const char* route,
                           const std::string& authToken, size_t length, HttpBodyProducer produce, void* context,
                           HttpBodyReader* answer) {
    if (g_cancelled) return failed("cancelled", false);
    char path[64];  // the request as the log names it
    snprintf(path, sizeof(path), "%s %s", method, route);
    Endpoint endpoint;
    if (!parseUrl(url, &endpoint)) {
        writeToLog("[Http] Only plain http:// addresses are supported.");
        return failed("url", false);
    }

    char port[8] = "";
    if (endpoint.port != 80) snprintf(port, sizeof(port), ":%u", (unsigned)endpoint.port);
    // The User-Agent names the client for HTTP logs, where nothing else does.
    // X-Client-Version is the bare version: the server already knows the
    // device's platform from its token and shows this next to the device's
    // label on its status page, so a name there would repeat the platform.
    // One request a connection: the console sleeps at any moment, and a fresh
    // connection costs less than a half-open one.
    char head[768];
    const int headLength = snprintf(head, sizeof(head),
                                    "%s %s%s HTTP/1.1\r\n"
                                    "Host: %s%s\r\n"
                                    "User-Agent: %s\r\n"
                                    "X-Client-Version: %s\r\n"
                                    "Authorization: Bearer %s\r\n"
                                    "Content-Type: application/json\r\n"
                                    "Accept: application/json\r\n"
                                    "Connection: close\r\n"
                                    "Content-Length: %u\r\n"
                                    "\r\n",
                                    method, endpoint.prefix.c_str(), route, endpoint.host.c_str(), port, MODULE_CLIENT,
                                    MODULE_VERSION, authToken.c_str(), (unsigned)length);
    if (headLength <= 0 || (size_t)headLength >= sizeof(head)) {
        writeToLog("[Http] %s: the request's head runs past %u bytes.", path, (unsigned)sizeof(head));
        return failed("url", false);
    }

    const u64 startMs = nowMs();
    const u64 deadlineMs = startMs + REQUEST_TIMEOUT_MS;

    writeTrace("    http: resolve");
    struct sockaddr_in address;
    if (!resolve(endpoint, &address)) return failed("dns", false);

    writeTrace("    http: connect");
    const int fd = connectTo(address, startMs + CONNECT_TIMEOUT_MS, path);
    if (fd < 0) return failed("connect", false);

    writeTrace("    http: send");
    SocketWriter writer(fd, deadlineMs);
    writer.write(head, (size_t)headLength);
    if (produce != NULL) produce(context, &writer);
    const int sendError = writer.flush();
    if (sendError != 0) {
        writeToLog("[Http] %s: sending failed: %s", path, strerror(sendError));
        close(fd);
        return failed("send", true);
    }
    if (writer.written() != (size_t)headLength + length) {
        // The server would wait for the rest, or take the excess for a request.
        writeToLog("[Http] %s: the body came to %u bytes, not the %u announced.", path,
                   (unsigned)(writer.written() - (size_t)headLength), (unsigned)length);
        close(fd);
        return failed("send", true);
    }

    writeTrace("    http: receive");
    SuccessOnly body(answer);
    HttpAnswerParser parser(&body);
    body.watch(&parser);
    const char* const unreceived = receive(fd, &parser, deadlineMs, path);
    close(fd);

    // The console's clock drifts on CFW and the server refuses timestamps
    // from the future, so every answer teaches the module the real time.
    if (parser.date() != 0) {
        const u64 rawLocal = getRawNowSec();
        if (rawLocal > 0) updateTimeOffset(parser.date() - (int64_t)rawLocal);
        updateClockAnchors(parser.date());
    }

    const int status = parser.status();
    if (unreceived != NULL) return failed(unreceived, true, status);
    if (status < 200 || status >= 300) {
        writeToLog("[Http] %s returned HTTP %d.", path, status);
        char code[sizeof(HttpResult::code)];
        snprintf(code, sizeof(code), "http-%u", (unsigned)status % 1000);
        return failed(code, true, status);
    }

    static bool announced = false;
    if (!announced) {
        announced = true;
        writeToLog("[Http] Transport works (%s).", MODULE_CLIENT);
    }
    HttpResult result;
    result.ok = result.connected = true;
    result.status = status;
    return result;
}

static HttpResult request(const char* method, const std::string& url, const char* route, const std::string& authToken,
                          size_t length, HttpBodyProducer produce, void* context, HttpBodyReader* answer) {
    const HttpResult result = exchange(method, url, route, authToken, length, produce, context, answer);
    if (result) return result;
    // Cut short on purpose, whatever it ran into first.
    if (g_cancelled) return failed("cancelled", false);
    g_failures++;
    return result;
}

HttpResult httpPost(const std::string& url, const char* path, const std::string& authToken, size_t length,
                    HttpBodyProducer produce, void* context, HttpBodyReader* answer) {
    return request("POST", url, path, authToken, length, produce, context, answer);
}

static void produceText(void* context, HttpBodyWriter* out) {
    const char* text = static_cast<const char*>(context);
    out->write(text, strlen(text));
}

// Keeps a short answer whole. Room is asked of malloc before the string takes
// it: a std::string that cannot grow does not throw in this module, built
// without exceptions, but aborts the whole process.
class HeldAnswer : public HttpBodyReader {
public:
    explicit HeldAnswer(std::string* text) : text_(text) {}

    bool take(const char* data, size_t length) override {
        if (text_ == NULL) return true;
        const size_t needed = text_->size() + length;
        if (needed > MAX_HELD_ANSWER) {
            writeToLog("[Http] The answer runs past %u bytes.", (unsigned)MAX_HELD_ANSWER);
            return false;
        }
        if (needed > text_->capacity()) {
            // A kilobyte at a time, in a string of exactly that size: an empty
            // string reserves what it is asked for, a full one may double it.
            const size_t capacity = (needed + 1023) / 1024 * 1024;
            void* room = malloc(capacity + 1);
            if (room == NULL) {
                writeToLog("[Http] An answer of %u bytes does not fit the heap.", (unsigned)needed);
                return false;
            }
            free(room);
            std::string bigger;
            bigger.reserve(capacity);
            bigger.append(*text_);
            text_->swap(bigger);
        }
        text_->append(data, length);
        return true;
    }

private:
    std::string* text_;
};

HttpResult httpPost(const std::string& url, const char* path, const std::string& authToken, const char* body,
                    std::string* response) {
    if (response != NULL) response->clear();
    HeldAnswer answer(response);
    return httpPost(url, path, authToken, strlen(body), produceText, const_cast<char*>(body), &answer);
}

HttpResult httpGet(const std::string& url, const char* path, const std::string& authToken, std::string* response) {
    if (response != NULL) response->clear();
    HeldAnswer answer(response);
    return request("GET", url, path, authToken, 0, NULL, NULL, &answer);
}
