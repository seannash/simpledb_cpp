#pragma once

#include <string>
#include "simpledb/parse/QueryData.hpp"

namespace simpledb::parse {

class CreateViewData {
public:
    CreateViewData(std::string viewName, QueryData viewDef);
    ~CreateViewData() = default;

    const std::string& viewName() const;
    const std::string& viewDef() const;

private:
    std::string d_viewName;
    std::string d_viewDef;
};

} // namespace simpledb::parse 