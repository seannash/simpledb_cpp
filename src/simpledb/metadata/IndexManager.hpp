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
    IndexManager(bool is_new,
                std::shared_ptr<simpledb::metadata::TableManager> table_manager,
                std::shared_ptr<simpledb::metadata::StatManager> stat_manager,
                std::shared_ptr<simpledb::tx::Transaction> tx);
    ~IndexManager() = default;

    void create_index(std::string_view iname,
                      std::string_view tname,
                      std::string_view fname,
                      std::shared_ptr<simpledb::tx::Transaction> tx);

    std::map<std::string, IndexInfo> get_index_info(std::string_view tname, std::shared_ptr<simpledb::tx::Transaction> tx);

private:
    std::shared_ptr<simpledb::metadata::TableManager> d_table_manager;
    std::shared_ptr<simpledb::metadata::StatManager> d_stat_manager;
    std::shared_ptr<simpledb::record::Layout> d_layout;
};

} // namespace simpledb::metadata
