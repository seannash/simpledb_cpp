#pragma once

#include <string>
#include <memory>
#include <mutex>
#include <span>

#include "simpledb/file/FileManager.hpp"
#include "simpledb/log/LogIterator.hpp"
#include "simpledb/file/Page.hpp"

namespace simpledb::log {

class LogManager {
public:
    LogManager(std::shared_ptr<file::FileManager> fileManager, const std::string& logFilePath);
    ~LogManager() = default;

    int append(std::span<char> data);
    void flush(int lsn);
    void flush();
    LogIterator iterator();

private:
    // Guards the log page and the LSN counters. Recursive because the public
    // methods call one another.
    std::recursive_mutex d_mutex;
    std::shared_ptr<file::FileManager> d_fileManager;
    std::string d_logFile;
    file::Page d_logPage;
    file::BlockId d_currentBlock;
    int d_latestLsn;
    int d_lastSavedLsn;

    file::BlockId appendNewBlock();
    
};

} // namespace simpledb::log
