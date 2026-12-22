#pragma once

#include <stddef.h>
#include <stdint.h>

// How a play history goes to a server that takes it oldest first, a batch at a
// time. Kept free of Horizon services so the host tests can check it (tests/).
//
// One session the server cannot take must not hold up the ones after it, and a
// server that takes nothing for a while must not cost the person any. So a batch
// that does not go is halved, down to the one session at fault. That one is
// offered a few times, then set aside, and the history goes on after it: a whole
// batch, and when that does not go the next session alone. When nothing goes
// after several set aside it is the server's trouble, and the upload goes back
// to the first of them.
//
// Whenever something goes, those set aside are offered again, each once. A
// session that fails right after the server took another, several times over, is
// at fault itself, and only that one is left out. With no history left to go
// before it, or no room to set another aside, the last batch that went is sent
// once more: the same one, for a server may take a session among others and
// fail on it alone.
//
// A position says where in the history an offer begins. Its meaning is the
// host's: a moment for the module, which reads the journal from there every
// time, an index for the installer, which holds the whole list. The host also
// keeps the oldest one set aside where it outlives the program (history_owed.hpp).
class Backfill {
public:
    /// Whose fault it is that an offer did not go.
    enum class Fault {
        Link,     ///< not the sessions': no connection, or the server turns away everything
        Batch,    ///< perhaps the sessions': an error, or no answer in time
        Refused,  ///< the sessions': the server will not have them as they are
    };

    /// What to do next.
    enum class Next {
        Offer,  ///< the next offer, at once
        Wait,   ///< the next offer, after a while that grows (waits)
        Stuck,  ///< nothing goes: after a long while, from the first that did not
        Done,   ///< nothing, all of it was offered
    };

    /// By how the request ended: whether it reached the server, and the status.
    static Fault faultOf(bool connected, int status) {
        if (!connected || status == 401 || status == 429) return Fault::Link;
        return status == 400 || status == 413 || status == 422 ? Fault::Refused : Fault::Batch;
    }

    /// Batches hold up to `largest` sessions; a halved one doubles again after
    /// `calm` that went in a row.
    Backfill(size_t largest, unsigned calm) : largest_(largest), calm_(calm), size_(largest) {}

    /// Begins at `position`, with nothing set aside.
    void restart(int64_t position) {
        position_ = position;
        offers_ = waits_ = 0;
        asides_ = 0;
        turn_ = Turn::History;
    }

    /// Where the next offer begins, and the most sessions it may hold.
    int64_t position() const {
        return turn_ == Turn::Aside ? aside_[at_].position : turn_ == Turn::Taken ? taken_ : position_;
    }
    size_t size() const { return turn_ == Turn::History ? size_ : turn_ == Turn::Taken ? takenCount_ : 1; }
    /// Whether it is that last batch, which only shows that the server takes any.
    bool probing() const { return turn_ == Turn::Taken; }

    /// The offer of `count` sessions went; the history goes on at `next`.
    void went(size_t count, int64_t next) {
        if (turn_ == Turn::Taken) {
            offers_ = 0;
            size_t failed = 0;
            while (failed < asides_ && aside_[failed].failures > 0) failed++;
            offerAsides(failed);
            return;
        }
        offers_ = waits_ = 0;
        if (turn_ == Turn::Aside) {
            dropAside();
            return;
        }
        taken_ = position_;
        takenCount_ = count;
        position_ = next;
        if (++wentInRow_ >= calm_) {
            wentInRow_ = 0;
            size_ = size_ * 2 < largest_ ? size_ * 2 : largest_;
        }
        offerAsides(asides_);
    }

    /// The offer of `count` sessions did not go; what comes after them begins at
    /// `next`.
    Next failed(Fault fault, size_t count, int64_t next) {
        if (fault == Fault::Link) return Next::Wait;
        // Not even what it had taken: from the first set aside, after a while.
        if (turn_ == Turn::Taken) return ++offers_ < kOffers ? wait() : goBack();
        const bool refused = fault == Fault::Refused;
        if (turn_ == Turn::Aside) {
            if (refused || ++aside_[at_].failures == kFailures) {
                leftOut_++;
                dropAside();
            } else if (++at_ == offered_) {
                turn_ = Turn::History;
            }
            return Next::Offer;
        }
        wentInRow_ = 0;
        const bool more = asides_ > 0;
        if (count > 1) {
            size_ = more ? 1 : count / 2;
            return Next::Offer;
        }
        if (!refused) {
            wait();
            if (!more && ++offers_ < kOffers) return Next::Wait;
        }
        offers_ = 0;
        size_ = largest_;
        if (asides_ == kAsides) return check();
        aside_[asides_++] = {position_, 0};
        position_ = next;
        return more && !refused ? Next::Wait : Next::Offer;
    }

    /// There is nothing to offer at position().
    Next ended() {
        if (turn_ == Turn::Aside) {
            // Not where it was: the history was read anew.
            dropAside();
            return Next::Offer;
        }
        if (asides_ == 0) return Next::Done;
        return turn_ == Turn::Taken ? goBack() : check();
    }

    /// How long to wait after Next::Wait, from 1 to 3; 0 when only the link failed.
    unsigned waits() const { return waits_; }
    /// Sessions left out for good.
    unsigned leftOut() const { return leftOut_; }
    /// Where the oldest one set aside begins; -1 when there is none.
    int64_t firstAside() const { return asides_ > 0 ? aside_[0].position : -1; }

private:
    static constexpr unsigned kOffers = 4;    ///< of the same before it is set aside or nothing goes
    static constexpr unsigned kFailures = 4;  ///< each after another went, before it is left out
    static constexpr size_t kAsides = 8;

    /// What is on offer: the history, one set aside, or the last batch that went.
    enum class Turn { History, Aside, Taken };

    struct Aside {
        int64_t position;
        unsigned failures;  ///< since it was set aside
    };

    Next wait() {
        if (waits_ < kOffers - 1) waits_++;
        return Next::Wait;
    }

    void offerAsides(size_t count) {
        at_ = 0;
        offered_ = count;
        turn_ = count > 0 ? Turn::Aside : Turn::History;
    }

    void dropAside() {
        asides_--;
        offered_--;
        for (size_t i = at_; i < asides_; i++) aside_[i] = aside_[i + 1];
        if (at_ == offered_) turn_ = Turn::History;
    }

    /// Nothing new can go before those set aside.
    Next check() {
        // Nothing went after them, so nothing says it is not the server.
        if (aside_[0].failures == 0) return goBack();
        turn_ = Turn::Taken;
        return wait();
    }

    Next goBack() {
        restart(aside_[0].position);
        return Next::Stuck;
    }

    size_t largest_;
    unsigned calm_;
    size_t size_;
    unsigned wentInRow_ = 0;
    int64_t position_ = 0;  ///< how far the history has been offered
    int64_t taken_ = 0;     ///< where the last batch of it that went began
    size_t takenCount_ = 1;
    unsigned offers_ = 0;  ///< failures in a row of the same offer
    unsigned waits_ = 0;
    Turn turn_ = Turn::History;
    Aside aside_[kAsides] = {};
    size_t asides_ = 0;
    size_t at_ = 0;       ///< the one on offer
    size_t offered_ = 0;  ///< how many of them are offered this time
    unsigned leftOut_ = 0;
};
