#include "simpledb/metadata/StatManager.hpp"
#include "simpledb/record/TableScan.hpp"
#include <stdexcept>

namespace simpledb::metadata {

StatManager::StatManager(std::shared_ptr<simpledb::metadata::TableManager> tblManager,
                        std::shared_ptr<simpledb::tx::Transaction> tx)
: d_mutex()
, d_tblManager(tblManager)
, d_stats()
, d_numCalls(0) {
    refreshStats(tx);
}

StatInfo StatManager::getStatInfo(std::string tblname,
                              std::shared_ptr<simpledb::record::Layout> layout,
                              std::shared_ptr<simpledb::tx::Transaction> tx) {
    std::lock_guard<std::mutex> lock(d_mutex);
    d_numCalls++;
    if (d_numCalls > 100) {
        refreshStats(tx);
    }
    auto it = d_stats.find(tblname);
    if (it == d_stats.end()) {
        auto si = calculateStats(tblname, layout, tx);
        d_stats.emplace(tblname, si);
        return si;
    }
    return it->second;
}

void StatManager::refreshStats(std::shared_ptr<simpledb::tx::Transaction> tx) {
    d_stats.clear();
    d_numCalls = 0;
    auto tcatLayout = d_tblManager->getLayout("tblcat", tx);
    simpledb::record::TableScan tcat(tx, "tblcat", tcatLayout);
    while (tcat.next()) {
        std::string tblname = tcat.getString("tblname");
        auto layout = d_tblManager->getLayout(tblname, tx);
        auto si = calculateStats(tblname, layout, tx);
        d_stats.emplace(tblname, si);
    }
    tcat.close();
}

StatInfo StatManager::calculateStats(std::string tblname,
                                      std::shared_ptr<simpledb::record::Layout> layout,
                                      std::shared_ptr<simpledb::tx::Transaction> tx) {
    int numBlocks = 0;
    int numRecords = 0;
    simpledb::record::TableScan ts(tx, tblname, layout);
    while (ts.next()) {
        numBlocks = ts.currentRid().blockNumber() + 1;
        numRecords++;
    }
    ts.close();
    return StatInfo(numBlocks, numRecords);
}

} // namespace simpledb::metadata
