#include "simpledb/parse/Lexer.hpp"
#include "simpledb/plan/Planner.hpp"
#include "simpledb/query/Scan.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/testutil/TempDir.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>

#include <string>
#include <vector>

using namespace simpledb;

namespace {

// A database holding table t(a int, b varchar(9), c int) with four rows.
class Fixture {
public:
    Fixture() : d_db(d_dir.path(), 400, 200), d_tx(d_db.newTx()) {
        update("create table t (a int, b varchar(9), c int)");
        update("insert into t (a, b, c) values (1, 'x', 1)");
        update("insert into t (a, b, c) values (1, 'x', 2)");
        update("insert into t (a, b, c) values (1, 'y', 2)");
        update("insert into t (a, b, c) values (2, 'x', 2)");
    }

    int update(const std::string& sql) {
        return d_db.planner()->executeUpdate(sql, *d_tx);
    }

    // The values of an int column, in scan order.
    std::vector<int> ints(const std::string& sql, const std::string& field) {
        auto scan = d_db.planner()->createQueryPlan(sql, *d_tx)->open();
        std::vector<int> values;
        while (values.size() < 1000 && scan->next()) {
            values.push_back(scan->getInt(field));
        }
        scan->close();
        return values;
    }

private:
    testutil::TempDir d_dir;
    server::SimpleDB d_db;
    std::unique_ptr<tx::Transaction> d_tx;
};

} // namespace

TEST_CASE("A predicate may join any number of terms with and", "[sql]") {
    Fixture f;
    CHECK(f.ints("select c from t where a = 1 and b = 'x'", "c") == std::vector<int>{1, 2});
    CHECK(f.ints("select c from t where a = 1 and b = 'x' and c = 2", "c") == std::vector<int>{2});
    CHECK(f.ints("select c from t where a = 1 and b = 'x' and c = 2 and a = 2", "c").empty());
}

TEST_CASE("Update and delete without a where clause apply to every row", "[sql]") {
    Fixture f;
    CHECK(f.update("update t set c = 9") == 4);
    CHECK(f.ints("select c from t", "c") == std::vector<int>{9, 9, 9, 9});
    CHECK(f.update("delete from t") == 4);
    CHECK(f.ints("select c from t", "c").empty());
}

TEST_CASE("A view keeps the where clause of its definition", "[sql]") {
    Fixture f;
    f.update("create view ones as select b, c from t where a = 1");
    CHECK(f.ints("select c from ones", "c") == std::vector<int>{1, 2, 2});

    f.update("create view onex as select c from t where a = 1 and b = 'x'");
    CHECK(f.ints("select c from onex", "c") == std::vector<int>{1, 2});
    CHECK(f.ints("select c from onex where c = 2", "c") == std::vector<int>{2});
}

TEST_CASE("Negative integer constants can be stored and compared", "[sql]") {
    Fixture f;
    CHECK(f.update("insert into t (a, b, c) values (-5, 'neg', -7)") == 1);
    CHECK(f.ints("select c from t where a = -5", "c") == std::vector<int>{-7});
    CHECK(f.update("update t set c = -1 where a = -5") == 1);
    CHECK(f.ints("select c from t where a = -5", "c") == std::vector<int>{-1});
}

TEST_CASE("An insert needs one value for each field", "[sql]") {
    Fixture f;
    CHECK_THROWS_AS(f.update("insert into t (a, b, c) values (7, 'z')"), parse::BadSyntaxException);
    CHECK_THROWS_AS(f.update("insert into t (a, b) values (7, 'z', 3)"), parse::BadSyntaxException);
    CHECK(f.ints("select a from t where a = 7", "a").empty());

    CHECK(f.update("insert into t (c, a) values (3, 7)") == 1);  // any order, not every field
    CHECK(f.ints("select c from t where a = 7", "c") == std::vector<int>{3});
}

TEST_CASE("A string longer than its field is rejected", "[sql]") {
    Fixture f;
    f.update("create table s (a varchar(3), b int)");
    f.update("insert into s (a, b) values ('abc', 1)");

    CHECK_THROWS_WITH(f.update("insert into s (b, a) values (2, 'abcd')"),
                      "Value too long for field a: 4 bytes, at most 3");
    CHECK_THROWS(f.update("update s set a = 'abcd' where b = 1"));
    CHECK(f.ints("select b from s where a = 'abc'", "b") == std::vector<int>{1});
    // It can be searched for, but is not there.
    CHECK(f.ints("select b from s where a = 'abcd'", "b").empty());
}

TEST_CASE("Names and view definitions have to fit in the catalog", "[sql]") {
    Fixture f;
    CHECK_NOTHROW(f.update("create table sixteen_letters_ (a int)"));
    CHECK_THROWS(f.update("create table seventeen_letters (a int)"));
    CHECK_THROWS(f.update("create table s (seventeen_letters int)"));

    std::string condition = "a = 1";
    CHECK_NOTHROW(f.update("create view v as select a from t where " + condition));
    for (int i = 0; i < 20; i++) {
        condition += " and a = 1";
    }
    CHECK_THROWS(f.update("create view w as select a from t where " + condition));
}
