#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/RecordPage.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    simpledb::server::SimpleDB db("testdb", 4096, 10);
    auto tx = db.newTx();
    simpledb::record::Schema sch{};
    sch.addIntField("A");
    sch.addStringField("B", 9);
    auto layout = std::make_shared<const simpledb::record::Layout>(sch);
    for (const auto& field : sch.fields()) {
        int offset = layout->offset(field);
        std::cout << "offset of " << field << " is " << offset << std::endl;
    }
    auto blk = tx->append("testfile");
    tx->pin(blk);
    simpledb::record::RecordPage rp{*tx, blk, layout};
    rp.format();

    std::cout << "Filling the page with random records..." << std::endl;
    int slot = rp.insertAfter(-1);
    while (rp.isSlotValid(slot)) {
        if (slot < 0) {
            throw std::runtime_error("Slot is negative");
        }
        std::cout << "Inserting record at slot " << slot << std::endl;
        int n = std::rand() % 51;  // 0 to 50
        rp.setInt(slot, "A", n);
        rp.setString(slot, "B", "rec" + std::to_string(n));
        std::cout << "Inserted record " << n << " at slot " << slot << std::endl;
        slot = rp.insertAfter(slot);
    }

    std::cout << "Will Delete records with a < 25" << std::endl;
    slot = rp.nextAfter(-1);
    int count = 0;
    while (rp.isSlotValid(slot)) {
        int a = rp.getInt(slot, "A");
        auto b = rp.getString(slot, "B");
        if (a < 25) {
            ++count;
            std::cout << "Deleting record " << a << " " << b << " at slot " << slot << std::endl;
            rp.deleteSlot(slot);
        }
        slot = rp.nextAfter(slot);
    }
    std::cout << "Deleted " << count << " records" << std::endl;
    std::cout << "Will print the page" << std::endl;
    slot = rp.nextAfter(-1);
    while (rp.isSlotValid(slot)) {
        int a = rp.getInt(slot, "A");
        auto b = rp.getString(slot, "B");
        std::cout << "Record: " << a << " " << b << " at slot " << slot << std::endl;
        slot = rp.nextAfter(slot);
    }
    tx->unpin(blk);
    tx->commit();

}
