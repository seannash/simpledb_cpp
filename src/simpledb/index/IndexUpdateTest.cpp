#include <iostream>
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
#include "simpledb/query/UpdateScan.hpp"

using namespace simpledb;

int main() {
    try {
        // Initialize the database
        auto db = std::make_unique<server::SimpleDB>("studentdb");
        auto tx = db->newTx();
        auto mdm = db->metadataManager();
        auto studentplan = std::make_unique<plan::TablePlan>(*tx, "student", mdm);
        auto studentscan = simpledb::query::scanCast<query::UpdateScan>(studentplan->open());

        // Create a map containing all indexes for STUDENT
        std::unordered_map<std::string, std::shared_ptr<index::Index>> indexes;
        
        auto idxinfo = mdm->getIndexInfo("student", *tx);
        if (idxinfo.empty()) {
            mdm->createIndex("student-sid", "student", "sid", *tx);    
            idxinfo= mdm->getIndexInfo("student", *tx);
        }
        for (auto& [fldname, info] : idxinfo) {
            std::cout << "Index on " << fldname << std::endl;
            indexes[fldname] = info.open();
        }

        // Task 1: insert a new STUDENT record for Sam
        // First, insert the record into STUDENT
        studentscan->insert();
        studentscan->setInt("sid", 11);
        studentscan->setString("sname", "sam");
        studentscan->setInt("gradyear", 2023);
        studentscan->setInt("majorid", 30);

        // Then insert a record into each of the indexes
        auto datarid = studentscan->currentRid(); // FIXME: should currentRid() be renamed getRid()?
        for (const auto& [fldname, idx] : indexes) {
            std::cout << "Inserting into index on " << fldname << std::endl;
            auto dataval = studentscan->getVal(fldname);
            idx->insert(dataval, datarid);
        }

        // Task 2: find and delete Joe's record
        studentscan->beforeFirst();
        while (studentscan->next()) {
            if (studentscan->getString("sname") == "joe") {
                // First, delete the index records for Joe
                auto joeRid = studentscan->currentRid(); // FIXME: should currentRid() be renamed getRid()?
                for (const auto& [fldname, idx] : indexes) {
                    auto dataval = studentscan->getVal(fldname);
                    idx->deleteRow(dataval, joeRid);
                }

                // Then delete Joe's record in STUDENT
                studentscan->deleteRecord();
                break;
            }
        }

        // Print the records to verify the updates
        studentscan->beforeFirst();
        while (studentscan->next()) {
            std::cout << studentscan->getString("sname") << " " 
                     << studentscan->getInt("sid") << std::endl;
        }
        studentscan->close();

        // Close all indexes
        for (const auto& [fldname, idx] : indexes) {
            idx->close();
        }
        tx->commit();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}