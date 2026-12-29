#pragma once

#include "simpledb/plan/Plan.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/metadata/StatInfo.hpp"
#include "simpledb/record/TableScan.hpp"

#include <string>
#include <memory>

namespace simpledb::plan {

class TablePlan: public Plan {
public:
    TablePlan(simpledb::tx::Transaction& tx,
              std::string_view tableName,
              std::shared_ptr<simpledb::metadata::MetadataManager> metadataManager);
    ~TablePlan();

    std::unique_ptr<simpledb::query::Scan> open() override;
    int blocksAccessed() const override;
    int recordsOutput() const override;
    int distinctValues(std::string_view field) const override;
    const record::Schema& schema() const override;

private:
    simpledb::tx::Transaction& d_tx;
    std::string d_tableName;
    std::shared_ptr<const record::Layout> d_layout;
    metadata::StatInfo d_statInfo;
};

} // namespace simpledb::plan