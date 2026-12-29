#include "simpledb/materialize/CountFn.hpp"

namespace simpledb::materialize {

CountFn::CountFn(std::string_view fieldname)
    : d_fldname(fieldname)
    , d_count(0) {}

simpledb::query::Constant CountFn::processFirst(simpledb::query::Scan& /*s*/) {
    d_count = 1;
    return value();
}

simpledb::query::Constant CountFn::processNext(simpledb::query::Scan& /*s*/) {
    d_count++;
    return value();
}

std::string CountFn::fieldName() const {
    return "countof" + d_fldname;
}

simpledb::query::Constant CountFn::value() const {
    return simpledb::query::Constant(d_count);
}

} // namespace simpledb::materialize
