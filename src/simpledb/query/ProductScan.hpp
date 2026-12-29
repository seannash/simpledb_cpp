#pragma once

#include "simpledb/query/Scan.hpp"

#include <memory>

namespace simpledb::query {

class ProductScan : public Scan {
public:
    ProductScan(std::shared_ptr<Scan> leftScan, std::shared_ptr<Scan> rightScan);

    void beforeFirst() override;
    bool next() override;
    int getInt(std::string_view field) override;
    std::string getString(std::string_view field) override;
    Constant getVal(std::string_view field) override;
    bool hasField(std::string_view field) override;
    void close() override;

private:
    std::shared_ptr<Scan> d_leftScan;
    std::shared_ptr<Scan> d_rightScan;
};

} // namespace simpledb::query