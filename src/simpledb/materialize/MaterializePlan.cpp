#include "simpledb/materialize/MaterializePlan.hpp"
#include "simpledb/materialize/TempTable.hpp"

#include <cmath>

namespace simpledb::materialize {

MaterializePlan::MaterializePlan(simpledb::tx::Transaction& tx,
                                       std::shared_ptr<simpledb::plan::Plan> srcplan)
: d_tx(tx)
, d_srcplan(std::move(srcplan))
{
}

std::unique_ptr<simpledb::query::Scan> MaterializePlan::open() {
    const auto& sch = d_srcplan->schema();
    TempTable tempTable(d_tx, sch);
    auto src = d_srcplan->open();
    auto dest = tempTable.open();
    while (src->next()) {
        dest->insert();
        for (const auto& fldname : sch.fields()) {
            dest->setVal(fldname, src->getVal(fldname));
        }
    }
    src->close();
    dest->beforeFirst();
    return dest;
}

int MaterializePlan::blocksAccessed() const {
    simpledb::record::Layout layout {d_srcplan->schema()};
    double rpb = (double) (d_tx.blockSize() / layout.slotSize());
    return (int) std::ceil(d_srcplan->recordsOutput() / rpb);
}

int MaterializePlan::recordsOutput() const {
    return d_srcplan->recordsOutput();
}

int MaterializePlan::distinctValues(std::string_view fldname) const {
    return d_srcplan->distinctValues(fldname);
}

const simpledb::record::Schema& MaterializePlan::schema() const {
    return d_srcplan->schema();
}

} // namespace simpledb::materialize 