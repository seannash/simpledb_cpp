#pragma once

#include "simpledb/query/Term.hpp"
#include "simpledb/query/Scan.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/plan/Plan.hpp"

#include <memory>
#include <string>

namespace simpledb::query {

class Predicate {
public:
    Predicate();
    Predicate(std::shared_ptr<Term> term);
    ~Predicate() = default;

    void conjoinWith(std::shared_ptr<Predicate> pred);
    bool isSatisfied(simpledb::query::Scan& s) const;
    int reductionFactor(const simpledb::plan::Plan& plan) const;
    std::shared_ptr<Predicate> selectSubPred(const simpledb::record::Schema& schema) const;
    std::shared_ptr<Predicate> joinSubPred(const simpledb::record::Schema& schema1, const simpledb::record::Schema& schema2) const;
    Constant equatesWithConstant(std::string_view field) const;
    Constant equatesWithField(std::string_view field) const;
    
    std::string toString() const;

private:
    std::vector<std::shared_ptr<Term>> d_terms;
};

std::ostream& operator<<(std::ostream& os, const Predicate& p);

} // namespace simpledb::query