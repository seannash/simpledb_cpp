#include "simpledb/tx/concurrency/ConcurrencyManager.hpp"
#include <stdexcept>

namespace simpledb::tx::concurrency {

ConcurrencyManager::ConcurrencyManager() = default;

ConcurrencyManager::~ConcurrencyManager() {
    release();
}

void ConcurrencyManager::sLock(const simpledb::file::BlockId& blk) {
    if (d_locks.find(blk) == d_locks.end()) {
        s_lockTable.sLock(blk);
        d_locks[blk] = "S";
    }
}

void ConcurrencyManager::xLock(const simpledb::file::BlockId& blk) {
    if (!hasXLock(blk)) {
        sLock(blk);  // Upgrade to X lock by first getting S lock
        s_lockTable.xLock(blk);
        d_locks[blk] = "X";
    }
}

void ConcurrencyManager::release() {
    for (const auto& [blk, _] : d_locks) {
        s_lockTable.unlock(blk);
    }
    d_locks.clear();
}

bool ConcurrencyManager::hasXLock(const simpledb::file::BlockId& blk) {
    auto it = d_locks.find(blk);
    return it != d_locks.end() && it->second == "X";
}

} // namespace simpledb::tx::concurrency
