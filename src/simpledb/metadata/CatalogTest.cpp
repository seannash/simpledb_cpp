#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/metadata/TableManager.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/TableScan.hpp"
#include <print>
using namespace simpledb::metadata;
using namespace simpledb::record;
using namespace simpledb::server;

int main () {
    SimpleDB simpledb("catalogtest", 400, 8);
    auto tx = simpledb.newTx();
    TableManager tm(true, *tx);

    Schema sch;
    sch.addIntField("A");
    sch.addStringField("B", 9);
    tm.createTable("MyTable", sch, *tx);

    std::println("All tables have theur lengths: ");
    auto layout = tm.getLayout("tblcat", *tx);
    TableScan ts(*tx, "tblcat", layout);
    while (ts.next()) {
        std::println("{} {}", ts.getString("tblname"), ts.getInt("slotsize"));
    }
    ts.close();

    std::println("All fields have their offsets: ");
    layout = tm.getLayout("fldcat", *tx);
    TableScan fts(*tx, "fldcat", layout);
    while (fts.next()) {
        std::println("{} {} {}", fts.getString("tblname"), fts.getString("fldname"), fts.getInt("offset"));
    }
    fts.close();
}
