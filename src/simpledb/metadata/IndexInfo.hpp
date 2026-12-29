#pragma once

#include "simpledb/tx/Transaction.hpp"
#include <string_view>
#include <memory>
#include "StatInfo.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/index/Index.hpp"

namespace simpledb::metadata {

class IndexInfo {
public:
    IndexInfo(std::string_view iname,
              std::string_view fname,
              std::shared_ptr<simpledb::record::Schema> tableSchema,
              std::shared_ptr<simpledb::tx::Transaction> tx,
              StatInfo statInfo);
    // FIXME: Should these be here
    IndexInfo(const IndexInfo& other) = default;
    IndexInfo& operator=(const IndexInfo& other) = default;
    ~IndexInfo() = default;

    std::shared_ptr<simpledb::index::Index> open();

    int blocksAccessed() const;
    int recordsOutput() const;
    int distinctValues(std::string_view fname) const;

private:
    std::string d_indexName;
    std::string d_fieldName;
    std::shared_ptr<simpledb::tx::Transaction> d_tx;
    std::shared_ptr<simpledb::record::Schema> d_tableSchema;
    std::shared_ptr<simpledb::record::Layout> d_indexLayout;
    StatInfo d_statInfo;

    std::shared_ptr<simpledb::record::Layout> createIndexLayout();

};

} // namespace simpledb::metadata   