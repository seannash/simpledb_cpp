#include "simpledb/parse/CreateIndexData.hpp"

namespace simpledb::parse {

CreateIndexData::CreateIndexData(std::string indexName, std::string tableName, std::string fieldName)
    : d_indexName(std::move(indexName))
    , d_tableName(std::move(tableName))
    , d_fieldName(std::move(fieldName))
{}

const std::string& CreateIndexData::indexName() const {
    return d_indexName;
}

const std::string& CreateIndexData::tableName() const {
    return d_tableName;
}

const std::string& CreateIndexData::fieldName() const {
    return d_fieldName;
}

} // namespace simpledb::parse 