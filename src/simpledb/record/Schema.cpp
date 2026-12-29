#include "simpledb/record/Schema.hpp"
#include <span>
#include <algorithm>


namespace simpledb::record {

Schema::Schema(): d_info() {
}

void Schema::addField(std::string_view name, ::jdbc::ColumnType type, int length) {
    d_info.emplace(std::piecewise_construct,
                   std::forward_as_tuple(std::string(name)),
                   std::forward_as_tuple(type, length));
    d_fields.push_back(std::string(name));
}

void Schema::addIntField(std::string_view name) {
    addField(name, ::jdbc::ColumnType::INT, sizeof(int));
}

void Schema::addStringField(std::string_view name, int length) {
    addField(name, ::jdbc::ColumnType::STRING, length);
}

void Schema::add(std::string_view name, Schema schema) {
    auto type = schema.getType(name);
    auto length = schema.getLength(name);
    addField(name, type, length);
}

void Schema::addAll(const Schema& schema) {
    for (const auto& field : schema.fields()) {
        addField(field, schema.getType(field), schema.getLength(field));
    }
}

std::span<const std::string> Schema::fields() const {
    return d_fields;
}

bool Schema::hasField(std::string_view name) const {
    // FIXME: Lower only once
    std::string lowerName = std::string(name);
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
    return d_info.find(lowerName) != d_info.end();
}

::jdbc::ColumnType Schema::getType(std::string_view name) const {
    return d_info.find(std::string(name))->second.type();
}

int Schema::getLength(std::string_view name) const {
    return d_info.find(std::string(name))->second.length();
}

} // namespace simpledb::record

