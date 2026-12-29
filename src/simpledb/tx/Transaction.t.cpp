#include "simpledb/tx/Transaction.hpp"
#include "simpledb/buffer/BufferManager.hpp"
#include "simpledb/file/BlockId.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/testutil/TempDir.hpp"
#include "simpledb/tx/concurrency/LockAbortException.hpp"
#include "simpledb/tx/concurrency/LockTable.hpp"
#include "simpledb/tx/recovery/CheckpointLogRecord.hpp"
#include "simpledb/tx/recovery/LogRecordBuilder.hpp"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <filesystem>
#include <future>

using namespace simpledb;

namespace {

void commitValue(server::SimpleDB& db, const file::BlockId& blk, int value) {
    auto tx = db.newTx();
    tx->pin(blk);
    tx->setInt(blk, 0, value, true);
    tx->commit();
}

int readValue(server::SimpleDB& db, const file::BlockId& blk) {
    auto tx = db.newTx();
    tx->pin(blk);
    int value = tx->getInt(blk, 0);
    tx->commit();
    return value;
}

file::BlockId newBlock(server::SimpleDB& db) {
    auto tx = db.newTx();
    auto blk = tx->append("data");
    tx->commit();
    return blk;
}

} // namespace

TEST_CASE("Readers wait for a writer to finish", "[tx]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path());
    auto blk = newBlock(db);
    commitValue(db, blk, 1);

    auto writer = db.newTx();
    writer->pin(blk);
    writer->setInt(blk, 0, 999, true);

    auto reader = std::async(std::launch::async, [&] { return readValue(db, blk); });
    CHECK(reader.wait_for(std::chrono::milliseconds(200)) == std::future_status::timeout);

    writer->rollback();
    CHECK(reader.get() == 1);
}

TEST_CASE("Opening a database undoes uncommitted changes", "[recovery]") {
    testutil::TempDir dir;
    testutil::TempDir crashed;
    file::BlockId blk("data", 0);
    {
        server::SimpleDB db(dir.path());
        blk = newBlock(db);
        commitValue(db, blk, 1);
        auto tx = db.newTx();
        tx->pin(blk);
        tx->setInt(blk, 0, 999, true);
        // Force the change to disk, then copy the files as a crash would leave them.
        for (int txnum = 0; txnum < 1000; txnum++) {
            db.bufferManager()->flushAll(txnum);
        }
        std::filesystem::copy(dir.path(), crashed.path());
    }
    server::SimpleDB db(crashed.path());
    CHECK(readValue(db, blk) == 1);
}

TEST_CASE("Recovery keeps the work of many committed transactions", "[recovery]") {
    constexpr int COUNT = 400;  // more than fits in a char
    testutil::TempDir dir;
    file::BlockId blk("data", 0);
    {
        server::SimpleDB db(dir.path());
        blk = newBlock(db);
        for (int i = 1; i <= COUNT; i++) {
            commitValue(db, blk, i);
        }
    }
    server::SimpleDB db(dir.path());
    auto tx = db.newTx();
    tx->recover();
    tx->commit();
    CHECK(readValue(db, blk) == COUNT);
}

TEST_CASE("A checkpoint record is a single operation code", "[recovery]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 8);

    tx::recovery::CheckpointLogRecord::writeToLog(db.logManager(), 7);

    auto it = db.logManager()->iterator();
    REQUIRE(it.hasNext());
    auto bytes = it.next();
    REQUIRE(bytes.size() == sizeof(int));
    auto rec = tx::recovery::LogRecordBuilder::build(bytes);
    REQUIRE(rec->op() == tx::recovery::LogRecord::CHECKPOINT);
}

TEST_CASE("A file cannot grow while another transaction relies on its size", "[tx]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path());
    newBlock(db);

    auto reader = db.newTx();
    CHECK(reader->size("data") == 1);

    auto appender = std::async(std::launch::async, [&] {
        auto tx = db.newTx();
        auto blk = tx->append("data");
        tx->commit();
        return blk.number();
    });
    CHECK(appender.wait_for(std::chrono::milliseconds(200)) == std::future_status::timeout);
    CHECK(reader->size("data") == 1);

    reader->commit();
    CHECK(appender.get() == 1);
}

TEST_CASE("A transaction that is dropped is rolled back", "[tx]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 8);
    auto blk = newBlock(db);
    commitValue(db, blk, 1);
    const int available = db.bufferManager()->available();

    {
        auto tx = db.newTx();
        tx->pin(blk);
        tx->setInt(blk, 0, 999, true);
    }

    CHECK(db.bufferManager()->available() == available);
    CHECK(readValue(db, blk) == 1);
}

TEST_CASE("Dropping a finished transaction keeps its changes", "[tx]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 8);
    auto blk = newBlock(db);
    commitValue(db, blk, 1);
    CHECK(readValue(db, blk) == 1);

    const int available = db.bufferManager()->available();
    {
        auto tx = db.newTx();
        tx->pin(blk);
        tx->commit();
        tx->pin(blk);  // used again after the commit
    }
    CHECK(db.bufferManager()->available() == available);
    CHECK(readValue(db, blk) == 1);
}

TEST_CASE("A lock request that times out throws LockAbortException", "[tx]") {
    using tx::concurrency::LockAbortException;
    using tx::concurrency::LockTable;
    using namespace std::chrono_literals;
    LockTable locks(50ms);
    file::BlockId blk("data", 0);

    SECTION("shared lock on an exclusively locked block") {
        locks.sLock(blk);
        locks.xLock(blk);
        const auto start = std::chrono::steady_clock::now();
        CHECK_THROWS_AS(locks.sLock(blk), LockAbortException);
        CHECK(std::chrono::steady_clock::now() - start >= 50ms);

        locks.unlock(blk);
        CHECK_NOTHROW(locks.sLock(blk));
    }
    SECTION("exclusive lock on a block others share") {
        locks.sLock(blk);
        locks.sLock(blk);
        CHECK_THROWS_AS(locks.xLock(blk), LockAbortException);
    }
}
