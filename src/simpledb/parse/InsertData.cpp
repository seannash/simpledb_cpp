#include "simpledb/parse/InsertData.hpp"

namespace simpledb::parse {

InsertData::InsertData(std::string tableName, std::vector<std::string> fields, std::vector<simpledb::query::Constant> values)
: d_tableName(std::move(tableName))
, d_fields(std::move(fields))
, d_values(std::move(values))
{}

const std::string& InsertData::tableName() const {
    return d_tableName;
}

const std::vector<std::string>& InsertData::fields() const {
    return d_fields;
}

const std::vector<simpledb::query::Constant>& InsertData::values() const {
    return d_values;
}

} // namespace simpledb::parse
