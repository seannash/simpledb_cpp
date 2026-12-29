#pragma once

#include "simpledb/file/FileManager.hpp"
#include "simpledb/log/LogManager.hpp"
#include "simpledb/file/Page.hpp"
#include "simpledb/file/BlockId.hpp"

namespace simpledb::buffer {

class Buffer {
public:
    Buffer(std::shared_ptr<simpledb::file::FileManager> fileManager, std::shared_ptr<simpledb::log::LogManager> logManager);
    ~Buffer();
    simpledb::file::Page& contents();
    simpledb::file::BlockId block();
    bool isPinned();
    void setModified(int txnum, int lsn);
    int modifingTx();

    void assignToBlock(const simpledb::file::BlockId& blk);
    void flush();
    void pin();
    void unpin();

private:
    std::shared_ptr<simpledb::file::FileManager> d_fileManager;
    std::shared_ptr<simpledb::log::LogManager> d_logManager;
    simpledb::file::Page d_page;
    int d_pins;
    int d_modifyingTx;
    int d_modifyingLsn;
    simpledb::file::BlockId d_blockId;


};

} // namespace simpledb::buffer

