#pragma once

#include <memory>

#include "simpledb/query/Scan.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/index/Index.hpp"
#include "simpledb/query/Constant.hpp"

namespace simpledb::index::query {

class IndexSelectScan : public simpledb::query::Scan {
public:

    IndexSelectScan(std::shared_ptr<simpledb::record::TableScan> ts,
                   std::shared_ptr<simpledb::index::Index> idx,
                   const simpledb::query::Constant& val);

    void beforeFirst() override;
    bool next() override;
    simpledb::query::Constant getVal(std::string_view fldname) override;
    int getInt(std::string_view fldname) override;
    std::string getString(std::string_view fldname) override;
    bool hasField(std::string_view fldname) override;
    void close() override;

private:
    std::shared_ptr<simpledb::record::TableScan> d_ts;
    std::shared_ptr<simpledb::index::Index> d_idx;
    simpledb::query::Constant d_val;
};

} // namespace simpledb::index::planner