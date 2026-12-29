#include <iostream>
#include <memory>
#include <string>
#include <map>

#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/query/Constant.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/plan/TablePlan.hpp"
#include "simpledb/index/hash/HashIndex.hpp"
#include "simpledb/index/planner/IndexSelectPlan.hpp"
#include "simpledb/record/TableScan.hpp"

// Find the grades of student 6.
void useIndexManually(std::shared_ptr<simpledb::metadata::IndexInfo> ii,
                       std::shared_ptr<simpledb::plan::Plan> p,
                       const simpledb::query::Constant& c)
{
    // Open a scan on the table.
    auto s = std::dynamic_pointer_cast<simpledb::record::TableScan>(p->open());  // must be a table scan
    auto idx = ii->open();

    // Retrieve all index records having the specified dataval.
    idx->beforeFirst(c);
    while (idx->next()) {
        // Use the datarid to go to the corresponding Enroll record.
        auto datarid = idx->getDataRid();
        s->moveToRid(datarid);  // table scans can move to a specified RID.
        std::cout << s->getString("grade") << std::endl;
    }
    idx->close();
    s->close();
}

void useIndexScan(std::shared_ptr<simpledb::metadata::IndexInfo> ii,
                   std::shared_ptr<simpledb::plan::Plan> p,
                   const simpledb::query::Constant& c)
{
    // Open an index select scan on the enroll table.
    auto idxplan = std::make_shared<simpledb::index::planner::IndexSelectPlan>(p, ii, c);
    auto s = idxplan->open();
    
    while (s->next()) {
        std::cout << s->getString("grade") << std::endl;
    }
    s->close();
}

int main()
{
    auto db = std::make_shared<simpledb::server::SimpleDB>("studentdb");
    auto mdm = db->metadataManager();
    auto tx = db->newTx();

    // Find the index on StudentId.
    auto indexes = mdm->getIndexInfo("enroll", tx);
    for (const auto& [key, value] : indexes) {
        std::cout << "Index: " <<key << std::endl;
    }
    auto sidIdx = indexes.at("studentid");
    // FIXME: Making shared_ptr
    auto sidIdxPtr = std::make_shared<simpledb::metadata::IndexInfo>(sidIdx);
    // Get the plan for the Enroll table
    auto enrollplan = std::make_shared<simpledb::plan::TablePlan>(tx, "enroll", mdm);
    
    // Create the selection constant
    simpledb::query::Constant c(6);
    
    // Two different ways to use the index in simpledb:
    useIndexManually(sidIdxPtr, enrollplan, c);       
    useIndexScan(sidIdxPtr, enrollplan, c);
    
    tx->commit();
    return 0;
}