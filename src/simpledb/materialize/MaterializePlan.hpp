#pragma once

#include "simpledb/plan/Plan.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/query/Scan.hpp"
#include "simpledb/record/Schema.hpp"

namespace simpledb::materialize {

class MaterializePlan : public simpledb::plan::Plan {
public:
    MaterializePlan(simpledb::tx::Transaction& tx, 
                        std::shared_ptr<simpledb::plan::Plan> srcplan);

    std::unique_ptr<simpledb::query::Scan> open() override;
    int blocksAccessed() const override;
    int recordsOutput() const override;
    int distinctValues(std::string_view fldname) const override;

    const simpledb::record::Schema& schema() const override;
    
private:
    simpledb::tx::Transaction& d_tx;
    std::shared_ptr<simpledb::plan::Plan> d_srcplan;

};
} // namespace simpledb::materialize
