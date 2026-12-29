#include "simpledb/materialize/CountFn.hpp"
#include "simpledb/materialize/GroupByPlan.hpp"
#include "simpledb/materialize/MaxFn.hpp"
#include "simpledb/materialize/MergeJoinPlan.hpp"
#include "simpledb/materialize/SortPlan.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/plan/Planner.hpp"
#include "simpledb/plan/TablePlan.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/testutil/TempDir.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <map>
#include <string>
#include <utility>
#include <vector>

using namespace simpledb;
using Rows = std::vector<std::pair<int, int>>;

namespace {

class Fixture {
public:
    Fixture() : d_db(d_dir.path(), 400, 200), d_tx(d_db.newTx()) {}

    std::shared_ptr<plan::Plan> table(const std::string& name, const std::string& f1,
                                      const std::string& f2, const Rows& rows) {
        auto planner = d_db.planner();
        planner->executeUpdate("create table " + name + " (" + f1 + " int, " + f2 + " int)", d_tx);
        for (const auto& [x, y] : rows) {
            planner->executeUpdate("insert into " + name + " (" + f1 + ", " + f2 + ") values ("
                                   + std::to_string(x) + ", " + std::to_string(y) + ")", d_tx);
        }
        return std::make_shared<plan::TablePlan>(d_tx, name, d_db.metadataManager());
    }

    std::shared_ptr<tx::Transaction> tx() { return d_tx; }

private:
    testutil::TempDir d_dir;
    server::SimpleDB d_db;
    std::shared_ptr<tx::Transaction> d_tx;
};

// Stops early if a scan returns too many rows, so a broken scan cannot hang.
Rows readAll(query::Scan& scan, const std::string& f1, const std::string& f2) {
    Rows rows;
    while (rows.size() < 5000 && scan.next()) {
        rows.emplace_back(scan.getInt(f1), scan.getInt(f2));
    }
    return rows;
}

Rows scrambled(int count, int distinct) {
    Rows rows;
    for (int i = 0; i < count; i++) {
        rows.emplace_back((i * 37) % distinct, i);
    }
    return rows;
}

} // namespace

TEST_CASE("SortPlan sorts by every field", "[sort]") {
    Rows rows;
    SECTION("empty") {}
    SECTION("one row") { rows = {{1, 1}}; }
    SECTION("already sorted") { rows = {{1, 1}, {1, 2}, {2, 0}}; }
    SECTION("reversed") { rows = {{5, 0}, {4, 0}, {3, 0}, {2, 0}, {1, 0}}; }
    SECTION("many rows with duplicates") { rows = scrambled(150, 11); }

    Fixture fx;
    materialize::SortPlan sort(fx.table("t", "a", "b", rows), {"a", "b"}, fx.tx());
    auto scan = sort.open();
    std::sort(rows.begin(), rows.end());
    CHECK(readAll(*scan, "a", "b") == rows);

    scan->beforeFirst();
    CHECK(readAll(*scan, "a", "b") == rows);
    scan->close();
}

TEST_CASE("GroupByPlan groups unsorted input", "[sort]") {
    auto rows = scrambled(100, 7);
    std::map<int, int> expected;
    for (const auto& [a, b] : rows) {
        auto [it, isNew] = expected.emplace(a, b);
        it->second = std::max(it->second, b);
    }

    Fixture fx;
    materialize::GroupByPlan group(fx.tx(), fx.table("t", "a", "b", rows), {"a"},
                                   {std::make_shared<materialize::MaxFn>("b")});
    auto scan = group.open();
    CHECK(readAll(*scan, "a", "maxofb") == Rows(expected.begin(), expected.end()));
    scan->close();
}

TEST_CASE("CountFn counts the records of each group", "[sort]") {
    auto rows = scrambled(100, 7);
    std::map<int, int> expected;
    for (const auto& [a, b] : rows) {
        expected[a]++;
    }

    Fixture fx;
    materialize::GroupByPlan group(fx.tx(), fx.table("t", "a", "b", rows), {"a"},
                                   {std::make_shared<materialize::CountFn>("b")});
    CHECK(group.schema().hasField("countofb"));
    auto scan = group.open();
    CHECK(readAll(*scan, "a", "countofb") == Rows(expected.begin(), expected.end()));
    scan->close();
}

TEST_CASE("MergeJoinPlan returns every matching pair", "[sort]") {
    Rows left;
    Rows right;
    SECTION("unique values") { left = {{3, 0}, {1, 1}, {2, 2}}; right = {{2, 0}, {3, 1}, {4, 2}}; }
    SECTION("no matches") { left = {{1, 0}}; right = {{2, 0}}; }
    SECTION("duplicates held in only one sorted run") {
        left = {{1, 0}, {1, 1}};
        right = {{2, 0}, {3, 1}, {1, 2}, {1, 3}};  // sorts into runs [2 3] and [1 1]
    }
    SECTION("duplicates on both sides") { left = scrambled(40, 6); right = scrambled(50, 9); }

    Rows expected;
    for (const auto& [a, x] : left) {
        for (const auto& [b, y] : right) {
            if (a == b) {
                expected.emplace_back(x, y);
            }
        }
    }
    std::sort(expected.begin(), expected.end());

    Fixture fx;
    materialize::MergeJoinPlan join(fx.tx(), fx.table("l", "a", "x", left),
                                    fx.table("r", "b", "y", right), "a", "b");
    auto scan = join.open();
    auto actual = readAll(*scan, "x", "y");
    std::sort(actual.begin(), actual.end());
    CHECK(actual == expected);
    scan->close();
}
