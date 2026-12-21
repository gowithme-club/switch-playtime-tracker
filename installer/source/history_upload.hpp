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

#include "play_journal.hpp"

namespace app {

class HistoryUpload : private JournalReader {
public:
    struct Progress {
        float fraction = 0;    ///< of the whole work, reading and sending
        std::string through;   ///< ISO; the server's watermark, "" before the first batch
        int sessions = 0;
        int games = 0;
        int seconds = 0;
    };

    /// Sends what the server does not have yet, on a thread of its own. False
    /// when it could not start.
    bool start(const std::string& ingestUrl, const std::string& token);
    /// Ends it and waits for the thread: under a second, unless the network
    /// holds a name lookup.
    void stop();

    bool running() const { return running_; }
    /// Everything the server owed went up; read once `running` is false.
    bool finished() const { return finished_; }
    Progress progress();

private:
    static void threadMain(void* self);
    bool reached(s32 done, s32 total) override;
    bool run();
    bool waitForModule();
    bool send(std::vector<PlayJournalSession>* sessions, std::string* watermark);
    bool pause(int seconds);
    void setFraction(float fraction);

    std::string ingestUrl_;
    std::string token_;
    IngestConfig config_;
    Thread thread_ = {};
    bool threadMade_ = false;
    bool logStarted_ = false;  ///< the log is this run's, tries before included
    std::atomic<bool> running_{false};
    std::atomic<bool> stopping_{false};
    std::atomic<bool> finished_{false};
    Mutex lock_ = 0;
    Progress progress_;
};

}  // namespace app
