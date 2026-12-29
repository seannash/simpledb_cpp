#include "simpledb/query/Term.hpp"
#include <stdexcept>
#include <limits>
#include <algorithm>

namespace simpledb::query {

Term::Term(std::shared_ptr<Expression> lhs, std::shared_ptr<Expression> rhs)
    : d_lhs(std::move(lhs))
    , d_rhs(std::move(rhs)) {
}

bool Term::isSatisfied(simpledb::query::Scan& s) const {
    Constant lhsVal = d_lhs->evaluate(s);
    Constant rhsVal = d_rhs->evaluate(s);
    return lhsVal == rhsVal;
}

bool Term::appliesTo(const simpledb::record::Schema& sch) const {
    return d_lhs->appliesTo(sch) && d_rhs->appliesTo(sch);
}

int Term::reductionFactor(const simpledb::plan::Plan& plan) const {
    std::string lhsName {};
    std::string rhsName {};
    if (d_lhs->isFieldName() && d_rhs->isFieldName()) {
        lhsName = d_lhs->asFieldName();
        rhsName = d_rhs->asFieldName();
        return std::max(plan.distinctValues(lhsName), plan.distinctValues(rhsName));
    }
    if (d_lhs->isFieldName()) {
        lhsName = d_lhs->asFieldName();
        return plan.distinctValues(lhsName);  
    }
    if (d_rhs->isFieldName()) {
        rhsName = d_rhs->asFieldName();
        return plan.distinctValues(rhsName);
    }
    // The term equates two constants, so it holds for every record or for none.
    const Constant lhs = d_lhs->asConstant();
    const Constant rhs = d_rhs->asConstant();
    // Constants of different types cannot be compared, and are never equal.
    if (lhs.isString() == rhs.isString() && lhs == rhs) {
        return 1;
    }
    return std::numeric_limits<int>::max();
}

Constant Term::equatesWithConstant(std::string_view field) const {
    if (d_lhs->isFieldName() && d_lhs->asFieldName() == field && !d_rhs->isFieldName()) {
        return d_rhs->asConstant();
    }
    if (d_rhs->isFieldName() && d_rhs->asFieldName() == field && !d_lhs->isFieldName()) {
        return d_lhs->asConstant();
    }
    return Constant();  // null: the term does not equate the field with a constant
}

std::string Term::equatesWithField(std::string_view field) const {
    if (d_lhs->isFieldName() && d_lhs->asFieldName() == field && d_rhs->isFieldName()) {
        return d_rhs->asFieldName();
    }
    if (d_rhs->isFieldName() && d_rhs->asFieldName() == field && d_lhs->isFieldName()) {
        return d_lhs->asFieldName();
    }
    return "";  // empty: the term does not equate the field with another field
}

std::string Term::toString() const {
    return d_lhs->toString() + "=" + d_rhs->toString();
}

std::ostream& operator<<(std::ostream& os, const Term& t) {
    os << t.toString();
    return os;
}

} // namespace simpledb::query
