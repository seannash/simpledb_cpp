#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/RecordPage.hpp"

#include <cstdlib>
#include <print>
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
        std::println("offset of {} is {}", field, offset);
    }
    auto blk = tx->append("testfile");
    tx->pin(blk);
    simpledb::record::RecordPage rp{*tx, blk, layout};
    rp.format();

    std::println("Filling the page with random records...");
    int slot = rp.insertAfter(-1);
    while (rp.isSlotValid(slot)) {
        if (slot < 0) {
            throw std::runtime_error("Slot is negative");
        }
        std::println("Inserting record at slot {}", slot);
        int n = std::rand() % 51;  // 0 to 50
        rp.setInt(slot, "A", n);
        rp.setString(slot, "B", "rec" + std::to_string(n));
        std::println("Inserted record {} at slot {}", n, slot);
        slot = rp.insertAfter(slot);
    }

    std::println("Will Delete records with a < 25");
    slot = rp.nextAfter(-1);
    int count = 0;
    while (rp.isSlotValid(slot)) {
        int a = rp.getInt(slot, "A");
        auto b = rp.getString(slot, "B");
        if (a < 25) {
            ++count;
            std::println("Deleting record {} {} at slot {}", a, b, slot);
            rp.deleteSlot(slot);
        }
        slot = rp.nextAfter(slot);
    }
    std::println("Deleted {} records", count);
    std::println("Will print the page");
    slot = rp.nextAfter(-1);
    while (rp.isSlotValid(slot)) {
        int a = rp.getInt(slot, "A");
        auto b = rp.getString(slot, "B");
        std::println("Record: {} {} at slot {}", a, b, slot);
        slot = rp.nextAfter(slot);
    }
    tx->unpin(blk);
    tx->commit();

}
