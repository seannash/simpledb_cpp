#include "simpledb/opt/HeuristicQueryPlanner.hpp"
#include "simpledb/parse/Parser.hpp"
#include "simpledb/plan/Planner.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/testutil/TempDir.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <vector>

using namespace simpledb;

TEST_CASE("HeuristicQueryPlanner plans a query on one table", "[opt]") {
    testutil::TempDir dir;
    server::SimpleDB db(dir.path(), 400, 200);
    auto tx = db.newTx();
    auto planner = db.planner();
    planner->executeUpdate("create table h (k int, v int)", tx);
    for (int k = 1; k <= 20; k++) {
        planner->executeUpdate("insert into h (k, v) values (" + std::to_string(k % 4) + ", "
                               + std::to_string(k) + ")", tx);
    }

    opt::HeuristicQueryPlanner heuristic(db.metadataManager());
    parse::Parser parser("select v from h where k = 1");
    auto plan = heuristic.createPlan(parser.query(), tx);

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
    planner->executeUpdate("create table h (k int, v int)", tx);
    planner->executeUpdate("create table g (j int, w int)", tx);
    for (int i = 0; i < 6; i++) {
        std::string key = std::to_string(i % 3);
        planner->executeUpdate("insert into h (k, v) values (" + key + ", " + std::to_string(i) + ")", tx);
        planner->executeUpdate("insert into g (j, w) values (" + key + ", " + std::to_string(i) + ")", tx);
    }

    opt::HeuristicQueryPlanner heuristic(db.metadataManager());
    parse::Parser parser("select v, w from h, g where k = j");
    auto scan = heuristic.createPlan(parser.query(), tx)->open();
    int count = 0;
    while (count < 1000 && scan->next()) {
        CHECK(scan->getInt("v") % 3 == scan->getInt("w") % 3);
        count++;
    }
    scan->close();
    tx->commit();

    CHECK(count == 12);
}
