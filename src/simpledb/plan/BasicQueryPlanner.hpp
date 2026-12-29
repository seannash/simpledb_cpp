#pragma once

#include "simpledb/plan/QueryPlanner.hpp"
#include "simpledb/metadata/MetadataManager.hpp"

#include <memory>

namespace simpledb::plan {

class BasicQueryPlanner: public QueryPlanner {
public:
    BasicQueryPlanner(std::shared_ptr<metadata::MetadataManager> metadata_manager);
    ~BasicQueryPlanner() = default;

    std::shared_ptr<Plan> create_plan(
        const parse::QueryData& data,
        std::shared_ptr<tx::Transaction> tx) override;

private:
    std::shared_ptr<metadata::MetadataManager> d_metadata_manager;
};

} // namespace simpledb::plan 