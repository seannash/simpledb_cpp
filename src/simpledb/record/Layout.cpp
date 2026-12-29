#include "simpledb/record/Layout.hpp"
#include "simpledb/record/Schema.hpp"
#include "jdbc/ColumnTypes.hpp"
#include <stdexcept>
#include <string>

namespace simpledb::record {

Layout::Layout(Schema schema):
    d_schema(std::move(schema)),
    d_offsets(),
    d_slotSize(sizeof(int)) {
    for (const auto& field : d_schema.fields()) {
        d_offsets[field] = d_slotSize;
        d_slotSize += lengthInBytes(field);
    }
}

Layout::Layout(Schema schema,
               std::unordered_map<std::string, int> offsets,
               int slotSize)
    : d_schema(std::move(schema))
    , d_offsets(std::move(offsets))
    , d_slotSize(slotSize) {
}

int Layout::slotSize() const {
    return d_slotSize;
}

int Layout::offset(std::string_view field) const {
    return d_offsets.at(std::string(field));
}

void Layout::checkLength(std::string_view field, std::string_view value) const {
    const int max = d_schema.getLength(field);
    if (static_cast<long long>(value.size()) > max) {
        throw std::runtime_error("Value too long for field " + std::string(field) + ": "
                                 + std::to_string(value.size()) + " bytes, at most "
                                 + std::to_string(max));
    }
}

const Schema& Layout::schema() const {
    return d_schema;
}

int Layout::lengthInBytes(std::string_view field) const {
    auto type = d_schema.getType(field);
    switch (type) {
        case ::jdbc::ColumnType::INT:
            return sizeof(int);
        case ::jdbc::ColumnType::STRING:
            return d_schema.getLength(field)+sizeof(int);
    }
    throw std::runtime_error("Invalid type");
}
} // namespace simpledb::record
