#include "simpledb/index/hash/HashIndex.hpp"

namespace {
const int NUM_BUCKETS = 100;
}

namespace simpledb::index::hash {

HashIndex::HashIndex(std::shared_ptr<simpledb::tx::Transaction> tx, 
                    std::string_view indexName, 
                    std::shared_ptr<simpledb::record::Layout> indexLayout)
    : d_tx(std::move(tx))
    , d_indexName(indexName)
    , d_indexLayout(std::move(indexLayout))
    , d_searchKey()
    , d_ts(nullptr)
{
}

void HashIndex::beforeFirst(const simpledb::query::Constant& dataval)
{
    close();
    d_searchKey = dataval;
    int bucket = d_searchKey.hashCode() % NUM_BUCKETS;
    std::string tableName = d_indexName + std::to_string(bucket);
    d_ts = std::make_shared<simpledb::record::TableScan>(d_tx, tableName, d_indexLayout);
}

bool HashIndex::next()
{
    while (d_ts->next()) {
        if (d_ts->getVal("dataval") == d_searchKey) {
            return true;
        }
    }
    return false;
}

simpledb::record::RID HashIndex::getDataRid()
{
    int blknum = d_ts->getInt("block");
    int id = d_ts->getInt("id");
    return simpledb::record::RID(blknum, id);
}

void HashIndex::insert(const simpledb::query::Constant& dataval, 
                      const simpledb::record::RID& rid)                   
{
    beforeFirst(dataval);
    d_ts->insert();
    d_ts->setInt("block", rid.blockNumber());
    d_ts->setInt("id", rid.slot());
    d_ts->setVal("dataval", dataval);
}

void HashIndex::deleteRow(const simpledb::query::Constant& dataval, 
                           const simpledb::record::RID& rid)
{
    beforeFirst(dataval);
    while (next()) {
        if (getDataRid() == rid) {
            d_ts->deleteRecord();
            return;
        }
    }
}

void HashIndex::close()
{
    if (d_ts) {
        d_ts->close();
    }
}

int HashIndex::searchCost(int numBlocks, int rpb)
{
    return numBlocks / NUM_BUCKETS;
}

} // namespace simpledb::index::hash