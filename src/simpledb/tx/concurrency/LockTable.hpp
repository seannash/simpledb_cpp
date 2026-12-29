#pragma once

#include "simpledb/file/BlockId.hpp"

#include <chrono>
#include <mutex>
#include <unordered_map>

namespace simpledb::tx::concurrency {

class LockTable {
public:
    // How long a lock request waits before giving up.
    static constexpr std::chrono::milliseconds DEFAULT_MAX_WAIT{10000};

    LockTable();
    explicit LockTable(std::chrono::milliseconds maxWait);
    ~LockTable() = default;

    // Both throw LockAbortException if the lock is not granted in time.
    void sLock(simpledb::file::BlockId blk);
    void xLock(simpledb::file::BlockId blk);
    void unlock(simpledb::file::BlockId blk);

private:
    std::chrono::milliseconds d_maxWait;
    std::mutex d_mutex;
    std::unordered_map<simpledb::file::BlockId, int> d_locks;

    bool hasXLock(simpledb::file::BlockId& blk);
    bool hasOtherSLock(simpledb::file::BlockId& blk);

    bool waitingTooLong(std::chrono::steady_clock::time_point startTime);

};

} // namespace simpledb::tx::concurrency