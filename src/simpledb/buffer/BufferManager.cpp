#include "simpledb/buffer/BufferManager.hpp"
#include <algorithm>

namespace simpledb::buffer {

BufferManager::BufferManager(std::shared_ptr<simpledb::file::FileManager> fileManager,
                           std::shared_ptr<simpledb::log::LogManager> logManager,
                           int numBuffers,
                           std::chrono::milliseconds maxWait)
    : d_mutex()
    , d_bufferAvailable()
    , d_fileManager(fileManager)
    , d_logManager(logManager)
    , d_numBuffers(numBuffers)
    , d_bufferPool()
    , d_numAvailable(numBuffers)
    , d_maxWait(maxWait)
{
    for (int i = 0; i < numBuffers; i++) {
        d_bufferPool.push_back(std::make_shared<Buffer>(fileManager, logManager));
    }
}

BufferManager::~BufferManager() {

}

int BufferManager::available() {
    std::lock_guard guard(d_mutex);
    return d_numAvailable;
}

void BufferManager::flushAll(int txnum) {
    std::lock_guard guard(d_mutex);
    for (auto& buffer : d_bufferPool) {
        if (buffer->modifingTx() == txnum) {
            buffer->flush();
        }
    }
}

std::shared_ptr<Buffer> BufferManager::pin(const simpledb::file::BlockId& blk) {
    std::unique_lock lock(d_mutex);
    const auto deadline = std::chrono::steady_clock::now() + d_maxWait;
    auto buffer = tryToPin(blk);
    while (!buffer) {
        // Wait for unpin to free a buffer, then try again.
        if (d_bufferAvailable.wait_until(lock, deadline) == std::cv_status::timeout) {
            buffer = tryToPin(blk);
            break;
        }
        buffer = tryToPin(blk);
    }
    if (!buffer) {
        throw BufferAbortException();
    }
    return buffer;
}

void BufferManager::unpin(Buffer& buffer) {
    std::lock_guard guard(d_mutex);
    buffer.unpin();
    if (!buffer.isPinned()) {
        d_numAvailable++;
        d_bufferAvailable.notify_all();
    }
}

std::shared_ptr<Buffer> BufferManager::tryToPin(const simpledb::file::BlockId& blk) {
    auto buffer = findExistingBuffer(blk);
    if (!buffer) {
        buffer = chooseUnpinnedBuffer();
        if (!buffer) {
            return nullptr;
        }
        buffer->assignToBlock(blk);
    }
    if (!buffer->isPinned()) {
        d_numAvailable--;
    }
    buffer->pin();
    return buffer;
}

std::shared_ptr<Buffer> BufferManager::findExistingBuffer(const simpledb::file::BlockId& blk) {
    for (auto& buffer : d_bufferPool) {
        if (buffer->block() == blk) {
            return buffer;
        }
    }
    return nullptr;
}

std::shared_ptr<Buffer> BufferManager::chooseUnpinnedBuffer() {
    for (auto& buffer : d_bufferPool) {
        if (!buffer->isPinned()) {
            return buffer;
        }
    }
    return nullptr;
}

} // namespace simpledb::buffer
