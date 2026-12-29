#include "simpledb/buffer/BufferManager.hpp"
#include "simpledb/file/Page.hpp"
#include "simpledb/index/hash/HashIndex.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/plan/Planner.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/RecordPage.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/testutil/TempDir.hpp"
#include "simpledb/tx/PinnedPage.hpp"

#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

using namespace simpledb;

static_assert(!std::is_copy_constructible_v<tx::PinnedPage>);
static_assert(std::is_nothrow_move_constructible_v<tx::PinnedPage>);
static_assert(!std::is_copy_constructible_v<record::RecordPage>);
static_assert(!std::is_copy_constructible_v<file::Page>);

namespace {

// A database with table t(a int) holding 0 to 199, more than one block.
class Fixture {
public:
    Fixture() : d_db(d_dir.path(), 400, 20) {
        auto tx = d_db.newTx();
        d_db.planner()->executeUpdate("create table t (a int)", *tx);
        d_layout = d_db.metadataManager()->getLayout("t", *tx);
        record::TableScan scan(*tx, "t", d_layout);
        for (int i = 0; i < 200; i++) {
            scan.insert();
            scan.setInt("a", i);
        }
        scan.close();
        tx->commit();
    }

    server::SimpleDB& db() { return d_db; }
    int available() { return d_db.bufferManager()->available(); }
    std::shared_ptr<const record::Layout> layout() { return d_layout; }

private:
    testutil::TempDir d_dir;
    server::SimpleDB d_db;
    std::shared_ptr<const record::Layout> d_layout;
};

} // namespace

TEST_CASE("A PinnedPage holds its pin until the last owner is gone", "[pin]") {
    Fixture f;
    auto tx = f.db().newTx();
    const int before = f.available();
    {
        tx::PinnedPage first(*tx, file::BlockId("t.tbl", 0));
        CHECK(f.available() == before - 1);
        tx::PinnedPage moved(std::move(first));
        CHECK(f.available() == before - 1);
        moved = tx::PinnedPage(*tx, file::BlockId("t.tbl", 1));
        CHECK(f.available() == before - 1);
        CHECK(moved.block() == file::BlockId("t.tbl", 1));
    }
    CHECK(f.available() == before);
}

TEST_CASE("A scan releases its block when it goes out of scope", "[pin]") {
    Fixture f;
    auto tx = f.db().newTx();
    const int before = f.available();
    {
        record::TableScan scan(*tx, "t", f.layout());
        while (scan.next()) {}
        CHECK(f.available() == before - 1);
    }
    CHECK(f.available() == before);

    auto failing = [&] {
        record::TableScan scan(*tx, "t", f.layout());
        scan.next();
        throw std::runtime_error("before close");
    };
    CHECK_THROWS_AS(failing(), std::runtime_error);
    CHECK(f.available() == before);
}

TEST_CASE("Closing a scan twice leaves other scans alone", "[pin]") {
    Fixture f;
    auto tx = f.db().newTx();
    record::TableScan first(*tx, "t", f.layout());
    record::TableScan second(*tx, "t", f.layout());
    REQUIRE(second.next());

    first.close();
    first.close();
    CHECK(second.getInt("a") == 0);

    CHECK_THROWS_AS(first.next(), std::runtime_error);
    first.beforeFirst();  // opens it again
    CHECK(first.next());
}

TEST_CASE("A hash index can be closed and used again", "[pin]") {
    Fixture f;
    auto tx = f.db().newTx();
    record::Schema schema;
    schema.addIntField("block");
    schema.addIntField("id");
    schema.addIntField("dataval");
    auto layout = std::make_shared<const record::Layout>(schema);
    index::hash::HashIndex one(*tx, "ia", layout);
    index::hash::HashIndex two(*tx, "ia", layout);
    one.insert(query::Constant(5), record::RID(1, 2));
    two.beforeFirst(query::Constant(5));
    one.close();
    one.beforeFirst(query::Constant(5));  // closes again before it reopens
    REQUIRE(two.next());
    CHECK(two.getDataRid() == record::RID(1, 2));
}

TEST_CASE("Using a block that is not pinned is an error", "[pin]") {
    Fixture f;
    auto tx = f.db().newTx();
    CHECK_THROWS_AS(tx->getInt(file::BlockId("t.tbl", 0), 0), std::runtime_error);
}

TEST_CASE("Dropping a transaction rolls it back at once", "[pin]") {
    Fixture f;
    auto tx = f.db().newTx();
    {
        record::TableScan scan(*tx, "t", f.layout());
        scan.next();
        scan.setInt("a", 999);
    }
    tx.reset();

    auto reader = f.db().newTx();
    record::TableScan scan(*reader, "t", f.layout());
    REQUIRE(scan.next());
    CHECK(scan.getInt("a") == 0);
}

TEST_CASE("Splitting B-tree pages leaves no block pinned", "[pin]") {
    Fixture f;
    auto tx = f.db().newTx();
    auto planner = f.db().planner();
    planner->executeUpdate("create table b (k int)", *tx);
    planner->executeUpdate("create index kidx on b (k)", *tx);
    const int before = f.available();
    for (int i = 0; i < 300; i++) {
        planner->executeUpdate("insert into b (k) values (" + std::to_string((i * 7) % 300) + ")", *tx);
    }
    CHECK(f.available() == before);
    tx->commit();
}
