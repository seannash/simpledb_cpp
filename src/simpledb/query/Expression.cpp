#include "simpledb/query/Expression.hpp"
#include <stdexcept>

namespace simpledb::query {

Expression::Expression(Constant val)
    : d_isFieldName(false)
    , d_val(std::move(val))
    , d_fieldName() {
}

Expression::Expression(std::string fieldName)
    : d_isFieldName(true)
    , d_val(0)  // Default value, won't be used
    , d_fieldName(std::move(fieldName)) {
}

bool Expression::isFieldName() const {
    return d_isFieldName;
}

bool Expression::isConstant() const {
    return !d_isFieldName;
}

std::string Expression::asFieldName() const {
    if (!d_isFieldName) {
        throw std::runtime_error("Expression is not a field name");
    }
    return d_fieldName;
}

Constant Expression::asConstant() const {
    if (d_isFieldName) {
        throw std::runtime_error("Expression is not a constant");
    }
    return d_val;
}

Constant Expression::evaluate(simpledb::query::Scan& scan) const {
    if (d_isFieldName) {
        if (!scan.hasField(d_fieldName)) {
            throw std::runtime_error("Field not found: " + d_fieldName);
        }
        return Constant(scan.getVal(d_fieldName));
    }
    return d_val;
}

bool Expression::appliesTo(const simpledb::record::Schema& schema) const {
    if (!d_isFieldName) {
        return true;
    }
    return schema.hasField(d_fieldName);
}

std::string Expression::toString() const {
    if (d_isFieldName) {
        return d_fieldName;
    }
    // Quote string constants so the text parses back as a constant rather
    // than as a field name.
    if (d_val.isString()) {
        return "'" + d_val.asString() + "'";
    }
    return d_val.toString();
}

std::ostream& operator<<(std::ostream& os, const Expression& e) {
    os << e.toString();
    return os;
}

} // namespace simpledb::query
