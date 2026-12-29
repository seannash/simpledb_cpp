#include "IndexInfo.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/index/Index.hpp"
#include "simpledb/index/hash/HashIndex.hpp"
#include "simpledb/index/btree/BTreeIndex.hpp"
#include "jdbc/ColumnTypes.hpp"

namespace simpledb::metadata {

IndexInfo::IndexInfo(
    std::string_view iname,
    std::string_view fname,
    const simpledb::record::Schema& tableSchema,
    simpledb::tx::Transaction& tx,
    StatInfo statInfo)
: d_indexName(iname)
, d_fieldName(fname)
, d_tx(tx)
, d_statInfo(statInfo) {
    d_indexLayout = createIndexLayout(tableSchema);
}

int IndexInfo::blocksAccessed() const {
    int rpb = d_tx.blockSize() / d_indexLayout->slotSize();
    int numBlocks = d_statInfo.recordsOutput() / rpb;
    // Has to match the index type created by open.
    return simpledb::index::btree::BTreeIndex::searchCost(numBlocks, rpb);
}

int IndexInfo::recordsOutput() const {
    return d_statInfo.recordsOutput() / d_statInfo.distinctValues(d_fieldName);
}

int IndexInfo::distinctValues(std::string_view fname) const {
    return d_fieldName == fname ? 1 : d_statInfo.distinctValues(d_fieldName);
}

std::unique_ptr<simpledb::index::Index> IndexInfo::open() {
    // FIXME: Make switchable with BTreeIndex
    // return std::make_unique<simpledb::index::hash::HashIndex>(d_tx, d_indexName, d_indexLayout);
    return std::make_unique<simpledb::index::btree::BTreeIndex>(d_tx, d_indexName, d_indexLayout);
}

std::shared_ptr<const simpledb::record::Layout> IndexInfo::createIndexLayout(const simpledb::record::Schema& tableSchema) const {
    simpledb::record::Schema schema;
    schema.addIntField("block");
    schema.addIntField("id");
    if (tableSchema.getType(d_fieldName) == ::jdbc::ColumnType::INT) {
        schema.addIntField("dataval");
    } else {
        int fieldLen = tableSchema.getLength(d_fieldName);
        schema.addStringField("dataval", fieldLen);
    }
    return std::make_shared<simpledb::record::Layout>(schema);
}

} // namespace simpledb::metadata