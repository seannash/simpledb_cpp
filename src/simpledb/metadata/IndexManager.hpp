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
                simpledb::metadata::TableManager& tableManager,
                simpledb::metadata::StatManager& statManager,
                simpledb::tx::Transaction& tx);
    ~IndexManager() = default;

    void createIndex(std::string_view iname,
                      std::string_view tname,
                      std::string_view fname,
                      simpledb::tx::Transaction& tx);

    std::map<std::string, IndexInfo> getIndexInfo(std::string_view tname, simpledb::tx::Transaction& tx);

private:
    simpledb::metadata::TableManager& d_tableManager;
    simpledb::metadata::StatManager& d_statManager;
    std::shared_ptr<const simpledb::record::Layout> d_layout;
};

} // namespace simpledb::metadata
