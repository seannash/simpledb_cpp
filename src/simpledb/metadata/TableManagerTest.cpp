#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/metadata/TableManager.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"
#include <iostream>

int main() {
    simpledb::server::SimpleDB simpledb("tblmgrtest", 400, 8);
    auto tx = simpledb.newTx();
    simpledb::metadata::TableManager tm(true, tx);

    auto sch = std::make_shared<simpledb::record::Schema>();
    sch->addIntField("A");
    sch->addStringField("B", 9);
    tm.createTable("MyTable", sch, tx);
    tx->commit();

    //auto layout = std::make_shared<simpledb::record::Layout>(*sch);
    auto layout = tm.getLayout("MyTable", tx);
    int size = layout->slotSize();
    auto& sch2 = layout->schema();
    
    std::cout << "MyTable has slot size " << size << std::endl;
    std::cout << "Its fields are:" << std::endl;
    
    for (const auto& fldname : sch2.fields()) {
        std::string type;
        if (sch2.getType(fldname) == ::jdbc::ColumnType::INT) {
            type = "int";
        } else {
            int strlen = sch2.getLength(fldname);
            type = "varchar(" + std::to_string(strlen) + ")";
        }
        std::cout << "FIELD: " << fldname << ": " << type << std::endl;
    }
    
    tx->commit();
    return 0;
}
