#include "simpledb/index/planner/IndexUpdatePlanner.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/query/UpdateScan.hpp"
#include "simpledb/parse/Parser.hpp"
#include "simpledb/plan/TablePlan.hpp"
#include "simpledb/plan/SelectPlan.hpp"
#include "simpledb/index/Index.hpp"

namespace simpledb::index::planner {

IndexUpdatePlanner::IndexUpdatePlanner(std::shared_ptr<simpledb::metadata::MetadataManager> mdm)
    : d_mdm(std::move(mdm))
{
}

int IndexUpdatePlanner::executeInsert(const simpledb::parse::InsertData& data, 
                                     std::shared_ptr<simpledb::tx::Transaction> tx)
{
    auto tblname = data.tableName();
    auto p = std::make_shared<simpledb::plan::TablePlan>(tx, tblname, d_mdm);
    
    // first, insert the record
    auto s = std::dynamic_pointer_cast<simpledb::query::UpdateScan>(p->open());
    s->insert();
    auto rid = s->currentRid();
    
    // then modify each field, inserting an index record if appropriate
    auto indexes = d_mdm->getIndexInfo(tblname, tx);
    auto valIter = data.values().begin();
    for (const auto& fldname : data.fields()) {
        auto val = *valIter++;
        s->setVal(fldname, val);
        
        auto ii = indexes.find(fldname);
        if (ii != indexes.end()) {
            auto idx = ii->second.open();
            idx->insert(val, rid);
            idx->close();
        }
    }
    s->close();
    return 1;
}

int IndexUpdatePlanner::executeDelete(const simpledb::parse::DeleteData& data,
                                     std::shared_ptr<simpledb::tx::Transaction> tx)
{
    auto tblname = data.tableName();
    std::shared_ptr<simpledb::plan::Plan> p = std::make_shared<simpledb::plan::TablePlan>(tx, tblname, d_mdm);
    p = std::make_shared<simpledb::plan::SelectPlan>(p, data.predicate());
    auto indexes = d_mdm->getIndexInfo(tblname, tx);
    
    auto s = std::dynamic_pointer_cast<simpledb::query::UpdateScan>(p->open());
    int count = 0;
    while (s->next()) {
        // first, delete the record's RID from every index
        auto rid = s->currentRid();
        for (auto& [fldname, ii] : indexes) {
            auto val = s->getVal(fldname);
            auto idx = ii.open();
            idx->deleteRow(val, rid);
            idx->close();
        }
        // then delete the record
        s->deleteRecord();
        count++;
    }
    s->close();
    return count;
}

int IndexUpdatePlanner::executeModify(const simpledb::parse::ModifyData& data,
                                     std::shared_ptr<simpledb::tx::Transaction> tx)
{
    auto tblname = data.tableName();
    auto fldname = data.targetField();
    std::shared_ptr<simpledb::plan::Plan> p = std::make_shared<simpledb::plan::TablePlan>(tx, tblname, d_mdm);
    p = std::make_shared<simpledb::plan::SelectPlan>(p, data.predicate());
    
    auto indexes = d_mdm->getIndexInfo(tblname, tx);
    auto ii = indexes.find(fldname);
    std::shared_ptr<simpledb::index::Index> idx = (ii == indexes.end()) ? nullptr : ii->second.open();
    
    auto s = std::dynamic_pointer_cast<simpledb::query::UpdateScan>(p->open());
    int count = 0;
    while (s->next()) {
        // first, update the record
        auto newval = data.newValue()->evaluate(*s);
        auto oldval = s->getVal(fldname);
        s->setVal(data.targetField(), newval);
        
        // then update the appropriate index, if it exists
        if (idx) {
            auto rid = s->currentRid();
            idx->deleteRow(oldval, rid);
            idx->insert(newval, rid);
        }
        count++;
    }
    if (idx) idx->close();
    s->close();
    return count;
}

int IndexUpdatePlanner::executeCreateTable(const simpledb::parse::CreateTableData& data,
                                           std::shared_ptr<simpledb::tx::Transaction> tx)
{
    // FIXME: Useless conversion
    std::shared_ptr<simpledb::record::Schema> sch = std::make_shared<simpledb::record::Schema>(data.newSchema());
    d_mdm->createTable(data.tableName(), sch, tx);
    return 0;
}

int IndexUpdatePlanner::executeCreateView(const simpledb::parse::CreateViewData& data,
                                          std::shared_ptr<simpledb::tx::Transaction> tx)
{
    d_mdm->createView(data.viewName(), data.viewDef(), tx);
    return 0;
}

int IndexUpdatePlanner::executeCreateIndex(const simpledb::parse::CreateIndexData& data,
                                          std::shared_ptr<simpledb::tx::Transaction> tx)
{
    d_mdm->createIndex(data.indexName(), data.tableName(), data.fieldName(), tx);
    return 0;
}

} // namespace simpledb::index::planner