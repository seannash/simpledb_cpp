#include "simpledb/multibuffer/MultibufferProductPlan.hpp"
#include "simpledb/materialize/MaterializePlan.hpp"
#include "simpledb/multibuffer/MultibufferProductScan.hpp"
#include "simpledb/query/UpdateScan.hpp"

namespace simpledb::multibuffer {

MultibufferProductPlan::MultibufferProductPlan(
    std::shared_ptr<simpledb::tx::Transaction> tx,
    std::shared_ptr<simpledb::plan::Plan> lhs,
    std::shared_ptr<simpledb::plan::Plan> rhs)
    : d_tx(std::move(tx))
    , d_lhs(std::make_shared<simpledb::materialize::MaterializePlan>(d_tx, std::move(lhs)))
    , d_rhs(std::move(rhs))
{
    d_schema.addAll(d_lhs->schema());
    d_schema.addAll(d_rhs->schema());
}

std::shared_ptr<simpledb::query::Scan> MultibufferProductPlan::open() {
    auto leftscan = d_lhs->open();
    auto t = copyRecordsFrom(d_rhs);
    // FIXME: Should layout be a shared_ptr?
    return std::make_shared<MultibufferProductScan>(d_tx, leftscan, std::string(t.tableName()), *t.getLayout());
}

int MultibufferProductPlan::blocksAccessed() const{
    // this guesses at the # of chunks
    int avail = d_tx->availableBuffers();
    int size = simpledb::materialize::MaterializePlan(d_tx, d_rhs).blocksAccessed();
    int numchunks = size / avail;
    return d_rhs->blocksAccessed() + (d_lhs->blocksAccessed() * numchunks);
}

int MultibufferProductPlan::recordsOutput() const {
    return d_lhs->recordsOutput() * d_rhs->recordsOutput();
}

int MultibufferProductPlan::distinctValues(std::string_view field) const {
    if (d_lhs->schema().hasField(field)) {
        return d_lhs->distinctValues(field);
    } else {
        return d_rhs->distinctValues(field);
    }
}

const simpledb::record::Schema& MultibufferProductPlan::schema() const {
    return d_schema;
}

simpledb::materialize::TempTable MultibufferProductPlan::copyRecordsFrom(std::shared_ptr<simpledb::plan::Plan> p) {
    auto src = p->open();
    auto sch = p->schema();
    // FIXME: this is an extra conversion to get around the fact that the schema() is not a shared_ptr
    simpledb::materialize::TempTable tt(d_tx, std::make_shared<simpledb::record::Schema>(sch));
    auto dest = std::dynamic_pointer_cast<simpledb::query::UpdateScan>(tt.open());
    while (src->next()) {
        dest->insert();
        for (const auto& fldname : sch.fields()) {
            dest->setVal(fldname, src->getVal(fldname));
        }
    }
    
    src->close();
    dest->close();
    return tt;
}

} // namespace simpledb::multibuffer 