#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/TableScan.hpp"
#include <print>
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
        std::println("{} has offset {}", fldname, offset);
    }

    std::println("Filling the table with 50 random records.");
    simpledb::record::TableScan ts(*tx, "T", layout);
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 50);

    for (int i = 0; i < 50; i++) {
        ts.insert();
        int n = dis(gen);
        ts.setInt("A", n);
        ts.setString("B", "rec" + std::to_string(n));
        std::println("inserting into slot {},{}: {{{}, rec{}}}", ts.currentRid().blockNumber(), ts.currentRid().slot(), n, n);
    }

    std::println("Deleting these records, whose A-values are less than 25.");
    int count = 0;
    ts.beforeFirst();
    while (ts.next()) {
        int a = ts.getInt("A");
        std::string b = ts.getString("B");
        if (a < 25) {
            count++;
            std::println("slot {},{}: {{{}, {}}}", ts.currentRid().blockNumber(), ts.currentRid().slot(), a, b);
            ts.deleteRecord();
        }
    }
    std::println("{} values under 25 were deleted.\n", count);

    std::println("Here are the remaining records.");
    ts.beforeFirst();
    while (ts.next()) {
        int a = ts.getInt("A");
        std::string b = ts.getString("B");
        std::println("slot {},{}: {{{}, {}}}", ts.currentRid().blockNumber(), ts.currentRid().slot(), a, b);
    }
    ts.close();
    tx->commit();
    
    return 0;
}
