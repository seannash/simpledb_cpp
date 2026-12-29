#pragma once

#include <string>
#include <vector>
#include <string_view>
#include <unordered_map>
#include <span>

#include "jdbc/ColumnTypes.hpp"

namespace simpledb::record {

class Schema {
public:
    Schema();

    void addField(std::string_view name, ::jdbc::ColumnType type, int length);
    void addIntField(std::string_view name);
    void addStringField(std::string_view name, int length);
    void add(std::string_view name, const Schema& schema);
    void addAll(const Schema& schema);

    std::span<const std::string> fields() const;
    bool hasField(std::string_view name) const;
    ::jdbc::ColumnType getType(std::string_view name) const;
    int getLength(std::string_view name) const;

private:

    class FieldInfo {
    public:
        FieldInfo(::jdbc::ColumnType type, int length) : d_type(type), d_length(length) {}
        ::jdbc::ColumnType type() const { return d_type; }
        int length() const { return d_length; }
    private:
        ::jdbc::ColumnType d_type;
        int d_length;
    };

    std::unordered_map<std::string, FieldInfo> d_info;
    std::vector<std::string> d_fields;

};

} // namespace simpledb::record

