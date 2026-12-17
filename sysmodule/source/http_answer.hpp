#pragma once

#include <stddef.h>
#include <stdint.h>

/// Takes the body of an answer a piece at a time, as it arrives. Returns false
/// to stop reading it, which fails the request.
class HttpBodyReader {
public:
    virtual bool take(const char* data, size_t length) = 0;

protected:
    ~HttpBodyReader() {}
};

/// Reads an HTTP/1.1 answer fed to it in pieces of any size: the status, the
/// headers this module uses, and the body, whether it comes by Content-Length,
/// chunked (as it does through a proxy) or up to the connection's close. It
/// keeps one header line at a time and hands the body on as it arrives.
class HttpAnswerParser {
public:
    explicit HttpAnswerParser(HttpBodyReader* body) : body_(body) {}

    /// False once the answer is malformed or the body reader refused it.
    bool feed(const char* data, size_t length);
    /// The connection closed: whether the answer arrived whole.
    bool finish();
    /// The whole answer has arrived; whatever comes after it is ignored.
    bool complete() const { return state_ == Done; }

    int status() const { return status_; }
    /// The server's Date header, in seconds since 1970 (UTC); 0 when it had none.
    int64_t date() const { return date_; }

private:
    enum State { StatusLine, Headers, Body, BodyToClose, ChunkSize, ChunkData, ChunkEnd, Trailers, Done, Failed };

    bool takeLine(const char* line, size_t length);
    bool takeHeader(const char* line);
    bool fail() {
        state_ = Failed;
        return false;
    }

    HttpBodyReader* body_;
    State state_ = StatusLine;
    int status_ = 0;
    int64_t date_ = 0;
    bool chunked_ = false;
    bool lengthKnown_ = false;
    uint64_t remaining_ = 0;  // of the body, or of the current chunk
    // One line of the head or of the chunk framing. Longer lines are cut: the
    // headers read here are all short, and the rest are skipped.
    char line_[256];
    size_t lineLength_ = 0;
};

/// "Fri, 14 Aug 2026 14:41:52 GMT", the one form a Date header takes, to
/// seconds since 1970 (UTC), without mktime, which reads the console's time
/// zone. False for anything else.
bool parseHttpDate(const char* text, int64_t* out);
