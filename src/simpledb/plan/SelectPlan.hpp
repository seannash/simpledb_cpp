#pragma once

#include "simpledb/plan/Plan.hpp"
#include "simpledb/query/Predicate.hpp"
#include "simpledb/query/Scan.hpp"

namespace simpledb::plan {

class SelectPlan: public Plan {
public:
    SelectPlan(std::shared_ptr<Plan> p, std::shared_ptr<query::Predicate> pred);
    ~SelectPlan() override;

    std::shared_ptr<query::Scan> open() override;
    int blocks_accessed() const override;
    int records_output() const override;
    int distinct_values(std::string_view field) const override;
    const simpledb::record::Schema& schema() const override;

private:
    std::shared_ptr<Plan> d_plan;
    std::shared_ptr<query::Predicate> d_pred;
};

} // namespace simpledb::plan