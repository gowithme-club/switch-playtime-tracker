#pragma once

#include <stddef.h>

/// Splits a JSON object, fed in pieces of any size, into the elements of one
/// array it holds at its top level and everything else, so that each element
/// can be parsed on its own and let go before the next arrives. Everything
/// else comes out with that array empty. Elements that are not objects are
/// dropped. Nothing is parsed or held here: the bytes pass straight through.
class JsonRowSplitter {
public:
    class Output {
    public:
        /// Part of the object, less the array's elements.
        virtual void rest(const char* data, size_t length) = 0;
        /// Part of the current element.
        virtual void row(const char* data, size_t length) = 0;
        /// The current element is complete.
        virtual void rowEnd() = 0;

    protected:
        ~Output() {}
    };

    /// `key` is the array's name, at most 31 characters.
    JsonRowSplitter(const char* key, Output* out) : key_(key), out_(out) {}

    void feed(const char* data, size_t length);

private:
    enum Route { Rest, Row, Drop };

    Route route() const { return !inArray_ ? Rest : inRow_ ? Row : Drop; }
    void flush(Route route, const char* data, size_t length);
    void endKey();

    const char* key_;
    Output* out_;
    int depth_ = 0;
    bool inString_ = false;
    bool escaped_ = false;
    bool keyExpected_ = false;  // at the top level, the next string is a key
    bool inKey_ = false;
    bool keyMatches_ = false;  // the last key at the top level was `key_`
    bool inArray_ = false;
    bool inRow_ = false;
    char keyRead_[32];
    size_t keyLength_ = 0;
};
