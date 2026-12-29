#pragma once

#include <string>
#include <memory>
#include "simpledb/query/Predicate.hpp"

namespace simpledb::parse {

class DeleteData {
public:
    DeleteData(std::string tableName, std::shared_ptr<simpledb::query::Predicate> predicate);
    ~DeleteData() = default;

    const std::string& tableName() const;
    const std::shared_ptr<simpledb::query::Predicate>& predicate() const;

private:
    std::string d_tableName;
    std::shared_ptr<simpledb::query::Predicate> d_predicate;
};

} // namespace simpledb::parse 