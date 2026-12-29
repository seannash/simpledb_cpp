#include "simpledb/multibuffer/BufferNeeds.hpp"
#include "simpledb/multibuffer/MultibufferProductPlan.hpp"
#include "simpledb/plan/Planner.hpp"
#include "simpledb/plan/TablePlan.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/testutil/TempDir.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <set>
#include <string>
#include <utility>

using namespace simpledb;
using multibuffer::BufferNeeds;

TEST_CASE("BufferNeeds picks a chunk size that fits in the buffers", "[multibuffer]") {
    // Two buffers are held back.
    CHECK(BufferNeeds::bestFactor(102, 80) == 80);
    CHECK(BufferNeeds::bestFactor(102, 100) == 100);
    CHECK(BufferNeeds::bestFactor(102, 1000) == 100);
    CHECK(BufferNeeds::bestFactor(12, 25) == 9);
    CHECK(BufferNeeds::bestFactor(3, 1000) == 1);
    CHECK(BufferNeeds::bestFactor(0, 1000) == 1);
}

TEST_CASE("BufferNeeds picks a root that fits in the buffers", "[multibuffer]") {
    CHECK(BufferNeeds::bestRoot(102, 900) == 30);
    CHECK(BufferNeeds::bestRoot(12, 900) == 10);
    CHECK(BufferNeeds::bestRoot(3, 1000) == 1);
    CHECK(BufferNeeds::bestRoot(0, 1000) == 1);
}

TEST_CASE("A multibuffer product returns every pair of rows", "[multibuffer]") {
    constexpr int LEFT = 10;
    constexpr int RIGHT = 400;  // 12 bytes each: 13 blocks, more than the buffers
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 12);
    auto tx = db.newTx();
    auto planner = db.planner();
    planner->executeUpdate("create table l (a int, x int)", *tx);
    planner->executeUpdate("create table r (b int, y int)", *tx);
    for (int i = 0; i < LEFT; i++) {
        planner->executeUpdate("insert into l (a, x) values (" + std::to_string(i) + ", 0)", *tx);
    }
    for (int i = 0; i < RIGHT; i++) {
        planner->executeUpdate("insert into r (b, y) values (" + std::to_string(i) + ", 0)", *tx);
    }
    REQUIRE(tx->size("r.tbl") > tx->availableBuffers());

    auto left = std::make_shared<plan::TablePlan>(*tx, "l", db.metadataManager());
    auto right = std::make_shared<plan::TablePlan>(*tx, "r", db.metadataManager());
    multibuffer::MultibufferProductPlan product(*tx, left, right);

    auto scan = product.open();
    std::set<std::pair<int, int>> pairs;
    int count = 0;
    while (count <= LEFT * RIGHT && scan->next()) {
        pairs.emplace(scan->getInt("a"), scan->getInt("b"));
        count++;
    }
    scan->close();
    tx->commit();

    CHECK(count == LEFT * RIGHT);
    CHECK(pairs.size() == LEFT * RIGHT);
}
