#include "simpledb/index/Index.hpp"
#include "simpledb/index/btree/BTreeIndex.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/plan/Planner.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/testutil/TempDir.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <string>

using namespace simpledb;

TEST_CASE("B-tree index finds every row after its pages split", "[btree]") {
    constexpr int ROWS = 1000;
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 1000);  // small blocks split often
    auto tx = db.newTx();
    auto planner = db.planner();
    planner->executeUpdate("create table t (a int)", *tx);
    planner->executeUpdate("create index ia on t (a)", *tx);
    for (int i = 0; i < ROWS; i++) {
        int key = (i * 7) % ROWS;  // visits every key, out of order
        planner->executeUpdate("insert into t (a) values (" + std::to_string(key) + ")", *tx);
    }

    auto idx = db.metadataManager()->getIndexInfo("t", *tx).at("a").open();
    int found = 0;
    for (int i = 0; i < ROWS; i++) {
        idx->beforeFirst(query::Constant(i));
        if (idx->next()) {
            found++;
        }
    }
    idx->close();
    tx->commit();
    CHECK(found == ROWS);
}

TEST_CASE("B-tree search cost grows with the height of the tree", "[btree]") {
    using index::btree::BTreeIndex;
    CHECK(BTreeIndex::searchCost(0, 25) == 1);
    CHECK(BTreeIndex::searchCost(1, 25) == 1);
    CHECK(BTreeIndex::searchCost(24, 25) == 1);
    CHECK(BTreeIndex::searchCost(100, 25) == 2);
    CHECK(BTreeIndex::searchCost(1000, 25) == 3);
}

TEST_CASE("IndexInfo estimates the cost of a B-tree search", "[btree]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 100);
    auto tx = db.newTx();
    record::Schema schema;
    schema.addIntField("a");
    // 400-byte blocks hold 25 index records of 16 bytes: 2500 records, 100 blocks.
    metadata::IndexInfo info("ia", "a", schema, *tx,
                             metadata::StatInfo(50, 2500));
    CHECK(info.blocksAccessed() == 2);
    tx->commit();
}

TEST_CASE("A B-tree index rejects a key longer than the field", "[btree]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 100);
    auto tx = db.newTx();
    db.planner()->executeUpdate("create table t (a varchar(3))", *tx);
    db.planner()->executeUpdate("create index ia on t (a)", *tx);

    auto idx = db.metadataManager()->getIndexInfo("t", *tx).at("a").open();
    CHECK_NOTHROW(idx->insert(query::Constant(std::string("abc")), record::RID(0, 0)));
    CHECK_THROWS(idx->insert(query::Constant(std::string("abcd")), record::RID(0, 1)));
}
