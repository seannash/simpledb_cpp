#include <cstdio>
#include <print>
#include <memory>
#include <string>
#include <unordered_map>

#include "simpledb/index/Index.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/plan/TablePlan.hpp"
#include "simpledb/query/Constant.hpp"
#include "simpledb/record/RID.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/query/Constant.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/query/UpdateScan.hpp"

using namespace simpledb;

int main() {
    try {
        // Initialize the database
        auto db = std::make_unique<server::SimpleDB>("studentdb");
        auto tx = db->newTx();
        auto mdm = db->metadataManager();

        // Open a scan on the data table
        auto studentplan = std::make_unique<plan::TablePlan>(*tx, "student", mdm);
        auto studentscan = simpledb::query::scanCast<simpledb::query::UpdateScan>(studentplan->open());

        // Open the index on MajorId
        auto indexes = mdm->getIndexInfo("student", *tx);
        auto ii = indexes.at("majorid");
        auto idx = ii.open();

        // Retrieve all index records having a dataval of 20
        auto searchVal = std::make_unique<query::Constant>(20);
        idx->beforeFirst(simpledb::query::Constant(20));
        while (idx->next()) {
            // Use the datarid to go to the corresponding STUDENT record
            auto datarid = idx->getDataRid();
            studentscan->moveToRid(datarid);
            std::println("{}", studentscan->getString("sname"));
        }

        // Close the index and the data table
        idx->close();
        studentscan->close();
        tx->commit();

    } catch (const std::exception& e) {
        std::println(stderr, "Error: {}", e.what());
        return 1;
    }

    return 0;
}
