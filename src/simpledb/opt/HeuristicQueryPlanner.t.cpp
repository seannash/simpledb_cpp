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
