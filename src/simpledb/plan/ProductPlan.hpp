#pragma once

#include "simpledb/plan/Plan.hpp"
#include "simpledb/query/Scan.hpp"
#include "simpledb/record/Schema.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace simpledb::plan {

class ProductPlan: public Plan {
public:
    ProductPlan(std::shared_ptr<Plan> p1, std::shared_ptr<Plan> p2);
    ~ProductPlan();

    std::unique_ptr<query::Scan> open() override;
    int blocksAccessed() const override;
    int recordsOutput() const override;
    int distinctValues(std::string_view field) const override;
    const record::Schema& schema() const override;

private:
    std::shared_ptr<Plan> d_plan1;
    std::shared_ptr<Plan> d_plan2;
    record::Schema d_schema;
};

} // namespace simpledb::plan