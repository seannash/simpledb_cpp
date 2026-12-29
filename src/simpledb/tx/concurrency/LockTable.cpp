#include "simpledb/tx/concurrency/LockTable.hpp"
#include "simpledb/tx/concurrency/LockAbortException.hpp"
#include <thread>
#include <chrono>

namespace simpledb::tx::concurrency {

LockTable::LockTable()
    : LockTable(DEFAULT_MAX_WAIT) {}

LockTable::LockTable(std::chrono::milliseconds maxWait)
    : d_maxWait(maxWait) {}

void LockTable::sLock(simpledb::file::BlockId blk) {
    std::unique_lock<std::mutex> lock(d_mutex);
    auto startTime = std::chrono::steady_clock::now();
    while (hasXLock(blk) && !waitingTooLong(startTime)) {
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        lock.lock();
    }
    if (hasXLock(blk))
        throw LockAbortException("LockTable::sLock: timed out waiting for " + blk.toString());
    d_locks[blk] += 1;
}

void LockTable::xLock(simpledb::file::BlockId blk) {
    std::unique_lock<std::mutex> lock(d_mutex);
    auto startTime = std::chrono::steady_clock::now();
    while (hasOtherSLock(blk) && !waitingTooLong(startTime)) {
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        lock.lock();
    }
    if (hasOtherSLock(blk))
        throw LockAbortException("LockTable::xLock: timed out waiting for " + blk.toString());
    d_locks[blk] = -1;
}

void LockTable::unlock(simpledb::file::BlockId blk) {
    std::lock_guard<std::mutex> lock(d_mutex);
    int val = d_locks[blk];
    if (val > 1) {
        d_locks[blk] -= 1;
    } else {
        d_locks.erase(blk);
    }
}

bool LockTable::hasXLock(simpledb::file::BlockId& blk) {
    return d_locks[blk] < 0;
}

bool LockTable::hasOtherSLock(simpledb::file::BlockId& blk) {
    return d_locks[blk] > 1;
}

bool LockTable::waitingTooLong(std::chrono::steady_clock::time_point startTime) {
    return std::chrono::steady_clock::now() - startTime > d_maxWait;
}


} // namespace simpledb::tx::concurrency
