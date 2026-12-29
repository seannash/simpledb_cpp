#pragma once

#include <span>

#include "simpledb/file/Page.hpp"
#include "simpledb/file/BlockId.hpp"
#include "simpledb/file/FileManager.hpp"

namespace simpledb::log {

class LogIterator {
public:
    LogIterator(std::shared_ptr<file::FileManager> fileManager, file::BlockId blk);
    ~LogIterator();

    bool hasNext();
    std::vector<char> next();

    void moveToBlock(file::BlockId blk);

private:
    std::shared_ptr<file::FileManager> d_fileManager;
    file::BlockId d_blk;
    file::Page d_page;
    int d_currentPos;
    int d_boundary;
};

} // namespace simpledb::log