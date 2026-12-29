#pragma once

#include "simpledb/record/Schema.hpp"
#include <unordered_map>
#include <string_view>

namespace simpledb::record {

class Layout {
public:
    Layout(Schema schema);
    Layout(Schema schema,
           std::unordered_map<std::string, int> offsets,
           int slotSize);

    int slotSize() const;
    int offset(std::string_view field) const;
    // Throws if a string is longer than its field. It would overwrite the data
    // after the field.
    void checkLength(std::string_view field, std::string_view value) const;
    const Schema& schema() const;
    
private:
    Schema d_schema;
    std::unordered_map<std::string, int> d_offsets;
    int d_slotSize;

    int lengthInBytes(std::string_view field) const;
};

} // namespace simpledb::record

