#include "simpledb/metadata/MetadataManager.hpp"
#include <stdexcept>

namespace simpledb::metadata {

MetadataManager::MetadataManager(bool isNew, std::shared_ptr<simpledb::tx::Transaction> tx) {
    d_tableManager = std::make_shared<TableManager>(isNew, tx);
    d_viewManager = std::make_shared<ViewManager>(isNew, d_tableManager, tx);
    d_statManager = std::make_shared<StatManager>(d_tableManager, tx);
    d_indexManager = std::make_shared<IndexManager>(isNew, d_tableManager, d_statManager, tx);
}

void MetadataManager::createTable(
       std::string_view tableName,
       std::shared_ptr<simpledb::record::Schema> schema,
       std::shared_ptr<simpledb::tx::Transaction> tx) {
    d_tableManager->createTable(tableName, schema, tx);
}

std::shared_ptr<simpledb::record::Layout> MetadataManager::getLayout(
        std::string_view tableName,
        std::shared_ptr<simpledb::tx::Transaction> tx) {
    return d_tableManager->getLayout(tableName, tx);
}

void MetadataManager::createView(
        std::string_view viewName,
        std::string_view viewDef,
        std::shared_ptr<simpledb::tx::Transaction> tx) {
    d_viewManager->createView(viewName, viewDef, tx);
}

std::string MetadataManager::getViewDef(
        std::string_view viewName,
        std::shared_ptr<simpledb::tx::Transaction> tx) {
    return d_viewManager->getViewDef(viewName, tx);
}

void MetadataManager::createIndex(
        std::string_view indexName,
        std::string_view tableName,
        std::string_view fieldName,
        std::shared_ptr<simpledb::tx::Transaction> tx) {
    d_indexManager->createIndex(indexName, tableName, fieldName, tx);
}

std::map<std::string, IndexInfo> MetadataManager::getIndexInfo(
        std::string_view tableName,
        std::shared_ptr<simpledb::tx::Transaction> tx) {
    return d_indexManager->getIndexInfo(tableName, tx);
}

StatInfo MetadataManager::getStatInfo(
        std::string_view tableName,
        std::shared_ptr<simpledb::record::Layout> layout,
        std::shared_ptr<simpledb::tx::Transaction> tx) {
    return d_statManager->getStatInfo(std::string(tableName), layout, tx);
}

} // namespace simpledb::metadata
