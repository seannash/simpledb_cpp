#pragma once

#include <string>
#include <vector>

namespace simpledb::parse {

class CreateIndexData {
public:
    CreateIndexData(std::string indexName, std::string tableName, std::string fieldName);
    ~CreateIndexData() = default;

    const std::string& indexName() const;
    const std::string& tableName() const;
    const std::string& fieldName() const;

private:
    std::string d_indexName;
    std::string d_tableName;
    std::string d_fieldName;
};

} // namespace simpledb::parse 