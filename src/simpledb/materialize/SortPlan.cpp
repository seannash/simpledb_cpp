#include "simpledb/materialize/SortPlan.hpp"
#include "simpledb/materialize/MaterializePlan.hpp"
#include "simpledb/materialize/TempTable.hpp"
#include "simpledb/materialize/RecordComparator.hpp"
#include "simpledb/materialize/SortScan.hpp"
#include <algorithm>
#include <cmath>

namespace simpledb::materialize {

SortPlan::SortPlan(std::shared_ptr<simpledb::plan::Plan> plan,
                  std::vector<std::string> sortFields,
                  simpledb::tx::Transaction& tx)
: d_plan(std::move(plan))
, d_tx(tx)
, d_comp(sortFields)
{}

std::unique_ptr<simpledb::query::Scan> SortPlan::open() {
    auto src = d_plan->open();
    auto runs = splitIntoRuns(*src);
    src->close();
    while (runs.size() > 2) {
        runs = doAllMergeIntervals(std::move(runs));
    }
    return std::make_unique<SortScan>(runs, d_comp);
}

int SortPlan::blocksAccessed() const {
    MaterializePlan mp{d_tx, d_plan};
    return mp.blocksAccessed();
}

int SortPlan::recordsOutput() const {
    return d_plan->recordsOutput();
}

int SortPlan::distinctValues(std::string_view fldname) const {
    return d_plan->distinctValues(fldname);
}

const simpledb::record::Schema& SortPlan::schema() const {
    return d_plan->schema();
}

std::vector<TempTable> SortPlan::splitIntoRuns(simpledb::query::Scan& src) {
    std::vector<TempTable> runs;
    src.beforeFirst();
    bool hasmore = src.next();
    // An empty source still gets one (empty) run for SortScan to read.
    runs.emplace_back(d_tx, schema());
    auto currentscan = runs.back().open();

    // Start a new run whenever the next record sorts before the last one copied
    while (hasmore && copy(src, *currentscan)) {
        if (d_comp.compare(src, *currentscan) < 0) {
            currentscan->close();
            runs.emplace_back(d_tx, schema());
            currentscan = runs.back().open();
        }
    }
    currentscan->close();
    return runs;
}

std::vector<TempTable> SortPlan::doAllMergeIntervals(std::vector<TempTable> runs) {
    std::vector<TempTable> result;
    for (std::size_t i = 0; i + 1 < runs.size(); i += 2) {
        result.push_back(mergeTwoRuns(runs[i], runs[i + 1]));
    }
    if (runs.size() % 2 == 1) {
        result.push_back(std::move(runs.back()));
    }
    return result;
}

TempTable SortPlan::mergeTwoRuns(const TempTable& t1, const TempTable& t2) {
    auto src1 = t1.open();
    auto src2 = t2.open();
    TempTable result(d_tx, schema());
    auto dest = result.open();
    
    bool hasmore1 = src1->next();
    bool hasmore2 = src2->next();
    
    while (hasmore1 && hasmore2) {
        if (d_comp.compare(*src1, *src2) < 0) {
            hasmore1 = copy(*src1, *dest);
        } else {
            hasmore2 = copy(*src2, *dest);
        };
    }
    if (hasmore1) {
        while (hasmore1) {
            hasmore1 = copy(*src1, *dest);
        }
    } else {
        while (hasmore2) {
            hasmore2 = copy(*src2, *dest);
        }
    }
    dest->close();
    src1->close();
    src2->close();
    return result;
}

bool SortPlan::copy(simpledb::query::Scan& src, simpledb::query::UpdateScan& dest) {
    dest.insert();
    for (const auto& fldname : schema().fields()) {
        dest.setVal(fldname, src.getVal(fldname));
    }
    return src.next();
}

} // namespace simpledb::materialize 
