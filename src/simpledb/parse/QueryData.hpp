#pragma once

#include <string>
#include <vector>
#include <memory>
#include "simpledb/query/Predicate.hpp"

namespace simpledb::parse {

class QueryData {
public:
    QueryData(std::vector<std::string> selectList, std::vector<std::string> tableList, std::shared_ptr<simpledb::query::Predicate> predicate);
    ~QueryData() = default;

    const std::vector<std::string>& selectList() const;
    const std::vector<std::string>& tableList() const;
    const std::shared_ptr<simpledb::query::Predicate>& predicate() const;

    std::string toString() const;

private:
    std::vector<std::string> d_selectList;
    std::vector<std::string> d_tableList;
    std::shared_ptr<simpledb::query::Predicate> d_predicate;
};

} // namespace simpledb::parse 