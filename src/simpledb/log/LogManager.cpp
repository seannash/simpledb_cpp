#include "simpledb/log/LogManager.hpp"
#include <cstring>

namespace simpledb::log {

LogManager::LogManager(std::shared_ptr<file::FileManager> fileManager, const std::string& logFilePath)
    : d_fileManager(fileManager)
    , d_logFile(logFilePath)
    , d_logPage(fileManager->blockSize())
    , d_currentBlock(file::BlockId(logFilePath, 0))
    , d_latestLsn(0)
    , d_lastSavedLsn(0)
{
    int logSize = fileManager->length(logFilePath);
    if (logSize == 0) {
        d_currentBlock = appendNewBlock();
    } else {
        d_currentBlock = file::BlockId(logFilePath, logSize - 1);
        d_fileManager->read(d_currentBlock, &d_logPage);
    }
}

int LogManager::append(std::span<char> logRecord) {
    std::lock_guard guard(d_mutex);
    int boundary = d_logPage.getInt(0);
    int recordSize = logRecord.size();
    int bytesNeeded = recordSize + sizeof(int);
    if ((boundary - bytesNeeded) < (int)sizeof(int)) {
        flush();
        d_currentBlock = appendNewBlock();
        boundary = d_logPage.getInt(0);
    }
    int recPos = boundary - bytesNeeded;
    d_logPage.setBytes(recPos, logRecord);
    d_logPage.setInt(0, recPos);
    d_latestLsn++;
    return d_latestLsn;
}

file::BlockId LogManager::appendNewBlock() {
    file::BlockId blk = d_fileManager->append(d_logFile);
    d_logPage.setInt(0, d_fileManager->blockSize());
    d_fileManager->write(blk, &d_logPage);
    return blk;
}

void LogManager::flush(int lsn) {
    std::lock_guard guard(d_mutex);
    if (lsn >= d_lastSavedLsn) {
        flush();
    }
}

void LogManager::flush() {
    std::lock_guard guard(d_mutex);
    d_fileManager->write(d_currentBlock, &d_logPage);
    d_lastSavedLsn = d_latestLsn;
}

LogIterator LogManager::iterator() {
    std::lock_guard guard(d_mutex);
    flush();
    return LogIterator(d_fileManager, d_currentBlock);
}

} // namespace simpledb::log
