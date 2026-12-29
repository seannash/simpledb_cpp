#include "simpledb/plan/ProjectPlan.hpp"
#include "simpledb/query/ProjectScan.hpp"

namespace simpledb::plan {

ProjectPlan::ProjectPlan(std::shared_ptr<Plan> p, std::vector<std::string> fieldList)
    : d_plan(p)
    , d_fieldList(std::move(fieldList))
{
    // Create a new schema containing only the specified fields
    for (const auto& fieldName : d_fieldList) {
        d_schema.add(fieldName, d_plan->schema());
    }
}

ProjectPlan::~ProjectPlan() = default;

std::unique_ptr<query::Scan> ProjectPlan::open() {
    std::unique_ptr<query::Scan> s = d_plan->open();
    return std::make_unique<query::ProjectScan>(std::move(s), d_fieldList);
}

int ProjectPlan::blocksAccessed() const {
    return d_plan->blocksAccessed();
}

int ProjectPlan::recordsOutput() const {
    return d_plan->recordsOutput();
}

int ProjectPlan::distinctValues(std::string_view field) const {
    return d_plan->distinctValues(field);
}

const record::Schema& ProjectPlan::schema() const {
    return d_schema;
}

} // namespace simpledb::plan 