#pragma once

#include <memory>
#include <string>

#include "simpledb/query/Scan.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/index/Index.hpp"
#include "simpledb/query/Constant.hpp"

namespace simpledb::index::query {

class IndexJoinScan : public simpledb::query::Scan {
public:

   IndexJoinScan(std::shared_ptr<simpledb::query::Scan> lhs,
                 std::shared_ptr<simpledb::index::Index> idx,
                 std::string joinfield,
                 std::shared_ptr<simpledb::record::TableScan> rhs);
   

   void beforeFirst() override;
   bool next() override;
   int getInt(std::string_view fldname) override;
   simpledb::query::Constant getVal(std::string_view fldname) override;
   std::string getString(std::string_view fldname) override;
   bool hasField(std::string_view fldname) override;
   void close() override;

private:
   std::shared_ptr<simpledb::query::Scan> d_lhs;
   std::shared_ptr<simpledb::index::Index> d_idx;
   std::string d_joinfield;
   std::shared_ptr<simpledb::record::TableScan> d_rhs;

   void resetIndex();
};

} // namespace simpledb::index::query