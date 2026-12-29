#pragma once

#include "LockTable.hpp"
#include <unordered_map>
#include <string>

namespace simpledb::tx::concurrency {

class ConcurrencyManager {
public:
    ConcurrencyManager();
    ~ConcurrencyManager();

    void sLock(const simpledb::file::BlockId& blk);
    void xLock(const simpledb::file::BlockId& blk);
    void release();

private:
    inline static LockTable s_lockTable;  // shared by all transactions
    std::unordered_map<simpledb::file::BlockId, std::string> d_locks;

    bool hasXLock(const simpledb::file::BlockId& blk);
};

} // namespace simpledb::tx::concurrency
