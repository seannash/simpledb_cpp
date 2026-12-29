#include "simpledb/materialize/TempTable.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/record/Layout.hpp"
#include <sstream>
#include <mutex>

namespace simpledb::materialize {

std::mutex TempTable::s_mutex;
static int nextTableNum = 0;

TempTable::TempTable(std::shared_ptr<simpledb::tx::Transaction> tx, 
                    std::shared_ptr<simpledb::record::Schema> schema)
: d_tx(std::move(tx))
, d_tblname(nextTableName())
, d_layout(std::make_shared<simpledb::record::Layout>(*schema))
{}

std::shared_ptr<simpledb::record::TableScan> TempTable::open() const {
    return std::make_shared<simpledb::record::TableScan>(d_tx, d_tblname, d_layout);
}

std::string_view TempTable::tableName() const {
    return d_tblname;
}

std::shared_ptr<simpledb::record::Layout> TempTable::getLayout() const {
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