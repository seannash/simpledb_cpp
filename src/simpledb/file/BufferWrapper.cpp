#include "BufferWrapper.hpp"
#include <cstring>
#include <stdexcept>

namespace simpledb::file {

namespace {

// Throws unless the count bytes starting at offset lie inside a buffer of
// the given size. Signed arithmetic, so negative values are rejected too.
void checkRange(std::size_t bufferSize, long long offset, long long count) {
    if (offset < 0 || count < 0 || offset + count > static_cast<long long>(bufferSize)) {
        throw std::out_of_range("Buffer access out of bounds");
    }
}

} // namespace

BufferWrapper::BufferWrapper(std::span<char> data)
    : d_data(data)
{
}

int BufferWrapper::getInt(int offset) const {
    checkRange(d_data.size(), offset, sizeof(int));
    int value;
    std::memcpy(&value, d_data.data() + offset, sizeof(int));
    return value;
}

void BufferWrapper::setInt(int offset, int value) {
    checkRange(d_data.size(), offset, sizeof(int));
    std::memcpy(d_data.data() + offset, &value, sizeof(int));
}

std::vector<char> BufferWrapper::getBytes(int offset) const {
    int size = getInt(offset);
    checkRange(d_data.size(), offset + static_cast<long long>(sizeof(int)), size);
    return std::vector<char>(d_data.begin() + offset+sizeof(int),
                             d_data.begin() + offset+sizeof(int)+size);
}

void BufferWrapper::setBytes(int offset, std::span<char> value) {
    // The value is stored after its length, so both have to fit.
    checkRange(d_data.size(), offset, sizeof(int) + value.size());
    setInt(offset, value.size());
    std::memcpy(d_data.data() + offset+sizeof(int), value.data(), value.size());
}

std::string BufferWrapper::getString(int offset) const {
    int size = getInt(offset);
    checkRange(d_data.size(), offset + static_cast<long long>(sizeof(int)), size);
    const char* start = d_data.data() + offset+sizeof(int);
    const char* end = d_data.data() + offset+sizeof(int)+size;
    return std::string(start, end);
}

void BufferWrapper::setString(int offset, std::string_view value) {
    // The value is stored after its length, so both have to fit.
    checkRange(d_data.size(), offset, sizeof(int) + value.size());
    setInt(offset, value.size());
    std::memcpy(d_data.data() + offset+sizeof(int), value.data(), value.size());
}

int BufferWrapper::maxLength(std::string_view str) const {
    return str.size() + sizeof(int);
}

} // namespace simpledb::file
