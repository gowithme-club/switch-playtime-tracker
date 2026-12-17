#include "http_answer.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

// Days since 1970-01-01 of a date in the proleptic Gregorian calendar.
static int64_t daysFromCivil(int64_t year, unsigned month, unsigned day) {
    year -= month <= 2;
    const int64_t era = (year >= 0 ? year : year - 399) / 400;
    const unsigned yearOfEra = (unsigned)(year - era * 400);
    const unsigned shiftedMonth = month > 2 ? month - 3 : month + 9;
    const unsigned dayOfYear = (153 * shiftedMonth + 2) / 5 + day - 1;
    const unsigned dayOfEra = yearOfEra * 365 + yearOfEra / 4 - yearOfEra / 100 + dayOfYear;
    return era * 146097 + (int64_t)dayOfEra - 719468;
}

bool parseHttpDate(const char* text, int64_t* out) {
    static const char* const MONTHS[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                         "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    char weekday[4] = {0};
    char monthName[4] = {0};
    char zone[4] = {0};
    int day = 0;
    int year = 0;
    int hour = 0;
    int minute = 0;
    int second = 0;
    if (sscanf(text, "%3s, %d %3s %d %d:%d:%d %3s", weekday, &day, monthName, &year, &hour, &minute, &second,
               zone) != 8) {
        return false;
    }
    if (strcmp(zone, "GMT") != 0 || day < 1 || day > 31 || year < 1970 || hour > 23 || minute > 59 ||
        second > 60 || hour < 0 || minute < 0 || second < 0) {
        return false;
    }
    unsigned month = 0;
    while (month < 12 && strcasecmp(monthName, MONTHS[month]) != 0) month++;
    if (month == 12) return false;

    *out = daysFromCivil(year, month + 1, (unsigned)day) * 86400 + hour * 3600 + minute * 60 + second;
    return true;
}

// The value of header `name` if `line` is that header, past the colon and the
// spaces after it; NULL if it is another.
static const char* headerValue(const char* line, const char* name) {
    const size_t length = strlen(name);
    if (strncasecmp(line, name, length) != 0 || line[length] != ':') return NULL;
    const char* value = line + length + 1;
    while (*value == ' ' || *value == '\t') value++;
    return value;
}

static bool containsWord(const char* text, const char* word) {
    const size_t length = strlen(word);
    for (; *text != '\0'; text++) {
        if (strncasecmp(text, word, length) == 0) return true;
    }
    return false;
}

bool HttpAnswerParser::takeHeader(const char* line) {
    const char* value = NULL;
    if ((value = headerValue(line, "Content-Length")) != NULL) {
        if (*value < '0' || *value > '9') return false;
        lengthKnown_ = true;
        remaining_ = strtoull(value, NULL, 10);
    } else if ((value = headerValue(line, "Transfer-Encoding")) != NULL) {
        // When chunked is there, it is the last coding, and it decides.
        if (containsWord(value, "chunked")) chunked_ = true;
    } else if ((value = headerValue(line, "Date")) != NULL) {
        int64_t date = 0;
        if (parseHttpDate(value, &date)) date_ = date;
    }
    return true;
}

bool HttpAnswerParser::takeLine(const char* line, size_t length) {
    switch (state_) {
        case StatusLine: {
            // "HTTP/1.1 200 OK"
            if (length < 12 || strncmp(line, "HTTP/1.", 7) != 0 || line[8] != ' ') return false;
            char* end = NULL;
            const long status = strtol(line + 9, &end, 10);
            if (end != line + 12 || status < 100) return false;
            status_ = (int)status;
            state_ = Headers;
            return true;
        }
        case Headers:
            if (length > 0) return takeHeader(line);
            // The end of the head. An interim answer has no body: the real
            // one comes after it.
            if (status_ < 200) {
                state_ = StatusLine;
                chunked_ = false;
                lengthKnown_ = false;
            } else if (status_ == 204 || status_ == 304) {
                state_ = Done;
            } else if (chunked_) {
                state_ = ChunkSize;
            } else if (lengthKnown_) {
                state_ = remaining_ > 0 ? Body : Done;
            } else {
                state_ = BodyToClose;
            }
            return true;
        case ChunkSize: {
            // A hex length, maybe with extensions after ';', which say nothing
            // this module needs.
            char* end = NULL;
            const unsigned long long size = strtoull(line, &end, 16);
            if (end == line) return false;
            remaining_ = size;
            state_ = size > 0 ? ChunkData : Trailers;
            return true;
        }
        case ChunkEnd:
            // The line break that closes a chunk's data.
            if (length != 0) return false;
            state_ = ChunkSize;
            return true;
        case Trailers:
            if (length == 0) state_ = Done;
            return true;
        default:
            return false;
    }
}

bool HttpAnswerParser::feed(const char* data, size_t length) {
    size_t at = 0;
    while (at < length) {
        switch (state_) {
            case Done:
                return true;
            case Failed:
                return false;
            case Body:
            case ChunkData: {
                size_t piece = length - at;
                if (piece > remaining_) piece = (size_t)remaining_;
                if (body_ != NULL && !body_->take(data + at, piece)) return fail();
                at += piece;
                remaining_ -= piece;
                if (remaining_ == 0) state_ = state_ == Body ? Done : ChunkEnd;
                break;
            }
            case BodyToClose:
                if (body_ != NULL && !body_->take(data + at, length - at)) return fail();
                at = length;
                break;
            default: {
                // A line of the head or of the chunk framing.
                const char* newline = static_cast<const char*>(memchr(data + at, '\n', length - at));
                const size_t piece = newline != NULL ? (size_t)(newline - (data + at)) : length - at;
                const size_t room = sizeof(line_) - 1 - lineLength_;
                const size_t kept = piece < room ? piece : room;
                memcpy(line_ + lineLength_, data + at, kept);
                lineLength_ += kept;
                at += piece;
                if (newline == NULL) break;
                at++;
                size_t lineLength = lineLength_;
                if (lineLength > 0 && line_[lineLength - 1] == '\r') lineLength--;
                line_[lineLength] = '\0';
                lineLength_ = 0;
                if (!takeLine(line_, lineLength)) return fail();
                break;
            }
        }
    }
    return state_ != Failed;
}

bool HttpAnswerParser::finish() {
    if (state_ == BodyToClose) state_ = Done;
    return state_ == Done;
}
