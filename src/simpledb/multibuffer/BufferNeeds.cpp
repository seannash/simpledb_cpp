#include "simpledb/multibuffer/BufferNeeds.hpp"

#include <cmath>
#include <limits>

namespace simpledb::multibuffer {

namespace {
// Buffers left for other uses, so that the pool does not run out completely.
constexpr int RESERVED = 2;
}

int BufferNeeds::bestRoot(int available, int size) {
    const int avail = available - RESERVED;
    if (avail <= 1) {
        return 1;
    }
    int k = std::numeric_limits<int>::max();
    double i = 1.0;
    while (k > avail) {
        i++;
        k = static_cast<int>(std::ceil(std::pow(size, 1 / i)));
    }
    return k;
}

int BufferNeeds::bestFactor(int available, int size) {
    const int avail = available - RESERVED;
    if (avail <= 1) {
        return 1;
    }
    int k = size;
    double i = 1.0;
    while (k > avail) {
        i++;
        k = static_cast<int>(std::ceil(size / i));
    }
    return k;
}

} // namespace simpledb::multibuffer
