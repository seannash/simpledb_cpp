#pragma once

#include "simpledb/plan/Plan.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/query/Scan.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/materialize/RecordComparator.hpp"
#include "simpledb/materialize/TempTable.hpp"
#include <vector>
#include <memory>
#include <string_view>


namespace simpledb::materialize {

class SortPlan : public simpledb::plan::Plan {
public:
    SortPlan(std::shared_ptr<simpledb::plan::Plan> plan,
            std::vector<std::string> sortFields,
            simpledb::tx::Transaction& tx);

    std::unique_ptr<simpledb::query::Scan> open() override;

    int blocksAccessed() const override;
    int recordsOutput() const override;
    int distinctValues(std::string_view fldname) const override;
    const simpledb::record::Schema& schema() const override;

private:
    std::shared_ptr<simpledb::plan::Plan> d_plan;
    simpledb::tx::Transaction& d_tx;
    RecordComparator d_comp;

    std::vector<TempTable> splitIntoRuns(simpledb::query::Scan& src);
    std::vector<TempTable> doAllMergeIntervals(std::vector<TempTable> runs);
    TempTable mergeTwoRuns(const TempTable& t1, const TempTable& t2);
    bool copy(simpledb::query::Scan& src, simpledb::query::UpdateScan& dest);

};
}