#pragma once

#include "simpledb/record/Schema.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/metadata/TableManager.hpp"
#include "simpledb/metadata/StatManager.hpp"
#include "simpledb/metadata/IndexManager.hpp"
#include "simpledb/metadata/ViewManager.hpp"
#include <memory>
#include <string_view>

namespace simpledb::metadata {

class MetadataManager {
public:
    MetadataManager(bool isNew, std::shared_ptr<simpledb::tx::Transaction> tx);

    ~MetadataManager() = default;

    void createTable(
        std::string_view tableName,
        std::shared_ptr<simpledb::record::Schema> schema,
        std::shared_ptr<simpledb::tx::Transaction> tx);

    std::shared_ptr<simpledb::record::Layout> getLayout(
        std::string_view tableName,
        std::shared_ptr<simpledb::tx::Transaction> tx);
    
    void createView(
        std::string_view viewName,
        std::string_view viewDef,
        std::shared_ptr<simpledb::tx::Transaction> tx);

    std::string getViewDef(
        std::string_view viewName,
        std::shared_ptr<simpledb::tx::Transaction> tx);

    void createIndex(
        std::string_view indexName,
        std::string_view tableName,
        std::string_view fieldName,
        std::shared_ptr<simpledb::tx::Transaction> tx);

    std::map<std::string, IndexInfo> getIndexInfo(
        std::string_view tableName,
        std::shared_ptr<simpledb::tx::Transaction> tx);

    StatInfo getStatInfo(
        std::string_view tableName,
        std::shared_ptr<simpledb::record::Layout> layout,
        std::shared_ptr<simpledb::tx::Transaction> tx);

private:
    std::shared_ptr<simpledb::metadata::TableManager> d_tableManager;
    std::shared_ptr<simpledb::metadata::ViewManager> d_viewManager;
    std::shared_ptr<simpledb::metadata::StatManager> d_statManager;
    std::shared_ptr<simpledb::metadata::IndexManager> d_indexManager;
};
} // namespace simpledb::metadata