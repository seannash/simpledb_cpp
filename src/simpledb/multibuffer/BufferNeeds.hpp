#pragma once

namespace simpledb::multibuffer {

class BufferNeeds {
public:

    BufferNeeds() = delete;

    // The highest root of size, in blocks, that fits in the available buffers.
    static int bestRoot(int available, int size);

    // The highest factor of size, in blocks, that fits in the available buffers.
    static int bestFactor(int available, int size);

};

} // namespace simpledb::multibuffer
