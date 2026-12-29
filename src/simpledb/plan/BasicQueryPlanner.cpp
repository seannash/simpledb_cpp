#include "simpledb/plan/BasicQueryPlanner.hpp"
#include "simpledb/plan/TablePlan.hpp"
#include "simpledb/plan/SelectPlan.hpp"
#include "simpledb/plan/ProjectPlan.hpp"
#include "simpledb/plan/ProductPlan.hpp"
#include "simpledb/parse/Parser.hpp"

namespace simpledb::plan {

BasicQueryPlanner::BasicQueryPlanner(std::shared_ptr<metadata::MetadataManager> metadataManager)
    : d_metadataManager(metadataManager)
{
}

std::shared_ptr<Plan> BasicQueryPlanner::createPlan(
    const parse::QueryData& data,
    std::shared_ptr<tx::Transaction> tx)
{
    std::vector<std::shared_ptr<Plan>> plans;
    for (const auto& tableName : data.tableList()) {
        const auto viewdef = d_metadataManager->getViewDef(tableName, tx);
        if (!viewdef.empty()) {
            simpledb::parse::Parser parser{viewdef};
            auto queryData = parser.query();
            auto plan = createPlan(queryData, tx);
            plans.push_back(plan);
        } else {
            plans.push_back(std::make_shared<TablePlan>(tx, tableName, d_metadataManager));
        }
    }

    // Step 2: Create the product of all table plans
    std::shared_ptr<Plan> p = plans[0];
    for (size_t i = 1; i < plans.size(); i++) {
        p = std::make_shared<ProductPlan>(p, plans[i]);
    }

    // Step 3: Add a select plan for the predicate
    p = std::make_shared<SelectPlan>(p, data.predicate());

    // Step 4: Project on the field names
    return std::make_shared<ProjectPlan>(p, data.selectList());
}

} // namespace simpledb::plan 