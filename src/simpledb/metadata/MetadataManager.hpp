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
    MetadataManager(bool isNew, simpledb::tx::Transaction& tx);

    ~MetadataManager() = default;
    MetadataManager(const MetadataManager&) = delete;
    MetadataManager& operator=(const MetadataManager&) = delete;

    void createTable(
        std::string_view tableName,
        const simpledb::record::Schema& schema,
        simpledb::tx::Transaction& tx);

    std::shared_ptr<const simpledb::record::Layout> getLayout(
        std::string_view tableName,
        simpledb::tx::Transaction& tx);
    
    void createView(
        std::string_view viewName,
        std::string_view viewDef,
        simpledb::tx::Transaction& tx);

    std::string getViewDef(
        std::string_view viewName,
        simpledb::tx::Transaction& tx);

    void createIndex(
        std::string_view indexName,
        std::string_view tableName,
        std::string_view fieldName,
        simpledb::tx::Transaction& tx);

    std::map<std::string, IndexInfo> getIndexInfo(
        std::string_view tableName,
        simpledb::tx::Transaction& tx);

    StatInfo getStatInfo(
        std::string_view tableName,
        std::shared_ptr<const simpledb::record::Layout> layout,
        simpledb::tx::Transaction& tx);

private:
    // In order of construction: each refers to the ones before it.
    simpledb::metadata::TableManager d_tableManager;
    simpledb::metadata::ViewManager d_viewManager;
    simpledb::metadata::StatManager d_statManager;
    simpledb::metadata::IndexManager d_indexManager;
};
} // namespace simpledb::metadata