#include "simpledb/parse/CreateViewData.hpp"

namespace simpledb::parse {

CreateViewData::CreateViewData(std::string viewName, QueryData viewDef)
    : d_viewName(std::move(viewName))
    , d_viewDef(viewDef.toString())
{}

const std::string& CreateViewData::viewName() const {
    return d_viewName;
}

const std::string& CreateViewData::viewDef() const {
    return d_viewDef;
}

} // namespace simpledb::parse 