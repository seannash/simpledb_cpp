#include "simpledb/index/planner/IndexSelectPlan.hpp"
#include "simpledb/index/Index.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/index/query/IndexSelectScan.hpp"

namespace simpledb::index::planner {

IndexSelectPlan::IndexSelectPlan(std::shared_ptr<simpledb::plan::Plan> p,
                                simpledb::metadata::IndexInfo ii,
                                const simpledb::query::Constant& val)
    : d_plan(std::move(p))
    , d_ii(std::move(ii))
    , d_val(val)
{
}

std::unique_ptr<simpledb::query::Scan> IndexSelectPlan::open()
{
    auto ts = simpledb::query::scanCast<simpledb::record::TableScan>(d_plan->open());
    auto idx = d_ii.open();
    return std::make_unique<simpledb::index::query::IndexSelectScan>(std::move(ts), std::move(idx), d_val);
}

int IndexSelectPlan::blocksAccessed() const
{
    return d_ii.blocksAccessed() + recordsOutput();
}

int IndexSelectPlan::recordsOutput() const
{
    return d_ii.recordsOutput();
}

int IndexSelectPlan::distinctValues(std::string_view field) const
{
    return d_ii.distinctValues(field);
}

const simpledb::record::Schema& IndexSelectPlan::schema() const
{
    return d_plan->schema();
}

} // namespace simpledb::index::planner 