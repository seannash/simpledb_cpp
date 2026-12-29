#include "simpledb/opt/HeuristicQueryPlanner.hpp"
#include "simpledb/parse/Parser.hpp"
#include "simpledb/plan/Planner.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/testutil/TempDir.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <catch2/catch_test_macros.hpp>

#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace simpledb;

TEST_CASE("HeuristicQueryPlanner plans a query on one table", "[opt]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 200);
    auto tx = db.newTx();
    auto planner = db.planner();
    planner->executeUpdate("create table h (k int, v int)", *tx);
    for (int k = 1; k <= 20; k++) {
        planner->executeUpdate("insert into h (k, v) values (" + std::to_string(k % 4) + ", "
                               + std::to_string(k) + ")", *tx);
    }

    opt::HeuristicQueryPlanner heuristic(db.metadataManager());
    parse::Parser parser("select v from h where k = 1");
    auto plan = heuristic.createPlan(parser.query(), *tx);

    auto scan = plan->open();
    std::vector<int> values;
    while (values.size() < 1000 && scan->next()) {
        values.push_back(scan->getInt("v"));
    }
    scan->close();
    tx->commit();

    CHECK(values == std::vector<int>{1, 5, 9, 13, 17});
}

TEST_CASE("HeuristicQueryPlanner joins two tables", "[opt]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 200);
    auto tx = db.newTx();
    auto planner = db.planner();
    planner->executeUpdate("create table h (k int, v int)", *tx);
    planner->executeUpdate("create table g (j int, w int)", *tx);
    for (int i = 0; i < 6; i++) {
        std::string key = std::to_string(i % 3);
        planner->executeUpdate("insert into h (k, v) values (" + key + ", " + std::to_string(i) + ")", *tx);
        planner->executeUpdate("insert into g (j, w) values (" + key + ", " + std::to_string(i) + ")", *tx);
    }

    opt::HeuristicQueryPlanner heuristic(db.metadataManager());
    parse::Parser parser("select v, w from h, g where k = j");
    auto scan = heuristic.createPlan(parser.query(), *tx)->open();
    int count = 0;
    while (count < 1000 && scan->next()) {
        CHECK(scan->getInt("v") % 3 == scan->getInt("w") % 3);
        count++;
    }
    scan->close();
    tx->commit();

    CHECK(count == 12);
}

TEST_CASE("HeuristicQueryPlanner looks up constants in an index", "[opt]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 200);
    auto tx = db.newTx();
    auto planner = db.planner();
    planner->executeUpdate("create table h (k int, s varchar(5), v int)", *tx);
    planner->executeUpdate("create index hk on h (k)", *tx);
    planner->executeUpdate("create index hs on h (s)", *tx);
    for (int i = 0; i < 12; i++) {
        std::string key = std::to_string(i % 3);
        planner->executeUpdate("insert into h (k, s, v) values (" + key + ", 's" + key + "', "
                               + std::to_string(i) + ")", *tx);
    }

    std::string where;
    SECTION("int") { where = "k = 1"; }
    SECTION("string") { where = "s = 's1'"; }

    opt::HeuristicQueryPlanner heuristic(db.metadataManager());
    parse::Parser parser("select v from h where " + where);
    auto scan = heuristic.createPlan(parser.query(), *tx)->open();
    std::set<int> values;
    int count = 0;
    while (count < 1000 && scan->next()) {
        values.insert(scan->getInt("v"));
        count++;
    }
    scan->close();
    tx->commit();

    CHECK(count == 4);
    CHECK(values == std::set<int>{1, 4, 7, 10});
}

TEST_CASE("TablePlanner joins only tables that a term connects", "[opt]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 200);
    auto tx = db.newTx();
    auto planner = db.planner();
    planner->executeUpdate("create table h (k int)", *tx);
    planner->executeUpdate("create table g (j int)", *tx);
    planner->executeUpdate("create table u (z int)", *tx);
    for (int i = 0; i < 3; i++) {
        std::string value = std::to_string(i);
        planner->executeUpdate("insert into h (k) values (" + value + ")", *tx);
        planner->executeUpdate("insert into g (j) values (" + value + ")", *tx);
    }
    planner->executeUpdate("insert into u (z) values (0)", *tx);
    planner->executeUpdate("insert into u (z) values (1)", *tx);

    auto mdm = db.metadataManager();
    parse::Parser predicate("k = j");
    auto pred = predicate.parsePredicate();
    auto h = opt::TablePlanner("h", *pred, *tx, mdm).makeSelectPlan();
    CHECK(opt::TablePlanner("g", *pred, *tx, mdm).makeJoinPlan(h));
    CHECK_FALSE(opt::TablePlanner("u", *pred, *tx, mdm).makeJoinPlan(h));

    // The unrelated table is still part of the result, as a product.
    opt::HeuristicQueryPlanner heuristic(mdm);
    parse::Parser parser("select k, j, z from h, g, u where k = j");
    auto scan = heuristic.createPlan(parser.query(), *tx)->open();
    std::set<std::pair<int, int>> rows;
    int count = 0;
    while (count < 1000 && scan->next()) {
        CHECK(scan->getInt("k") == scan->getInt("j"));
        rows.emplace(scan->getInt("k"), scan->getInt("z"));
        count++;
    }
    scan->close();
    tx->commit();
    CHECK(count == 6);
    CHECK(rows.size() == 6);
}
