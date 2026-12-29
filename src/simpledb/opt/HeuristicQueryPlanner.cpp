#include "simpledb/opt/HeuristicQueryPlanner.hpp"
#include "simpledb/opt/TablePlanner.hpp"
#include <algorithm>

namespace simpledb::opt {

HeuristicQueryPlanner::HeuristicQueryPlanner(
    std::shared_ptr<simpledb::metadata::MetadataManager> mdm)
    : d_mdm(std::move(mdm))
{
}

std::shared_ptr<simpledb::plan::Plan> HeuristicQueryPlanner::createPlan(
      const simpledb::parse::QueryData& data,
      simpledb::tx::Transaction& tx) {
    
    // A plan that failed half way may have left planners for another transaction.
    d_tableplanners.clear();

    // Step 1: Create a TablePlanner object for each mentioned table
    // FIXME: Should predicate be a pointer?
    for (const auto& tblname : data.tableList()) {
        d_tableplanners.push_back(std::make_shared<TablePlanner>(
            tblname, *data.predicate(), tx, d_mdm));
    }
    
    // Step 2: Choose the lowest-size plan to begin the join order
    auto currentplan = getLowestSelectPlan();
    
    // Step 3: Repeatedly add a plan to the join order
    while (!d_tableplanners.empty()) {
        auto p = getLowestJoinPlan(currentplan);
        if (p) {
            currentplan = p;
        } else {  // no applicable join
            currentplan = getLowestProductPlan(currentplan);
        }
    }
    
    // Step 4: Project on the field names and return
    return std::make_shared<simpledb::plan::ProjectPlan>(currentplan, data.selectList());
}

std::shared_ptr<simpledb::plan::Plan> HeuristicQueryPlanner::getLowestSelectPlan() {
    std::shared_ptr<TablePlanner> besttp;
    std::shared_ptr<simpledb::plan::Plan> bestplan;
    
    for (const auto& tp : d_tableplanners) {
        auto plan = tp->makeSelectPlan();
        if (!bestplan || plan->recordsOutput() < bestplan->recordsOutput()) {
            besttp = tp;
            bestplan = plan;
        }
    }
    
    if (besttp) {
        d_tableplanners.erase(
            std::remove(d_tableplanners.begin(), d_tableplanners.end(), besttp),
            d_tableplanners.end());
    }
    
    return bestplan;
}

std::shared_ptr<simpledb::plan::Plan> HeuristicQueryPlanner::getLowestJoinPlan(
    std::shared_ptr<simpledb::plan::Plan> current) {
    std::shared_ptr<TablePlanner> besttp;
    std::shared_ptr<simpledb::plan::Plan> bestplan;
    
    for (const auto& tp : d_tableplanners) {
        auto plan = tp->makeJoinPlan(current);
        if (plan && (!bestplan || plan->recordsOutput() < bestplan->recordsOutput())) {
            besttp = tp;
            bestplan = plan;
        }
    }
    
    if (besttp) {
        d_tableplanners.erase(
            std::remove(d_tableplanners.begin(), d_tableplanners.end(), besttp),
            d_tableplanners.end());
    }
    
    return bestplan;
}

std::shared_ptr<simpledb::plan::Plan> HeuristicQueryPlanner::getLowestProductPlan(
    std::shared_ptr<simpledb::plan::Plan> current) {
    std::shared_ptr<TablePlanner> besttp;
    std::shared_ptr<simpledb::plan::Plan> bestplan;
    
    for (const auto& tp : d_tableplanners) {
        auto plan = tp->makeProductPlan(current);
        if (!bestplan || plan->recordsOutput() < bestplan->recordsOutput()) {
            besttp = tp;
            bestplan = plan;
        }
    }
    
    if (besttp) {
        d_tableplanners.erase(
            std::remove(d_tableplanners.begin(), d_tableplanners.end(), besttp),
            d_tableplanners.end());
    }
    
    return bestplan;
}

void HeuristicQueryPlanner::setPlanner(std::shared_ptr<simpledb::plan::Planner> p) {
    // for use in planning views, which
    // for simplicity this code doesn't do.
}

} // namespace simpledb::opt 
