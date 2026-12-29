#include "simpledb/query/Constant.hpp"
#include <stdexcept>
#include <functional>
namespace simpledb::query {

Constant::Constant()
: d_isNull(true)
, d_type()
, d_val(nullptr) {
}


Constant::Constant(int val)
: d_isNull(false)
, d_type(::jdbc::ColumnType::INT)
, d_val(val) {
}

Constant::Constant(std::string val)
: d_isNull(false)
, d_type(::jdbc::ColumnType::STRING)
, d_val(std::move(val)) {
}

bool Constant::isNull() const {
    return d_isNull;
}

bool Constant::isString() const {
    return !d_isNull && d_type == ::jdbc::ColumnType::STRING;
}

int Constant::asInt() const {
    if (!d_isNull && d_type != ::jdbc::ColumnType::INT) {
        throw std::runtime_error("Constant is not an integer");
    }
    return std::any_cast<int>(d_val);
}

std::string Constant::asString() const {
    if (!d_isNull && d_type != ::jdbc::ColumnType::STRING) {
        throw std::runtime_error("Constant is not a string");
    }
    return std::any_cast<std::string>(d_val);
}

std::string Constant::toString() const {
    if (d_isNull) {
        return "null";
    }
    if (d_type == ::jdbc::ColumnType::INT) {
        return std::to_string(asInt());
    } else {
        return asString();
    }
}

std::strong_ordering Constant::operator<=>(const Constant& other) const {
    if (d_isNull || other.d_isNull || d_type != other.d_type) {
        throw std::runtime_error("Cannot compare constants of different types");
    }
    if (d_type == ::jdbc::ColumnType::INT) {
        return asInt() <=> other.asInt();
    } else {
        return asString() <=> other.asString();
    }
}

bool Constant::operator==(const Constant& other) const {
    return *this <=> other == 0;
}

int Constant::hashCode() const {
switch (d_type) {
        case ::jdbc::ColumnType::INT:
            return std::hash<int>{}(asInt());
        case ::jdbc::ColumnType::STRING:
            return std::hash<std::string>{}(asString());
        default:
            throw std::runtime_error("Unsupported constant type");
    }
}

std::ostream& operator<<(std::ostream& os, const Constant& c) {
    os << c.toString();
    return os;
}


} // namespace simpledb::query
