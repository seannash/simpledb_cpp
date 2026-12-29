#include "simpledb/tx/concurrency/LockTable.hpp"
#include <stdexcept>
#include <thread>
#include <chrono>

namespace simpledb::tx::concurrency {

namespace {
constexpr int MAX_WAITING_TIME = 10;
}

LockTable::LockTable() {}

void LockTable::sLock(simpledb::file::BlockId blk) {
    std::unique_lock<std::mutex> lock(d_mutex);
    //lock.lock();
    try {
        auto startTime = std::chrono::steady_clock::now();
        while (hasXLock(blk) && !waitingTooLong(startTime)) {
            lock.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            lock.lock();
        }
        if (hasXLock(blk))
            throw std::runtime_error("LockTable::sLock: Has x lock");
        d_locks[blk] += 1;
    } catch (const std::runtime_error& e) {
        throw std::runtime_error("LockTable::sLock: " + std::string(e.what()));
    }
}

void LockTable::xLock(simpledb::file::BlockId blk) {
    std::unique_lock<std::mutex> lock(d_mutex);
    try {
        auto startTime = std::chrono::steady_clock::now();
        while (hasOtherSLock(blk) && !waitingTooLong(startTime)) {
            lock.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            lock.lock();
        }
        if (hasOtherSLock(blk))
            throw std::runtime_error("LockTable::xLock: Has other s lock");
        d_locks[blk] = -1;
    } catch (const std::runtime_error& e) {
        throw std::runtime_error("LockTable::xLock: " + std::string(e.what()));
    }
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
    return std::chrono::steady_clock::now() - startTime > std::chrono::seconds(MAX_WAITING_TIME);
}


} // namespace simpledb::tx::concurrency
