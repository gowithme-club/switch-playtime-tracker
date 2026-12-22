#include "history_upload.hpp"

#include <stdio.h>
#include <sys/stat.h>

#include <algorithm>

#include "backfill.hpp"
#include "http.hpp"
#include "ingest.hpp"
#include "logging.hpp"
#include "recent_sessions.hpp"
#include "shared_files.hpp"
#include "utilities.hpp"

namespace app {

namespace {

// The server takes at most this many slices in a request, and a body of 1 MB:
// an event is at most 150 bytes of it.
constexpr size_t kBatchSlices = 100;
constexpr size_t kBatchEvents = 3000;
// Batches that went in a row before a halved one grows again.
constexpr unsigned kCalmBatches = 2;
// The server refuses a console more than 120 requests a minute, and the module
// has its own to make.
constexpr int kBatchesPerMinute = 100;

constexpr u64 kModuleWaitMs = 90 * 1000;
// With nothing getting through for this long, the module may as well carry on.
constexpr u64 kPatienceMs = 180 * 1000;
// Between requests while the server is out of reach, in seconds.
constexpr int kLinkPause = 5;
// Before a session that did not go is offered again: once, twice and four times
// this (Backfill::waits).
constexpr int kOfferPause = 3;

// How often the journal is read at most, when the server turns out to want it
// from an earlier moment on.
constexpr int kReadings = 3;
// Reading takes about four times as long as sending.
constexpr float kReadingShare = 0.8f;

u64 nowMs() { return armTicksToNs(armGetSystemTick()) / 1'000'000ULL; }

// Up to `most` slices from `at` on. One offset goes with a batch.
std::vector<PlayJournalSession> batchFrom(const std::vector<PlayJournalSession>& sessions, size_t at, size_t most) {
    std::vector<PlayJournalSession> batch;
    size_t events = 0;
    for (; at < sessions.size() && batch.size() < most; at++) {
        const PlayJournalSession& session = sessions[at];
        events += session.events.size();
        if (!batch.empty() &&
            (session.clockOffsetSeconds != batch.front().clockOffsetSeconds || events > kBatchEvents))
            break;
        batch.push_back(session);
    }
    return batch;
}

}  // namespace

bool HistoryUpload::start(const std::string& ingestUrl, const std::string& token, int attempt, bool last) {
    stop();
    ingestUrl_ = ingestUrl;
    token_ = token;
    attempt_ = attempt;
    last_ = last;
    progress_ = Progress();
    facts_ = Facts();
    stopping_ = false;
    httpCancel(false);
    remove(HISTORY_HANDOFF_FILE);
    if (!logStarted_) remove(INSTALLER_LOG_FILE);
    logStarted_ = true;
    // On a core of its own: the screen's thread draws every frame meanwhile.
    // Where that core is not to be had, below that thread.
    if (R_FAILED(threadCreate(&thread_, threadMain, this, NULL, 0x40000, 0x2C, 1)) &&
        R_FAILED(threadCreate(&thread_, threadMain, this, NULL, 0x40000, 0x2D, -2)))
        return false;
    running_ = true;
    if (R_FAILED(threadStart(&thread_))) {
        running_ = false;
        threadClose(&thread_);
        return false;
    }
    threadMade_ = true;
    return true;
}

void HistoryUpload::stop() {
    if (!threadMade_) return;
    stopping_ = true;
    httpCancel(true);
    threadWaitForExit(&thread_);
    threadClose(&thread_);
    threadMade_ = false;
    finished_ = false;
}

HistoryUpload::Progress HistoryUpload::progress() {
    mutexLock(&lock_);
    const Progress copy = progress_;
    mutexUnlock(&lock_);
    return copy;
}

void HistoryUpload::setFraction(float fraction) {
    mutexLock(&lock_);
    progress_.fraction = fraction;
    mutexUnlock(&lock_);
}

void HistoryUpload::threadMain(void* self) {
    HistoryUpload* upload = static_cast<HistoryUpload*>(self);
    const u64 startMs = nowMs();
    upload->movedMs_ = startMs;
    upload->finished_ = upload->run();
    const int seconds = (int)((nowMs() - startMs) / 1000);
    if (upload->finished_) {
        // Left by a pass of the module's while this app was put aside; at the
        // journal's end it writes it anew.
        remove(HISTORY_FILE);
        writeToLog("[Upload] Done in %d s.", seconds);
    } else {
        writeToLog("[Upload] Stopped after %d s (%s); the module carries on.", seconds,
                   upload->stopping_ ? "the app closes" : upload->facts_.error);
    }
    upload->running_ = false;
    upload->report(seconds);
}

bool HistoryUpload::reached(s32 done, s32 total) {
    if (total > 0) setFraction(kReadingShare * (float)done / (float)total);
    return !stopping_;
}

bool HistoryUpload::sleep(int seconds) {
    for (int tenths = seconds * 10; tenths > 0 && !stopping_; tenths--) svcSleepThread(100'000'000ULL);
    return !stopping_;
}

// Waits before the next request; false once it is time to give up.
bool HistoryUpload::pause(int seconds) { return nowMs() - movedMs_ < kPatienceMs && sleep(seconds); }

// The same after Backfill::Next::Wait.
bool HistoryUpload::pauseForOffer(unsigned waits) {
    return pause(waits == 0 ? kLinkPause : kOfferPause << (waits - 1));
}

// Keeps `code` for the report, "" for nothing wrong; false, for the caller to return.
bool HistoryUpload::fail(const char* code) {
    snprintf(facts_.error, sizeof(facts_.error), "%s", code);
    return false;
}

bool HistoryUpload::waitForModule() {
    const u64 until = nowMs() + kModuleWaitMs;
    struct stat info;
    while (stat(HISTORY_HANDOFF_FILE, &info) != 0) {
        if (stopping_) return false;
        if (nowMs() >= until) return fail("module");
        svcSleepThread(200'000'000ULL);
    }
    remove(HISTORY_HANDOFF_FILE);
    // What it says is about to be old; the module writes it anew.
    remove(HISTORY_FILE);
    movedMs_ = nowMs();
    return true;
}

bool HistoryUpload::sync(std::string* watermark) {
    for (;;) {
        const HttpResult got = ingestSync(config_, watermark);
        if (got) break;
        fail(got.code);
        if (!pause(kLinkPause)) return false;
    }
    movedMs_ = nowMs();
    return !stopping_;
}

bool HistoryUpload::run() {
    if (!waitForModule()) return false;
    // The profile aliases and defaultUid, from the config the module has just
    // read; after a pairing it is written only once this thread runs.
    loadConfigIfChanged(&config_);
    config_.baseUrl = ingestUrl_;
    config_.token = token_;

    for (int reading = 1;; reading++) {
        std::string watermark;
        if (!sync(&watermark)) return false;

        const u64 startMs = nowMs();
        std::vector<PlayJournalSession> sessions;
        const s64 from = owed_.beginning((s64)parseIso8601(watermark.c_str()));
        const JournalScan scan = collectWholeJournal(config_, from, this, &sessions);
        movedMs_ = nowMs();
        if (scan == JournalScan::Stopped) return false;
        s32 position = 0;
        playJournalProgress(&position, &facts_.entries);
        facts_.sessions = (int)sessions.size();
        facts_.leftOut = playJournalLeftOut();
        facts_.readingSec = (int)((movedMs_ - startMs) / 1000);
        writeToLog("[Upload] Read %d session(s) in %d s.", facts_.sessions, facts_.readingSec);

        const Sent sent = send(sessions, &watermark, scan == JournalScan::Read, reading < kReadings);
        if (sent == Sent::Stuck) return false;
        if (sent == Sent::Anew) continue;
        if (scan != JournalScan::Read) return fail(scan == JournalScan::Unclear ? "clocks" : "journal");
        setFraction(1);
        return true;
    }
}

// Whether another batch may go now, after a wait when the minute has had its
// share.
bool HistoryUpload::waitForMinute() {
    const u64 passedMs = nowMs() - minuteMs_;
    if (inMinute_ >= kBatchesPerMinute && passedMs < 61'000 && !sleep((int)((61'000 - passedMs) / 1000) + 1))
        return false;
    if (inMinute_ >= kBatchesPerMinute || passedMs >= 61'000) inMinute_ = 0;
    if (inMinute_++ == 0) minuteMs_ = nowMs();
    return !stopping_;
}

// Oldest first, each batch only after the one before it: the module carries on
// from the end of the newest session the server has, or from the moment kept on
// the card for one left behind (owed_).
HistoryUpload::Sent HistoryUpload::send(const std::vector<PlayJournalSession>& sessions, std::string* watermark,
                                        bool complete, bool mayBeginAnew) {
    Backfill backfill(kBatchSlices, kCalmBatches);
    s64 mark = (s64)parseIso8601(watermark->c_str());
    std::vector<u64> games;
    int seconds = 0;
    bool repeated = false;
    size_t settled = 0;
    facts_.sent = 0;
    for (;;) {
        const size_t at = (size_t)backfill.position();
        // An index stands for the moment just before that session ended. What
        // was not read may hold more of what the card says is owed.
        const s64 aside = backfill.firstAside();
        const s64 position = at < sessions.size() ? sessions[at].endedAt - 1 : complete ? mark : -1;
        owed_.update(aside < 0 ? -1 : sessions[aside].endedAt - 1, position, mark);
        std::vector<PlayJournalSession> batch = batchFrom(sessions, at, backfill.size());
        if (batch.empty()) {
            const Backfill::Next next = backfill.ended();
            if (next == Backfill::Next::Offer) continue;
            if (next == Backfill::Next::Wait) {
                if (!pauseForOffer(backfill.waits())) return Sent::Stuck;
                continue;
            }
            if (next == Backfill::Next::Done) fail("");
            // Only the newest did not go: the module has time to offer them.
            return next == Backfill::Next::Done || settled > 0 ? Sent::All : Sent::Stuck;
        }
        const size_t count = batch.size();
        if (!waitForMinute()) return Sent::Stuck;

        IngestBatchResult result;
        const HttpResult sent = ingestPlaySessions(config_, &batch, watermark, &result);
        if (!sent) {
            fail(sent.code);
            const unsigned leftOut = backfill.leftOut();
            const Backfill::Next next =
                backfill.failed(Backfill::faultOf(sent.connected, sent.status), count, (s64)(at + count));
            if (backfill.leftOut() > leftOut) {
                writeToLog("[Upload] Left out session %u, %016llX: the server takes others and not this one (%s).",
                           (unsigned)at, (unsigned long long)sessions[at].titleId, sent.code);
            }
            facts_.skipped = (int)backfill.leftOut();
            if (next == Backfill::Next::Stuck) return Sent::Stuck;
            if (!(next == Backfill::Next::Wait ? pauseForOffer(backfill.waits()) : pause(0))) return Sent::Stuck;
            continue;
        }

        movedMs_ = nowMs();
        if (!backfill.probing()) {
            settled = std::max(settled, at + count);
            facts_.sent += (int)count;
            // Only while all of it is new: a history sent again would show the
            // time of the few sessions the server missed.
            repeated = repeated || result.duplicates > 0;
            seconds = repeated ? 0 : seconds + result.totalSeconds;
            for (size_t i = at; i < at + count; i++) {
                if (std::find(games.begin(), games.end(), sessions[i].titleId) == games.end()) {
                    games.push_back(sessions[i].titleId);
                }
            }
            writeRecentSessions(result.latest);
            mutexLock(&lock_);
            progress_.fraction = kReadingShare + (1 - kReadingShare) * (float)settled / (float)sessions.size();
            progress_.through = *watermark;
            progress_.sessions = facts_.sent;
            progress_.games = (int)games.size();
            progress_.seconds = seconds;
            mutexUnlock(&lock_);
        }
        backfill.went(count, (s64)(at + count));

        const s64 before = mark;
        mark = (s64)parseIso8601(watermark->c_str());
        if (mark < before && mayBeginAnew) {
            writeToLog("[Upload] The server wants the journal from an earlier moment on.");
            return Sent::Anew;
        }
    }
}

// Tells the server how it went, once and without waiting for a good answer: a
// person whose history does not load seldom writes.
void HistoryUpload::report(int seconds) {
    if (stopping_) return;
    char body[512];
    snprintf(body, sizeof(body),
             "{\"event\":\"history-upload\",\"result\":\"%s\",\"final\":%s,\"error\":\"%s\",\"attempt\":%d,"
             "\"entries\":%d,\"sessions\":%d,\"sent\":%d,\"skipped\":%d,\"undated\":%d,\"ownerless\":%d,"
             "\"unread\":%d,\"reading\":%d,\"seconds\":%d}",
             finished_ ? "done" : "failed", finished_ || last_ ? "true" : "false", facts_.error, attempt_,
             facts_.entries, facts_.sessions, facts_.sent, facts_.skipped, facts_.leftOut.undated,
             facts_.leftOut.ownerless, facts_.leftOut.unread, facts_.readingSec, seconds);
    httpPost(ingestUrl_, "/ingest/v1/diagnostics", token_, body, NULL);
}

}  // namespace app
