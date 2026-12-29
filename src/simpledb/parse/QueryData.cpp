#include "simpledb/parse/QueryData.hpp"
#include <sstream>

namespace simpledb::parse {

QueryData::QueryData(std::vector<std::string> selectList, std::vector<std::string> tableList, std::shared_ptr<simpledb::query::Predicate> predicate)
    : d_selectList(std::move(selectList))
    , d_tableList(std::move(tableList))
    , d_predicate(std::move(predicate))
{}

const std::vector<std::string>& QueryData::selectList() const {
    return d_selectList;
}

const std::vector<std::string>& QueryData::tableList() const {
    return d_tableList;
}

const std::shared_ptr<simpledb::query::Predicate>& QueryData::predicate() const {
    return d_predicate;
}

std::string QueryData::toString() const {
    std::stringstream ss {};
    ss << "SELECT ";
    auto fieldIter = d_selectList.begin();
    ss << *fieldIter;
    while (++fieldIter != d_selectList.end()) {
        ss << ", " << *fieldIter;
    }
    ss << " FROM ";
    auto tableIter = d_tableList.begin();
    ss << *tableIter;
    while (++tableIter != d_tableList.end()) {
        ss << ", " << *tableIter;
    }
    auto predicateStr = d_predicate->toString();
    if (!predicateStr.empty()) {
        ss << " WHERE " << predicateStr;
    }
    return ss.str();
}
} // namespace simpledb::parse 