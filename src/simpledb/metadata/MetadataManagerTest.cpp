#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <print>
#include <random>
#include <map>

using namespace simpledb::server;
using namespace simpledb::metadata;
using namespace simpledb::record;
using namespace simpledb::tx;

int main() {
    SimpleDB db("metadatamgrtest", 400, 8);
    auto mdm = db.metadataManager();
    auto tx = db.newTx();

    Schema sch;
    sch.addIntField("A");
    sch.addStringField("B", 9);

    // Part 1: Table Metadata
    mdm->createTable("MyTable", sch, *tx);
    auto layout = mdm->getLayout("MyTable", *tx);
    int size = layout->slotSize();
    auto& sch2 = layout->schema();
    std::println("MyTable has slot size {}", size);
    std::println("Its fields are:");
    for (const auto& fldname : sch2.fields()) {
        std::string type;
        if (sch2.getType(fldname) == ::jdbc::ColumnType::INT)
            type = "int";
        else {
            int strlen = sch2.getLength(fldname);
            type = "varchar(" + std::to_string(strlen) + ")";
        }
        std::println("{}: {}", fldname, type);
    }

    // Part 2: Statistics Metadata
    TableScan ts(*tx, "MyTable", layout);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 50);
    
    for (int i = 0; i < 50; i++) {
        ts.insert();
        int n = dis(gen);
        ts.setInt("A", n);
        ts.setString("B", "rec" + std::to_string(n));
    }
        
    auto si = mdm->getStatInfo("MyTable", layout, *tx);
    std::println("B(MyTable) = {}", si.blocksAccessed());
    std::println("R(MyTable) = {}", si.recordsOutput());
    std::println("V(MyTable,A) = {}", si.distinctValues("A"));
    std::println("V(MyTable,B) = {}", si.distinctValues("B"));

    // Part 3: View Metadata
    std::string viewdef = "select B from MyTable where A = 1";
    mdm->createView("viewA", viewdef, *tx);
    std::string v = mdm->getViewDef("viewA", *tx);
    std::println("View def = {}", v);

    // Part 4: Index Metadata
    mdm->createIndex("indexA", "MyTable", "A", *tx);
    mdm->createIndex("indexB", "MyTable", "B", *tx);
 
    auto idxmap = mdm->getIndexInfo("MyTable", *tx);

    const auto& iiA = idxmap.at("A");

    std::println("B(indexA) = {}", iiA.blocksAccessed());
    std::println("R(indexA) = {}", iiA.recordsOutput());
    std::println("V(indexA,A) = {}", iiA.distinctValues("A"));
    std::println("V(indexA,B) = {}", iiA.distinctValues("B"));

    const auto& iiB = idxmap.at("B");
    std::println("B(indexB) = {}", iiB.blocksAccessed());
    std::println("R(indexB) = {}", iiB.recordsOutput());
    std::println("V(indexB,A) = {}", iiB.distinctValues("A"));
    std::println("V(indexB,B) = {}", iiB.distinctValues("B"));

    tx->commit();

    return 0;
}
