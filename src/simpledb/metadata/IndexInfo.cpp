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
    std::shared_ptr<simpledb::record::Schema> tableSchema,
    std::shared_ptr<simpledb::tx::Transaction> tx,
    StatInfo statInfo)
: d_indexName(iname)
, d_fieldName(fname)
, d_tx(tx)
, d_tableSchema(tableSchema)
, d_statInfo(statInfo) {
    d_indexLayout = createIndexLayout();
}

int IndexInfo::blocksAccessed() const {
    int rpb = d_tx->blockSize() / d_indexLayout->slotSize();
    int numBlocks = d_statInfo.recordsOutput() / rpb;
    // TODO: This depends on the index type and is codes to a static function in the index subclass
    // https://github.com/seannash/sciore-simpledb-3.4/blob/473a93d5bda1d8eac85491d52656c5633cbc60a8/SimpleDB_3.4/simpledb/metadata/IndexInfo.java#L67
    return numBlocks / 2; // FIXME: Lets divide by 42 for now
}

int IndexInfo::recordsOutput() const {
    return d_statInfo.recordsOutput() / d_statInfo.distinctValues(d_fieldName);
}

int IndexInfo::distinctValues(std::string_view fname) const {
    return d_fieldName == fname ? 1 : d_statInfo.distinctValues(d_fieldName);
}

std::shared_ptr<simpledb::index::Index> IndexInfo::open() {
    // FIXME: Make switchable with BTreeIndex
    // return std::make_shared<simpledb::index::hash::HashIndex>(d_tx, d_indexName, d_indexLayout);
    return std::make_shared<simpledb::index::btree::BTreeIndex>(d_tx, d_indexName, d_indexLayout);
}

std::shared_ptr<simpledb::record::Layout> IndexInfo::createIndexLayout() {
    auto schema = std::make_shared<simpledb::record::Schema>();
    schema->addIntField("block");
    schema->addIntField("id");
    if (d_tableSchema->getType(d_fieldName) == ::jdbc::ColumnType::INT) {
        schema->addIntField("dataval");
    } else {
        int fieldLen = d_tableSchema->getLength(d_fieldName);
        schema->addStringField("dataval", fieldLen);
    }
    return std::make_shared<simpledb::record::Layout>(*schema);
}

} // namespace simpledb::metadata