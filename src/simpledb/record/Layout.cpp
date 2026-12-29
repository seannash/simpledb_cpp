#include "simpledb/record/Layout.hpp"
#include "simpledb/record/Schema.hpp"
#include "jdbc/ColumnTypes.hpp"
#include <stdexcept>

#include <algorithm>

namespace simpledb::record {

Layout::Layout(Schema schema):
    d_schema(schema),
    d_offsets(),
    d_slotSize(sizeof(int)) {
    for (const auto& field : schema.fields()) {
        d_offsets[field] = d_slotSize;
        d_slotSize += lengthInBytes(field);
    }
}

Layout::Layout(Schema schema,
               std::unordered_map<std::string, int> offsets,
               int slotSize)
    : d_schema(schema)
    , d_offsets(std::move(offsets))
    , d_slotSize(slotSize) {
}

int Layout::slotSize() {
    return d_slotSize;
}

int Layout::offset(std::string_view field) {
    // FIXME: Lower only once
    std::string lowerField = std::string(field);
    std::transform(lowerField.begin(), lowerField.end(), lowerField.begin(), ::tolower);
    return d_offsets.at(lowerField);
}

Schema& Layout::schema() {
    return d_schema;
}

int Layout::lengthInBytes(std::string_view field) {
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
