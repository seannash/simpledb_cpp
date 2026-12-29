#include "simpledb/tx/Transaction.hpp"
#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
namespace simpledb::tx {

namespace {
// Block number of the dummy block that stands for the end of a file.
constexpr int END_OF_FILE = -1;
}

Transaction::Transaction(std::shared_ptr<simpledb::file::FileManager> fileManager,
                       std::shared_ptr<simpledb::log::LogManager> logManager,
                       std::shared_ptr<simpledb::buffer::BufferManager> bufferManager)
    : d_fileManager(fileManager)
    , d_logManager(logManager)
    , d_bufferManager(bufferManager)
    , d_txnum(nextTxnum())
    , d_ended(false)
    , d_concurrencyManager()
    , d_recoveryManager(this, d_txnum, d_logManager, d_bufferManager)
    , d_myBuffers(d_bufferManager)
{
}

Transaction::~Transaction() {
    if (!d_ended) {
        // Abandoned without commit or rollback, for instance because of an
        // exception. Undo its changes before other transactions can see them.
        try {
            rollback();
        } catch (const std::exception& e) {
            // A destructor must not throw. Recovery undoes the changes when the
            // database is next opened.
            std::cerr << "Transaction " << d_txnum << ": rollback failed: " << e.what() << std::endl;
        }
    }
    d_concurrencyManager.release();
    d_myBuffers.unpinAll();
}

void Transaction::commit() {
    d_recoveryManager.commit();
    d_ended = true;
    d_concurrencyManager.release();
    d_myBuffers.unpinAll();
}

void Transaction::rollback() {
    d_recoveryManager.rollback();
    d_ended = true;
    d_concurrencyManager.release();
    d_myBuffers.unpinAll();
}

void Transaction::recover() {
    d_bufferManager->flushAll(d_txnum);
    d_recoveryManager.recover();
}

void Transaction::pin(const simpledb::file::BlockId& blk) {
    d_myBuffers.pin(blk);
}

void Transaction::unpin(const simpledb::file::BlockId& blk) {
    d_myBuffers.unpin(blk);
}

int Transaction::getInt(const simpledb::file::BlockId& blk, int offset) {
    d_concurrencyManager.sLock(blk);
    auto& buffer = pinnedBuffer(blk);
    return buffer.contents().getInt(offset);
}

std::string Transaction::getString(const simpledb::file::BlockId& blk, int offset) {
    d_concurrencyManager.sLock(blk);
    auto& buffer = pinnedBuffer(blk);
    return buffer.contents().getString(offset);
}

void Transaction::setInt(const simpledb::file::BlockId& blk, int offset, int val, bool okToLog) {
    d_concurrencyManager.xLock(blk);
    auto& buffer = pinnedBuffer(blk);
    int lsn = -1;
    if (okToLog) {
        lsn = d_recoveryManager.setInt(buffer, offset, val);
    }
    auto& page = buffer.contents();
    page.setInt(offset, val);
    buffer.setModified(d_txnum, lsn);
}

void Transaction::setString(const simpledb::file::BlockId& blk, int offset, const std::string& val, bool okToLog) {
    d_concurrencyManager.xLock(blk);
    auto& buffer = pinnedBuffer(blk);
    int lsn = -1;
    if (okToLog) {
        lsn = d_recoveryManager.setString(buffer, offset, val);
    }
    auto& page = buffer.contents();
    page.setString(offset, val);
    buffer.setModified(d_txnum, lsn);
}

simpledb::buffer::Buffer& Transaction::pinnedBuffer(const simpledb::file::BlockId& blk) {
    auto buffer = d_myBuffers.getBuffer(blk);
    if (!buffer) {
        throw std::runtime_error("Transaction: block is not pinned: " + blk.toString());
    }
    return *buffer;  // the buffer manager keeps the buffer alive
}

int Transaction::availableBuffers() {
    return d_bufferManager->available();
}

int Transaction::size(const std::string& filename) {
    // Lock the end-of-file marker so the file cannot grow while we rely on its size.
    d_concurrencyManager.sLock(file::BlockId(filename, END_OF_FILE));
    return d_fileManager->length(filename);
}

simpledb::file::BlockId Transaction::append(const std::string& filename) {
    d_concurrencyManager.xLock(file::BlockId(filename, END_OF_FILE));
    return d_fileManager->append(filename);
}

int Transaction::blockSize() {
    return d_fileManager->blockSize();
}

int Transaction::nextTxnum() {
    static int nextTxnum = 0;
    static std::mutex s_txnumMutex;
    std::lock_guard<std::mutex> lock(s_txnumMutex);
    return nextTxnum++;
}

} // namespace simpledb::tx 
