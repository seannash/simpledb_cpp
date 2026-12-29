#include "jdbc/Connection.hpp"
#include "jdbc/MetaData.hpp"
#include "jdbc/ResultSet.hpp"
#include "jdbc/SQLException.hpp"
#include "jdbc/Statement.hpp"
#include "simpledb/jdbc/embedded/EmbeddedConnection.hpp"
#include "simpledb/jdbc/embedded/EmbeddedDriver.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/testutil/TempDir.hpp"

#include <catch2/catch_test_macros.hpp>

#include <memory>

using namespace simpledb;

TEST_CASE("A connection stays open after a result set is closed", "[jdbc]") {
    testutil::TempDir dir;
    simpledb::jdbc::embedded::EmbeddedDriver driver;
    auto conn = driver.connect(dir.path(), {});
    auto stmt = conn->createStatement();
    stmt->executeUpdate("create table t (a int)");
    stmt->executeUpdate("insert into t (a) values (1)");

    auto first = stmt->executeQuery("select a from t");
    REQUIRE(first->next());
    first->close();

    stmt->executeUpdate("insert into t (a) values (2)");
    auto second = stmt->executeQuery("select a from t");
    int count = 0;
    while (second->next()) {
        count++;
    }
    second->close();
    CHECK(count == 2);

    conn->close();
    CHECK_NOTHROW(conn->close());
    CHECK_THROWS_AS(conn->createStatement(), ::jdbc::SQLException);
    CHECK_THROWS_AS(stmt->executeQuery("select a from t"), ::jdbc::SQLException);
}

TEST_CASE("Closing a connection commits its transaction", "[jdbc]") {
    testutil::TempDir dir;
    file::BlockId blk("data", 0);
    {
        auto conn = std::make_shared<simpledb::jdbc::embedded::EmbeddedConnection>(std::make_unique<server::SimpleDB>(dir.path()));
        auto tx = conn->getTransaction();
        blk = tx->append("data");
        tx->pin(blk);
        tx->setInt(blk, 0, 42, true);
        conn->close();
    }
    server::SimpleDB db(dir.path());
    auto tx = db.newTx();
    tx->pin(blk);
    CHECK(tx->getInt(blk, 0) == 42);
    tx->commit();
}

TEST_CASE("Columns are displayed one wider than their contents", "[jdbc]") {
    testutil::TempDir dir;
    simpledb::jdbc::embedded::EmbeddedDriver driver;
    auto conn = driver.connect(dir.path(), {});
    auto stmt = conn->createStatement();
    stmt->executeUpdate("create table t (a int, b varchar(9), longname varchar(2))");

    auto rs = stmt->executeQuery("select a, b, longname from t");
    const auto& md = rs->getMetaData();
    CHECK(md.getColumnDisplaySize(1) == 7);
    CHECK(md.getColumnDisplaySize(2) == 10);
    CHECK(md.getColumnDisplaySize(3) == 9);
    rs->close();
    conn->close();
}

TEST_CASE("Metadata reports the type of a column by name", "[jdbc]") {
    testutil::TempDir dir;
    simpledb::jdbc::embedded::EmbeddedDriver driver;
    auto conn = driver.connect(dir.path(), {});
    auto stmt = conn->createStatement();
    stmt->executeUpdate("create table t (a int, b varchar(9))");

    auto rs = stmt->executeQuery("select a, b from t");
    const auto& md = rs->getMetaData();
    CHECK(md.getColumnTypeName(1) == "int");
    CHECK(md.getColumnTypeName(2) == "varchar");
    CHECK_THROWS_AS(md.getColumnTypeName(0), ::jdbc::SQLException);
    CHECK_THROWS_AS(md.getColumnTypeName(3), ::jdbc::SQLException);
    rs->close();
    conn->close();
}

TEST_CASE("A result set survives a commit on its connection", "[jdbc]") {
    testutil::TempDir dir;
    simpledb::jdbc::embedded::EmbeddedDriver driver;
    auto conn = driver.connect(dir.path(), {});
    auto stmt = conn->createStatement();
    stmt->executeUpdate("create table t (a int)");
    stmt->executeUpdate("create table u (b int)");
    stmt->executeUpdate("insert into t (a) values (1)");

    auto rs = stmt->executeQuery("select a from t");
    REQUIRE(rs->next());
    stmt->executeUpdate("insert into u (b) values (2)");  // commits
    // The transaction has ended, so reading reports an error instead of crashing.
    CHECK_THROWS_AS(rs->getInt("a"), ::jdbc::SQLException);
    rs.reset();

    auto again = stmt->executeQuery("select a from t");
    REQUIRE(again->next());
    CHECK(again->getInt("a") == 1);
}

TEST_CASE("Statements and result sets keep their connection alive", "[jdbc]") {
    testutil::TempDir dir;
    simpledb::jdbc::embedded::EmbeddedDriver driver;
    auto conn = driver.connect(dir.path(), {});
    auto stmt = conn->createStatement();
    stmt->executeUpdate("create table t (a int)");
    stmt->executeUpdate("insert into t (a) values (1)");
    conn.reset();

    auto rs = stmt->executeQuery("select a from t");
    stmt.reset();
    REQUIRE(rs->next());
    CHECK(rs->getInt("a") == 1);
    rs->close();
}

TEST_CASE("A statement with a string that is too long has no effect", "[jdbc]") {
    testutil::TempDir dir;
    simpledb::jdbc::embedded::EmbeddedDriver driver;
    auto conn = driver.connect(dir.path(), {});
    auto stmt = conn->createStatement();
    stmt->executeUpdate("create table t (b int, a varchar(3))");
    stmt->executeUpdate("insert into t (b, a) values (1, 'abc')");
    CHECK_THROWS_AS(stmt->executeUpdate("insert into t (b, a) values (2, 'abcd')"),
                    ::jdbc::SQLException);

    auto rs = stmt->executeQuery("select b from t");
    REQUIRE(rs->next());
    CHECK(rs->getInt("b") == 1);
    CHECK_FALSE(rs->next());
    rs->close();
}
