#include "simpledb/query/Predicate.hpp"
#include "simpledb/query/Expression.hpp"
#include "simpledb/query/Term.hpp"
#include "simpledb/record/Schema.hpp"

#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <string>

using namespace simpledb::query;

namespace {

std::shared_ptr<Expression> field(const std::string& name) {
    return std::make_shared<Expression>(name);
}

std::shared_ptr<Expression> constant(int value) {
    return std::make_shared<Expression>(Constant(value));
}

std::shared_ptr<Predicate> term(std::shared_ptr<Expression> lhs, std::shared_ptr<Expression> rhs) {
    return std::make_shared<Predicate>(std::make_shared<Term>(lhs, rhs));
}

// a = b and c = 7 and 9 = d
Predicate example() {
    Predicate pred;
    pred.conjoinWith(term(field("a"), field("b")));
    pred.conjoinWith(term(field("c"), constant(7)));
    pred.conjoinWith(term(constant(9), field("d")));
    return pred;
}

} // namespace

TEST_CASE("A term reports no constant when it does not equate the field with one", "[predicate]") {
    Term fieldsOnly(field("a"), field("b"));
    CHECK(fieldsOnly.equatesWithConstant("a").isNull());

    Term withConstant(field("c"), constant(7));
    CHECK(withConstant.equatesWithConstant("c").asInt() == 7);
    CHECK(withConstant.equatesWithConstant("x").isNull());
}

TEST_CASE("A predicate finds the constant a field is equated with in any term", "[predicate]") {
    Predicate pred = example();
    CHECK(pred.equatesWithConstant("c").asInt() == 7);
    CHECK(pred.equatesWithConstant("d").asInt() == 9);
    CHECK(pred.equatesWithConstant("a").isNull());
    CHECK(pred.equatesWithConstant("x").isNull());
}

TEST_CASE("A predicate finds the field another field is equated with", "[predicate]") {
    Predicate pred = example();
    CHECK(pred.equatesWithField("a").asString() == "b");
    CHECK(pred.equatesWithField("b").asString() == "a");
    CHECK(pred.equatesWithField("c").isNull());
    CHECK(pred.equatesWithField("x").isNull());
}

TEST_CASE("A predicate has no sub-predicate when no term applies", "[predicate]") {
    simpledb::record::Schema left;
    left.addIntField("a");
    left.addIntField("c");
    simpledb::record::Schema right;
    right.addIntField("b");
    simpledb::record::Schema unrelated;
    unrelated.addIntField("z");

    Predicate pred = example();
    REQUIRE(pred.joinSubPred(left, right));
    CHECK(pred.joinSubPred(left, right)->toString() == "a=b");
    CHECK_FALSE(pred.joinSubPred(left, unrelated));

    REQUIRE(pred.selectSubPred(left));
    CHECK(pred.selectSubPred(left)->toString() == "c=7");
    CHECK_FALSE(pred.selectSubPred(unrelated));
}
