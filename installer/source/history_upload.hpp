#pragma once

// The console's whole play history, sent by the installer: it has the memory to
// read the journal once and send it in big batches, where the module reads it
// again for every few sessions. The module steps aside meanwhile
// (INSTALLER_UPLOADING) and carries on from the server's watermark whenever
// this stops, finished or not.

#include <switch.h>

#include <atomic>
#include <string>
#include <vector>

#include "history_owed.hpp"
#include "play_journal.hpp"
#include "shared_files.hpp"

namespace app {

class HistoryUpload : private JournalReader {
public:
    struct Progress {
        float fraction = 0;    ///< of the whole work, reading and sending
        std::string through;   ///< ISO; the server's watermark, "" before the first batch
        int sessions = 0;
        int games = 0;
        int seconds = 0;       ///< of play; 0 once some of it turns out to be stored already
    };

    /// Sends what the server does not have yet, on a thread of its own: the
    /// `attempt`-th try, `last` when none follows it. False when it could not
    /// start.
    bool start(const std::string& ingestUrl, const std::string& token, int attempt, bool last);
    /// Ends it and waits for the thread: under a second, unless the network
    /// holds a name lookup.
    void stop();

    bool running() const { return running_; }
    /// Everything the server owed went up; read once `running` is false.
    bool finished() const { return finished_; }
    Progress progress();

private:
    enum class Sent {
        All,
        Stuck,  ///< the rest does not go now
        Anew,   ///< the server wants the journal from an earlier moment on
    };

    /// What the report to the server says beside how it ended.
    struct Facts {
        char error[12] = "";  ///< code of what went wrong last
        int entries = 0;      ///< the journal's length
        int sessions = 0;     ///< those the server did not have
        int sent = 0;
        int skipped = 0;      ///< sessions it would not take, left out
        JournalLeftOut leftOut;
        int readingSec = 0;
    };

    static void threadMain(void* self);
    bool reached(s32 done, s32 total) override;
    bool run();
    bool waitForModule();
    bool sync(std::string* watermark);
    /// `complete`: `sessions` are all that is owed, not what could be read of it.
    Sent send(const std::vector<PlayJournalSession>& sessions, std::string* watermark, bool complete,
              bool mayBeginAnew);
    bool waitForMinute();
    bool sleep(int seconds);
    bool pause(int seconds);
    bool pauseForOffer(unsigned waits);
    bool fail(const char* code);
    void setFraction(float fraction);
    void report(int seconds);

    std::string ingestUrl_;
    std::string token_;
    int attempt_ = 1;
    bool last_ = false;
    IngestConfig config_;
    Thread thread_ = {};
    bool threadMade_ = false;
    bool logStarted_ = false;  ///< the log is this run's, tries before included
    std::atomic<bool> running_{false};
    std::atomic<bool> stopping_{false};
    std::atomic<bool> finished_{false};
    Mutex lock_ = 0;
    Progress progress_;

    // The thread's own.
    HistoryOwed owed_{HISTORY_OWED_FILE};
    Facts facts_;
    u64 movedMs_ = 0;  ///< when something last went through
    u64 minuteMs_ = 0;
    int inMinute_ = 0;  ///< batches sent since then
};

}  // namespace app
