#pragma once

#include <string>
#include <vector>
#include "simpledb/query/Constant.hpp"
#include "simpledb/query/Expression.hpp"
#include "simpledb/query/Predicate.hpp"

namespace simpledb::parse {

class ModifyData {
public:
    ModifyData(std::string tableName,
               std::string targetField,
               std::shared_ptr<simpledb::query::Expression> newValue,
               std::shared_ptr<simpledb::query::Predicate> predicate);
    ~ModifyData() = default;

    const std::string& tableName() const;
    std::string targetField() const;
    std::shared_ptr<simpledb::query::Expression> newValue() const;
    const std::shared_ptr<simpledb::query::Predicate> predicate() const;

private:
    std::string d_tableName;
    std::string d_targetField;
    std::shared_ptr<simpledb::query::Expression> d_newValue;
    std::shared_ptr<simpledb::query::Predicate> d_predicate;
};

} // namespace simpledb::parse 