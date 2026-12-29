#include "simpledb/index/query/IndexJoinScan.hpp"

namespace simpledb::index::query {

IndexJoinScan::IndexJoinScan(std::shared_ptr<simpledb::query::Scan> lhs,
                           std::shared_ptr<simpledb::index::Index> idx,
                           std::string joinfield,
                           std::shared_ptr<simpledb::record::TableScan> rhs)
: d_lhs(std::move(lhs))
, d_idx(std::move(idx))
, d_joinfield(std::move(joinfield))
, d_rhs(std::move(rhs))
{
    beforeFirst();
}

void IndexJoinScan::beforeFirst()
{
    d_lhs->beforeFirst();
    d_lhs->next();
    resetIndex();
}

bool IndexJoinScan::next()
{
    while (true) {
        if (d_idx->next()) {
            d_rhs->moveToRid(d_idx->getDataRid());
            return true;
        }
        if (!d_lhs->next()) {
            return false;
        }
        resetIndex();
    }
}

int IndexJoinScan::getInt(std::string_view fldname)
{
    if (d_rhs->hasField(fldname)) {
        return d_rhs->getInt(fldname);
    } else {
        return d_lhs->getInt(fldname);
    }
}

simpledb::query::Constant IndexJoinScan::getVal(std::string_view fldname)
{
    if (d_rhs->hasField(fldname)) {
        return d_rhs->getVal(fldname);
    } else {
        return d_lhs->getVal(fldname);
    }
}

std::string IndexJoinScan::getString(std::string_view fldname)
{
    if (d_rhs->hasField(fldname)) {
        return d_rhs->getString(fldname);
    } else {
        return d_lhs->getString(fldname);
    }
}

bool IndexJoinScan::hasField(std::string_view fldname)
{
    return d_rhs->hasField(fldname) || d_lhs->hasField(fldname);
}

void IndexJoinScan::close()
{
    d_lhs->close();
    d_idx->close();
    d_rhs->close();
}

void IndexJoinScan::resetIndex()
{
    auto searchkey = d_lhs->getVal(d_joinfield);
    d_idx->beforeFirst(searchkey);
}

} // namespace simpledb::index::query 