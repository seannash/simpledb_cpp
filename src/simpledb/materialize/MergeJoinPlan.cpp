#include "simpledb/materialize/MergeJoinPlan.hpp"
#include "simpledb/materialize/SortPlan.hpp"
#include "simpledb/materialize/MergeJoinScan.hpp"
#include <algorithm>

namespace simpledb::materialize {

MergeJoinPlan::MergeJoinPlan(std::shared_ptr<simpledb::tx::Transaction> tx,
                           std::shared_ptr<simpledb::plan::Plan> p1,
                           std::shared_ptr<simpledb::plan::Plan> p2,
                           std::string fldname1,
                           std::string fldname2)
    : d_fldname1(std::move(fldname1))
    , d_fldname2(std::move(fldname2))
{
    std::vector<std::string> sortlist1{d_fldname1};
    d_p1 = std::make_shared<SortPlan>(p1, sortlist1, tx);
    std::vector<std::string> sortlist2{d_fldname2};
    d_p2 = std::make_shared<SortPlan>(p2, sortlist2, tx);
    d_sch = d_p1->schema();
    d_sch.addAll(d_p2->schema());
}

std::shared_ptr<simpledb::query::Scan> MergeJoinPlan::open() {
    auto s1 = d_p1->open();
    auto s2 = std::dynamic_pointer_cast<SortScan>(d_p2->open());
    return std::make_shared<MergeJoinScan>(std::move(s1), std::move(s2), d_fldname1, d_fldname2);
}

int MergeJoinPlan::blocksAccessed() const {
    return d_p1->blocksAccessed() + d_p2->blocksAccessed();
}

int MergeJoinPlan::recordsOutput() const {
    int maxvals = std::max(d_p1->distinctValues(d_fldname1),
                          d_p2->distinctValues(d_fldname2));
    return (d_p1->recordsOutput() * d_p2->recordsOutput()) / maxvals;
}

int MergeJoinPlan::distinctValues(std::string_view fldname) const {
    if (d_p1->schema().hasField(fldname)) {
        return d_p1->distinctValues(fldname);
    } else {
        return d_p2->distinctValues(fldname);
    }
}

const simpledb::record::Schema& MergeJoinPlan::schema() const {
    return d_sch;
}

} // namespace simpledb::materialize 