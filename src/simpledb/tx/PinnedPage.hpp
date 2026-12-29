#pragma once

#include "simpledb/file/BlockId.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <utility>

namespace simpledb::tx {

// Keeps a block pinned for as long as the object lives. There is exactly one
// owner of each pin: a PinnedPage can be moved but not copied, so a pin cannot
// be released twice.
//
// The transaction has to outlive the object. If the transaction has ended in
// the meantime it has already released its pins, and unpinning does nothing.
class PinnedPage {
public:
    PinnedPage(Transaction& tx, file::BlockId blk)
        : d_tx(&tx)
        , d_blk(std::move(blk)) {
        d_tx->pin(d_blk);
    }

    ~PinnedPage() {
        release();
    }

    PinnedPage(PinnedPage&& other) noexcept
        : d_tx(std::exchange(other.d_tx, nullptr))
        , d_blk(std::move(other.d_blk)) {}

    PinnedPage& operator=(PinnedPage&& other) noexcept {
        if (this != &other) {
            release();
            d_tx = std::exchange(other.d_tx, nullptr);
            d_blk = std::move(other.d_blk);
        }
        return *this;
    }

    PinnedPage(const PinnedPage&) = delete;
    PinnedPage& operator=(const PinnedPage&) = delete;

    const file::BlockId& block() const { return d_blk; }

private:
    Transaction* d_tx;  // null once moved from
    file::BlockId d_blk;

    void release() noexcept {
        if (d_tx) {
            d_tx->unpin(d_blk);
        }
    }
};

} // namespace simpledb::tx
