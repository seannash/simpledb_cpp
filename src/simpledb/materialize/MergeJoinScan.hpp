#pragma once

#include "simpledb/query/Scan.hpp"
#include "simpledb/materialize/SortScan.hpp"
#include "simpledb/query/Constant.hpp"

#include <memory>
#include <string>

namespace simpledb::materialize {


class MergeJoinScan : public simpledb::query::Scan {
public:

    MergeJoinScan(std::shared_ptr<simpledb::query::Scan> s1,
                 std::shared_ptr<SortScan> s2,
                 std::string fldname1,
                 std::string fldname2);


    void close() override;
    void beforeFirst() override;
    bool next() override;
    int getInt(std::string_view field) override;
    std::string getString(std::string_view field) override;
    simpledb::query::Constant getVal(std::string_view field) override;
    bool hasField(std::string_view field) override;

private:
    std::shared_ptr<simpledb::query::Scan> d_s1;
    std::shared_ptr<SortScan> d_s2;
    std::string d_fldname1;
    std::string d_fldname2;
    simpledb::query::Constant d_joinval;
};

} // namespace simpledb::materialize
