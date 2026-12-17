#include "json_rows.hpp"

#include <string.h>

void JsonRowSplitter::flush(Route route, const char* data, size_t length) {
    if (length == 0) return;
    if (route == Rest) {
        out_->rest(data, length);
    } else if (route == Row) {
        out_->row(data, length);
    }
}

void JsonRowSplitter::endKey() {
    inKey_ = false;
    keyMatches_ = keyLength_ < sizeof(keyRead_) && keyLength_ == strlen(key_) && memcmp(keyRead_, key_, keyLength_) == 0;
}

void JsonRowSplitter::feed(const char* data, size_t length) {
    // Bytes are passed on in runs: from `start`, everything goes to `current`
    // until a byte has to go elsewhere.
    size_t start = 0;
    Route current = route();
    for (size_t i = 0; i < length; i++) {
        const char c = data[i];
        Route here;
        bool rowDone = false;
        if (inString_) {
            here = route();
            if (escaped_) {
                escaped_ = false;
            } else if (c == '\\') {
                escaped_ = true;
                // A key spelled with an escape is never the one looked for.
                if (inKey_) keyLength_ = sizeof(keyRead_);
            } else if (c == '"') {
                inString_ = false;
                if (inKey_) endKey();
            } else if (inKey_ && keyLength_ < sizeof(keyRead_)) {
                keyRead_[keyLength_++] = c;
            }
        } else if (c == '"') {
            here = route();
            inString_ = true;
            if (depth_ == 1 && keyExpected_) {
                keyExpected_ = false;
                inKey_ = true;
                keyLength_ = 0;
            }
        } else if (c == '{' || c == '[') {
            if (inArray_ && depth_ == 2 && c == '{') inRow_ = true;
            here = route();
            // The array's own bracket stays with the rest, which so reads "[]".
            if (depth_ == 1 && c == '[' && keyMatches_) inArray_ = true;
            depth_++;
            if (depth_ == 1 && c == '{') keyExpected_ = true;
        } else if (c == '}' || c == ']') {
            depth_--;
            if (inArray_ && depth_ == 1) inArray_ = false;
            here = route();
            if (inRow_ && depth_ == 2) {
                inRow_ = false;
                rowDone = true;
            }
        } else {
            if (c == ',' && depth_ == 1) keyExpected_ = true;
            here = route();
        }

        if (here != current) {
            flush(current, data + start, i - start);
            start = i;
            current = here;
        }
        if (rowDone) {
            flush(Row, data + start, i + 1 - start);
            out_->rowEnd();
            start = i + 1;
            current = route();
        }
    }
    flush(current, data + start, length - start);
}
