#include "simpledb/plan/TablePlan.hpp"

namespace simpledb::plan {

TablePlan::TablePlan(std::shared_ptr<simpledb::tx::Transaction> tx, std::string_view tableName, std::shared_ptr<simpledb::metadata::MetadataManager> metadataManager)
    : d_tx(tx)
    , d_tableName(tableName)
    , d_layout(metadataManager->getLayout(tableName, tx))
    , d_statInfo(metadataManager->getStatInfo(tableName, d_layout, tx))
{
}

TablePlan::~TablePlan() = default;

std::shared_ptr<simpledb::query::Scan> TablePlan::open() {
    return std::make_shared<simpledb::record::TableScan>(d_tx, d_tableName, d_layout);
}

int TablePlan::blocksAccessed() const {
    return d_statInfo.blocksAccessed();
}

int TablePlan::recordsOutput() const {
    return d_statInfo.recordsOutput();
}

int TablePlan::distinctValues(std::string_view field) const {
    return d_statInfo.distinctValues(field);
}

const record::Schema& TablePlan::schema() const {
    return d_layout->schema();
}

} // namespace simpledb::plan 