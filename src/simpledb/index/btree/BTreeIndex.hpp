#pragma once

#include <memory>
#include <string>

#include "simpledb/index/Index.hpp"
#include "simpledb/file/BlockId.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/query/Constant.hpp"
#include "simpledb/record/RID.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/file/BlockId.hpp"
#include "simpledb/index/btree/BTPage.hpp"
#include "simpledb/index/btree/BTreeLeaf.hpp"
namespace simpledb::index::btree {

class BTreeIndex : public simpledb::index::Index {
public:
    BTreeIndex(std::shared_ptr<simpledb::tx::Transaction> tx, const std::string& idxname, std::shared_ptr<simpledb::record::Layout> leafLayout);

    void beforeFirst(const simpledb::query::Constant& dataval) override;
    bool next() override;
    simpledb::record::RID getDataRid() override;
    void insert(const simpledb::query::Constant& key, const simpledb::record::RID& rid) override;
    void deleteRow(const simpledb::query::Constant& key, const simpledb::record::RID& rid) override;
    void close() override;

    // Estimated number of block accesses to find all index records with a given
    // key, for an index of numBlocks blocks holding rpb records each.
    static int searchCost(int numBlocks, int rpb);
    
private:
    std::shared_ptr<simpledb::tx::Transaction> d_tx;
    std::shared_ptr<simpledb::record::Layout> d_dirLayout;
    std::shared_ptr<simpledb::record::Layout> d_leafLayout;
    std::string d_leaftbl;
    simpledb::file::BlockId d_root;
    std::unique_ptr<BTreeLeaf> d_leaf;
    simpledb::file::BlockId d_rootblk;
};

} // namespace simpledb::index::btree