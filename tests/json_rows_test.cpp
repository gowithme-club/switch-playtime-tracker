// The play-sessions answer is read a row at a time: each element of
// `sessions` comes out on its own, and the rest of the answer with that array
// empty, however the bytes are cut.

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include <string>
#include <vector>

#include "json_rows.hpp"

struct Split : JsonRowSplitter::Output {
    std::string restText;
    std::string current;
    std::vector<std::string> rows;
    void rest(const char* data, size_t length) override { restText.append(data, length); }
    void row(const char* data, size_t length) override { current.append(data, length); }
    void rowEnd() override {
        rows.push_back(current);
        current.clear();
    }
};

static Split split(const std::string& text, const std::vector<size_t>& cuts) {
    Split out;
    JsonRowSplitter splitter("sessions", &out);
    size_t at = 0;
    for (size_t cut : cuts) {
        splitter.feed(text.data() + at, cut - at);
        at = cut;
    }
    splitter.feed(text.data() + at, text.size() - at);
    assert(out.current.empty());
    return out;
}

static void expect(const std::string& text, const std::string& rest, const std::vector<std::string>& rows) {
    // Every single cut, then random sets of them.
    for (size_t cut = 0; cut <= text.size(); cut++) {
        const Split out = split(text, {cut});
        assert(out.restText == rest);
        assert(out.rows == rows);
    }
    srand(7);
    for (int round = 0; round < 500; round++) {
        std::vector<size_t> cuts;
        for (size_t at = (size_t)(rand() % 4); at < text.size(); at += 1 + (size_t)(rand() % 9)) cuts.push_back(at);
        const Split out = split(text, cuts);
        assert(out.restText == rest);
        assert(out.rows == rows);
    }
}

int main() {
    const std::string first = "{\"titleId\":\"0100000000010000\",\"titleName\":\"A {b} [c] \\\"d\\\" \\\\\",\"seconds\":5}";
    const std::string second = "{\"titleId\":\"0100000000020000\",\"nested\":{\"sessions\":[1,{\"x\":[]}]},\"seconds\":7}";
    const std::string head = "{\"accepted\":2,\"duplicates\":0,\"rejected\":[{\"index\":1}],"
                             "\"sessionsWatermark\":\"2024-02-15T19:15:37.000Z\",\"sessions\":[";
    const std::string tail = "],\"profile\":{\"sessions\":[{\"url\":\"x\"}]},\"note\":\"\\\"sessions\\\":[{}]\"}";

    // The server's own answer: compact.
    expect(head + first + "," + second + tail, head + tail, {first, second});

    // Spaced out, the way another server might write it.
    expect("{ \"sessions\" : [\n  " + first + " ,\n  " + second + "\n ] , \"accepted\" : 2 }",
           "{ \"sessions\" : [] , \"accepted\" : 2 }", {first, second});

    // Nothing stored, or nothing to split.
    expect("{\"sessions\":[],\"accepted\":0}", "{\"sessions\":[],\"accepted\":0}", {});
    expect("{\"sessions\":null,\"rejected\":[{\"a\":1}]}", "{\"sessions\":null,\"rejected\":[{\"a\":1}]}", {});
    expect("{\"accepted\":0}", "{\"accepted\":0}", {});

    // Elements that are not objects are dropped.
    expect("{\"sessions\":[1,\"two\",[3],{\"a\":4}]}", "{\"sessions\":[]}", {"{\"a\":4}"});

    // Only the top level's key counts, spelled plainly.
    expect("{\"profile\":{\"sessions\":[{\"a\":1}]}}", "{\"profile\":{\"sessions\":[{\"a\":1}]}}", {});
    expect("{\"sess\\u0069ons\":[{\"a\":1}]}", "{\"sess\\u0069ons\":[{\"a\":1}]}", {});
    expect("{\"sessionsWatermark\":[{\"a\":1}],\"session\":[{\"b\":2}]}",
           "{\"sessionsWatermark\":[{\"a\":1}],\"session\":[{\"b\":2}]}", {});
    // A value that reads like the key is still a value.
    expect("{\"name\":\"sessions\",\"list\":[{\"a\":1}]}", "{\"name\":\"sessions\",\"list\":[{\"a\":1}]}", {});

    printf("json_rows_test: ok\n");
    return 0;
}
