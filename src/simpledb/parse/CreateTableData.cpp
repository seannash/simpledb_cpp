#include "simpledb/parse/CreateTableData.hpp"

namespace simpledb::parse {

CreateTableData::CreateTableData(std::string tableName, simpledb::record::Schema newSchema)
    : d_tableName(std::move(tableName))
    , d_newSchema(std::move(newSchema))
{}

const std::string& CreateTableData::tableName() const {
    return d_tableName;
}

const simpledb::record::Schema& CreateTableData::newSchema() const {
    return d_newSchema;
}

} // namespace simpledb::parse 