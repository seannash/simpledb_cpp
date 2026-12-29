#include "simpledb/index/planner/IndexJoinPlan.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/index/query/IndexJoinScan.hpp"

namespace simpledb::index::planner {

IndexJoinPlan::IndexJoinPlan(std::shared_ptr<simpledb::plan::Plan> p1,
                            std::shared_ptr<simpledb::plan::Plan> p2,
                            simpledb::metadata::IndexInfo ii,
                            std::string joinfield)
: d_p1(std::move(p1))
, d_p2(std::move(p2))
, d_ii(std::move(ii))
, d_joinfield(std::move(joinfield))
{
    d_sch.addAll(d_p1->schema());
    d_sch.addAll(d_p2->schema());
}

std::unique_ptr<simpledb::query::Scan> IndexJoinPlan::open()
{
    auto s = d_p1->open();
    // throws an exception if p2 is not a tableplan
    auto ts = simpledb::query::scanCast<simpledb::record::TableScan>(d_p2->open());
    auto idx = d_ii.open();
    return std::make_unique<simpledb::index::query::IndexJoinScan>(std::move(s), std::move(idx), d_joinfield, std::move(ts));
}

int IndexJoinPlan::blocksAccessed() const
{
    return d_p1->blocksAccessed() 
        + (d_p1->recordsOutput() * d_ii.blocksAccessed())
        + recordsOutput();
}

int IndexJoinPlan::recordsOutput() const
{
    return d_p1->recordsOutput() * d_ii.recordsOutput();
}

int IndexJoinPlan::distinctValues(std::string_view fldname) const
{
    if (d_p1->schema().hasField(fldname)) {
        return d_p1->distinctValues(fldname);
    } else {
        return d_p2->distinctValues(fldname);
    }
}

const simpledb::record::Schema& IndexJoinPlan::schema() const
{
    return d_sch;
}

} // namespace simpledb::index::planner 