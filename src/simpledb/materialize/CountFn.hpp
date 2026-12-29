#pragma once

#include "simpledb/materialize/AggregateFn.hpp"
#include "simpledb/query/Constant.hpp"

#include <string>
#include <string_view>

namespace simpledb::materialize {

// Counts the records of a group. SimpleDB has no null values, so every record
// counts, whatever the field.
class CountFn : public AggregateFn {
public:
    explicit CountFn(std::string_view fieldname);

    simpledb::query::Constant processFirst(simpledb::query::Scan& s) override;
    simpledb::query::Constant processNext(simpledb::query::Scan& s) override;
    std::string fieldName() const override;
    simpledb::query::Constant value() const override;

private:
    std::string d_fldname;
    int d_count;
};

} // namespace simpledb::materialize
