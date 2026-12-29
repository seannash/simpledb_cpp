#pragma once

#include "simpledb/file/BlockId.hpp"

#include <chrono>
#include <mutex>
#include <unordered_map>

namespace simpledb::tx::concurrency {

class LockTable {
public:
    LockTable();
    ~LockTable() = default;

    void sLock(simpledb::file::BlockId blk);
    void xLock(simpledb::file::BlockId blk);
    void unlock(simpledb::file::BlockId blk);

private:
    std::mutex d_mutex;
    std::unordered_map<simpledb::file::BlockId, int> d_locks;

    bool hasXLock(simpledb::file::BlockId& blk);
    bool hasOtherSLock(simpledb::file::BlockId& blk);

    bool waitingTooLong(std::chrono::steady_clock::time_point startTime);

};

} // namespace simpledb::tx::concurrency