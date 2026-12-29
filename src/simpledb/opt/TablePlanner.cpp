#include "simpledb/opt/TablePlanner.hpp"
#include "simpledb/plan/TablePlan.hpp"
#include "simpledb/plan/SelectPlan.hpp"
#include "simpledb/index/planner/IndexSelectPlan.hpp"
#include "simpledb/index/planner/IndexJoinPlan.hpp"
#include "simpledb/plan/Plan.hpp"
#include <iostream>

namespace simpledb::opt {

TablePlanner::TablePlanner(
    std::string tblname,
    simpledb::query::Predicate mypred,
    std::shared_ptr<simpledb::tx::Transaction> tx,
    std::shared_ptr<simpledb::metadata::MetadataManager> mdm)
    : d_mypred(std::move(mypred))
    , d_tx(std::move(tx))
{
    // tblname and mdm are used again below, so they must not be moved from here.
    d_myplan = std::make_shared<simpledb::plan::TablePlan>(d_tx, tblname, mdm);
    d_myschema = d_myplan->schema();
    d_indexes = mdm->getIndexInfo(tblname, d_tx);
}

std::shared_ptr<simpledb::plan::Plan> TablePlanner::makeSelectPlan() {
    auto p = makeIndexSelect();
    if (!p) {
        p = d_myplan;
    }
    return addSelectPred(p);
}

std::shared_ptr<simpledb::plan::Plan> TablePlanner::makeJoinPlan(
    std::shared_ptr<simpledb::plan::Plan> current) {
    auto currsch = current->schema();
    auto joinpred = d_mypred.joinSubPred(d_myschema, currsch);
    if (!joinpred) {
        return nullptr;
    }

    auto p = makeIndexJoin(current, currsch);
    if (!p) {
        p = makeProductJoin(current, currsch);
    }
    return p;
}

std::shared_ptr<simpledb::plan::Plan> TablePlanner::makeProductPlan(
    std::shared_ptr<simpledb::plan::Plan> current) {
    auto p = addSelectPred(d_myplan);
    return std::make_shared<simpledb::multibuffer::MultibufferProductPlan>(d_tx, current, p);
}

std::shared_ptr<simpledb::plan::Plan> TablePlanner::makeIndexSelect() {
    for (const auto& [fldname, ii] : d_indexes) {
        auto val = d_mypred.equatesWithConstant(fldname);
        if (!val.isNull()) {
            // FIXME: Correct extra shared_ptr creation
            return std::make_shared<simpledb::index::planner::IndexSelectPlan>(
                d_myplan, std::make_shared<simpledb::metadata::IndexInfo>(ii), val.asString());
        }
    }
    return nullptr;
}

std::shared_ptr<simpledb::plan::Plan> TablePlanner::makeIndexJoin(
      std::shared_ptr<simpledb::plan::Plan> current,
      const simpledb::record::Schema& currsch) {
    for (const auto& [fldname, ii] : d_indexes) {
        auto outerfield = d_mypred.equatesWithField(fldname);
        if (!outerfield.isNull() && currsch.hasField(outerfield.asString())) {
            // FIXME: Correct extra shared_ptr creation
            auto p = std::dynamic_pointer_cast<simpledb::plan::Plan>(std::make_shared<simpledb::index::planner::IndexJoinPlan>(current, d_myplan, std::make_shared<simpledb::metadata::IndexInfo>(ii), outerfield.asString()));
            p = addSelectPred(p);
            return addJoinPred(p, currsch);
        }
    }
    return nullptr;
}

std::shared_ptr<simpledb::plan::Plan> TablePlanner::makeProductJoin(
    std::shared_ptr<simpledb::plan::Plan> current,
    const simpledb::record::Schema& currsch) {
    auto p = makeProductPlan(current);
    return addJoinPred(p, currsch);
}

std::shared_ptr<simpledb::plan::Plan> TablePlanner::addSelectPred(
    std::shared_ptr<simpledb::plan::Plan> p) {
    auto selectpred = d_mypred.selectSubPred(d_myschema);
    if (selectpred) {
        return std::make_shared<simpledb::plan::SelectPlan>(p, selectpred);
    }
    return p;
}

std::shared_ptr<simpledb::plan::Plan> TablePlanner::addJoinPred(
    std::shared_ptr<simpledb::plan::Plan> p,
    const simpledb::record::Schema& currsch) {
    auto joinpred = d_mypred.joinSubPred(currsch, d_myschema);
    if (joinpred) {
        return std::make_shared<simpledb::plan::SelectPlan>(p, joinpred);
    }
    return p;
}

} // namespace simpledb::opt 