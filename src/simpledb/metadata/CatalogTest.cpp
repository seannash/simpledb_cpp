#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/metadata/TableManager.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/TableScan.hpp"
using namespace simpledb::metadata;
using namespace simpledb::record;
using namespace simpledb::server;

int main () {
    SimpleDB simpledb("catalogtest", 400, 8);
    auto tx = simpledb.newTx();
    TableManager tm(true, tx);

    auto sch = std::make_shared<Schema>();
    sch->addIntField("A");
    sch->addStringField("B", 9);
    tm.createTable("MyTable", sch, tx);

    std::cout << "All tables have theur lengths: " << std::endl;
    auto layout = tm.getLayout("tblcat", tx);
    TableScan ts(tx, "tblcat", layout);
    while (ts.next()) {
        std::cout << ts.getString("tblname") << " " << ts.getInt("slotsize") << std::endl;
    }
    ts.close();

    std::cout << "All fields have their offsets: " << std::endl;
    layout = tm.getLayout("fldcat", tx);
    ts = TableScan(tx, "fldcat", layout);
    while (ts.next()) {
        std::cout << ts.getString("tblname") << " " << ts.getString("fldname") << " " << ts.getInt("offset") << std::endl;
    }
    ts.close();
}