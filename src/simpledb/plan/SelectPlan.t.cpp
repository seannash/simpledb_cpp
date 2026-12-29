#include "simpledb/plan/SelectPlan.hpp"
#include "simpledb/parse/Parser.hpp"
#include "simpledb/plan/Planner.hpp"
#include "simpledb/plan/ProductPlan.hpp"
#include "simpledb/plan/TablePlan.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/testutil/TempDir.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <string>

using namespace simpledb;

TEST_CASE("Equated fields share the smaller distinct value estimate", "[plan]") {
    testutil::TempDir dir;
    // Names of 16 characters do not fit in a string's internal buffer.
    const std::string few = "few_values_field";
    const std::string many = "many_value_field";
    {
        server::SimpleDB db(dir.path(), 400, 200);
        auto tx = db.newTx();
        auto planner = db.planner();
        planner->executeUpdate("create table small (" + few + " int)", *tx);
        planner->executeUpdate("create table large (" + many + " int, other int)", *tx);
        for (int i = 0; i < 3; i++) {
            planner->executeUpdate("insert into small (" + few + ") values (" + std::to_string(i) + ")", *tx);
        }
        for (int i = 0; i < 30; i++) {
            planner->executeUpdate("insert into large (" + many + ", other) values ("
                                   + std::to_string(i) + ", 0)", *tx);
        }
        tx->commit();
    }

    // Statistics are gathered when a database is opened, so open it again.
    server::SimpleDB db(dir.path(), 400, 200);
    auto tx = db.newTx();
    auto mdm = db.metadataManager();
    auto small = std::make_shared<plan::TablePlan>(*tx, "small", mdm);
    auto large = std::make_shared<plan::TablePlan>(*tx, "large", mdm);
    REQUIRE(small->distinctValues(few) < large->distinctValues(many));

    auto product = std::make_shared<plan::ProductPlan>(small, large);
    parse::Parser parser(few + " = " + many);
    plan::SelectPlan select(product, parser.parsePredicate());

    CHECK(select.distinctValues(many) == small->distinctValues(few));
    CHECK(select.distinctValues(few) == small->distinctValues(few));
    CHECK(select.distinctValues("other") == large->distinctValues("other"));
}

TEST_CASE("Terms on constants alone keep every record or none", "[plan]") {
    testutil::TempDir dir;
    {
        server::SimpleDB db(dir.path(), 400, 200);
        auto tx = db.newTx();
        db.planner()->executeUpdate("create table t (a int)", *tx);
        for (int i = 0; i < 30; i++) {
            db.planner()->executeUpdate("insert into t (a) values (" + std::to_string(i) + ")", *tx);
        }
        tx->commit();
    }
    server::SimpleDB db(dir.path(), 400, 200);
    auto tx = db.newTx();
    auto table = std::make_shared<plan::TablePlan>(*tx, "t", db.metadataManager());
    auto estimate = [&](const std::string& predicate) {
        parse::Parser parser(predicate);
        return plan::SelectPlan(table, parser.parsePredicate()).recordsOutput();
    };

    CHECK(estimate("1 = 1") == 30);
    CHECK(estimate("'x' = 'x'") == 30);
    CHECK(estimate("1 = 2") == 0);
    CHECK(estimate("1 = 'x'") == 0);
    // Several factors together must not overflow.
    CHECK(estimate("1 = 2 and a = 3") == 0);
    CHECK(estimate("1 = 2 and 3 = 4 and a = 5") == 0);
}
