#pragma once

#include <stdexcept>

namespace simpledb::buffer {

// Thrown when a transaction has to abort because no buffer became available
// within the time the buffer manager is willing to wait.
class BufferAbortException : public std::runtime_error {
public:
    BufferAbortException()
        : std::runtime_error("BufferManager::pin: no buffer became available") {}
};

} // namespace simpledb::buffer
