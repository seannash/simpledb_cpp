#pragma once

#include <string>
#include <vector>
#include "simpledb/record/Schema.hpp"

namespace simpledb::parse {

class CreateTableData {
public:
    CreateTableData(std::string tableName, simpledb::record::Schema schema);
    ~CreateTableData() = default;

    const std::string& tableName() const;
    const simpledb::record::Schema& newSchema() const;

private:
    std::string d_tableName;
    simpledb::record::Schema d_newSchema;
};

} // namespace simpledb::parse 