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
    SimpleDB(std::string_view db_directory, int block_size, int buffer_size);
    SimpleDB(std::string_view db_directory);
    ~SimpleDB() = default;

    std::shared_ptr<simpledb::tx::Transaction> new_tx();

    std::shared_ptr<simpledb::file::FileManager> file_manager();
    std::shared_ptr<simpledb::log::LogManager> log_manager();
    std::shared_ptr<simpledb::buffer::BufferManager> buffer_manager();
    std::shared_ptr<simpledb::metadata::MetadataManager> metadata_manager();
    std::shared_ptr<simpledb::plan::Planner> planner();
private:
    std::string d_db_directory;
    int d_block_size;
    int d_buffer_size;
    std::shared_ptr<simpledb::file::FileManager> d_file_manager;
    std::shared_ptr<simpledb::log::LogManager> d_log_manager;
    std::shared_ptr<simpledb::buffer::BufferManager> d_buffer_manager;
    std::shared_ptr<simpledb::metadata::MetadataManager> d_metadata_manager;
    std::shared_ptr<simpledb::plan::Planner> d_planner;
};

} // namespace simpledb::server
