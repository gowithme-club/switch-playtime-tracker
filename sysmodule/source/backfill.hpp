#pragma once

#include <stddef.h>
#include <stdint.h>

// How a play history goes to a server that takes it oldest first, a batch at a
// time. Kept free of Horizon services so the host tests can check it (tests/).
//
// One session the server cannot take must not hold up the ones after it, and a
// server that takes nothing for a while must not cost the person any. So a batch
// that does not go is halved, down to the one session at fault. That one is
// offered a few times, then set aside, and offered again once something after it
// has gone: only a session the server refuses while it takes others is left out.
// To see whether anything goes at all, a whole batch after it is tried and then
// the next session alone, a few times over; when nothing does it is the server's
// trouble, and the upload goes back to the first one set aside.
//
// A position says where in the history an offer begins. Its meaning is the
// host's: a moment for the module, which reads the journal from there every
// time, an index for the installer, which holds the whole list.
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
        again_ = false;
    }

    /// Where the next offer begins, and the most sessions it may hold.
    int64_t position() const { return again_ ? aside_[0] : position_; }
    size_t size() const { return again_ ? 1 : size_; }

    /// The offer went; the history goes on at `next`.
    void went(int64_t next) {
        offers_ = waits_ = 0;
        if (again_) {
            dropAside();
            return;
        }
        position_ = next;
        if (++wentInRow_ >= calm_) {
            wentInRow_ = 0;
            size_ = size_ * 2 < largest_ ? size_ * 2 : largest_;
        }
        again_ = asides_ > 0;
    }

    /// The offer of `count` sessions did not go; what comes after them begins at
    /// `next`.
    Next failed(Fault fault, size_t count, int64_t next) {
        if (fault == Fault::Link) return Next::Wait;
        wentInRow_ = 0;
        const bool probe = !again_ && asides_ > 0;
        if (count > 1) {
            size_ = probe ? 1 : count / 2;
            return Next::Offer;
        }
        const bool refused = fault == Fault::Refused;
        if (!refused && waits_ < kOffers - 1) waits_++;
        if (!refused && !probe && ++offers_ < kOffers) return Next::Wait;
        offers_ = 0;
        if (again_) {
            leftOut_++;
            waits_ = 0;
            dropAside();
            return Next::Offer;
        }
        size_ = largest_;
        if (asides_ == kAsides) return goBack();
        aside_[asides_++] = position_;
        position_ = next;
        return probe && !refused ? Next::Wait : Next::Offer;
    }

    /// There is nothing to offer at position().
    Next ended() {
        if (again_) {
            // Not where it was: the history was read anew.
            dropAside();
            return Next::Offer;
        }
        return asides_ > 0 ? goBack() : Next::Done;
    }

    /// How long to wait after Next::Wait, from 1 to 3; 0 when only the link failed.
    unsigned waits() const { return waits_; }
    /// Sessions left out for good.
    unsigned leftOut() const { return leftOut_; }

private:
    static constexpr unsigned kOffers = 4;
    static constexpr size_t kAsides = 8;

    void dropAside() {
        asides_--;
        for (size_t i = 0; i < asides_; i++) aside_[i] = aside_[i + 1];
        again_ = asides_ > 0;
    }

    Next goBack() {
        position_ = aside_[0];
        asides_ = 0;
        waits_ = 0;
        return Next::Stuck;
    }

    size_t largest_;
    unsigned calm_;
    size_t size_;
    unsigned wentInRow_ = 0;
    int64_t position_ = 0;
    unsigned offers_ = 0;  ///< failures of the one session on offer
    unsigned waits_ = 0;
    int64_t aside_[kAsides] = {};  ///< where the ones set aside begin, oldest first
    size_t asides_ = 0;
    bool again_ = false;  ///< the first of them is on offer again
    unsigned leftOut_ = 0;
};
