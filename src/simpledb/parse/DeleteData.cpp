#include "simpledb/parse/DeleteData.hpp"

namespace simpledb::parse {

DeleteData::DeleteData(std::string tableName, std::shared_ptr<simpledb::query::Predicate> predicate)
    : d_tableName(std::move(tableName))
    , d_predicate(std::move(predicate))
{}

const std::string& DeleteData::tableName() const {
    return d_tableName;
}

const std::shared_ptr<simpledb::query::Predicate>& DeleteData::predicate() const {
    return d_predicate;
}

} // namespace simpledb::parse 