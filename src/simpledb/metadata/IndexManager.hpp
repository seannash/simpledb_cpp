#pragma once

#include "simpledb/metadata/TableManager.hpp"
#include "simpledb/metadata/StatManager.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/metadata/IndexInfo.hpp"
#include "simpledb/record/Layout.hpp"

#include <memory>
#include <string_view>
#include <map>
namespace simpledb::metadata {

class IndexManager {
public:
    IndexManager(bool isNew,
                std::shared_ptr<simpledb::metadata::TableManager> tableManager,
                std::shared_ptr<simpledb::metadata::StatManager> statManager,
                std::shared_ptr<simpledb::tx::Transaction> tx);
    ~IndexManager() = default;

    void createIndex(std::string_view iname,
                      std::string_view tname,
                      std::string_view fname,
                      std::shared_ptr<simpledb::tx::Transaction> tx);

    std::map<std::string, IndexInfo> getIndexInfo(std::string_view tname, std::shared_ptr<simpledb::tx::Transaction> tx);

private:
    std::shared_ptr<simpledb::metadata::TableManager> d_tableManager;
    std::shared_ptr<simpledb::metadata::StatManager> d_statManager;
    std::shared_ptr<simpledb::record::Layout> d_layout;
};

} // namespace simpledb::metadata
