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
              const simpledb::record::Schema& tableSchema,
              simpledb::tx::Transaction& tx,
              StatInfo statInfo);
    ~IndexInfo() = default;

    std::unique_ptr<simpledb::index::Index> open();

    int blocksAccessed() const;
    int recordsOutput() const;
    int distinctValues(std::string_view fname) const;

private:
    std::string d_indexName;
    std::string d_fieldName;
    simpledb::tx::Transaction& d_tx;
    std::shared_ptr<const simpledb::record::Layout> d_indexLayout;
    StatInfo d_statInfo;

    std::shared_ptr<const simpledb::record::Layout> createIndexLayout(const simpledb::record::Schema& tableSchema) const;

};

} // namespace simpledb::metadata   