#include "simpledb/materialize/SortScan.hpp"
#include <stdexcept>

namespace simpledb::materialize {

SortScan::SortScan(std::vector<std::shared_ptr<TempTable>> runs,
                  RecordComparator comp)
: d_s1(nullptr)
, d_s2(nullptr)
, d_currentscan(nullptr)
, d_comp(std::move(comp))
, d_hasmore1(false)
, d_hasmore2(false)
, d_savedpositions(2)
{
    d_s1 = std::dynamic_pointer_cast<simpledb::query::UpdateScan>(runs.at(0)->open());
    d_hasmore1 = d_s1->next();
    if (runs.size() > 1) {
        d_s2 = std::dynamic_pointer_cast<simpledb::query::UpdateScan>(runs.at(1)->open());
        d_hasmore2 = d_s2->next();
    }
}

void SortScan::beforeFirst() {
    d_currentscan = nullptr;
    d_s1->beforeFirst();
    d_hasmore1 = d_s1->next();
    if (d_s2) {
        d_s2->beforeFirst();
        d_hasmore2 = d_s2->next();
    }
}

bool SortScan::next() {
    // No current scan means both runs are already on their first record.
    if (d_currentscan && d_currentscan == d_s1) {
        d_hasmore1 = d_s1->next();
    } else if (d_currentscan) {
        d_hasmore2 = d_s2->next();
    }

    if (!d_hasmore1 && !d_hasmore2) {
        return false;
    } else if (d_hasmore1 && d_hasmore2) {
        if (d_comp.compare(*d_s1, *d_s2) < 0) {
            d_currentscan = d_s1;
        } else {
            d_currentscan = d_s2;
        }
    } else if (d_hasmore1) {
        d_currentscan = d_s1;
    } else {
        d_currentscan = d_s2;
    }
    return true;
}

int SortScan::getInt(std::string_view field) {
    return d_currentscan->getInt(field);
}

std::string SortScan::getString(std::string_view field) {
    return d_currentscan->getString(field);
}

simpledb::query::Constant SortScan::getVal(std::string_view field) {
    return d_currentscan->getVal(field);
}

bool SortScan::hasField(std::string_view field) {
    return d_s1->hasField(field);
}

void SortScan::close() {
    d_s1->close();
    if (d_s2) {
        d_s2->close();
    }
}

void SortScan::savePosition() {
    d_savedpositions[0] = d_s1->currentRid();
    if (d_s2) {
        d_savedpositions[1] = d_s2->currentRid();
    }
    d_savedscan = d_currentscan;
    d_savedhasmore1 = d_hasmore1;
    d_savedhasmore2 = d_hasmore2;
}

void SortScan::restorePosition() {
    d_s1->moveToRid(d_savedpositions[0]);
    if (d_s2) {
        d_s2->moveToRid(d_savedpositions[1]);
    }
    d_currentscan = d_savedscan;
    d_hasmore1 = d_savedhasmore1;
    d_hasmore2 = d_savedhasmore2;
}

} // namespace simpledb::materialize 