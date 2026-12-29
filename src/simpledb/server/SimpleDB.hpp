#pragma once

#include "simpledb/tx/Transaction.hpp"
#include "simpledb/buffer/BufferManager.hpp"
#include "simpledb/log/LogManager.hpp"
#include "simpledb/file/FileManager.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/plan/Planner.hpp"

namespace simpledb::server {

class SimpleDB {
public:
    SimpleDB(std::string_view dbDirectory, int blockSize, int bufferSize);
    SimpleDB(std::string_view dbDirectory);
    ~SimpleDB() = default;

    // The caller owns the transaction. Plans, scans and indexes only refer to it,
    // so it has to outlive them.
    std::unique_ptr<simpledb::tx::Transaction> newTx();

    std::shared_ptr<simpledb::file::FileManager> fileManager();
    std::shared_ptr<simpledb::log::LogManager> logManager();
    std::shared_ptr<simpledb::buffer::BufferManager> bufferManager();
    std::shared_ptr<simpledb::metadata::MetadataManager> metadataManager();
    std::shared_ptr<simpledb::plan::Planner> planner();
private:
    std::string d_dbDirectory;
    int d_blockSize;
    int d_bufferSize;
    std::shared_ptr<simpledb::file::FileManager> d_fileManager;
    std::shared_ptr<simpledb::log::LogManager> d_logManager;
    std::shared_ptr<simpledb::buffer::BufferManager> d_bufferManager;
    std::shared_ptr<simpledb::metadata::MetadataManager> d_metadataManager;
    std::shared_ptr<simpledb::plan::Planner> d_planner;
};

} // namespace simpledb::server
