#include "simpledb/index/query/IndexSelectScan.hpp"

namespace simpledb::index::query {

IndexSelectScan::IndexSelectScan(std::unique_ptr<simpledb::record::TableScan> ts,
                                std::unique_ptr<simpledb::index::Index> idx,
                                const simpledb::query::Constant& val)
: d_ts(std::move(ts))
, d_idx(std::move(idx))
, d_val(val)
{
    beforeFirst();
}

void IndexSelectScan::beforeFirst()
{
    d_idx->beforeFirst(d_val);
}

bool IndexSelectScan::next()
{
    bool ok = d_idx->next();
    if (ok) {
        auto rid = d_idx->getDataRid();
        d_ts->moveToRid(rid);
    }
    return ok;
}

simpledb::query::Constant IndexSelectScan::getVal(std::string_view fldname)
{
    return d_ts->getVal(fldname);
}

int IndexSelectScan::getInt(std::string_view fldname)
{
    return d_ts->getInt(fldname);
}

std::string IndexSelectScan::getString(std::string_view fldname)
{
    return d_ts->getString(fldname);
}

bool IndexSelectScan::hasField(std::string_view fldname)
{
    return d_ts->hasField(fldname);
}

void IndexSelectScan::close()
{
    d_idx->close();
    d_ts->close();
}

} // namespace simpledb::index::planner 