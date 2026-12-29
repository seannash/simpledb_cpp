#include "EmbeddedMetadata.hpp"
#include "jdbc/SQLException.hpp"
#include "jdbc/ColumnTypes.hpp"

#include <algorithm>

namespace simpledb::jdbc::embedded {

EmbeddedMetadata::EmbeddedMetadata(record::Schema schema)
    : d_schema(std::move(schema)) {
}

std::size_t EmbeddedMetadata::getColumnCount() const {
    return d_schema.fields().size();
}

std::string EmbeddedMetadata::getColumnName(int columnIndex) const {
    return d_schema.fields()[columnIndex - 1 ];
}

::jdbc::ColumnType EmbeddedMetadata::getColumnType(int columnIndex) const {
    std::string fldname = getColumnName(columnIndex);
    return d_schema.getType(fldname);
}

std::string EmbeddedMetadata::getColumnTypeName(int columnIndex) const {
    if (columnIndex < 1 || columnIndex > static_cast<int>(d_schema.fields().size())) {
        throw ::jdbc::SQLException("Invalid column index");
    }
    // The names used in a create table statement.
    return getColumnType(columnIndex) == ::jdbc::ColumnType::INT ? "int" : "varchar";
}

int EmbeddedMetadata::getColumnDisplaySize(int columnIndex) const {
    std::string fldname = getColumnName(columnIndex);
    auto fldtype = d_schema.getType(fldname);
    auto fldlength = (fldtype == ::jdbc::ColumnType::INT) ? 6 : d_schema.getLength(fldname);
    return std::max((int)fldname.length(), fldlength) + 1;  // one space between columns
}

} // namespace simpledb::jdbc::embedded 
