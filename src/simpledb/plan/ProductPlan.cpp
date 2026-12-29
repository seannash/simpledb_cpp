#include "simpledb/plan/ProductPlan.hpp"
#include "simpledb/query/ProductScan.hpp"

namespace simpledb::plan {

ProductPlan::ProductPlan(std::shared_ptr<Plan> p1, std::shared_ptr<Plan> p2)
    : d_plan1(p1)
    , d_plan2(p2)
{
    d_schema.addAll(p1->schema());
    d_schema.addAll(p2->schema());
}

ProductPlan::~ProductPlan() = default;

std::shared_ptr<query::Scan> ProductPlan::open() {
    std::shared_ptr<query::Scan> s1 = d_plan1->open();
    std::shared_ptr<query::Scan> s2 = d_plan2->open();
    return std::make_shared<query::ProductScan>(s1, s2);
}

int ProductPlan::blocksAccessed() const {
    return d_plan1->blocksAccessed() + (d_plan1->recordsOutput() * d_plan2->blocksAccessed());
}

int ProductPlan::recordsOutput() const {
    return d_plan1->recordsOutput() * d_plan2->recordsOutput();
}

int ProductPlan::distinctValues(std::string_view field) const {
    if (d_plan1->schema().hasField(field)) {
        return d_plan1->distinctValues(field);
    } else {
        return d_plan2->distinctValues(field);
    }
}

record::Schema& ProductPlan::schema() const {
    return const_cast<record::Schema&>(d_schema);
}

} // namespace simpledb::plan 