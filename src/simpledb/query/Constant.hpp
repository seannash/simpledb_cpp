#pragma once

#include "jdbc/ColumnTypes.hpp"

#include <any>
#include <string>
#include <compare>

namespace simpledb::query {

class Constant {
public:
    Constant();
    Constant(int val);
    Constant(std::string val);

    bool isNull() const;
    bool isString() const;

    int asInt() const;
    std::string asString() const;

    std::strong_ordering operator<=>(const Constant& other) const;
    bool operator==(const Constant& other) const;

    std::string toString() const;


    int hashCode() const;
    
private:
    bool d_isNull;
    ::jdbc::ColumnType d_type;
    std::any d_val;
};

std::ostream& operator<<(std::ostream& os, const Constant& c);

} // namespace simpledb::query
