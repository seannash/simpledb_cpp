#include "simpledb/materialize/MaterializePlan.hpp"
#include "simpledb/materialize/TempTable.hpp"

#include <cmath>

namespace simpledb::materialize {

MaterializePlan::MaterializePlan(std::shared_ptr<simpledb::tx::Transaction> tx,
                                       std::shared_ptr<simpledb::plan::Plan> srcplan)
: d_tx(std::move(tx))
, d_srcplan(std::move(srcplan))
{
}

std::shared_ptr<simpledb::query::Scan> MaterializePlan::open() {
    auto sch = d_srcplan->schema();
    // FIXME: this is a hack to get around the fact that the schema() is not a shared_ptr
    auto schPtr = std::make_shared<simpledb::record::Schema>(sch);
    std::shared_ptr<simpledb::materialize::TempTable> tempTable = std::make_shared<TempTable>(d_tx, schPtr);
    auto src = d_srcplan->open();
    auto dest = tempTable->open();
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
    double rbp = (double) (d_tx->blockSize() / layout.slotSize());
    return (int) std::ceil(d_srcplan->blocksAccessed() * rbp);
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