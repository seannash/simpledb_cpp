#pragma once

#include "simpledb/buffer/Buffer.hpp"
#include "simpledb/buffer/BufferAbortException.hpp"
#include "simpledb/file/FileManager.hpp"
#include "simpledb/log/LogManager.hpp"

#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <vector>

namespace simpledb::buffer {

class BufferManager {
public:
    // How long pin waits for a buffer before giving up.
    static constexpr std::chrono::milliseconds DEFAULT_MAX_WAIT{10000};

    BufferManager(std::shared_ptr<simpledb::file::FileManager> fileManager,
                  std::shared_ptr<simpledb::log::LogManager> logManager,
                  int numBuffers,
                  std::chrono::milliseconds maxWait = DEFAULT_MAX_WAIT);
    ~BufferManager();

    // Pins a buffer to the block, waiting for one to be unpinned if the pool
    // is full. Throws BufferAbortException if none becomes available in time.
    std::shared_ptr<Buffer> pin(const simpledb::file::BlockId& blk);
    void unpin(Buffer& buffer);
    int available();
    void flushAll(int txnum);

private:
    std::mutex d_mutex;
    std::condition_variable d_bufferAvailable;
    std::shared_ptr<simpledb::file::FileManager> d_fileManager;
    std::shared_ptr<simpledb::log::LogManager> d_logManager;
    int d_numBuffers;
    std::vector<std::shared_ptr<Buffer>> d_bufferPool;
    int d_numAvailable;
    std::chrono::milliseconds d_maxWait;

    std::shared_ptr<Buffer> chooseUnpinnedBuffer();
    std::shared_ptr<Buffer> findExistingBuffer(const simpledb::file::BlockId& blk);
    std::shared_ptr<Buffer> tryToPin(const simpledb::file::BlockId& blk);
};

} // namespace simpledb::buffer
