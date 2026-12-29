#pragma once

#include "simpledb/metadata/TableManager.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/metadata/StatInfo.hpp"
#include "simpledb/record/Layout.hpp"
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <mutex>

namespace simpledb::metadata {


class StatManager {
public:
    StatManager(simpledb::metadata::TableManager& tblManager, simpledb::tx::Transaction& tx);
    ~StatManager() = default;

    StatInfo getStatInfo(std::string tblname, std::shared_ptr<const simpledb::record::Layout> layout, simpledb::tx::Transaction& tx);
    
private:
    std::mutex d_mutex;
    simpledb::metadata::TableManager& d_tblManager;
    std::unordered_map<std::string, StatInfo> d_stats;
    int d_numCalls;

    void refreshStats(simpledb::tx::Transaction& tx);
    StatInfo calculateStats(std::string tblname, std::shared_ptr<const simpledb::record::Layout> layout, simpledb::tx::Transaction& tx);

};
} // namespace simpledb::metadata