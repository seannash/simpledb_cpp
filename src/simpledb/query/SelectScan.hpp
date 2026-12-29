#pragma once

#include "simpledb/query/Scan.hpp"
#include "simpledb/query/UpdateScan.hpp"
#include "simpledb/record/RID.hpp"
#include "simpledb/query/Predicate.hpp"

#include <memory>

namespace simpledb::query {

class SelectScan : public UpdateScan {
public:
    SelectScan(std::shared_ptr<Scan> scan, std::shared_ptr<Predicate> pred);

    // Scan interface methods
    void beforeFirst() override;
    bool next() override;
    int getInt(std::string_view field) override;
    std::string getString(std::string_view field) override;
    Constant getVal(std::string_view field) override;
    bool hasField(std::string_view field) override;
    void close() override;    

    // UpdateScan interface methods
    void setInt(std::string_view field, int val) override;
    void setString(std::string_view field, std::string_view val) override;
    void setVal(std::string_view field, Constant val) override;
    void insert() override;
    void deleteRecord() override;
    simpledb::record::RID currentRid() override;
    void moveToRid(simpledb::record::RID rid) override;

private:
    std::shared_ptr<Scan> d_scan;
    std::shared_ptr<Predicate> d_predicate;
};

} // namespace simpledb::query