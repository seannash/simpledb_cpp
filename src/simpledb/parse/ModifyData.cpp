#include "simpledb/parse/ModifyData.hpp"

namespace simpledb::parse {

ModifyData::ModifyData(std::string tableName, std::string targetField, std::shared_ptr<simpledb::query::Expression> newValue, std::shared_ptr<simpledb::query::Predicate> predicate)
    : d_tableName(std::move(tableName))
    , d_targetField(std::move(targetField))
    , d_newValue(std::move(newValue))
    , d_predicate(std::move(predicate))
{}

const std::string& ModifyData::tableName() const {
    return d_tableName;
}

std::string ModifyData::targetField() const {
    return d_targetField;
}

std::shared_ptr<simpledb::query::Expression> ModifyData::newValue() const {
    return d_newValue;
}

const std::shared_ptr<simpledb::query::Predicate> ModifyData::predicate() const {
    return d_predicate;
}

} // namespace simpledb::parse 