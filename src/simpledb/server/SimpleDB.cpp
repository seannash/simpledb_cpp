#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/plan/BasicQueryPlanner.hpp"
#include "simpledb/plan/BasicUpdatePlanner.hpp"
#include "simpledb/index/planner/IndexUpdatePlanner.hpp"

#include <filesystem>

namespace {

const int DEFAULT_BLOCK_SIZE = 4096;
const int DEFAULT_BUFFER_SIZE = 4000;


}

namespace simpledb::server {

SimpleDB::SimpleDB(std::string_view dbDirectory, int blockSize, int bufferSize)
    : d_dbDirectory(dbDirectory)
    , d_blockSize(blockSize)
    , d_bufferSize(bufferSize)
{
    bool isNew = !std::filesystem::exists(dbDirectory);


    // Initialize components in the correct order
    d_fileManager = std::make_shared<simpledb::file::FileManager>(dbDirectory, blockSize);
    d_logManager = std::make_shared<simpledb::log::LogManager>(d_fileManager, "logfile");
    d_bufferManager = std::make_shared<simpledb::buffer::BufferManager>(d_fileManager, d_logManager, bufferSize);
    auto tx = newTx();
    if (!isNew) {
        tx->recover();
    }
    d_metadataManager = std::make_shared<simpledb::metadata::MetadataManager>(isNew, tx);
    tx->commit();
    std::shared_ptr<simpledb::plan::QueryPlanner> qplanner = std::make_shared<simpledb::plan::BasicQueryPlanner>(d_metadataManager);
    
    //std::shared_ptr<simpledb::plan::UpdatePlanner> uplanner = std::make_shared<simpledb::plan::BasicUpdatePlanner>(d_metadataManager);
    std::shared_ptr<simpledb::plan::UpdatePlanner> uplanner = std::make_shared<simpledb::index::planner::IndexUpdatePlanner>(d_metadataManager);
    
    d_planner = std::make_shared<simpledb::plan::Planner>(qplanner, uplanner);
}

SimpleDB::SimpleDB(std::string_view dbDirectory)
    : SimpleDB(dbDirectory, DEFAULT_BLOCK_SIZE, DEFAULT_BUFFER_SIZE)
{
}

std::shared_ptr<simpledb::file::FileManager> SimpleDB::fileManager() {
    return d_fileManager;
}

std::shared_ptr<simpledb::log::LogManager> SimpleDB::logManager() {
    return d_logManager;
}

std::shared_ptr<simpledb::buffer::BufferManager> SimpleDB::bufferManager() {
    return d_bufferManager;
}

std::shared_ptr<simpledb::tx::Transaction> SimpleDB::newTx() {
    return std::make_shared<simpledb::tx::Transaction>(d_fileManager, d_logManager, d_bufferManager);
}

std::shared_ptr<simpledb::metadata::MetadataManager> SimpleDB::metadataManager() {
    return d_metadataManager;
}

std::shared_ptr<simpledb::plan::Planner> SimpleDB::planner() {
    return d_planner;
}

} // namespace simpledb::server
