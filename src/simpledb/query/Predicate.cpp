#include "simpledb/query/Predicate.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include "simpledb/record/Schema.hpp"
#include <sstream>
namespace simpledb::query {

Predicate::Predicate() = default;

Predicate::Predicate(std::shared_ptr<Term> term)
: d_terms({term}) {
}

void Predicate::conjoinWith(std::shared_ptr<Predicate> pred) {
    d_terms.insert(d_terms.end(), pred->d_terms.begin(), pred->d_terms.end());
}

bool Predicate::isSatisfied(simpledb::query::Scan& s) const {
    for (const auto& term : d_terms) {
        if (!term->isSatisfied(s)) {
            return false;
        }
    }
    return true;
}

int Predicate::reductionFactor(const simpledb::plan::Plan& plan) const {
    // A term that never holds has the largest factor there is, so stop there
    // rather than overflow.
    constexpr long long MAX = std::numeric_limits<int>::max();
    long long factor = 1;
    for (const auto& term : d_terms) {
        factor = std::min(factor * term->reductionFactor(plan), MAX);
    }
    return static_cast<int>(factor);
}

std::shared_ptr<Predicate> Predicate::selectSubPred(const simpledb::record::Schema& schema) const {
    Predicate result;
    for (const auto& term : d_terms) {
        if (term->appliesTo(schema)) {
            result.d_terms.push_back(term);
        }
    }
    if (result.d_terms.empty()) {
        return nullptr;
    }
    return std::make_shared<Predicate>(result);
}

std::shared_ptr<Predicate> Predicate::joinSubPred(
    const simpledb::record::Schema& schema1,
    const simpledb::record::Schema& schema2) const
{
    std::shared_ptr<Predicate> result = std::make_shared<Predicate>();
    simpledb::record::Schema newSchema {};
    newSchema.addAll(schema1);
    newSchema.addAll(schema2);

    for (const auto& term : d_terms) {
        if (!term->appliesTo(schema1) && !term->appliesTo(schema2) && term->appliesTo(newSchema)) {
            result->d_terms.push_back(term);
        }
    }
    if (result->d_terms.empty()) {
        return nullptr;
    }
    return result;
}

Constant Predicate::equatesWithConstant(std::string_view field) const {
    for (const auto& term : d_terms) {
        Constant c = term->equatesWithConstant(field);
        if (!c.isNull()) {
            return c;
        }
    }
    return Constant();
}

Constant Predicate::equatesWithField(std::string_view field) const {
    for (const auto& term : d_terms) {
        std::string other = term->equatesWithField(field);
        if (!other.empty()) {
            return Constant(other);
        }
    }
    return Constant();
}

std::string Predicate::toString() const {
    if (d_terms.empty()) {
        return "";
    }
    // The result is stored as part of a view definition, so it has to be
    // something the parser accepts.
    std::stringstream ss {};
    auto iter = d_terms.begin();
    ss << (*iter)->toString();
    while (++iter != d_terms.end()) {
        ss << " and " << (*iter)->toString();
    }
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const Predicate& p) {
    os << p.toString();
    return os;
}

} // namespace simpledb::query
