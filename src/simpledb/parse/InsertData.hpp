#pragma once

#include <string>
#include <vector>
#include <span>
#include "simpledb/query/Constant.hpp"

namespace simpledb::parse {

class InsertData {
public:
    InsertData(std::string tableName, std::vector<std::string> fields, std::vector<simpledb::query::Constant> values);
    ~InsertData() = default;

    const std::string& tableName() const;
    const std::vector<std::string>& fields() const;
    const std::vector<simpledb::query::Constant>& values() const;

private:
    std::string d_tableName;
    std::vector<std::string> d_fields;
    std::vector<simpledb::query::Constant> d_values;
};

} // namespace simpledb::parse