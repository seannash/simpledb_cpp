#pragma once

#include "simpledb/log/LogManager.hpp"
#include "simpledb/buffer/BufferManager.hpp"
#include "simpledb/file/FileManager.hpp"
#include "simpledb/tx/concurrency/ConcurrencyManager.hpp"
#include "simpledb/tx/recovery/RecoveryManager.hpp"
#include "simpledb/tx/BufferList.hpp"
#include <mutex>
#include <memory>
#include <string>

namespace recovery {
class RecoveryManager;
}

namespace simpledb::tx {

class Transaction {
public:
    Transaction(std::shared_ptr<simpledb::file::FileManager> fileManager, std::shared_ptr<simpledb::log::LogManager> logManager, std::shared_ptr<simpledb::buffer::BufferManager> bufferManager);
    // Rolls back if the transaction was neither committed nor rolled back.
    ~Transaction();

    // The recovery manager points back to its transaction.
    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;

    void commit();
    void rollback();
    void recover();

    void pin(const simpledb::file::BlockId& blk);
    void unpin(const simpledb::file::BlockId& blk);

    int getInt(const simpledb::file::BlockId& blk, int offset);
    std::string getString(const simpledb::file::BlockId& blk, int offset);

    void setInt(const simpledb::file::BlockId& blk, int offset, int val, bool okToLog);
    void setString(const simpledb::file::BlockId& blk, int offset, const std::string& val, bool okToLog);

    int availableBuffers();
    int size(const std::string& filename);
    simpledb::file::BlockId append(const std::string& filename);
    int blockSize();
private:
    std::shared_ptr<simpledb::file::FileManager> d_fileManager;
    std::shared_ptr<simpledb::log::LogManager> d_logManager;
    std::shared_ptr<simpledb::buffer::BufferManager> d_bufferManager;
    int d_txnum;
    bool d_ended;  // committed or rolled back

    simpledb::tx::concurrency::ConcurrencyManager d_concurrencyManager;
    recovery::RecoveryManager d_recoveryManager;
    BufferList d_myBuffers;

    // The buffer holding a block this transaction has pinned. Throws if it has not.
    simpledb::buffer::Buffer& pinnedBuffer(const simpledb::file::BlockId& blk);

    static int nextTxnum();
};

} // namespace simpledb::tx