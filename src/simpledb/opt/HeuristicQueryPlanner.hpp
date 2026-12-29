#pragma once

#include "simpledb/plan/QueryPlanner.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/parse/QueryData.hpp"
#include "simpledb/plan/Plan.hpp"
#include "simpledb/plan/Planner.hpp"
#include "simpledb/plan/ProjectPlan.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/opt/TablePlanner.hpp"

#include <memory>
#include <vector>
#include <string>

namespace simpledb::opt {


class HeuristicQueryPlanner : public simpledb::plan::QueryPlanner {
public:

    explicit HeuristicQueryPlanner(std::shared_ptr<simpledb::metadata::MetadataManager> mdm);


    std::shared_ptr<simpledb::plan::Plan> createPlan(
        const simpledb::parse::QueryData& data,
        std::shared_ptr<simpledb::tx::Transaction> tx) override;

    void setPlanner(std::shared_ptr<simpledb::plan::Planner> p);

private:
    std::shared_ptr<simpledb::plan::Plan> getLowestSelectPlan();
    std::shared_ptr<simpledb::plan::Plan> getLowestJoinPlan(
        std::shared_ptr<simpledb::plan::Plan> current);
    std::shared_ptr<simpledb::plan::Plan> getLowestProductPlan(
        std::shared_ptr<simpledb::plan::Plan> current);

    std::vector<std::shared_ptr<simpledb::opt::TablePlanner>> d_tableplanners;
    std::shared_ptr<simpledb::metadata::MetadataManager> d_mdm;
};

} // namespace simpledb::opt