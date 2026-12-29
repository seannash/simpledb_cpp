#pragma once

#include <memory>

#include "simpledb/tx/Transaction.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/TableScan.hpp"
#include "simpledb/record/Layout.hpp"

namespace simpledb::materialize {

class TempTable {
public:
    TempTable(simpledb::tx::Transaction& tx, 
            const simpledb::record::Schema& schema);

    std::unique_ptr<simpledb::record::TableScan> open() const;

    std::string_view tableName() const;

    std::shared_ptr<const simpledb::record::Layout> getLayout() const;

    static std::string nextTableName();

private:
    static std::mutex s_mutex;
    simpledb::tx::Transaction& d_tx;
    std::string d_tblname;
    std::shared_ptr<const simpledb::record::Layout> d_layout;
};

}  // namespace simpledb::materialize