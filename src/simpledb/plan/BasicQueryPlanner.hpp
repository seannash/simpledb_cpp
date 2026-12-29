#pragma once

#include "simpledb/plan/QueryPlanner.hpp"
#include "simpledb/metadata/MetadataManager.hpp"

#include <memory>

namespace simpledb::plan {

class BasicQueryPlanner: public QueryPlanner {
public:
    BasicQueryPlanner(std::shared_ptr<metadata::MetadataManager> metadataManager);
    ~BasicQueryPlanner() = default;

    std::shared_ptr<Plan> createPlan(
        const parse::QueryData& data,
        std::shared_ptr<tx::Transaction> tx) override;

private:
    std::shared_ptr<metadata::MetadataManager> d_metadataManager;
};

} // namespace simpledb::plan 