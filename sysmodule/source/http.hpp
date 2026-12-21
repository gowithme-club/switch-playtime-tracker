#pragma once

#include <stddef.h>

#include <string>

#include "http_answer.hpp"

/// Takes a request body a piece at a time, as it is produced.
class HttpBodyWriter {
public:
    virtual void write(const char* data, size_t length) = 0;

protected:
    ~HttpBodyWriter() {}
};

/// Writes a whole request body through `out`, in order.
typedef void (*HttpBodyProducer)(void* context, HttpBodyWriter* out);

/// One HTTP/1.1 POST over a plain socket. There is no libcurl here: its code
/// and the buffers it asks for, two of 16 KB on every request, are memory this
/// module holds out of the pool a game's applets draw on, and after a journal
/// scan has cut up the heap, a buffer that size is what fails to fit. Plain
/// http:// only, since a TLS stack would cost as much again.
///
/// `url` is http://host[:port][/prefix]: an IP, or a hostname when DNS works.
/// The body, `length` bytes, is written by `produce` straight into the socket;
/// the answer's body goes to `answer` as it arrives (NULL drops it). Returns
/// true only for a 2xx that arrived whole.
bool httpPost(const std::string& url, const char* path, const std::string& authToken, size_t length,
              HttpBodyProducer produce, void* context, HttpBodyReader* answer);

/// The same for a body held whole, with a short answer kept whole in
/// `response`.
bool httpPost(const std::string& url, const char* path, const std::string& authToken, const char* body,
              std::string* response);

/// A GET with a short answer, kept whole in `response`.
bool httpGet(const std::string& url, const char* path, const std::string& authToken, std::string* response);

/// Makes the request under way, and every later one, fail within a quarter of
/// a second, until called with false. For the installer, which a person closes
/// while it sends.
void httpCancel(bool cancelled);
