#include "simpledb/plan/BasicUpdatePlanner.hpp"
#include "simpledb/plan/TablePlan.hpp"
#include "simpledb/plan/SelectPlan.hpp"
#include "simpledb/query/SelectScan.hpp"
#include "simpledb/query/UpdateScan.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/metadata/MetadataManager.hpp"

namespace simpledb::plan {

BasicUpdatePlanner::BasicUpdatePlanner(std::shared_ptr<metadata::MetadataManager> metadataManager)
    : d_metadataManager(metadataManager)
{
}

int BasicUpdatePlanner::executeInsert(const parse::InsertData& data, std::shared_ptr<tx::Transaction> tx) {
    auto p = std::make_shared<TablePlan>(tx, data.tableName(), d_metadataManager);
    auto us = std::dynamic_pointer_cast<query::UpdateScan>(p->open());
    us->insert();
    auto iter = data.values().begin();
    for (const auto& field : data.fields()) {
        auto val = *iter++;
        us->setVal(field, val);
    }
    us->close();
    return 1;
}

int BasicUpdatePlanner::executeDelete(const parse::DeleteData& data, std::shared_ptr<tx::Transaction> tx) {
    std::shared_ptr<Plan> p = std::make_shared<TablePlan>(tx, data.tableName(), d_metadataManager);
    p = std::make_shared<SelectPlan>(p, data.predicate());
    auto us = std::dynamic_pointer_cast<query::UpdateScan>(p->open());
    int count = 0;
    while (us->next()) {
        us->deleteRecord();
        count++;
    }
    us->close();
    return count;
}

int BasicUpdatePlanner::executeModify(const parse::ModifyData& data, std::shared_ptr<tx::Transaction> tx) {
    std::shared_ptr<Plan> p = std::make_shared<TablePlan>(tx, data.tableName(), d_metadataManager);
    p = std::make_shared<SelectPlan>(p, data.predicate());
    auto us = std::dynamic_pointer_cast<query::UpdateScan>(p->open());
    int count = 0;
    while (us->next()) {
        auto val = data.newValue()->evaluate(*us);
        us->setVal(data.targetField(), val);
        count++;
    }
    us->close();
    return count;
}

int BasicUpdatePlanner::executeCreateTable(const parse::CreateTableData& data, std::shared_ptr<tx::Transaction> tx) {
    // FIXME Change createTable to take a reference
    auto schemaPtr = std::make_shared<simpledb::record::Schema>(data.newSchema());
    d_metadataManager->createTable(data.tableName(), schemaPtr, tx);
    return 1;
}

int BasicUpdatePlanner::executeCreateView(const parse::CreateViewData& data, std::shared_ptr<tx::Transaction> tx) {
    // TODO: Why is data.viewDef a string?
    d_metadataManager->createView(data.viewName(), data.viewDef(), tx);
    return 1;
}

int BasicUpdatePlanner::executeCreateIndex(const parse::CreateIndexData& data, std::shared_ptr<tx::Transaction> tx) {
    d_metadataManager->createIndex(data.indexName(), data.tableName(), data.fieldName(), tx);
    return 1;
}

} // namespace simpledb::plan 