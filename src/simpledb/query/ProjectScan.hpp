#pragma once

#include "simpledb/query/Scan.hpp"
#include "simpledb/query/UpdateScan.hpp"
#include "simpledb/record/RID.hpp"

#include <span>
#include <string>
#include <vector>

namespace simpledb::query {

class ProjectScan : public Scan {
public:
    ProjectScan(std::unique_ptr<Scan> scan, std::span<std::string> fields);

    void beforeFirst() override;
    bool next() override;
    int getInt(std::string_view field) override;
    std::string getString(std::string_view field) override;
    Constant getVal(std::string_view field) override;
    bool hasField(std::string_view field) override;
    void close() override;

private:
    std::unique_ptr<Scan> d_scan;
    std::vector<std::string> d_fields;  
};

} // namespace simpledb::query