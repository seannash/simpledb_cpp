#pragma once

#include "simpledb/plan/Plan.hpp"
#include "simpledb/query/Scan.hpp"
#include "simpledb/record/Schema.hpp"

#include <string>
#include <vector>
#include <memory>

namespace simpledb::plan {

class ProjectPlan: public Plan {

public:
    ProjectPlan(std::shared_ptr<Plan> p, std::vector<std::string> fieldList);
    ~ProjectPlan() override;

    std::unique_ptr<query::Scan> open() override;

    int blocksAccessed() const override;
    int recordsOutput() const override;
    int distinctValues(std::string_view field) const override;
    const record::Schema& schema() const override;

private:
    std::shared_ptr<Plan> d_plan;
    std::vector<std::string> d_fieldList;
    record::Schema d_schema;
};

} // namespace simpledb::plan