#include "simpledb/materialize/TempTable.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/record/Layout.hpp"
#include <sstream>
#include <mutex>

namespace simpledb::materialize {

std::mutex TempTable::s_mutex;
static int nextTableNum = 0;

TempTable::TempTable(simpledb::tx::Transaction& tx, 
                    const simpledb::record::Schema& schema)
: d_tx(tx)
, d_tblname(nextTableName())
, d_layout(std::make_shared<const simpledb::record::Layout>(schema))
{}

std::unique_ptr<simpledb::record::TableScan> TempTable::open() const {
    return std::make_unique<simpledb::record::TableScan>(d_tx, d_tblname, d_layout);
}

std::string_view TempTable::tableName() const {
    return d_tblname;
}

std::shared_ptr<const simpledb::record::Layout> TempTable::getLayout() const {
    return d_layout;
}

std::string TempTable::nextTableName() {
    std::lock_guard<std::mutex> lock(s_mutex);
    std::stringstream ss;
    // FileManager deletes files starting with "temp_" when a database is opened.
    ss << "temp_" << nextTableNum++;
    return ss.str();
}

} // namespace simpledb::materialize 