#pragma once

#include "simpledb/query/Expression.hpp"
#include "simpledb/query/Scan.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/query/Constant.hpp"
#include "simpledb/plan/Plan.hpp"

namespace simpledb::query {

class Term {
public:
    Term(std::shared_ptr<Expression> lhs, std::shared_ptr<Expression> rhs);

    bool isSatisfied(simpledb::query::Scan& s) const;
    bool appliesTo(const simpledb::record::Schema& sch) const;
    int reductionFactor(const simpledb::plan::Plan& plan) const;
    Constant equatesWithConstant(std::string_view field) const;
    std::string equatesWithField(std::string_view field) const;
    std::string toString() const;

private:
    std::shared_ptr<Expression> d_lhs;
    std::shared_ptr<Expression> d_rhs;
};

std::ostream& operator<<(std::ostream& os, const Term& t);

} // namespace simpledb::query