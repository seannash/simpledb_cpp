#pragma once

#include "simpledb/buffer/Buffer.hpp"
#include "simpledb/file/FileManager.hpp"
#include "simpledb/log/LogManager.hpp"

#include <memory>

namespace simpledb::buffer {

class BufferManager {
public:
    BufferManager(std::shared_ptr<simpledb::file::FileManager> fileManager, std::shared_ptr<simpledb::log::LogManager> logManager, int numBuffers);
    ~BufferManager();
    std::shared_ptr<Buffer> pin(const simpledb::file::BlockId& blk);
    void unpin(Buffer& buffer);

    int available();
    void flushAll(int txnum);

private:
    std::mutex d_mutex;
    std::shared_ptr<simpledb::file::FileManager> d_fileManager;
    std::shared_ptr<simpledb::log::LogManager> d_logManager;
    int d_numBuffers;
    std::vector<std::shared_ptr<Buffer>> d_bufferPool;
    int d_numAvailable;

    std::shared_ptr<Buffer> chooseUnpinnedBuffer();
    std::shared_ptr<Buffer> findExistingBuffer(const simpledb::file::BlockId& blk);
    std::shared_ptr<Buffer> tryToPin(const simpledb::file::BlockId& blk);
};
} // namespace simpledb::buffer

