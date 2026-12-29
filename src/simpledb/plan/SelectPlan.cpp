#include "simpledb/plan/SelectPlan.hpp"
#include "simpledb/query/SelectScan.hpp"

#include <string>
#include <string_view>
#include <memory>

namespace simpledb::plan {

SelectPlan::SelectPlan(std::shared_ptr<Plan> p, std::shared_ptr<query::Predicate> pred)
    : d_plan(p)
    , d_pred(pred)
{
}

SelectPlan::~SelectPlan() = default;

std::unique_ptr<query::Scan> SelectPlan::open() {
    std::unique_ptr<query::Scan> s = d_plan->open();
    return std::make_unique<query::SelectScan>(std::move(s), d_pred);
}

int SelectPlan::blocksAccessed() const {
    return d_plan->blocksAccessed();
}

int SelectPlan::recordsOutput() const {
    return d_plan->recordsOutput() / d_pred->reductionFactor(*d_plan.get());
}

int SelectPlan::distinctValues(std::string_view field) const {
    if (!d_pred->equatesWithConstant(field).isNull()) {
        return 1;
    } else if (!d_pred->equatesWithField(field).isNull()) {
        const std::string otherField = d_pred->equatesWithField(field).asString();
        return std::min(d_plan->distinctValues(field), d_plan->distinctValues(otherField));
    } else {
        return d_plan->distinctValues(field);
    }
}

const record::Schema& SelectPlan::schema() const {
    return d_plan->schema();
}

} // namespace simpledb::plan 