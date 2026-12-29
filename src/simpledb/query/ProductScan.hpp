#pragma once

#include "simpledb/query/Scan.hpp"

#include <memory>

namespace simpledb::query {

class ProductScan : public Scan {
public:
    ProductScan(std::unique_ptr<Scan> leftScan, std::unique_ptr<Scan> rightScan);

    void beforeFirst() override;
    bool next() override;
    int getInt(std::string_view field) override;
    std::string getString(std::string_view field) override;
    Constant getVal(std::string_view field) override;
    bool hasField(std::string_view field) override;
    void close() override;

    // Replaces the right-hand scan and starts again. releaseRight comes first,
    // so that the old scan gives up its buffers before the new one is opened.
    void releaseRight();
    void setRight(std::unique_ptr<Scan> rightScan);

private:
    std::unique_ptr<Scan> d_leftScan;
    std::unique_ptr<Scan> d_rightScan;
};

} // namespace simpledb::query