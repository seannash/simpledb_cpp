#include "simpledb/metadata/IndexManager.hpp"
#include <stdexcept>
#include "simpledb/record/TableScan.hpp"
namespace simpledb::metadata {

IndexManager::IndexManager(bool isNew,
                         std::shared_ptr<simpledb::metadata::TableManager> tableManager,
                         std::shared_ptr<simpledb::metadata::StatManager> statManager,
                         std::shared_ptr<simpledb::tx::Transaction> tx)
: d_tableManager(tableManager)
, d_statManager(statManager) {
    if (isNew) {
        auto schema = std::make_shared<simpledb::record::Schema>();
        schema->addStringField("indexname", TableManager::MAX_NAME_LEN);
        schema->addStringField("tablename", TableManager::MAX_NAME_LEN);
        schema->addStringField("fieldname", TableManager::MAX_NAME_LEN);
        d_tableManager->createTable("idxcat", schema, tx);
    }
    d_layout = d_tableManager->getLayout("idxcat", tx);
}

void IndexManager::createIndex(std::string_view iname,
                              std::string_view tname,
                              std::string_view fname,
                              std::shared_ptr<simpledb::tx::Transaction> tx) {
    simpledb::record::TableScan ts(tx, "idxcat", d_layout);
    ts.insert();
    ts.setString("indexname", iname);
    ts.setString("tablename", tname);
    ts.setString("fieldname", fname);
    ts.close();
}

std::map<std::string, IndexInfo> IndexManager::getIndexInfo(std::string_view tname,
                                     std::shared_ptr<simpledb::tx::Transaction> tx) {
    std::map<std::string, IndexInfo> result;
    simpledb::record::TableScan ts(tx, "idxcat", d_layout);
    while (ts.next()) {
        if (ts.getString("tablename") == tname) {
            std::string  indexname = ts.getString("indexname");
            std::string fieldname = ts.getString("fieldname");
            auto layout = d_tableManager->getLayout(tname, tx);
            StatInfo statInfo = d_statManager->getStatInfo(std::string(tname), layout, tx);
            // FIXME: Converting a reference to a shared_ptr is stuff of nightmares
            auto tableSchema = std::make_shared<simpledb::record::Schema>(layout->schema());
            IndexInfo indexInfo(indexname,
                                 fieldname,
                                 tableSchema,
                                 tx,
                                 statInfo);
            result.emplace(fieldname, indexInfo);
        }
    }
    ts.close();
    return result;
}

} // namespace simpledb::metadata
