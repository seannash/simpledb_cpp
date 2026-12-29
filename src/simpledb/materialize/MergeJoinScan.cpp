#include "simpledb/materialize/MergeJoinScan.hpp"
#include <stdexcept>

namespace simpledb::materialize {

MergeJoinScan::MergeJoinScan(std::shared_ptr<simpledb::query::Scan> s1,
                           std::shared_ptr<SortScan> s2,
                           std::string fldname1,
                           std::string fldname2)
    : d_s1(std::move(s1))
    , d_s2(std::move(s2))
    , d_fldname1(std::move(fldname1))
    , d_fldname2(std::move(fldname2))
{
    beforeFirst();
}

void MergeJoinScan::close() {
    d_s1->close();
    d_s2->close();
}

void MergeJoinScan::beforeFirst() {
    d_s1->beforeFirst();
    d_s2->beforeFirst();
    d_joinval = simpledb::query::Constant();
}

bool MergeJoinScan::next() {
    bool hasmore2 = d_s2->next();
    if (hasmore2 && !d_joinval.isNull() && d_s2->getVal(d_fldname2) == d_joinval) {
        return true;
    }

    bool hasmore1 = d_s1->next();
    if (hasmore1 && !d_joinval.isNull() && d_s1->getVal(d_fldname1) == d_joinval) {
        d_s2->restorePosition();
        return true;
    }

    while (hasmore1 && hasmore2) {
        auto v1 = d_s1->getVal(d_fldname1);
        auto v2 = d_s2->getVal(d_fldname2);
        if (v1 < v2) {
            hasmore1 = d_s1->next();
        } else if (v1 > v2) {
            hasmore2 = d_s2->next();
        } else {
            d_s2->savePosition();
            d_joinval = d_s2->getVal(d_fldname2);
            return true;
        }
    }
    return false;
}

int MergeJoinScan::getInt(std::string_view field) {
    if (d_s1->hasField(field)) {
        return d_s1->getInt(field);
    } else {
        return d_s2->getInt(field);
    }
}

std::string MergeJoinScan::getString(std::string_view field) {
    if (d_s1->hasField(field)) {
        return d_s1->getString(field);
    } else {
        return d_s2->getString(field);
    }
}

simpledb::query::Constant MergeJoinScan::getVal(std::string_view field) {
    if (d_s1->hasField(field)) {
        return d_s1->getVal(field);
    } else {
        return d_s2->getVal(field);
    }
}

bool MergeJoinScan::hasField(std::string_view field) {
    return d_s1->hasField(field) || d_s2->hasField(field);
}

} // namespace simpledb::materialize 