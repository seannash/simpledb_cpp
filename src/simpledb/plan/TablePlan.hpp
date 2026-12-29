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
    TablePlan(std::shared_ptr<simpledb::tx::Transaction> tx,
              std::string_view table_name,
              std::shared_ptr<simpledb::metadata::MetadataManager> metadata_manager);
    ~TablePlan();

    std::shared_ptr<simpledb::query::Scan> open() override;
    int blocks_accessed() const override;
    int records_output() const override;
    int distinct_values(std::string_view field) const override;
    const record::Schema& schema() const override;

private:
    std::shared_ptr<simpledb::tx::Transaction> d_tx;
    std::string d_table_name;
    std::shared_ptr<record::Layout> d_layout;
    metadata::StatInfo d_stat_info;
};

} // namespace simpledb::plan