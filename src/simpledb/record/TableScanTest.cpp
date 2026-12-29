#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/TableScan.hpp"
#include <iostream>
#include <random>

int main() {
    simpledb::server::SimpleDB simpledb("tabletest", 400, 8);
    auto tx = simpledb.newTx();

    simpledb::record::Schema sch {};
    sch.addIntField("A");
    sch.addStringField("B", 9);
    std::shared_ptr<simpledb::record::Layout> layout = std::make_shared<simpledb::record::Layout>(sch);
    for (const auto& fldname : layout->schema().fields()) {
        int offset = layout->offset(fldname);
        std::cout << fldname << " has offset " << offset << std::endl;
    }

    std::cout << "Filling the table with 50 random records." << std::endl;
    simpledb::record::TableScan ts(*tx, "T", layout);
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 50);

    for (int i = 0; i < 50; i++) {
        ts.insert();
        int n = dis(gen);
        ts.setInt("A", n);
        ts.setString("B", "rec" + std::to_string(n));
        std::cout << "inserting into slot " << ts.currentRid().blockNumber() 
                  << "," << ts.currentRid().slot() << ": {" << n << ", rec" 
                  << n << "}" << std::endl;
    }

    std::cout << "Deleting these records, whose A-values are less than 25." << std::endl;
    int count = 0;
    ts.beforeFirst();
    while (ts.next()) {
        int a = ts.getInt("A");
        std::string b = ts.getString("B");
        if (a < 25) {
            count++;
            std::cout << "slot " << ts.currentRid().blockNumber() << "," 
                      << ts.currentRid().slot() << ": {" << a << ", " << b 
                      << "}" << std::endl;
            ts.deleteRecord();
        }
    }
    std::cout << count << " values under 25 were deleted." << std::endl << std::endl;

    std::cout << "Here are the remaining records." << std::endl;
    ts.beforeFirst();
    while (ts.next()) {
        int a = ts.getInt("A");
        std::string b = ts.getString("B");
        std::cout << "slot " << ts.currentRid().blockNumber() << "," 
                  << ts.currentRid().slot() << ": {" << a << ", " << b 
                  << "}" << std::endl;
    }
    ts.close();
    tx->commit();
    
    return 0;
}