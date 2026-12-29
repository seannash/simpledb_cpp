#pragma once

#include <stdexcept>
#include <string>

namespace simpledb::tx::concurrency {

// Thrown when a transaction has to abort because it could not get a lock
// within the time the lock table is willing to wait.
class LockAbortException : public std::runtime_error {
public:
    explicit LockAbortException(const std::string& what)
        : std::runtime_error(what) {}
};

} // namespace simpledb::tx::concurrency
