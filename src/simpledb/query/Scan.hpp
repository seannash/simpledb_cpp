#pragma once

#include "simpledb/query/Constant.hpp"

#include <string>
#include <memory>
#include <stdexcept>
#include <string_view>

namespace simpledb::query {

class Scan {
public:

    virtual ~Scan() = default;

    virtual void beforeFirst() = 0;
    virtual bool next() = 0;
    virtual int getInt(std::string_view field) = 0;
    virtual std::string getString(std::string_view field) = 0;
    virtual Constant getVal(std::string_view field) = 0;
    virtual bool hasField(std::string_view field) = 0;
    virtual void close() = 0;    

};

// Turns a scan into the more specific kind it is known to be, for instance the
// UpdateScan of a table. Throws if it is something else.
template <typename T>
std::unique_ptr<T> scanCast(std::unique_ptr<Scan> scan) {
    T* specific = dynamic_cast<T*>(scan.get());
    if (!specific) {
        throw std::runtime_error("The scan does not support this operation");
    }
    scan.release();
    return std::unique_ptr<T>(specific);
}

} // namespace simpledb::query
