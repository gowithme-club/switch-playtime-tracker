#include "history_upload.hpp"

#include <stdio.h>
#include <sys/stat.h>

#include <algorithm>

#include "http.hpp"
#include "ingest.hpp"
#include "logging.hpp"
#include "recent_sessions.hpp"
#include "shared_files.hpp"

namespace app {

namespace {

// The server takes at most this many slices in a request, and a body of 1 MB:
// an event is at most 150 bytes of it.
constexpr size_t kBatchSlices = 100;
constexpr size_t kBatchEvents = 3000;
// The server refuses a console more than 120 requests a minute, and the module
// has its own to make.
constexpr int kBatchesPerMinute = 100;
constexpr u64 kModuleWaitMs = 90 * 1000;
// Reading takes about four times as long as sending.
constexpr float kReadingShare = 0.8f;

u64 nowMs() { return armTicksToNs(armGetSystemTick()) / 1'000'000ULL; }

}  // namespace

bool HistoryUpload::start(const std::string& ingestUrl, const std::string& token) {
    stop();
    ingestUrl_ = ingestUrl;
    token_ = token;
    progress_ = Progress();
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
    upload->finished_ = upload->run();
    if (!upload->finished_) writeToLog("[Upload] Stopped; the module carries on.");
    upload->running_ = false;
}

bool HistoryUpload::reached(s32 done, s32 total) {
    if (total > 0) setFraction(kReadingShare * (float)done / (float)total);
    return !stopping_;
}

bool HistoryUpload::pause(int seconds) {
    for (int tenths = seconds * 10; tenths > 0 && !stopping_; tenths--) svcSleepThread(100'000'000ULL);
    return !stopping_;
}

bool HistoryUpload::waitForModule() {
    const u64 until = nowMs() + kModuleWaitMs;
    struct stat info;
    while (stat(HISTORY_HANDOFF_FILE, &info) != 0) {
        if (stopping_) return false;
        if (nowMs() >= until) {
            writeToLog("[Upload] The module did not hand the history over.");
            return false;
        }
        svcSleepThread(200'000'000ULL);
    }
    remove(HISTORY_HANDOFF_FILE);
    // What it says is about to be old; the module writes it anew.
    remove(HISTORY_FILE);
    return true;
}

bool HistoryUpload::run() {
    if (!waitForModule()) return false;
    // The profile aliases and defaultUid, from the config the module has just
    // read; after a pairing it is written only once this thread runs.
    loadConfigIfChanged(&config_);
    config_.baseUrl = ingestUrl_;
    config_.token = token_;

    std::string watermark;
    for (int attempt = 0; !ingestSync(config_, &watermark); attempt++) {
        if (attempt == 3 || !pause(3)) return false;
    }
    const u64 startMs = nowMs();
    std::vector<PlayJournalSession> sessions;
    if (!collectWholeJournal(config_, watermark, this, &sessions)) return false;
    writeToLog("[Upload] Read %u session(s) in %llu ms.", (unsigned)sessions.size(),
               (unsigned long long)(nowMs() - startMs));
    if (!send(&sessions, &watermark)) return false;
    setFraction(1);
    writeToLog("[Upload] Done in %llu ms.", (unsigned long long)(nowMs() - startMs));
    return true;
}

// Oldest first, each batch only after the one before it is stored: the module
// carries on from the end of the newest session the server has, so one left
// out would be lost.
bool HistoryUpload::send(std::vector<PlayJournalSession>* sessions, std::string* watermark) {
    std::vector<u64> games;
    int inMinute = 0;
    u64 minuteMs = nowMs();
    for (size_t at = 0; at < sessions->size();) {
        std::vector<PlayJournalSession> batch;
        size_t events = 0, next = at;
        while (next < sessions->size() && batch.size() < kBatchSlices) {
            const PlayJournalSession& session = (*sessions)[next];
            // One offset goes with a batch.
            if (!batch.empty() && (session.clockOffsetSeconds != batch.front().clockOffsetSeconds ||
                                   events + session.events.size() > kBatchEvents))
                break;
            events += session.events.size();
            batch.push_back(session);
            next++;
        }

        IngestBatchResult result;
        for (int attempt = 0;; attempt++) {
            if (stopping_) return false;
            if (inMinute >= kBatchesPerMinute) {
                const u64 passed = nowMs() - minuteMs;
                if (passed < 61'000 && !pause((int)((61'000 - passed) / 1000) + 1)) return false;
                inMinute = 0;
            }
            if (inMinute++ == 0) minuteMs = nowMs();
            // Sending empties what it is given, and a failed batch goes again.
            std::vector<PlayJournalSession> copy = batch;
            if (ingestPlaySessions(config_, &copy, watermark, &result)) break;
            if (attempt == 3 || !pause(3 << attempt)) return false;
        }

        writeRecentSessions(result.latest);
        for (const PlayJournalSession& session : batch) {
            if (std::find(games.begin(), games.end(), session.titleId) == games.end()) games.push_back(session.titleId);
        }
        at = next;
        mutexLock(&lock_);
        progress_.fraction = kReadingShare + (1 - kReadingShare) * (float)at / (float)sessions->size();
        progress_.through = *watermark;
        progress_.sessions = (int)at;
        progress_.games = (int)games.size();
        progress_.seconds += result.totalSeconds;
        mutexUnlock(&lock_);
    }
    return true;
}

}  // namespace app
